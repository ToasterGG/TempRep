#include "Loot/LootItem.h"
#include "Player/FPSArenaPlayerCharacter.h"
#include "Weapon/WeaponManager.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Engine/World.h"

ALootItem::ALootItem()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create root sphere for pickup detection
	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	PickupSphere->SetCollisionEnabled(ECC_WorldDynamic);
	PickupSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	PickupSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	PickupSphere->SetSphereRadius(PickupRadius);
	RootComponent = PickupSphere;

	// Create visual mesh
	LootMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LootMesh"));
	LootMesh->SetupAttachment(RootComponent);
	LootMesh->SetCollisionEnabled(ECC_NoCollision);

	// Set default mesh (can be overridden in blueprint)
	static ConstructorHelpers::FObjectFinder<UStaticMesh> DefaultMesh(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	if (DefaultMesh.Succeeded())
	{
		LootMesh->SetStaticMesh(DefaultMesh.Object);
	}

	// Allow rotation
	LootMesh->bVisualizeComponent = false;
}

void ALootItem::BeginPlay()
{
	Super::BeginPlay();

	SpawnTime = GetWorld()->GetTimeSeconds();

	// Bind overlap event
	if (PickupSphere)
	{
		PickupSphere->OnComponentBeginOverlap.AddDynamic(this, &ALootItem::OnPickupSphereBeginOverlap);
	}

	// Set rarity color
	RarityColor = GetRarityColor();
	if (LootMesh)
	{
		LootMesh->SetVectorParameterValueOnMaterials(FName("Color"), RarityColor);
	}

	// Set despawn timer
	GetWorld()->GetTimerManager().SetTimer(
		DespawnTimerHandle,
		this,
		&ALootItem::Despawn,
		DespawnTime,
		false
	);

	UE_LOG(LogTemp, Warning, TEXT("Loot spawned: %s (Type: %s, Rarity: %s)"), 
		*ItemName, 
		*UEnum::GetValueAsString(ItemType),
		*UEnum::GetValueAsString(Rarity));
}

void ALootItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Rotate loot item for visual effect
	if (LootMesh && RotationSpeed > 0.0f)
	{
		FRotator CurrentRotation = LootMesh->GetComponentRotation();
		FRotator NewRotation = CurrentRotation + FRotator(0, RotationSpeed * DeltaTime, 0);
		LootMesh->SetWorldRotation(NewRotation);
	}

	// Bob up and down slightly
	float TimeSinceSpawn = GetWorld()->GetTimeSeconds() - SpawnTime;
	float BobAmount = FMath::Sin(TimeSinceSpawn * 2.0f) * 10.0f;
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation.Z += BobAmount * DeltaTime;
	SetActorLocation(CurrentLocation);
}

void ALootItem::OnPickupSphereBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	AFPSArenaPlayerCharacter* Player = Cast<AFPSArenaPlayerCharacter>(OtherActor);
	if (Player)
	{
		if (ApplyLootToPlayer(Player))
		{
			Despawn();
		}
	}
}

bool ALootItem::ApplyLootToPlayer(AFPSArenaPlayerCharacter* Player)
{
	if (!Player || !Player->IsAlive())
	{
		return false;
	}

	switch (ItemType)
	{
		case ELootItemType::Ammo:
			ApplyAmmoLoot(Player);
			return true;

		case ELootItemType::Health:
			ApplyHealthLoot(Player);
			return true;

		case ELootItemType::Armor:
			ApplyArmorLoot(Player);
			return true;

		case ELootItemType::Powerup:
			ApplyPowerupLoot(Player);
			return true;

		default:
			return false;
	}
}

void ALootItem::ApplyAmmoLoot(AFPSArenaPlayerCharacter* Player)
{
	if (!Player || !Player->WeaponManager)
	{
		return;
	}

	int32 WeaponIndex = Player->WeaponManager->CurrentWeaponIndex;
	Player->WeaponManager->AddAmmo(WeaponIndex, Quantity);
	UE_LOG(LogTemp, Warning, TEXT("Player picked up %d ammo for weapon %d"), Quantity, WeaponIndex);
}

void ALootItem::ApplyHealthLoot(AFPSArenaPlayerCharacter* Player)
{
	if (!Player)
	{
		return;
	}

	if (!Player->AddInventoryItem(this))
	{
		Player->Heal(Quantity);
		UE_LOG(LogTemp, Warning, TEXT("Inventory full, applied health immediately: %d"), Quantity);
	}
}

void ALootItem::ApplyArmorLoot(AFPSArenaPlayerCharacter* Player)
{
	if (!Player)
	{
		return;
	}

	if (!Player->AddInventoryItem(this))
	{
		Player->AddArmor(Quantity);
		UE_LOG(LogTemp, Warning, TEXT("Inventory full, applied armor immediately: %d"), Quantity);
	}
}

void ALootItem::ApplyPowerupLoot(AFPSArenaPlayerCharacter* Player)
{
	if (!Player)
	{
		return;
	}

	if (!Player->AddInventoryItem(this))
	{
		Player->PowerupTimeRemaining = FMath::Max(Quantity, 5);
		Player->bHasPowerupActive = true;
		if (Player->GetCharacterMovement())
		{
			Player->GetCharacterMovement()->MaxWalkSpeed = Player->WalkSpeed * 1.6f;
		}
		UE_LOG(LogTemp, Warning, TEXT("Inventory full, activated powerup immediately: %s"), *ItemName);
	}
}

void ALootItem::Despawn()
{
	UE_LOG(LogTemp, Warning, TEXT("Loot despawned: %s"), *ItemName);
	GetWorld()->DestroyActor(this);
}

FString ALootItem::GetLootDescription() const
{
	FString Description = ItemName;

	switch (ItemType)
	{
		case ELootItemType::Ammo:
			Description = FString::Printf(TEXT("Ammo x%d"), Quantity);
			break;
		case ELootItemType::Health:
			Description = FString::Printf(TEXT("Health +%d"), Quantity);
			break;
		case ELootItemType::Armor:
			Description = FString::Printf(TEXT("Armor +%d"), Quantity);
			break;
		case ELootItemType::Powerup:
			Description = FString::Printf(TEXT("Powerup: %s"), *ItemName);
			break;
		default:
			break;
	}

	return Description;
}

FLinearColor ALootItem::GetRarityColor() const
{
	switch (Rarity)
	{
		case ELootRarity::Common:
			return FLinearColor(0.75f, 0.75f, 0.75f, 1.0f);  // Gray
		case ELootRarity::Uncommon:
			return FLinearColor(0.0f, 1.0f, 0.0f, 1.0f);     // Green
		case ELootRarity::Rare:
			return FLinearColor(0.0f, 0.0f, 1.0f, 1.0f);     // Blue
		case ELootRarity::Epic:
			return FLinearColor(0.627f, 0.0f, 1.0f, 1.0f);   // Purple
		case ELootRarity::Legendary:
			return FLinearColor(1.0f, 0.843f, 0.0f, 1.0f);   // Gold
		default:
			return FLinearColor::White;
	}
}
