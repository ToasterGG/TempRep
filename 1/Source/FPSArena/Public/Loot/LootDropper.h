#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Loot/LootItem.h"
#include "LootDropper.generated.h"

/**
 * Loot drop table entry
 */
USTRUCT(BlueprintType)
struct FLootDropEntry
{
	GENERATED_BODY()

	/** Type of loot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	ELootItemType ItemType = ELootItemType::Ammo;

	/** Rarity of this drop */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	ELootRarity Rarity = ELootRarity::Common;

	/** Probability of dropping (0-1) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float DropProbability = 1.0f;

	/** Quantity (ammo count, health value, etc) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 Quantity = 30;

	/** Item display name */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	FString ItemName = TEXT("Item");
};

/**
 * Component that handles loot drops for an actor
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class FPSARENA_API ULootDropper : public UActorComponent
{
	GENERATED_BODY()

public:
	ULootDropper();

	// ========== LOOT DROP TABLE ==========

	/** Array of possible loot drops */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	TArray<FLootDropEntry> LootDropTable;

	/** Class to spawn for loot items */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	TSubclassOf<ALootItem> LootItemClass;

	/** Number of loot items to drop */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 LootDropCount = 1;

	/** Base chance modifier for loot roll */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float BaseDropChance = 1.0f;

	/** Spread distance for dropped items */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float DropSpreadRadius = 200.0f;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;

	// ========== LOOT DROPPING ==========

	/**
	 * Drop loot from this actor
	 * @param DropLocation Location to drop loot at
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	void DropLoot(FVector DropLocation);

	/**
	 * Generate a single loot item from drop table
	 * @return Loot drop entry, or empty if no drop
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	FLootDropEntry GenerateLootDrop() const;

	/**
	 * Roll for whether to drop loot
	 * @param DropEntry Drop table entry
	 * @return True if loot should drop
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	bool RollForDrop(const FLootDropEntry& DropEntry) const;

protected:
	/**
	 * Create and spawn a loot item
	 */
	void SpawnLootItem(const FLootDropEntry& LootEntry, FVector DropLocation);
};
