#include "Weapon/WeaponConfig.h"
#include "Weapon/Weapon.h"

TMap<EWeaponType, FWeaponConfig> UWeaponConfig::ConfigCache;
bool UWeaponConfig::bConfigsInitialized = false;

FWeaponConfig UWeaponConfig::GetWeaponConfig(EWeaponType WeaponType)
{
	if (!bConfigsInitialized)
	{
		InitializeDefaultConfigs();
		bConfigsInitialized = true;
	}

	if (ConfigCache.Contains(WeaponType))
	{
		return ConfigCache[WeaponType];
	}

	return ConfigCache[EWeaponType::Rifle];
}

void UWeaponConfig::ApplyWeaponConfig(AWeapon* Weapon, EWeaponType WeaponType)
{
	if (!Weapon)
	{
		return;
	}

	FWeaponConfig Config = GetWeaponConfig(WeaponType);

	Weapon->WeaponType = WeaponType;
	Weapon->WeaponName = Config.DisplayName;
	Weapon->Damage = Config.Damage;
	Weapon->FireRate = Config.FireRate;
	Weapon->MagazineSize = Config.MagazineSize;
	Weapon->ReloadTime = Config.ReloadTime;
	Weapon->Spread = Config.Spread;
	Weapon->ADSSpreadMultiplier = Config.ADSSpreadMultiplier;
	Weapon->MaxRange = Config.MaxRange;
	Weapon->MinDamageRange = Config.MinDamageRange;
	Weapon->CurrentAmmo = Config.MagazineSize;
	Weapon->ReserveAmmo = Config.MagazineSize * 3;  // Start with 3 magazines
}

TArray<EWeaponType> UWeaponConfig::GetAvailableWeaponTypes()
{
	TArray<EWeaponType> Types;
	Types.Add(EWeaponType::Rifle);
	Types.Add(EWeaponType::Shotgun);
	Types.Add(EWeaponType::SMG);
	Types.Add(EWeaponType::SniperRifle);
	Types.Add(EWeaponType::Pistol);
	Types.Add(EWeaponType::RocketLauncher);
	Types.Add(EWeaponType::PlasmaGun);
	Types.Add(EWeaponType::Minigun);
	return Types;
}

void UWeaponConfig::InitializeDefaultConfigs()
{
	// ===== PISTOL =====
	{
		FWeaponConfig PistolConfig;
		PistolConfig.WeaponType = EWeaponType::Pistol;
		PistolConfig.DisplayName = TEXT("Pistol");
		PistolConfig.Description = TEXT("Lightweight sidearm for emergency situations");
		PistolConfig.Damage = 15.0f;
		PistolConfig.FireRate = 8.0f;
		PistolConfig.MagazineSize = 15;
		PistolConfig.ReloadTime = 1.5f;
		PistolConfig.Spread = 2.5f;
		PistolConfig.ADSSpreadMultiplier = 0.4f;
		PistolConfig.MaxRange = 5000.0f;
		PistolConfig.MinDamageRange = 300.0f;
		PistolConfig.DamageFalloffRatio = 0.6f;
		PistolConfig.PelletsPerShot = 1;
		PistolConfig.WeaponWeight = 0.7f;
		ConfigCache.Add(EWeaponType::Pistol, PistolConfig);
	}

	// ===== RIFLE =====
	{
		FWeaponConfig RifleConfig;
		RifleConfig.WeaponType = EWeaponType::Rifle;
		RifleConfig.DisplayName = TEXT("Rifle");
		RifleConfig.Description = TEXT("Balanced all-purpose assault rifle");
		RifleConfig.Damage = 25.0f;
		RifleConfig.FireRate = 10.0f;
		RifleConfig.MagazineSize = 30;
		RifleConfig.ReloadTime = 2.0f;
		RifleConfig.Spread = 1.5f;
		RifleConfig.ADSSpreadMultiplier = 0.3f;
		RifleConfig.MaxRange = 10000.0f;
		RifleConfig.MinDamageRange = 500.0f;
		RifleConfig.DamageFalloffRatio = 0.5f;
		RifleConfig.PelletsPerShot = 1;
		RifleConfig.WeaponWeight = 1.0f;
		ConfigCache.Add(EWeaponType::Rifle, RifleConfig);
	}

	// ===== SHOTGUN =====
	{
		FWeaponConfig ShotgunConfig;
		ShotgunConfig.WeaponType = EWeaponType::Shotgun;
		ShotgunConfig.DisplayName = TEXT("Shotgun");
		ShotgunConfig.Description = TEXT("Devastating close-range weapon with spread pellets");
		ShotgunConfig.Damage = 50.0f;
		ShotgunConfig.FireRate = 2.0f;
		ShotgunConfig.MagazineSize = 8;
		ShotgunConfig.ReloadTime = 3.0f;
		ShotgunConfig.Spread = 8.0f;
		ShotgunConfig.ADSSpreadMultiplier = 0.6f;
		ShotgunConfig.MaxRange = 4000.0f;
		ShotgunConfig.MinDamageRange = 200.0f;
		ShotgunConfig.DamageFalloffRatio = 0.3f;
		ShotgunConfig.PelletsPerShot = 8;
		ShotgunConfig.WeaponWeight = 1.3f;
		ConfigCache.Add(EWeaponType::Shotgun, ShotgunConfig);
	}

	// ===== SMG =====
	{
		FWeaponConfig SMGConfig;
		SMGConfig.WeaponType = EWeaponType::SMG;
		SMGConfig.DisplayName = TEXT("SMG");
		SMGConfig.Description = TEXT("Submachine gun with high fire rate and low damage");
		SMGConfig.Damage = 15.0f;
		SMGConfig.FireRate = 20.0f;
		SMGConfig.MagazineSize = 35;
		SMGConfig.ReloadTime = 1.8f;
		SMGConfig.Spread = 2.0f;
		SMGConfig.ADSSpreadMultiplier = 0.35f;
		SMGConfig.MaxRange = 6000.0f;
		SMGConfig.MinDamageRange = 400.0f;
		SMGConfig.DamageFalloffRatio = 0.4f;
		SMGConfig.PelletsPerShot = 1;
		SMGConfig.WeaponWeight = 0.9f;
		ConfigCache.Add(EWeaponType::SMG, SMGConfig);
	}

	// ===== SNIPER RIFLE =====
	{
		FWeaponConfig SniperConfig;
		SniperConfig.WeaponType = EWeaponType::SniperRifle;
		SniperConfig.DisplayName = TEXT("Sniper Rifle");
		SniperConfig.Description = TEXT("Precision long-range weapon with high damage");
		SniperConfig.Damage = 80.0f;
		SniperConfig.FireRate = 1.5f;
		SniperConfig.MagazineSize = 5;
		SniperConfig.ReloadTime = 2.5f;
		SniperConfig.Spread = 0.2f;
		SniperConfig.ADSSpreadMultiplier = 0.1f;
		SniperConfig.MaxRange = 20000.0f;
		SniperConfig.MinDamageRange = 1000.0f;
		SniperConfig.DamageFalloffRatio = 0.8f;
		SniperConfig.PelletsPerShot = 1;
		SniperConfig.WeaponWeight = 1.5f;
		ConfigCache.Add(EWeaponType::SniperRifle, SniperConfig);
	}

	// ===== ROCKET LAUNCHER =====
	{
		FWeaponConfig RocketConfig;
		RocketConfig.WeaponType = EWeaponType::RocketLauncher;
		RocketConfig.DisplayName = TEXT("Rocket Launcher");
		RocketConfig.Description = TEXT("Area-of-effect explosive weapon");
		RocketConfig.Damage = 150.0f;
		RocketConfig.FireRate = 1.0f;
		RocketConfig.MagazineSize = 6;
		RocketConfig.ReloadTime = 3.0f;
		RocketConfig.Spread = 0.5f;
		RocketConfig.ADSSpreadMultiplier = 0.5f;
		RocketConfig.MaxRange = 15000.0f;
		RocketConfig.MinDamageRange = 800.0f;
		RocketConfig.DamageFalloffRatio = 0.6f;
		RocketConfig.PelletsPerShot = 1;
		RocketConfig.WeaponWeight = 2.0f;
		RocketConfig.bIsHitscan = false;
		ConfigCache.Add(EWeaponType::RocketLauncher, RocketConfig);
	}

	// ===== PLASMA GUN =====
	{
		FWeaponConfig PlasmaConfig;
		PlasmaConfig.WeaponType = EWeaponType::PlasmaGun;
		PlasmaConfig.DisplayName = TEXT("Plasma Gun");
		PlasmaConfig.Description = TEXT("High-tech weapon firing plasma bolts");
		PlasmaConfig.Damage = 35.0f;
		PlasmaConfig.FireRate = 12.0f;
		PlasmaConfig.MagazineSize = 50;
		PlasmaConfig.ReloadTime = 2.5f;
		PlasmaConfig.Spread = 1.2f;
		PlasmaConfig.ADSSpreadMultiplier = 0.25f;
		PlasmaConfig.MaxRange = 12000.0f;
		PlasmaConfig.MinDamageRange = 600.0f;
		PlasmaConfig.DamageFalloffRatio = 0.6f;
		PlasmaConfig.PelletsPerShot = 1;
		PlasmaConfig.WeaponWeight = 1.1f;
		PlasmaConfig.bIsHitscan = false;
		ConfigCache.Add(EWeaponType::PlasmaGun, PlasmaConfig);
	}

	// ===== MINIGUN =====
	{
		FWeaponConfig MinigunConfig;
		MinigunConfig.WeaponType = EWeaponType::Minigun;
		MinigunConfig.DisplayName = TEXT("Minigun");
		MinigunConfig.Description = TEXT("Heavy weapon with sustained fire");
		MinigunConfig.Damage = 18.0f;
		MinigunConfig.FireRate = 25.0f;
		MinigunConfig.MagazineSize = 200;
		MinigunConfig.ReloadTime = 4.0f;
		MinigunConfig.Spread = 3.0f;
		MinigunConfig.ADSSpreadMultiplier = 0.4f;
		MinigunConfig.MaxRange = 8000.0f;
		MinigunConfig.MinDamageRange = 500.0f;
		MinigunConfig.DamageFalloffRatio = 0.5f;
		MinigunConfig.PelletsPerShot = 1;
		MinigunConfig.WeaponWeight = 1.8f;
		ConfigCache.Add(EWeaponType::Minigun, MinigunConfig);
	}
}
