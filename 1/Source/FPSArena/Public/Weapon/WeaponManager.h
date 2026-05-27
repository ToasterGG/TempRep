#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Weapon/Weapon.h"
#include "WeaponManager.generated.h"

class AFPSArenaPlayerCharacter;

/**
 * Manages weapon equipping, switching, and ammunition
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSARENA_API UWeaponManager : public UActorComponent
{
	GENERATED_BODY()

public:
	UWeaponManager();

	// ========== WEAPON MANAGEMENT ==========

	/** Array of available weapons */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TArray<TSubclassOf<AWeapon>> WeaponClasses;

	/** Fallback weapon types used when no weapon classes are assigned */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	TArray<EWeaponType> DefaultWeaponTypes;

	/** Currently equipped weapon */
	UPROPERTY(BlueprintReadOnly, Category = "Weapons")
	AWeapon* CurrentWeapon;

	/** Index of currently equipped weapon */
	UPROPERTY(BlueprintReadOnly, Category = "Weapons")
	int32 CurrentWeaponIndex = 0;

	/** All spawned weapon instances */
	UPROPERTY(BlueprintReadOnly, Category = "Weapons")
	TArray<AWeapon*> Weapons;

	/** Weapon switch duration in seconds */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapons")
	float WeaponSwitchTime = 0.3f;

	/** Is currently switching weapons */
	UPROPERTY(BlueprintReadOnly, Category = "Weapons")
	bool bIsSwitchingWeapons = false;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// ========== WEAPON EQUIPPING ==========

	/**
	 * Initialize all weapons
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void InitializeWeapons();

	/**
	 * Equip a weapon by index
	 * @param WeaponIndex Index of weapon to equip
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void EquipWeapon(int32 WeaponIndex);

	/**
	 * Switch to next weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void SwitchToNextWeapon();

	/**
	 * Switch to previous weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void SwitchToPreviousWeapon();

	// ========== FIRING ==========

	/**
	 * Fire the current weapon
	 * @param FireOrigin Where the shot originates from
	 * @param FireDirection Direction to fire
	 * @return True if weapon fired
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	bool FireCurrentWeapon(FVector FireOrigin, FVector FireDirection);

	/**
	 * Reload current weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void ReloadCurrentWeapon();

	/**
	 * Start aiming current weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void StartAimingCurrentWeapon();

	/**
	 * Stop aiming current weapon
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void StopAimingCurrentWeapon();

	// ========== AMMUNITION ==========

	/**
	 * Add ammo to a weapon type
	 * @param WeaponIndex Index of weapon
	 * @param AmmoCount Amount to add
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	void AddAmmo(int32 WeaponIndex, int32 AmmoCount);

	/**
	 * Get total ammo for a weapon
	 * @param WeaponIndex Index of weapon
	 * @return Total ammo (magazine + reserve)
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	int32 GetTotalAmmo(int32 WeaponIndex) const;

	/**
	 * Get current ammo in magazine
	 * @param WeaponIndex Index of weapon
	 * @return Current magazine ammo
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapons")
	int32 GetCurrentMagazineAmmo(int32 WeaponIndex) const;

	// ========== GETTERS ==========

	UFUNCTION(BlueprintCallable, Category = "Weapons")
	AWeapon* GetWeapon(int32 WeaponIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Weapons")
	AWeapon* GetCurrentWeapon() const;

	UFUNCTION(BlueprintCallable, Category = "Weapons")
	int32 GetWeaponCount() const;

	UFUNCTION(BlueprintCallable, Category = "Weapons")
	bool IsCurrentWeaponReloading() const;

protected:
	/** Owner player character */
	AFPSArenaPlayerCharacter* OwnerCharacter;

	/** Timer for weapon switching */
	FTimerHandle WeaponSwitchTimerHandle;

	/**
	 * Complete weapon switch
	 */
	void CompleteWeaponSwitch();

};
