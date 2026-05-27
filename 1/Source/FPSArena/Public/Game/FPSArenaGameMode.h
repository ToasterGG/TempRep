#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "FPSArenaGameMode.generated.h"

class AFPSArenaPlayerCharacter;
class ABotCharacter;
class UFPSArenaHUD;

/**
 * Main game mode for FPS Arena Shooter
 * Manages game state, wave progression, and bot spawning
 */
UENUM(BlueprintType)
enum class EGameState : uint8
{
	Menu UMETA(DisplayName = "Menu"),
	Playing UMETA(DisplayName = "Playing"),
	Paused UMETA(DisplayName = "Paused"),
	WaveComplete UMETA(DisplayName = "Wave Complete"),
	GameOver UMETA(DisplayName = "Game Over")
};

UCLASS()
class FPSARENA_API AFPSArenaGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AFPSArenaGameMode();

	// ========== GAME STATE ==========

	/** Current game state */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	EGameState CurrentGameState = EGameState::Menu;

	/** Current wave number */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 CurrentWave = 1;

	/** Total kills in current game */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 TotalKills = 0;

	/** Total score earned from kills and bonuses */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 TotalScore = 0;

	/** Total shots fired this session */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 TotalShotsFired = 0;

	/** Total successful hits this session */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 TotalHits = 0;

	/** Time survived in seconds */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	float TimeSurvived = 0.0f;

	/** Game start time */
	float GameStartTime = 0.0f;

	// ========== BOT SPAWNING ==========

	/** Number of bots to spawn in current wave */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 BotsPerWave = 3;

	/** Increase bots per wave by this amount each wave */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 BotIncreasePerWave = 2;

	/** Time between bot spawns in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float SpawnInterval = 2.5f;

	/** Maximum number of active bots allowed simultaneously (spawn cap) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 MaxActiveBots = 12;

	/** Minimum allowed spawn distance from player (cm) to avoid immediate engagement */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	float MinSpawnDistanceFromPlayer = 1000.0f;

	/** Maximum attempts to find a valid spawn location before falling back */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 MaxSpawnLocationAttempts = 6;

	/** Calculate spawn interval for a given wave (may scale with difficulty) */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	float GetSpawnIntervalForWave(int32 WaveNumber) const;

	/** Populate a simple set of default spawn point vectors around player or world origin */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void PopulateDefaultSpawnPoints(int32 Count, float Radius);

	/** Difficulty multiplier (affects bot accuracy and health) */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	float DifficultyMultiplier = 1.0f;

	// ========== BOT TYPE CONFIGURATION ==========

	/** Array of bot types to spawn in waves (rotates through them) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bot Types")
	TArray<EBotType> BotTypesForWaves;

	/** Mix bot types in each wave (if true, spawns random types) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bot Types")
	bool bMixBotTypesInWaves = true;

	// ========== GAMEPLAY PARAMETERS ==========

	/** Bot character class to spawn */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<class ABotCharacter> BotCharacterClass;

	/** Spawn points for bots */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TArray<FVector> BotSpawnPoints;

	/** Registered actor-based spawn points placed in level */
	UPROPERTY(BlueprintReadOnly, Category = "Spawning")
	TArray<AActor*> RegisteredSpawnPointActors;

	/** Register a placed spawn point actor (called from ASpawnPoint instances) */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void RegisterSpawnPoint(AActor* SpawnPoint);

	/** Get a spawn location (prefers registered actor spawn points, falls back to vector list) */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	FVector GetSpawnLocation() const;

	/** Player character reference */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	AFPSArenaPlayerCharacter* PlayerCharacter;

	/** HUD widget class to display during gameplay */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UFPSArenaHUD> HUDWidgetClass;

	/** Active HUD instance */
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UFPSArenaHUD* ActiveHUD = nullptr;

	/** Accuracy threshold for bots (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bot AI")
	float BotBaseAccuracy = 0.72f;

	/** Reaction time for bots in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bot AI")
	float BotReactionTime = 0.35f;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ========== OBJECT POOLING ==========

	/** Enable object pooling for bots (reuses actors instead of destroying) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	bool bUseObjectPooling = true;

	/** Initial number of bots to preload into the pool */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	int32 BotPoolSize = 12;

	/** Internal pool of bot instances for reuse */
	UPROPERTY(BlueprintReadOnly, Category = "Spawning")
	TArray<class ABotCharacter*> BotPool;

	/** Initialize the bot pool (pre-spawn instances) */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void InitializeBotPool();

	/** Get an available bot from pool matching type, or nullptr if none */
	ABotCharacter* GetPooledBotOfType(EBotType BotType);

	/** Return a bot to the pool after death */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	void ReturnBotToPool(ABotCharacter* Bot);

	// ========== GAME MANAGEMENT ==========

	/**
	 * Start a new game
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartGame();

	/**
	 * Pause the game
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void PauseGame();

	/**
	 * Resume the game
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void ResumeGame();

	/**
	 * End the current game
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void EndGame();

	/**
	 * Restart the current game session
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void RestartGame();

	/**
	 * Handle player death
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void OnPlayerDeath();

	/**
	 * Handle bot death
	 * @param KilledBot The bot that died
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void OnBotKilled(class ABotCharacter* KilledBot);

	// ========== WAVE MANAGEMENT ==========

	/**
	 * Start the next wave
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartNextWave();

	/**
	 * Get number of bots for a given wave
	 * @param WaveNumber Wave number (1-based)
	 * @return Number of bots to spawn
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	int32 GetBotsForWave(int32 WaveNumber);

	/**
	 * Get difficulty multiplier for a wave
	 * @param WaveNumber Wave number (1-based)
	 * @return Difficulty multiplier
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	float GetDifficultyForWave(int32 WaveNumber);

	/**
	 * Get the bot type to spawn for a given wave
	 * @param WaveNumber Wave number (1-based)
	 * @return Bot type to spawn
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	EBotType GetBotTypeForWave(int32 WaveNumber);

	// ========== SCORING ==========

	/**
	 * Get current score
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	int32 GetCurrentScore() const;

	/**
	 * Get accuracy percentage
	 */
	UFUNCTION(BlueprintCallable, Category = "Game")
	float GetAccuracy() const;

	/** Returns seconds until the next scheduled bot spawn */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	float GetNextSpawnCountdown() const;

	/** Returns the number of bots remaining to spawn in the current wave */
	UFUNCTION(BlueprintCallable, Category = "Spawning")
	int32 GetBotsRemainingInWave() const;

	// ========== GETTERS ==========

	UFUNCTION(BlueprintCallable, Category = "Game")
	EGameState GetGameState() const;

	UFUNCTION(BlueprintCallable, Category = "Game")
	bool IsGameActive() const;

protected:
	/** Current active bots in the arena */
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 ActiveBotCount = 0;

	/** Timer for spawning bots */
	FTimerHandle SpawnTimerHandle;

	/** Timer for wave delay */
	FTimerHandle WaveDelayTimerHandle;

	/** Number of bots spawned in current wave */
	int32 BotsSpawnedInWave = 0;

	/** Number of bots still waiting to spawn for current wave */
	UPROPERTY(BlueprintReadOnly, Category = "Spawning")
	int32 RemainingBotsToSpawn = 0;

	/**
	 * Spawn a single bot with configurable type
	 * @param BotType The type of bot to spawn
	 * @return True if the bot was successfully spawned or reused
	 */
	bool SpawnBotOfType(EBotType BotType);
	void SpawnBotOfType(EBotType BotType);

	/**
	 * Spawn a single bot (uses wave-based type selection)
	 */
	void SpawnBot();

	/**
	 * Called when all bots in a wave are defeated
	 */
	void OnWaveComplete();

};
