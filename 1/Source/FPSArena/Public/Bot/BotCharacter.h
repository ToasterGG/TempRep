#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BotCharacter.generated.h"

class UBehaviorTree;
class UBlackboardComponent;
class UTextRenderComponent;
class AWeapon;

/**
 * Bot AI character for the arena
 * Different bot types inherit from this class
 */
UENUM(BlueprintType)
enum class EBotType : uint8
{
	Scout UMETA(DisplayName = "Scout"),
	Soldier UMETA(DisplayName = "Soldier"),
	Tank UMETA(DisplayName = "Tank"),
	Assassin UMETA(DisplayName = "Assassin"),
	Engineer UMETA(DisplayName = "Engineer")
};

UENUM(BlueprintType)
enum class EBotState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Patrolling UMETA(DisplayName = "Patrolling"),
	Alert UMETA(DisplayName = "Alert"),
	Attacking UMETA(DisplayName = "Attacking"),
	Fleeing UMETA(DisplayName = "Fleeing"),
	Dead UMETA(DisplayName = "Dead")
};

UCLASS()
class FPSARENA_API ABotCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ABotCharacter();

	// ========== BOT PROPERTIES ==========

	/** Bot type */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Bot")
	EBotType BotType = EBotType::Soldier;

	/** Bot display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Bot")
	FString BotName = TEXT("Soldier");

	/** Current bot state */
	UPROPERTY(BlueprintReadOnly, Category = "Bot")
	EBotState CurrentState = EBotState::Idle;

	// ========== HEALTH & DAMAGE ==========

	/** Max health points */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;

	/** Current health points */
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	/** Armor protection */
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurrentArmor = 0.0f;

	/** Score reward given when this bot is killed */
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	int32 ScoreReward = 100;

	// ========== COMBAT PROPERTIES ==========

	/** Perception range (how far bot can see) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float PerceptionRange = 3000.0f;

	/** Fire range (how close before attacking) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FireRange = 1000.0f;

	/** Preferred distance to maintain from player */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float PreferredCombatDistance = 550.0f;

	/** Bot weapon accuracy (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float Accuracy = 0.78f;

	/** Time between firing attempts */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FireInterval = 0.25f;

	/** Health threshold for fleeing */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FleeHealthThreshold = 0.3f;

	// ========== MOVEMENT PROPERTIES ==========

	/** Base movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float BaseSpeed = 600.0f;

	/** Speed multiplier for this bot type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SpeedMultiplier = 1.0f;

	/** Can this bot climb */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	bool bCanClimb = true;

	/** Is currently climbing */
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bIsClimbing = false;

	/** How far to check for climbable surfaces (cm) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float ClimbDetectionDistance = 100.0f;

	/** Climbing movement speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float ClimbingSpeed = 200.0f;

	/** Strafing behavior: time between strafing direction changes */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float StrafeChangeCooldown = 0.8f;

	/** Combat strafe radius while circling the player */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float CombatStrafeRadius = 420.0f;

	/** Internal timer since last strafe direction change */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float TimeSinceLastStrafeChange = 0.0f;

	/** Current combat movement target for strafing and repositioning */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	FVector CombatMoveTarget = FVector::ZeroVector;

	/** Whether the current combat movement target is valid */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	bool bHasCombatMoveTarget = false;

	/** Current strafe direction sign (+1 or -1) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	int32 StrafeDirectionSign = 1;

	/** Timer handle for climb duration */
	FTimerHandle ClimbTimerHandle;

	/** Last time this bot took damage (seconds) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	float LastDamageTime = -9999.0f;

	/** Cover search properties */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float CoverSearchRadius = 800.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	bool bSeekingCover = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	bool bInCover = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	FVector CoverLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float CoverAcceptRadius = 120.0f;

	/** Find a nearby cover point relative to a threat location */
	FVector FindCoverForThreat(const FVector& ThreatLocation);

	void StartUsingCover();
	void StopUsingCover();

	// ========== AI PROPERTIES ==========

	/** Behavior tree asset */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
	UBehaviorTree* BehaviorTree;

	/** AI controller reference */
	class ABotAIController* BotAIController;

	/** Last known player position */
	UPROPERTY(BlueprintReadOnly, Category = "AI")
	FVector LastKnownPlayerPosition = FVector::ZeroVector;

	/** Time since last fire */
	float TimeSinceLastFire = 0.0f;

	/** Last perception check time */
	float LastPerceptionCheck = 0.0f;

	/** Perception check interval */
	float PerceptionCheckInterval = 0.1f;

	// ========== REFERENCES ==========

	/** Target player */
	class AFPSArenaPlayerCharacter* TargetPlayer;

	/** Current weapon */
	UPROPERTY(BlueprintReadOnly, Category = "Combat")
	AWeapon* CurrentWeapon;

	/** Game mode reference */
	class AFPSArenaGameMode* GameMode;

	/** Loot dropper component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Loot")
	class ULootDropper* LootDropper;

	/** Floating health label displayed above the bot */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI")
	UTextRenderComponent* HealthLabel;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ========== COMBAT ==========

	/**
	 * Take damage
	 */
	void Die();

	/**
	 * Reset bot state when reused from an object pool
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ResetForReuse(EBotType NewType, const FVector& SpawnLocation);

	/**
	 * Die and cleanup
	 */
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Die();

	/**
	 * Apply armor mitigation to incoming damage
	 */
	float ApplyArmorMitigation(float IncomingDamage);

	// ========== PERCEPTION & AI ==========

	/**
	 * Check if bot can see the player
	 * @return True if player is visible and in range
	 */
	UFUNCTION(BlueprintCallable, Category = "AI")
	bool CanSeePlayer();

	/**
	 * Get distance to player
	 * @return Distance to player (or -1 if no player)
	 */
	UFUNCTION(BlueprintCallable, Category = "AI")
	float GetDistanceToPlayer() const;

	/**
	 * Get direction to player
	 * @return Direction vector to player
	 */
	UFUNCTION(BlueprintCallable, Category = "AI")
	FVector GetDirectionToPlayer() const;

	/**
	 * Update bot AI logic
	 */
	void UpdateAI(float DeltaTime);

	/**
	 * Update perception (check for player)
	 */
	void UpdatePerception(float DeltaTime);

	/**
	 * Make bot attack the player
	 */
	void AttackPlayer(float DeltaTime);

	/**
	 * Make bot flee from player
	 */
	void FleeFromPlayer(float DeltaTime);

	/**
	 * Make bot patrol around
	 */
	void Patrol(float DeltaTime);

	/**
	 * Move toward a target location
	 */
	void MoveToward(FVector TargetLocation, float DeltaTime);

	/**
	 * Move away from player
	 */
	void MoveAwayFromPlayer(float DeltaTime);

	/** Climbing helpers */
	bool DetectClimbableSurface();
	void StartClimbing();
	void StopClimbing();

	/**
	 * Fire at player
	 */
	void FireAtPlayer();

	// ========== GETTERS ==========

	UFUNCTION(BlueprintCallable, Category = "Bot")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Bot")
	bool IsAlive() const;

	UFUNCTION(BlueprintCallable, Category = "AI")
	bool IsInCombat() const;

protected:
	/**
	 * Initialize bot weapon
	 */
	void InitializeWeapon();

	/**
	 * Current patrol point index
	 */
	int32 CurrentPatrolIndex = 0;

	/**
	 * Patrol waypoints (in the future, use navigation mesh)
	 */
	TArray<FVector> PatrolWaypoints;

	/**
	 * Time since last state change
	 */
	float StateChangeTime = 0.0f;

	/**
	 * Change bot state
	 */
	void ChangeState(EBotState NewState);
};
