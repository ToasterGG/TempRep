#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "BotCharacter.h"
#include "BotTypeConfig.generated.h"

/**
 * Configuration data for different bot types
 * Can be used with a data table for easy configuration in editor
 */
USTRUCT(BlueprintType)
struct FBotTypeConfig : public FTableRowBase
{
	GENERATED_BODY()

	// ========== IDENTITY ==========

	/** Bot type identifier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	EBotType BotType = EBotType::Soldier;

	/** Display name for this bot type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	FString DisplayName = TEXT("Soldier");

	/** Description of this bot type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	FString Description = TEXT("Balanced combat bot");

	// ========== HEALTH & COMBAT ==========

	/** Maximum health points */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxHealth = 100.0f;

	/** Starting armor */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float StartingArmor = 0.0f;

	/** Bot accuracy (0-1, where 1 is perfect aim) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float Accuracy = 0.8f;

	/** Time between fire attempts (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FireInterval = 0.2f;

	/** Preferred distance to maintain during combat (cm) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float PreferredCombatDistance = 500.0f;

	/** Health threshold below which bot flees (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FleeHealthThreshold = 0.3f;

	// ========== PERCEPTION ==========

	/** How far the bot can perceive the player (cm) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perception")
	float PerceptionRange = 3000.0f;

	/** Reaction time delay (seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Perception")
	float ReactionTime = 0.1f;

	// ========== MOVEMENT ==========

	/** Base movement speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SpeedMultiplier = 1.0f;

	/** Whether this bot type can climb */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	bool bCanClimb = true;

	// ========== WEAPONS ==========

	/** Weapon class to spawn with */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<class AWeapon> PrimaryWeapon;

	/** Secondary weapon (optional) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TSubclassOf<class AWeapon> SecondaryWeapon;

	/** Magazine size for weapons */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	int32 MagazineSize = 30;

	// ========== LOOT DROPS ==========

	/** Base drop chance (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float LootDropChance = 0.8f;

	/** Number of loot items to drop on death */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 LootDropCount = 1;

	/** Score reward for killing this bot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 ScoreReward = 100;
};

/**
 * Manager for bot type configurations
 * Provides easy access to configurations for any bot type
 */
UCLASS()
class FPSARENA_API UBotTypeConfig : public UObject
{
	GENERATED_BODY()

public:
	// ========== CONFIGURATION MANAGEMENT ==========

	/**
	 * Get the configuration for a specific bot type
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Bot Config")
	static FBotTypeConfig GetBotTypeConfig(EBotType BotType);

	/**
	 * Apply bot type configuration to a character
	 */
	UFUNCTION(BlueprintCallable, Category = "Bot Config")
	static void ApplyBotTypeConfig(ABotCharacter* BotCharacter, EBotType BotType);

	/**
	 * Configure loot drops for a bot type
	 */
	UFUNCTION(BlueprintCallable, Category = "Bot Config")
	static void ConfigureLootDropsForBot(ABotCharacter* BotCharacter, EBotType BotType);

protected:
	// Default configurations for each bot type
	static void InitializeDefaultConfigs();
	
	// Configuration cache
	static TMap<EBotType, FBotTypeConfig> ConfigCache;
	static bool bConfigsInitialized;
};
