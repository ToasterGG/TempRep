#include "Bot/BotCharacter.h"
#include "Bot/BotAIController.h"
#include "Bot/BotTypeConfig.h"
#include "Player/FPSArenaPlayerCharacter.h"
#include "Game/FPSArenaGameMode.h"
#include "Weapon/Weapon.h"
#include "Weapon/WeaponConfig.h"
#include "Weapon/WeaponManager.h"
#include "Loot/LootDropper.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "Engine/TargetPoint.h"

ABotCharacter::ABotCharacter()
{
	PrimaryActorTick.TickInterval = 0.0f;

	// Don't rotate character with camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = BaseSpeed * SpeedMultiplier;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;

	// Initialize health
	CurrentHealth = MaxHealth;

	// Set AI controller
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Create loot dropper component
	LootDropper = CreateDefaultSubobject<ULootDropper>(TEXT("LootDropper"));

	// Create floating health label
	HealthLabel = CreateDefaultSubobject<UTextRenderComponent>(TEXT("HealthLabel"));
	HealthLabel->SetupAttachment(RootComponent);
	HealthLabel->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));
	HealthLabel->SetHorizontalAlignment(EHTA_Center);
	HealthLabel->SetVerticalAlignment(EVRTA_TextCenter);
	HealthLabel->SetTextRenderColor(FColor::Red);
	HealthLabel->SetText(FText::FromString(TEXT("100 / 100")));
	HealthLabel->SetWorldSize(30.0f);
}

void ABotCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Apply bot type configuration
	UBotTypeConfig::ApplyBotTypeConfig(this, BotType);
	
	// Configure loot drops for this bot type
	UBotTypeConfig::ConfigureLootDropsForBot(this, BotType);

	CurrentHealth = MaxHealth;

	// Get game mode reference
	GameMode = Cast<AFPSArenaGameMode>(GetWorld()->GetAuthGameMode());

	// Get player reference
	TargetPlayer = Cast<AFPSArenaPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	// Get AI controller
	BotAIController = Cast<ABotAIController>(GetController());

	// Initialize weapon
	InitializeWeapon();

	// If no patrol waypoints configured, attempt to find TargetPoint actors in the world
	if (PatrolWaypoints.Num() == 0 && GetWorld())
	{
		for (TActorIterator<ATargetPoint> It(GetWorld()); It; ++It)
		{
			ATargetPoint* TP = *It;
			if (TP)
			{
				PatrolWaypoints.Add(TP->GetActorLocation());
			}
		}

		if (PatrolWaypoints.Num() > 0)
		{
			UE_LOG(LogTemp, Warning, TEXT("Bot %s found %d patrol points."), *BotName, PatrolWaypoints.Num());
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Bot spawned: %s (Type: %s, Health: %.0f)"), *BotName, *UEnum::GetValueAsString(BotType), CurrentHealth);
}

void ABotCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!IsAlive())
	{
		if (HealthLabel)
		{
			HealthLabel->SetVisibility(false);
		}
		return;
	}

	if (HealthLabel)
	{
		FString HealthText = FString::Printf(TEXT("%.0f / %.0f"), CurrentHealth, MaxHealth);
		HealthLabel->SetText(FText::FromString(HealthText));
		FLinearColor HealthColor = FLinearColor::LerpUsingHSV(FLinearColor::Red, FLinearColor::Green, GetHealthPercent());
		HealthLabel->SetTextRenderColor(HealthColor.ToFColor(true));
	}

	// Update AI logic
	UpdateAI(DeltaTime);

	// Update timers
	TimeSinceLastFire += DeltaTime;
	TimeSinceLastStrafeChange += DeltaTime;
}

void ABotCharacter::UpdateAI(float DeltaTime)
{
	// Update perception
	UpdatePerception(DeltaTime);

	// Execute behavior based on state
	switch (CurrentState)
	{
		case EBotState::Idle:
		{
			if (CanSeePlayer())
			{
				ChangeState(EBotState::Alert);
			}
			break;
		}

		case EBotState::Patrolling:
		{
			if (CanSeePlayer())
			{
				ChangeState(EBotState::Alert);
			}
			else
			{
				Patrol(DeltaTime);
			}
			break;
		}

		case EBotState::Alert:
		{
			if (!CanSeePlayer())
			{
				// Lost sight of player - patrol
				ChangeState(EBotState::Patrolling);
			}
			else
			{
				ChangeState(EBotState::Attacking);
			}
			break;
		}

		case EBotState::Attacking:
		{
			if (!CanSeePlayer())
			{
				// Lost sight of player
				ChangeState(EBotState::Patrolling);
			}
			else if (GetHealthPercent() < FleeHealthThreshold && GetDistanceToPlayer() < 1500.0f)
			{
				// Low on health - flee
				ChangeState(EBotState::Fleeing);
			}
			else
			{
				// Consider seeking cover if recently damaged
				if (GetWorld() && (GetWorld()->GetTimeSeconds() - LastDamageTime) < 3.0f && !bInCover && !bSeekingCover && GetHealthPercent() < 0.8f)
				{
					FVector FoundCover = FindCoverForThreat(TargetPlayer ? TargetPlayer->GetActorLocation() : GetActorLocation());
					if (!FoundCover.IsZero())
					{
						bSeekingCover = true;
						CoverLocation = FoundCover;
					}
				}

				// If seeking cover, move toward it
				if (bSeekingCover)
				{
					MoveToward(CoverLocation, DeltaTime);
					if (FVector::Dist(GetActorLocation(), CoverLocation) <= CoverAcceptRadius)
					{
						bSeekingCover = false;
						StartUsingCover();
					}
				}
				else if (bInCover)
				{
					// In cover: use defensive behavior (peek and fire occasionally)
					AttackPlayer(DeltaTime);
					// Leave cover if safe
					if (GetWorld() && (GetWorld()->GetTimeSeconds() - LastDamageTime) > 6.0f)
					{
						StopUsingCover();
					}
				}
				else
				{
					// Default attacking behavior
					AttackPlayer(DeltaTime);
				}
			}
			break;
		}

		case EBotState::Fleeing:
		{
			if (GetHealthPercent() > FleeHealthThreshold * 1.5f)
			{
				// Health recovered - return to combat
				ChangeState(EBotState::Attacking);
			}
			else
			{
				FleeFromPlayer(DeltaTime);
			}
			break;
		}

		case EBotState::Dead:
		{
			// Do nothing
			break;
		}

		default:
			break;
	}
}

void ABotCharacter::UpdatePerception(float DeltaTime)
{
	LastPerceptionCheck += DeltaTime;

	if (LastPerceptionCheck < PerceptionCheckInterval)
	{
		return;
	}

	LastPerceptionCheck = 0.0f;

	if (CanSeePlayer())
	{
		LastKnownPlayerPosition = TargetPlayer->GetActorLocation();
	}
}

bool ABotCharacter::CanSeePlayer()
{
	if (!TargetPlayer || !IsAlive())
	{
		return false;
	}

	float DistanceToPlayer = GetDistanceToPlayer();

	// Check if player is in perception range
	if (DistanceToPlayer < 0.0f || DistanceToPlayer > PerceptionRange)
	{
		return false;
	}

	// Raycast to check line of sight
	FVector BotLocation = GetActorLocation();
	FVector PlayerLocation = TargetPlayer->GetActorLocation();
	FVector Direction = (PlayerLocation - BotLocation).GetSafeNormal();

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(TargetPlayer);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		BotLocation,
		PlayerLocation,
		ECC_Visibility,
		QueryParams
	);

	// If nothing blocks the line of sight, we can see the player
	return !bHit || HitResult.GetActor() == TargetPlayer;
}

float ABotCharacter::GetDistanceToPlayer() const
{
	if (!TargetPlayer)
	{
		return -1.0f;
	}

	return FVector::Dist(GetActorLocation(), TargetPlayer->GetActorLocation());
}

FVector ABotCharacter::GetDirectionToPlayer() const
{
	if (!TargetPlayer)
	{
		return FVector::ZeroVector;
	}

	return (TargetPlayer->GetActorLocation() - GetActorLocation()).GetSafeNormal();
}

void ABotCharacter::AttackPlayer(float DeltaTime)
{
	if (!TargetPlayer || !IsAlive())
	{
		return;
	}

	float DistanceToPlayer = GetDistanceToPlayer();
	FVector PlayerDirection = GetDirectionToPlayer();

	// If too far, move closer
	if (DistanceToPlayer > FireRange)
	{
		MoveToward(TargetPlayer->GetActorLocation(), DeltaTime);
		bHasCombatMoveTarget = false;
	}
	// If too close, maintain distance
	else if (DistanceToPlayer < PreferredCombatDistance * 0.85f)
	{
		MoveAwayFromPlayer(DeltaTime);
		bHasCombatMoveTarget = false;
	}
	// In good range - circle the player using pathfinding and stable strafing
	else
	{
		if (!bHasCombatMoveTarget || TimeSinceLastStrafeChange >= StrafeChangeCooldown || FVector::Dist(GetActorLocation(), CombatMoveTarget) <= 120.0f)
		{
			TimeSinceLastStrafeChange = 0.0f;
			StrafeDirectionSign = (FMath::RandBool() ? 1 : -1);

			FVector StrafeDirection = FVector::CrossProduct(PlayerDirection, FVector::UpVector).GetSafeNormal() * (float)StrafeDirectionSign;
			FVector ForwardOffset = PlayerDirection * FMath::RandRange(-120.0f, 120.0f);
			CombatMoveTarget = TargetPlayer->GetActorLocation() + StrafeDirection * CombatStrafeRadius + ForwardOffset;
			CombatMoveTarget.Z = GetActorLocation().Z;
			bHasCombatMoveTarget = true;
		}

		MoveToward(CombatMoveTarget, DeltaTime);
	}

	// If bot can climb, check for nearby climbable surface and start climb sometimes
	if (bCanClimb && !bIsClimbing)
	{
		if (DetectClimbableSurface() && FMath::FRand() < 0.15f)
		{
			StartClimbing();
		}
	}

	// Fire at player
	FireAtPlayer();
}

void ABotCharacter::FleeFromPlayer(float DeltaTime)
{
	if (!TargetPlayer || !IsAlive())
	{
		return;
	}

	MoveAwayFromPlayer(DeltaTime);
}

void ABotCharacter::Patrol(float DeltaTime)
{
	// If we have patrol waypoints, move between them using the AI controller
	if (PatrolWaypoints.Num() > 0)
	{
		FVector Target = PatrolWaypoints[CurrentPatrolIndex % PatrolWaypoints.Num()];
		float Dist = FVector::Dist(GetActorLocation(), Target);

		if (Dist <= 120.0f)
		{
			CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolWaypoints.Num();
		}

		// Request movement via AI controller
		if (BotAIController)
		{
			BotAIController->MoveToTargetLocation(Target, 80.0f);
		}
		else
		{
			// Fallback local movement
			MoveToward(Target, DeltaTime);
		}

		return;
	}

	// Fallback: simple wander if no patrol points
	if (FMath::RandRange(0.0f, 1.0f) > 0.98f)
	{
		FVector RandomDirection = FMath::VRand();
		RandomDirection.Z = 0.0f;  // Keep on ground
		GetCharacterMovement()->AddInputVector(RandomDirection, false);
	}
}

void ABotCharacter::MoveToward(FVector TargetLocation, float DeltaTime)
{
	// If we have an AI controller, request pathfinding movement
	if (BotAIController)
	{
		BotAIController->MoveToTargetLocation(TargetLocation, 60.0f);
		return;
	}

	// Fallback: simple local movement input
	FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal();
	GetCharacterMovement()->AddInputVector(Direction, false);
}

void ABotCharacter::MoveAwayFromPlayer(float DeltaTime)
{
	if (!TargetPlayer)
	{
		return;
	}

	FVector AwayDirection = (GetActorLocation() - TargetPlayer->GetActorLocation()).GetSafeNormal();
	FVector AwayTarget = GetActorLocation() + AwayDirection * PreferredCombatDistance * 1.25f;
	AwayTarget.Z = GetActorLocation().Z;

	if (BotAIController)
	{
		BotAIController->MoveToTargetLocation(AwayTarget, 100.0f);
	}
	else
	{
		GetCharacterMovement()->AddInputVector(AwayDirection, false);
	}
}

void ABotCharacter::FireAtPlayer()
{
	if (!CurrentWeapon || !TargetPlayer || !IsAlive())
	{
		return;
	}

	// Check fire interval
	if (TimeSinceLastFire < FireInterval)
	{
		return;
	}

	// If out of ammo, request reload and skip this firing tick
	if (CurrentWeapon->CurrentAmmo <= 0)
	{
		if (!CurrentWeapon->bIsReloading)
		{
			CurrentWeapon->Reload();
		}
		return;
	}

	// If low on ammo, occasionally decide to reload (makes bots more intelligent)
	if (CurrentWeapon->CurrentAmmo < FMath::Max(1, FMath::RoundToInt(CurrentWeapon->MagazineSize * 0.15f)))
	{
		if (!CurrentWeapon->bIsReloading && FMath::FRand() < 0.2f)
		{
			CurrentWeapon->Reload();
			return;
		}
	}

	// Apply accuracy - some spread to fire direction
	FVector FireDirection = GetDirectionToPlayer();
	
	if (Accuracy < 1.0f)
	{
		float InaccuracyAmount = (1.0f - Accuracy) * 10.0f;  // Increase spread with lower accuracy
		FVector Right = FireDirection.Cross(FVector::UpVector).GetSafeNormal();
		FVector Up = Right.Cross(FireDirection).GetSafeNormal();

		FireDirection += Right * FMath::RandRange(-InaccuracyAmount, InaccuracyAmount) * 0.1f;
		FireDirection += Up * FMath::RandRange(-InaccuracyAmount, InaccuracyAmount) * 0.1f;
		FireDirection = FireDirection.GetSafeNormal();
	}

	// Fire weapon
	FVector FireOrigin = GetActorLocation() + FVector(0, 0, 50);  // Offset from ground
	CurrentWeapon->FireWeapon(FireOrigin, FireDirection);

	TimeSinceLastFire = 0.0f;
}

void ABotCharacter::InitializeWeapon()
{
	if (!GetWorld())
	{
		return;
	}

	// Spawn a weapon for the bot based on its type config
	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this;
	SpawnParams.Instigator = this;

	CurrentWeapon = GetWorld()->SpawnActor<AWeapon>(AWeapon::StaticClass(), GetActorLocation(), FRotator::ZeroRotator, SpawnParams);

	if (!CurrentWeapon)
	{
		return;
	}

	// Map bot type to a weapon preset
	EWeaponType WeaponTypeForBot = EWeaponType::Rifle;

	switch (BotType)
	{
		case EBotType::Scout:
			WeaponTypeForBot = EWeaponType::Rifle;
			break;
		case EBotType::Soldier:
			WeaponTypeForBot = EWeaponType::Rifle;
			break;
		case EBotType::Tank:
			WeaponTypeForBot = EWeaponType::Shotgun;
			break;
		case EBotType::Assassin:
			WeaponTypeForBot = EWeaponType::SniperRifle;
			break;
		case EBotType::Engineer:
			WeaponTypeForBot = EWeaponType::SMG;
			break;
		default:
			WeaponTypeForBot = EWeaponType::Rifle;
			break;
	}

	UWeaponConfig::ApplyWeaponConfig(CurrentWeapon, WeaponTypeForBot);
	CurrentWeapon->WeaponName = FString::Printf(TEXT("%s %s"), *BotName, *UEnum::GetValueAsString(WeaponTypeForBot));
	CurrentWeapon->CurrentAmmo = CurrentWeapon->MagazineSize;
	CurrentWeapon->ReserveAmmo = CurrentWeapon->MagazineSize * 2;

	// Update bot fire range to match weapon range
	FireRange = CurrentWeapon->MaxRange;

	CurrentWeapon->AttachToComponent(GetMesh(), FAttachmentTransformRules::KeepRelativeTransform, FName("WeaponSocket"));
	CurrentWeapon->EquipWeapon();
}

float ABotCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float FinalDamage = ApplyArmorMitigation(DamageAmount);

	CurrentHealth -= FinalDamage;
	// Record the time we were hit for cover decisions
	if (GetWorld())
	{
		LastDamageTime = GetWorld()->GetTimeSeconds();
	}

	if (CurrentHealth <= 0.0f)
	{
		Die();
	}

	return FinalDamage;
}

float ABotCharacter::ApplyArmorMitigation(float IncomingDamage)
{
	if (CurrentArmor > 0.0f)
	{
		float DamageToArmor = IncomingDamage * 0.5f;
		float DamageRemaining = IncomingDamage * 0.5f;

		if (CurrentArmor >= DamageToArmor)
		{
			CurrentArmor -= DamageToArmor;
			return DamageRemaining;
		}
		else
		{
			DamageRemaining += (DamageToArmor - CurrentArmor);
			CurrentArmor = 0.0f;
			return DamageRemaining;
		}
	}

	return IncomingDamage;
}

void ABotCharacter::Die()
{
	ChangeState(EBotState::Dead);
	GetCharacterMovement()->DisableMovement();
	SetActorEnableCollision(false);
	if (HealthLabel)
	{
		HealthLabel->SetVisibility(false);
	}

	// Drop loot
	if (LootDropper)
	{
		LootDropper->DropLoot(GetActorLocation());
	}

	// Notify game mode
	if (GameMode)
	{
		GameMode->OnBotKilled(this);
	}

	// TODO: Play death animation
	// TODO: Create death effects
	// TODO: Create giblets/ragdoll

	UE_LOG(LogTemp, Warning, TEXT("Bot died: %s"), *BotName);

	// If pooling is enabled, return to pool; otherwise destroy actor
	if (GameMode && GameMode->bUseObjectPooling)
	{
		// Hide and disable ticking; GameMode will keep this instance for reuse
		SetActorHiddenInGame(true);
		SetActorTickEnabled(false);
		// GameMode::ReturnBotToPool will keep reference
		GameMode->ReturnBotToPool(this);
	}
	else
	{
		// Destroy bot after a short delay to allow any effects to play
		GetWorld()->DestroyActor(this);
	}
}

void ABotCharacter::ResetForReuse(EBotType NewType, const FVector& SpawnLocation)
{
	// Reset basic state
	SetActorLocation(SpawnLocation);
	SetActorHiddenInGame(false);
	SetActorTickEnabled(true);
	SetActorEnableCollision(true);
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
	CurrentState = EBotState::Idle;
	bInCover = false;
	bSeekingCover = false;
	LastDamageTime = -9999.0f;

	// Apply type config and reinitialize health/armor
	BotType = NewType;
	UBotTypeConfig::ApplyBotTypeConfig(this, BotType);
	CurrentHealth = MaxHealth;

	// Ensure weapon is reset
	if (CurrentWeapon)
	{
		CurrentWeapon->Destroy();
		CurrentWeapon = nullptr;
	}
	InitializeWeapon();

	UE_LOG(LogTemp, Warning, TEXT("Bot reused from pool: %s (Type: %s)"), *BotName, *UEnum::GetValueAsString(BotType));
}

void ABotCharacter::ChangeState(EBotState NewState)
{
	if (CurrentState != NewState)
	{
		CurrentState = NewState;
		StateChangeTime = 0.0f;
		UE_LOG(LogTemp, Warning, TEXT("Bot %s changed state to: %s"), *BotName, *UEnum::GetValueAsString(NewState));
	}
}

float ABotCharacter::GetHealthPercent() const
{
	return MaxHealth > 0 ? (CurrentHealth / MaxHealth) : 0.0f;
}

bool ABotCharacter::IsAlive() const
{
	return CurrentState != EBotState::Dead && CurrentHealth > 0.0f;
}

bool ABotCharacter::IsInCombat() const
{
	return CurrentState == EBotState::Attacking || CurrentState == EBotState::Fleeing;
}

FVector ABotCharacter::FindCoverForThreat(const FVector& ThreatLocation)
{
	if (!GetWorld())
	{
		return FVector::ZeroVector;
	}

	FVector Origin = GetActorLocation();
	const int32 Samples = 12;
	for (int32 i = 0; i < Samples; ++i)
	{
		float Angle = (360.0f / Samples) * i;
		FVector Dir = FVector(FMath::Cos(FMath::DegreesToRadians(Angle)), FMath::Sin(FMath::DegreesToRadians(Angle)), 0.0f);
		FVector End = Origin + Dir * CoverSearchRadius + FVector(0,0,50);

		FHitResult Hit;
		FCollisionQueryParams Params;
		Params.AddIgnoredActor(this);

		bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Origin, End, ECC_Visibility, Params);
		if (bHit)
		{
			// Ensure the hit point provides some occlusion from the threat
			FVector ToThreat = (ThreatLocation - Hit.ImpactPoint).GetSafeNormal();
			float Dot = FVector::DotProduct(Hit.ImpactNormal, ToThreat);
			// If normal faces away from threat, it's reasonable cover
			if (Dot > 0.3f)
			{
				DrawDebugSphere(GetWorld(), Hit.ImpactPoint, 24.0f, 8, FColor::Green, false, 2.0f);
				return Hit.ImpactPoint + Hit.ImpactNormal * 40.0f;
			}
		}
	}

	return FVector::ZeroVector;
}

void ABotCharacter::StartUsingCover()
{
	bInCover = true;
	// Slow down firing while in cover
	FireInterval *= 1.6f;
}

void ABotCharacter::StopUsingCover()
{
	if (bInCover)
	{
		bInCover = false;
		FireInterval = FMath::Max(0.05f, FireInterval / 1.6f);
	}
}

bool ABotCharacter::DetectClimbableSurface()
{
	FVector Start = GetActorLocation();
	FVector Forward = GetActorForwardVector();
	FVector End = Start + Forward * ClimbDetectionDistance + FVector(0,0,50);

	FHitResult Hit;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bHit)
	{
		// Consider roughly vertical surfaces climbable
		float NormalZ = Hit.ImpactNormal.Z;
		if (NormalZ < 0.9f)
		{
			DrawDebugLine(GetWorld(), Start, Hit.ImpactPoint, FColor::Blue, false, 1.0f, 0, 2.0f);
			return true;
		}
	}

	return false;
}

void ABotCharacter::StartClimbing()
{
	if (bIsClimbing || !GetCharacterMovement())
	{
		return;
	}

	bIsClimbing = true;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	GetCharacterMovement()->Velocity = FVector(0, 0, ClimbingSpeed);

	// Stop climbing after a short duration
	if (GetWorld())
	{
		GetWorld()->GetTimerManager().SetTimer(ClimbTimerHandle, this, &ABotCharacter::StopClimbing, 0.9f, false);
	}
}

void ABotCharacter::StopClimbing()
{
	if (!bIsClimbing || !GetCharacterMovement())
	{
		return;
	}

	bIsClimbing = false;
	GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}
