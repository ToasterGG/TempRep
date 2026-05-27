#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weapon.generated.h"

class USkeletalMeshComponent;

/**
 * Base weapon class for all weapons in FPS Arena
 */
UENUM(BlueprintType)
enum class EWeaponType : uint8
{
	Pistol UMETA(DisplayName = "Pistol"),
	Rifle UMETA(DisplayName = "Rifle"),
	Shotgun UMETA(DisplayName = "Shotgun"),
	SMG UMETA(DisplayName = "SMG"),
	SniperRifle UMETA(DisplayName = "Sniper Rifle"),
	RocketLauncher UMETA(DisplayName = "Rocket Launcher"),
	PlasmaGun UMETA(DisplayName = "Plasma Gun"),
	Minigun UMETA(DisplayName = "Minigun")
};

UCLASS()
class FPSARENA_API AWeapon : public AActor
{
	GENERATED_BODY()

public:
	AWeapon();

	// ========== WEAPON PROPERTIES ==========

	/** Weapon type */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Weapon")
	EWeaponType WeaponType = EWeaponType::Pistol;

	/** Weapon display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FString WeaponName = TEXT("Pistol");

	/** Damage per shot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Damage")
	float Damage = 25.0f;

	/** Fire rate in shots per second */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Firing")
	float FireRate = 10.0f;

	/** Magazine size */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Ammo")
	int32 MagazineSize = 30;

	/** Time to reload in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Ammo")
	float ReloadTime = 2.0f;

	/** Weapon weight / handling modifier (affects switch speed) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Handling")
	float WeaponWeight = 1.0f;

	/** Bullet spread in degrees (for hip fire) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Accuracy")
	float Spread = 1.5f;

	/** ADS spread reduction multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Accuracy")
	float ADSSpreadMultiplier = 0.3f;

	/** Maximum weapon range */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Range")
	float MaxRange = 10000.0f;

	/** Distance at which damage starts to falloff */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon|Range")
	float MinDamageRange = 500.0f;

	/** Weapon mesh */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	USkeletalMeshComponent* WeaponMesh;

	// ========== STATE VARIABLES ==========

	/** Current ammo in magazine */
	UPROPERTY(BlueprintReadOnly, Category = "Weapon|Ammo")
	int32 CurrentAmmo;

	/** Total ammo in reserve */
	UPROPERTY(BlueprintReadOnly, Category = "Weapon|Ammo")
	int32 ReserveAmmo;

	/** Is weapon currently reloading */
	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	bool bIsReloading = false;

	/** Is player aiming down sights */
	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	bool bIsAiming = false;

	/** Time since last fire */
	float TimeSinceLastFire = 0.0f;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ========== WEAPON MECHANICS ==========

	/**
	 * Fire the weapon
	 * @param FireOrigin Where the shot originates from
	 * @param FireDirection Direction to fire
	 * @return True if weapon fired, false if out of ammo or reloading
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual bool FireWeapon(FVector FireOrigin, FVector FireDirection);

	/**
	 * Reload the weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void Reload();

	/**
	 * Start aiming down sights
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StartAiming();

	/**
	 * Stop aiming down sights
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void StopAiming();

	/**
	 * Get current spread angle
	 * @return Spread in degrees
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	float GetCurrentSpread() const;

	/**
	 * Check if weapon is ready to fire
	 * @return True if weapon can fire
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	bool IsReadyToFire() const;

	/**
	 * Add ammo to the weapon
	 * @param AmmoCount Amount to add
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void AddAmmo(int32 AmmoCount);

	/**
	 * Get damage after falloff
	 * @param DistanceTraveled Distance the projectile traveled
	 * @return Damage after falloff applied
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	float GetDamageWithFalloff(float DistanceTraveled) const;

	/**
	 * Equip the weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void EquipWeapon();

	/**
	 * Unequip the weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	virtual void UnequipWeapon();

protected:
	/**
	 * Perform hitscan weapon trace
	 * @param FireOrigin Where the shot originates from
	 * @param FireDirection Direction to fire
	 * @param OutHitResult Result of the trace
	 * @return True if hit something
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	bool PerformHitscan(FVector FireOrigin, FVector FireDirection, FHitResult& OutHitResult);

	/**
	 * Apply damage to hit actor
	 * @param HitActor Actor that was hit
	 * @param HitLocation Location of impact
	 * @param DamageAmount Amount of damage
	 * @param FireDirection Direction of fire
	 */
	void ApplyDamageToActor(const FHitResult& HitResult, float DamageAmount, FVector FireDirection);

	/**
	 * Get headshot multiplier for this hit
	 */
	float GetHeadshotMultiplier(const FHitResult& HitResult) const;

	/**
	 * Called when reload is complete
	 */
	void OnReloadComplete();

	/** Timer handle for reload */
	FTimerHandle ReloadTimerHandle;
};
