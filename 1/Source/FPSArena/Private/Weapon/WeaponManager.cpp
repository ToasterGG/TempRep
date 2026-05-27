#include "Weapon/WeaponManager.h"
#include "Weapon/Weapon.h"
#include "Weapon/WeaponConfig.h"
#include "Player/FPSArenaPlayerCharacter.h"
#include "TimerManager.h"
#include "Engine/World.h"

UWeaponManager::UWeaponManager()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWeaponManager::BeginPlay()
{
	Super::BeginPlay();

	OwnerCharacter = Cast<AFPSArenaPlayerCharacter>(GetOwner());
	InitializeWeapons();
}

void UWeaponManager::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

void UWeaponManager::InitializeWeapons()
{
	if (!OwnerCharacter || !GetWorld())
	{
		UE_LOG(LogTemp, Error, TEXT("WeaponManager: Owner is not a player character or world is unavailable!"));
		return;
	}

	Weapons.Empty();

	if (WeaponClasses.Num() == 0)
	{
		if (DefaultWeaponTypes.Num() == 0)
		{
			DefaultWeaponTypes.Add(EWeaponType::Rifle);
			DefaultWeaponTypes.Add(EWeaponType::Shotgun);
			DefaultWeaponTypes.Add(EWeaponType::SMG);
			DefaultWeaponTypes.Add(EWeaponType::SniperRifle);
		}

		for (int32 i = 0; i < DefaultWeaponTypes.Num(); ++i)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = OwnerCharacter;
			SpawnParams.Instigator = OwnerCharacter;

			AWeapon* NewWeapon = GetWorld()->SpawnActor<AWeapon>(AWeapon::StaticClass(), SpawnParams);
			if (NewWeapon)
			{
				UWeaponConfig::ApplyWeaponConfig(NewWeapon, DefaultWeaponTypes[i]);
				Weapons.Add(NewWeapon);
				NewWeapon->UnequipWeapon();
			}
		}
	}
	else
	{
		// Spawn all configured weapon instances
		for (int32 i = 0; i < WeaponClasses.Num(); ++i)
		{
			if (WeaponClasses[i])
			{
				FActorSpawnParameters SpawnParams;
				SpawnParams.Owner = OwnerCharacter;
				SpawnParams.Instigator = OwnerCharacter;

				AWeapon* NewWeapon = GetWorld()->SpawnActor<AWeapon>(WeaponClasses[i], SpawnParams);
				if (NewWeapon)
				{
					Weapons.Add(NewWeapon);
					NewWeapon->UnequipWeapon();

					// Apply a default config preset if the weapon type is valid
					UWeaponConfig::ApplyWeaponConfig(NewWeapon, NewWeapon->WeaponType);
				}
			}
		}
	}

	// Equip first weapon
	if (Weapons.Num() > 0)
	{
		EquipWeapon(0);
	}
}

void UWeaponManager::EquipWeapon(int32 WeaponIndex)
{
	if (WeaponIndex < 0 || WeaponIndex >= Weapons.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("WeaponManager: Invalid weapon index %d"), WeaponIndex);
		return;
	}

	if (bIsSwitchingWeapons)
	{
		return;
	}

	// Unequip current weapon
	if (CurrentWeapon)
	{
		CurrentWeapon->UnequipWeapon();
	}

	CurrentWeaponIndex = WeaponIndex;
	CurrentWeapon = Weapons[WeaponIndex];

	// Determine switch time from weapon weight if available
	float SwitchTime = WeaponSwitchTime;
	if (CurrentWeapon)
	{
		SwitchTime = FMath::Max(0.1f, WeaponSwitchTime * CurrentWeapon->WeaponWeight);
	}

	// Start weapon switch animation
	bIsSwitchingWeapons = true;
	GetWorld()->GetTimerManager().SetTimer(
		WeaponSwitchTimerHandle,
		this,
		&UWeaponManager::CompleteWeaponSwitch,
		SwitchTime,
		false
	);
}

void UWeaponManager::CompleteWeaponSwitch()
{
	bIsSwitchingWeapons = false;
	if (CurrentWeapon)
	{
		CurrentWeapon->EquipWeapon();
		UE_LOG(LogTemp, Warning, TEXT("Equipped weapon: %s"), *CurrentWeapon->WeaponName);
	}
}

void UWeaponManager::SwitchToNextWeapon()
{
	if (Weapons.Num() == 0)
	{
		return;
	}

	int32 NextIndex = (CurrentWeaponIndex + 1) % Weapons.Num();
	EquipWeapon(NextIndex);
}

void UWeaponManager::SwitchToPreviousWeapon()
{
	if (Weapons.Num() == 0)
	{
		return;
	}

	int32 PrevIndex = (CurrentWeaponIndex - 1 + Weapons.Num()) % Weapons.Num();
	EquipWeapon(PrevIndex);
}

bool UWeaponManager::FireCurrentWeapon(FVector FireOrigin, FVector FireDirection)
{
	if (!CurrentWeapon || bIsSwitchingWeapons)
	{
		return false;
	}

	return CurrentWeapon->FireWeapon(FireOrigin, FireDirection);
}

void UWeaponManager::ReloadCurrentWeapon()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->Reload();
	}
}

void UWeaponManager::StartAimingCurrentWeapon()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StartAiming();
	}
}

void UWeaponManager::StopAimingCurrentWeapon()
{
	if (CurrentWeapon)
	{
		CurrentWeapon->StopAiming();
	}
}

void UWeaponManager::AddAmmo(int32 WeaponIndex, int32 AmmoCount)
{
	if (WeaponIndex >= 0 && WeaponIndex < Weapons.Num() && Weapons[WeaponIndex])
	{
		Weapons[WeaponIndex]->AddAmmo(AmmoCount);
	}
}

int32 UWeaponManager::GetTotalAmmo(int32 WeaponIndex) const
{
	if (WeaponIndex >= 0 && WeaponIndex < Weapons.Num() && Weapons[WeaponIndex])
	{
		return Weapons[WeaponIndex]->CurrentAmmo + Weapons[WeaponIndex]->ReserveAmmo;
	}
	return 0;
}

int32 UWeaponManager::GetCurrentMagazineAmmo(int32 WeaponIndex) const
{
	if (WeaponIndex >= 0 && WeaponIndex < Weapons.Num() && Weapons[WeaponIndex])
	{
		return Weapons[WeaponIndex]->CurrentAmmo;
	}
	return 0;
}

AWeapon* UWeaponManager::GetWeapon(int32 WeaponIndex) const
{
	if (WeaponIndex >= 0 && WeaponIndex < Weapons.Num())
	{
		return Weapons[WeaponIndex];
	}
	return nullptr;
}

AWeapon* UWeaponManager::GetCurrentWeapon() const
{
	return CurrentWeapon;
}

int32 UWeaponManager::GetWeaponCount() const
{
	return Weapons.Num();
}

bool UWeaponManager::IsCurrentWeaponReloading() const
{
	return CurrentWeapon && CurrentWeapon->bIsReloading;
}
