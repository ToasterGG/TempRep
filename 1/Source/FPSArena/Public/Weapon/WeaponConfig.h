#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Weapon.h"
#include "WeaponConfig.generated.h"

/**
 * Configuration for different weapon types
 * Stores stats for Rifle, Shotgun, SMG, Sniper Rifle, etc.
 */
USTRUCT(BlueprintType)
struct FWeaponConfig : public FTableRowBase
{
	GENERATED_BODY()

	// ========== IDENTITY ==========

	/** Weapon type */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	EWeaponType WeaponType = EWeaponType::Rifle;

	/** Display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	FString DisplayName = TEXT("Rifle");

	/** Weapon description */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Identity")
	FString Description = TEXT("Balanced all-purpose weapon");

	// ========== FIRING ==========

	/** Damage per shot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firing")
	float Damage = 25.0f;

	/** Fire rate (shots per second) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firing")
	float FireRate = 10.0f;

	/** Magazine size (rounds per mag) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firing")
	int32 MagazineSize = 30;

	/** Time to reload in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Firing")
	float ReloadTime = 2.0f;

	// ========== ACCURACY ==========

	/** Bullet spread in degrees (hip fire) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Accuracy")
	float Spread = 1.5f;

	/** ADS spread reduction multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Accuracy")
	float ADSSpreadMultiplier = 0.3f;

	// ========== RANGE ==========

	/** Maximum weapon range in cm */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Range")
	float MaxRange = 10000.0f;

	/** Distance at which damage falloff starts */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Range")
	float MinDamageRange = 500.0f;

	/** Damage falloff ratio (0-1, at max range) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Range")
	float DamageFalloffRatio = 0.5f;

	// ========== SPECIAL PROPERTIES ==========

	/** Number of pellets per shot (shotgun) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Special")
	int32 PelletsPerShot = 1;

	/** Whether this is a hitscan weapon (vs projectile) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Special")
	bool bIsHitscan = true;

	/** Weapon weight/handling (affects swap time) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Special")
	float WeaponWeight = 1.0f;  // 1.0 = default, < 1.0 = lighter/faster
};

/**
 * Weapon configuration manager
 * Provides presets and application of weapon configs
 */
UCLASS()
class FPSARENA_API UWeaponConfig : public UObject
{
	GENERATED_BODY()

public:
	// ========== CONFIGURATION MANAGEMENT ==========

	/**
	 * Get the configuration for a specific weapon type
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon Config")
	static FWeaponConfig GetWeaponConfig(EWeaponType WeaponType);

	/**
	 * Apply weapon configuration to a weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon Config")
	static void ApplyWeaponConfig(AWeapon* Weapon, EWeaponType WeaponType);

	/**
	 * Get all available weapon types
	 */
	UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Weapon Config")
	static TArray<EWeaponType> GetAvailableWeaponTypes();

protected:
	static void InitializeDefaultConfigs();
	
	static TMap<EWeaponType, FWeaponConfig> ConfigCache;
	static bool bConfigsInitialized;
};
