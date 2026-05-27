#include "Weapon/Weapon.h"
#include "Game/FPSArenaGameMode.h"
#include "Components/SkeletalMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"
#include "Engine/World.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	// Don't replicate for now
	SetReplicates(false);

	// Create weapon mesh
	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;

	// Initialize ammo
	CurrentAmmo = MagazineSize;
	ReserveAmmo = MagazineSize * 3;
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	TimeSinceLastFire = (FireRate > 0.0f) ? (1.0f / FireRate) : FLT_MAX;
}

void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update fire rate timer
	if (FireRate > 0.0f && TimeSinceLastFire < 1.0f / FireRate)
	{
		TimeSinceLastFire += DeltaTime;
	}
}

bool AWeapon::FireWeapon(FVector FireOrigin, FVector FireDirection)
{
	if (!IsReadyToFire())
	{
		return false;
	}

	// Register a fired shot for accuracy tracking
	if (GetWorld())
	{
		if (AFPSArenaGameMode* GameMode = Cast<AFPSArenaGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
		{
			GameMode->RegisterShotFired();
		}
	}

	// Perform hitscan
	FHitResult HitResult;
	bool bHit = PerformHitscan(FireOrigin, FireDirection, HitResult);

	// Apply damage if hit
	if (bHit && HitResult.GetActor())
	{
		float Distance = FVector::Dist(FireOrigin, HitResult.ImpactPoint);
		float FalloffDamage = GetDamageWithFalloff(Distance);
		ApplyDamageToActor(HitResult, FalloffDamage, FireDirection);

		if (GetWorld())
		{
			if (AFPSArenaGameMode* GameMode = Cast<AFPSArenaGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
			{
				GameMode->RegisterShotHit();
			}
		}
	}

	// Update ammo
	CurrentAmmo--;
	TimeSinceLastFire = 0.0f;

	return true;
}

void AWeapon::Reload()
{
	if (bIsReloading)
	{
		return;
	}

	if (CurrentAmmo == MagazineSize)
	{
		return;  // Magazine is already full
	}

	bIsReloading = true;

	// Set timer for reload completion
	GetWorld()->GetTimerManager().SetTimer(
		ReloadTimerHandle,
		this,
		&AWeapon::OnReloadComplete,
		ReloadTime,
		false
	);

	UE_LOG(LogTemp, Warning, TEXT("Reloading %s"), *WeaponName);
}

void AWeapon::OnReloadComplete()
{
	bIsReloading = false;

	// Transfer ammo from reserve to magazine
	int32 AmmoNeeded = MagazineSize - CurrentAmmo;
	int32 AmmoToTransfer = FMath::Min(AmmoNeeded, ReserveAmmo);

	CurrentAmmo += AmmoToTransfer;
	ReserveAmmo -= AmmoToTransfer;

	UE_LOG(LogTemp, Warning, TEXT("Reload complete! Ammo: %d / %d"), CurrentAmmo, ReserveAmmo);
}

void AWeapon::StartAiming()
{
	bIsAiming = true;
}

void AWeapon::StopAiming()
{
	bIsAiming = false;
}

float AWeapon::GetCurrentSpread() const
{
	float CurrentSpread = Spread;
	if (bIsAiming)
	{
		CurrentSpread *= ADSSpreadMultiplier;
	}
	return CurrentSpread;
}

bool AWeapon::IsReadyToFire() const
{
	return !bIsReloading && CurrentAmmo > 0 && TimeSinceLastFire >= (1.0f / FireRate);
}

void AWeapon::AddAmmo(int32 AmmoCount)
{
	ReserveAmmo += AmmoCount;
	UE_LOG(LogTemp, Warning, TEXT("Added %d ammo to %s. Reserve: %d"), AmmoCount, *WeaponName, ReserveAmmo);
}

float AWeapon::GetDamageWithFalloff(float DistanceTraveled) const
{
	if (DistanceTraveled < MinDamageRange)
	{
		return Damage;
	}

	// Linear falloff
	float FalloffRange = MaxRange - MinDamageRange;
	if (FalloffRange <= 0.0f)
	{
		return Damage;
	}

	float ExcessDistance = DistanceTraveled - MinDamageRange;
	float FalloffPercent = ExcessDistance / FalloffRange;
	float DamageReduction = Damage * FalloffPercent;

	return FMath::Max(Damage * 0.1f, Damage - DamageReduction);  // Min 10% damage
}

void AWeapon::EquipWeapon()
{
	SetActorHiddenInGame(false);
	SetActorEnableCollision(true);
	UE_LOG(LogTemp, Warning, TEXT("%s equipped"), *WeaponName);
}

void AWeapon::UnequipWeapon()
{
	SetActorHiddenInGame(true);
	SetActorEnableCollision(false);
	StopAiming();
	UE_LOG(LogTemp, Warning, TEXT("%s unequipped"), *WeaponName);
}

bool AWeapon::PerformHitscan(FVector FireOrigin, FVector FireDirection, FHitResult& OutHitResult)
{
	// Apply spread to fire direction
	float SpreadAmount = GetCurrentSpread();
	FVector SpreadDirection = FireDirection.GetSafeNormal();
	
	if (SpreadAmount > 0.0f)
	{
		float RandYaw = FMath::RandRange(-SpreadAmount, SpreadAmount);
		float RandPitch = FMath::RandRange(-SpreadAmount, SpreadAmount);
		
		FVector Right = SpreadDirection.Cross(FVector::UpVector).GetSafeNormal();
		FVector Up = Right.Cross(SpreadDirection).GetSafeNormal();
		
		SpreadDirection = (SpreadDirection + Right * FMath::Tan(FMath::DegreesToRadians(RandYaw)) + Up * FMath::Tan(FMath::DegreesToRadians(RandPitch))).GetSafeNormal();
	}

	FVector TraceEnd = FireOrigin + SpreadDirection * MaxRange;

	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(GetOwner());
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		OutHitResult,
		FireOrigin,
		TraceEnd,
		ECC_Visibility,
		QueryParams
	);

	return bHit;
}

void AWeapon::ApplyDamageToActor(const FHitResult& HitResult, float DamageAmount, FVector FireDirection)
{
	AActor* HitActor = HitResult.GetActor();
	if (!HitActor)
	{
		return;
	}

	float HeadshotMultiplier = GetHeadshotMultiplier(HitResult);
	float FinalDamage = DamageAmount * HeadshotMultiplier;

	// Calculate knockback
	FVector KnockbackDirection = FireDirection.GetSafeNormal();
	FVector Knockback = KnockbackDirection * 500.0f;

	// Apply damage
	UGameplayStatics::ApplyDamage(
		HitActor,
		FinalDamage,
		GetOwner() ? GetOwner()->GetInstigatorController() : nullptr,
		this,
		UDamageType::StaticClass()
	);

	// Temporary debug damage number at hit location
	if (GetWorld())
	{
		DrawDebugString(GetWorld(), HitResult.ImpactPoint + FVector(0,0,10), FString::Printf(TEXT("%.0f"), FinalDamage), nullptr, FColor::Red, 1.5f, true);
	}
	if (HeadshotMultiplier > 1.0f)
	{
		UE_LOG(LogTemp, Warning, TEXT("Headshot! %s took %.1f damage"), *HitActor->GetName(), FinalDamage);
	}

	// TODO: Apply knockback to rigidbody
	// TODO: Create impact effects
	// TODO: Play impact sound
}

float AWeapon::GetHeadshotMultiplier(const FHitResult& HitResult) const
{
	if (!HitResult.BoneName.IsNone())
	{
		FString BoneString = HitResult.BoneName.ToString();
		if (BoneString.Contains(TEXT("head"), ESearchCase::IgnoreCase))
		{
			return 2.0f;
		}
	}

	return 1.0f;
}
