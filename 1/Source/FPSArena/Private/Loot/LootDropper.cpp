#include "Loot/LootDropper.h"
#include "Loot/LootItem.h"
#include "Engine/World.h"

ULootDropper::ULootDropper()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void ULootDropper::BeginPlay()
{
	Super::BeginPlay();

	if (!LootItemClass)
	{
		LootItemClass = ALootItem::StaticClass();
	}
}

void ULootDropper::DropLoot(FVector DropLocation)
{
	if (!GetWorld() || !LootItemClass)
	{
		return;
	}

	// Generate loot drops
	for (int32 i = 0; i < LootDropCount; ++i)
	{
		FLootDropEntry LootEntry = GenerateLootDrop();
		
		if (!LootEntry.ItemName.IsEmpty())
		{
			// Spread drops around the drop location
			FVector SpreadLocation = DropLocation + FMath::VRand() * DropSpreadRadius;
			SpreadLocation.Z = DropLocation.Z;  // Keep Z consistent
			
			SpawnLootItem(LootEntry, SpreadLocation);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Loot dropped at location: %.0f, %.0f, %.0f"), DropLocation.X, DropLocation.Y, DropLocation.Z);
}

FLootDropEntry ULootDropper::GenerateLootDrop() const
{
	if (LootDropTable.Num() == 0)
	{
		return FLootDropEntry();
	}

	// Random selection from drop table
	int32 RandomIndex = FMath::RandRange(0, LootDropTable.Num() - 1);
	const FLootDropEntry& SelectedEntry = LootDropTable[RandomIndex];

	// Roll for drop probability
	if (RollForDrop(SelectedEntry))
	{
		return SelectedEntry;
	}

	// No drop
	return FLootDropEntry();
}

bool ULootDropper::RollForDrop(const FLootDropEntry& DropEntry) const
{
	if (DropEntry.DropProbability <= 0.0f)
	{
		return false;
	}

	float EffectiveChance = DropEntry.DropProbability * BaseDropChance;
	EffectiveChance = FMath::Clamp(EffectiveChance, 0.0f, 1.0f);
	return FMath::FRand() <= EffectiveChance;
}

void ULootDropper::SpawnLootItem(const FLootDropEntry& LootEntry, FVector DropLocation)
{
	if (!GetWorld())
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = GetOwner();
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	ALootItem* NewLoot = GetWorld()->SpawnActor<ALootItem>(
		LootItemClass,
		DropLocation,
		FRotator::ZeroRotator,
		SpawnParams
	);

	if (NewLoot)
	{
		NewLoot->ItemType = LootEntry.ItemType;
		NewLoot->Rarity = LootEntry.Rarity;
		NewLoot->ItemName = LootEntry.ItemName;
		NewLoot->Quantity = LootEntry.Quantity;

		UE_LOG(LogTemp, Warning, TEXT("Spawned loot: %s (Rarity: %s)"), *LootEntry.ItemName, *UEnum::GetValueAsString(LootEntry.Rarity));
	}
}
