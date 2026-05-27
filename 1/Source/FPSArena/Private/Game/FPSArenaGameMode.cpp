#include "Game/FPSArenaGameMode.h"
#include "Player/FPSArenaPlayerCharacter.h"
#include "Bot/BotCharacter.h"
#include "Bot/BotTypeConfig.h"
#include "UI/FPSArenaHUD.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"

AFPSArenaGameMode::AFPSArenaGameMode()
{
	PrimaryActorTick.TickInterval = 0.0f;
	PrimaryActorTick.TickRate = 0.0f;
}

void AFPSArenaGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Get the player character
	PlayerCharacter = Cast<AFPSArenaPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	if (!PlayerCharacter)
	{
		UE_LOG(LogTemp, Warning, TEXT("AFPSArenaGameMode: Player character not found!"));
	}

	if (!HUDWidgetClass)
	{
		HUDWidgetClass = UFPSArenaHUD::StaticClass();
	}

	if (!ActiveHUD && HUDWidgetClass)
	{
		ActiveHUD = CreateWidget<UFPSArenaHUD>(GetWorld(), HUDWidgetClass);
		if (ActiveHUD)
		{
			ActiveHUD->AddToViewport();
		}
	}

	// Ensure there are spawn points configured; if not, populate sensible defaults
	if (RegisteredSpawnPointActors.Num() == 0 && BotSpawnPoints.Num() == 0)
	{
		PopulateDefaultSpawnPoints(5, 800.0f);
	}

	StartGame();

	// Initialize pooling if configured
	if (bUseObjectPooling)
	{
		InitializeBotPool();
	}
}

void AFPSArenaGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsGameActive())
	{
		TimeSurvived = GetWorld()->GetTimeSeconds() - GameStartTime;
	}
}

void AFPSArenaGameMode::StartGame()
{
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(WaveDelayTimerHandle);

	CurrentGameState = EGameState::Playing;
	CurrentWave = 1;
	TotalKills = 0;
	TotalScore = 0;
	TotalShotsFired = 0;
	TotalHits = 0;
	TimeSurvived = 0.0f;
	GameStartTime = GetWorld()->GetTimeSeconds();
	ActiveBotCount = 0;

	if (PlayerCharacter)
	{
		PlayerCharacter->ResetPlayer();
	}

	if (ActiveHUD)
	{
		ActiveHUD->ShowStatusMessage(TEXT("Wave 1"), 2.0f);
	}

	StartNextWave();

	UE_LOG(LogTemp, Warning, TEXT("Game Started!"));
}

void AFPSArenaGameMode::PauseGame()
{
	if (CurrentGameState == EGameState::Playing)
	{
		CurrentGameState = EGameState::Paused;
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.0f);
		if (ActiveHUD)
		{
			ActiveHUD->ShowStatusMessage(TEXT("Paused"), 2.0f);
		}
		UE_LOG(LogTemp, Warning, TEXT("Game Paused"));
	}
}

void AFPSArenaGameMode::ResumeGame()
{
	if (CurrentGameState == EGameState::Paused)
	{
		CurrentGameState = EGameState::Playing;
		UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 1.0f);
		if (ActiveHUD)
		{
			ActiveHUD->ShowStatusMessage(TEXT("Resumed"), 2.0f);
		}
		UE_LOG(LogTemp, Warning, TEXT("Game Resumed"));
	}
}

void AFPSArenaGameMode::EndGame()
{
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(WaveDelayTimerHandle);

	CurrentGameState = EGameState::GameOver;
	UGameplayStatics::SetGlobalTimeDilation(GetWorld(), 0.0f);
	if (ActiveHUD)
	{
		ActiveHUD->ShowStatusMessage(FString::Printf(TEXT("GAME OVER - Score: %d\nPress Restart"), GetCurrentScore()), 6.0f);
	}

	UE_LOG(LogTemp, Warning, TEXT("Game Over! Kills: %d, Score: %d, Time: %.1f seconds"), TotalKills, GetCurrentScore(), TimeSurvived);
}

void AFPSArenaGameMode::OnPlayerDeath()
{
	EndGame();
}

void AFPSArenaGameMode::RegisterShotFired()
{
	TotalShotsFired++;
}

void AFPSArenaGameMode::RegisterShotHit()
{
	TotalHits++;
}

void AFPSArenaGameMode::RestartGame()
{
	GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	GetWorld()->GetTimerManager().ClearTimer(WaveDelayTimerHandle);

	// Destroy any remaining bots before restarting
	for (TActorIterator<ABotCharacter> It(GetWorld()); It; ++It)
	{
		ABotCharacter* Bot = *It;
		if (Bot && !Bot->IsPendingKill())
		{
			Bot->Destroy();
		}
	}

	StartGame();
	if (ActiveHUD)
	{
		ActiveHUD->ShowStatusMessage(TEXT("Restarting..."), 2.0f);
	}
}

void AFPSArenaGameMode::InitializeBotPool()
{
	if (!BotCharacterClass || !GetWorld())
	{
		UE_LOG(LogTemp, Warning, TEXT("InitializeBotPool: BotCharacterClass not set or no world available."));
		return;
	}

	for (int32 i = 0; i < BotPoolSize; ++i)
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		ABotCharacter* PooledBot = GetWorld()->SpawnActor<ABotCharacter>(BotCharacterClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
		if (PooledBot)
		{
			// Mark pooled bot as inactive
			PooledBot->SetActorHiddenInGame(true);
			PooledBot->SetActorTickEnabled(false);
			PooledBot->SetActorEnableCollision(false);
			PooledBot->GetCharacterMovement()->DisableMovement();
			PooledBot->CurrentState = EBotState::Dead;
			BotPool.Add(PooledBot);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Initialized bot pool with %d actors."), BotPool.Num());
}

ABotCharacter* AFPSArenaGameMode::GetPooledBotOfType(EBotType BotType)
{
	for (ABotCharacter* Bot : BotPool)
	{
		if (Bot && Bot->CurrentState == EBotState::Dead)
		{
			return Bot;
		}
	}

	return nullptr;
}

void AFPSArenaGameMode::ReturnBotToPool(ABotCharacter* Bot)
{
	if (!Bot)
	{
		return;
	}

	// Ensure bot is hidden and inactive
	Bot->SetActorHiddenInGame(true);
	Bot->SetActorTickEnabled(false);
	Bot->SetActorEnableCollision(false);
	Bot->GetCharacterMovement()->DisableMovement();

	if (!BotPool.Contains(Bot))
	{
		BotPool.Add(Bot);
	}

	UE_LOG(LogTemp, Warning, TEXT("Returned bot to pool: %s"), *Bot->BotName);
}

void AFPSArenaGameMode::OnBotKilled(ABotCharacter* KilledBot)
{
	TotalKills++;
	ActiveBotCount = FMath::Max(0, ActiveBotCount - 1);

	int32 RewardPoints = 100;
	if (KilledBot)
	{
		RewardPoints = KilledBot->ScoreReward;
	}

	TotalScore += RewardPoints;
	UE_LOG(LogTemp, Warning, TEXT("Bot killed: %s, reward: %d, total score: %d"), KilledBot ? *KilledBot->BotName : TEXT("Unknown"), RewardPoints, TotalScore);

	// Check if wave is complete
	if (ActiveBotCount <= 0 && RemainingBotsToSpawn <= 0)
	{
		OnWaveComplete();
	}
}

void AFPSArenaGameMode::RegisterSpawnPoint(AActor* SpawnPoint)
{
	if (!SpawnPoint)
	{
		return;
	}

	RegisteredSpawnPointActors.AddUnique(SpawnPoint);
	UE_LOG(LogTemp, Warning, TEXT("Registered spawn point: %s"), *SpawnPoint->GetName());
}

FVector AFPSArenaGameMode::GetSpawnLocation() const
{
	// Prefer actor-based registered spawn points
	FVector Candidate = FVector::ZeroVector;

	// Try to sample registered actor spawn points first, ensuring distance from player
	if (RegisteredSpawnPointActors.Num() > 0 && PlayerCharacter)
	{
		for (int32 i = 0; i < MaxSpawnLocationAttempts; ++i)
		{
			int32 Index = FMath::RandRange(0, RegisteredSpawnPointActors.Num() - 1);
			AActor* SpawnActor = RegisteredSpawnPointActors[Index];
			if (SpawnActor)
			{
				Candidate = SpawnActor->GetActorLocation();
				if (FVector::Dist(Candidate, PlayerCharacter->GetActorLocation()) >= MinSpawnDistanceFromPlayer)
				{
					return Candidate;
				}
			}
		}
	}

	// Try configured vector spawn points next
	if (BotSpawnPoints.Num() > 0 && PlayerCharacter)
	{
		for (int32 i = 0; i < MaxSpawnLocationAttempts; ++i)
		{
			int32 RandomIndex = FMath::RandRange(0, BotSpawnPoints.Num() - 1);
			Candidate = BotSpawnPoints[RandomIndex];
			if (FVector::Dist(Candidate, PlayerCharacter->GetActorLocation()) >= MinSpawnDistanceFromPlayer)
			{
				return Candidate;
			}
		}
	}

	// Fallback: random point around player at a safe offset
	if (PlayerCharacter)
	{
		for (int32 i = 0; i < MaxSpawnLocationAttempts; ++i)
		{
			FVector PlayerLocation = PlayerCharacter->GetActorLocation();
			FVector CandidateOffset = FMath::VRand() * FMath::RandRange(MinSpawnDistanceFromPlayer, MinSpawnDistanceFromPlayer + 1200.0f);
			FVector SpawnLocation = PlayerLocation + CandidateOffset;
			SpawnLocation.Z = PlayerLocation.Z;
			if (FVector::Dist(SpawnLocation, PlayerLocation) >= MinSpawnDistanceFromPlayer)
			{
				return SpawnLocation;
			}
		}
	}

	// Last resort
	return FVector(0, 0, 100);
}

void AFPSArenaGameMode::StartNextWave()
{
	CurrentGameState = EGameState::Playing;

	if (ActiveHUD)
	{
		ActiveHUD->ShowStatusMessage(FString::Printf(TEXT("Wave %d"), CurrentWave), 2.0f);
	}

	int32 BotsToSpawn = GetBotsForWave(CurrentWave);
	DifficultyMultiplier = GetDifficultyForWave(CurrentWave);
	BotsSpawnedInWave = 0;
	RemainingBotsToSpawn = BotsToSpawn;
	ActiveBotCount = 0;

	// Initialize bot types if not set
	if (BotTypesForWaves.Num() == 0)
	{
		BotTypesForWaves.Add(EBotType::Scout);
		BotTypesForWaves.Add(EBotType::Soldier);
		BotTypesForWaves.Add(EBotType::Tank);
		BotTypesForWaves.Add(EBotType::Assassin);
		BotTypesForWaves.Add(EBotType::Engineer);
	}

	UE_LOG(LogTemp, Warning, TEXT("Starting Wave %d - Spawning %d bots (Difficulty: %.2f)"), CurrentWave, BotsToSpawn, DifficultyMultiplier);

	// Start spawning bots
	ActiveBotCount = BotsToSpawn;
	float Interval = GetSpawnIntervalForWave(CurrentWave);
	GetWorld()->GetTimerManager().SetTimer(
		SpawnTimerHandle,
		this,
		&AFPSArenaGameMode::SpawnBot,
		Interval,
		true
	);
}

float AFPSArenaGameMode::GetSpawnIntervalForWave(int32 WaveNumber) const
{
	// Scale spawn speed with difficulty (higher difficulty -> faster spawns), clamp to reasonable minimum
	float Difficulty = GetDifficultyForWave(WaveNumber);
	float Interval = SpawnInterval / Difficulty;
	return FMath::Max(0.25f, Interval);
}

void AFPSArenaGameMode::PopulateDefaultSpawnPoints(int32 Count, float Radius)
{
	if (Count <= 0)
	{
		return;
	}

	FVector Center = FVector::ZeroVector;
	if (PlayerCharacter)
	{
		Center = PlayerCharacter->GetActorLocation();
	}

	BotSpawnPoints.Empty();
	for (int32 i = 0; i < Count; ++i)
	{
		float Angle = (360.0f / Count) * i;
		float Rad = FMath::DegreesToRadians(Angle);
		FVector Offset(FMath::Cos(Rad) * Radius, FMath::Sin(Rad) * Radius, 0.0f);
		FVector Point = Center + Offset;
		Point.Z = Center.Z + 150.0f; // height offset
		BotSpawnPoints.Add(Point);
	}

	UE_LOG(LogTemp, Warning, TEXT("PopulateDefaultSpawnPoints: Added %d spawn points around %s"), Count, *Center.ToString());
}

int32 AFPSArenaGameMode::GetBotsForWave(int32 WaveNumber)
{
	return BotsPerWave + (WaveNumber - 1) * BotIncreasePerWave;
}

float AFPSArenaGameMode::GetDifficultyForWave(int32 WaveNumber)
{
	// Difficulty increases by 0.1 each wave, capped at 2.0
	return FMath::Min(1.0f + (WaveNumber - 1) * 0.1f, 2.0f);
}

EBotType AFPSArenaGameMode::GetBotTypeForWave(int32 WaveNumber)
{
	// Initialize default types if not set
	if (BotTypesForWaves.Num() == 0)
	{
		BotTypesForWaves.Add(EBotType::Scout);
		BotTypesForWaves.Add(EBotType::Soldier);
		BotTypesForWaves.Add(EBotType::Tank);
		BotTypesForWaves.Add(EBotType::Assassin);
		BotTypesForWaves.Add(EBotType::Engineer);
	}

	if (bMixBotTypesInWaves)
	{
		// Random bot type
		return BotTypesForWaves[FMath::RandRange(0, BotTypesForWaves.Num() - 1)];
	}
	else
	{
		// Rotate through bot types by wave
		int32 TypeIndex = (WaveNumber - 1) % BotTypesForWaves.Num();
		return BotTypesForWaves[TypeIndex];
	}
}

int32 AFPSArenaGameMode::GetCurrentScore() const
{
	return TotalScore + FMath::FloorToInt(TimeSurvived);
}

int32 AFPSArenaGameMode::GetRemainingBotsToSpawn() const
{
	return FMath::Max(0, RemainingBotsToSpawn);
}

float AFPSArenaGameMode::GetAccuracy() const
{
	if (TotalShotsFired == 0)
	{
		return 0.0f;
	}

	return FMath::RoundToFloat((TotalHits / (float)TotalShotsFired) * 100.0f);
}

float AFPSArenaGameMode::GetNextSpawnCountdown() const
{
	if (!GetWorld())
	{
		return 0.0f;
	}

	return GetWorld()->GetTimerManager().GetTimerRemaining(SpawnTimerHandle);
}

int32 AFPSArenaGameMode::GetBotsRemainingInWave() const
{
	return FMath::Max(0, GetBotsForWave(CurrentWave) - BotsSpawnedInWave);
}

EGameState AFPSArenaGameMode::GetGameState() const
{
	return CurrentGameState;
}

bool AFPSArenaGameMode::IsGameActive() const
{
	return CurrentGameState == EGameState::Playing;
}

void AFPSArenaGameMode::SpawnBot()
{
	if (RemainingBotsToSpawn <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	// Enforce maximum active bots cap
	if (MaxActiveBots > 0 && ActiveBotCount >= MaxActiveBots)
	{
		UE_LOG(LogTemp, Verbose, TEXT("SpawnBot: ActiveBotCount (%d) has reached MaxActiveBots (%d). Skipping spawn."), ActiveBotCount, MaxActiveBots);
		return;
	}

	if (!BotCharacterClass)
	{
		UE_LOG(LogTemp, Error, TEXT("AFPSArenaGameMode: Bot character class not set!"));
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	// Get the bot type for this wave
	EBotType BotTypeToSpawn = GetBotTypeForWave(CurrentWave);
	if (SpawnBotOfType(BotTypeToSpawn))
	{
		ActiveBotCount++;
		RemainingBotsToSpawn--;
		BotsSpawnedInWave++;
	}

	// Check if all bots for this wave have been spawned
	if (RemainingBotsToSpawn <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	}
}

bool AFPSArenaGameMode::SpawnBotOfType(EBotType BotType)
{
	if (!BotCharacterClass)
	{
		UE_LOG(LogTemp, Error, TEXT("AFPSArenaGameMode: Bot character class not set!"));
		return false;
	}

	// Get a spawn location (prefer registered actor spawn points)
	FVector SpawnLocation = GetSpawnLocation();

	// If pooling enabled, try to reuse a pooled bot
	if (bUseObjectPooling)
	{
		ABotCharacter* Pooled = GetPooledBotOfType(BotType);
		if (Pooled)
		{
			Pooled->ResetForReuse(BotType, SpawnLocation);
			BotPool.RemoveSingle(Pooled);
			UE_LOG(LogTemp, Warning, TEXT("Reused pooled bot: %s (Type: %s)"), *Pooled->BotName, *UEnum::GetValueAsString(BotType));
			return true;
		}
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ABotCharacter* NewBot = GetWorld()->SpawnActor<ABotCharacter>(BotCharacterClass, SpawnLocation, FRotator::ZeroRotator, SpawnParams);

	if (NewBot)
	{
		// Set the bot type before BeginPlay applies config
		NewBot->BotType = BotType;

		// Apply difficulty multiplier on top of bot type config
		NewBot->MaxHealth *= DifficultyMultiplier;
		NewBot->CurrentHealth = NewBot->MaxHealth;
		NewBot->Accuracy = FMath::Clamp(NewBot->Accuracy * DifficultyMultiplier, 0.0f, 1.0f);

		UE_LOG(LogTemp, Warning, TEXT("Spawned bot: %s (Type: %s, Health: %.0f, Accuracy: %.2f)"), 
			*NewBot->BotName, *UEnum::GetValueAsString(BotType), NewBot->MaxHealth, NewBot->Accuracy);
		return true;
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to spawn bot of type %s!"), *UEnum::GetValueAsString(BotType));
		return false;
	}
}

void AFPSArenaGameMode::OnWaveComplete()
{
	CurrentGameState = EGameState::WaveComplete;
	CurrentWave++;

	UE_LOG(LogTemp, Warning, TEXT("Wave Complete! Starting wave %d in 5 seconds..."), CurrentWave);

	// Wait before starting next wave
	GetWorld()->GetTimerManager().SetTimer(
		WaveDelayTimerHandle,
		this,
		&AFPSArenaGameMode::StartNextWave,
		5.0f,
		false
	);
}
