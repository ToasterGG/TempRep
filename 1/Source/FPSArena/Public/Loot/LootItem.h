#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LootItem.generated.h"

class AFPSArenaPlayerCharacter;

/**
 * Loot item that drops from bots and can be picked up by player
 */
UENUM(BlueprintType)
enum class ELootItemType : uint8
{
	Ammo UMETA(DisplayName = "Ammunition"),
	Health UMETA(DisplayName = "Health Pack"),
	Armor UMETA(DisplayName = "Armor"),
	Weapon UMETA(DisplayName = "Weapon"),
	Powerup UMETA(DisplayName = "Powerup")
};

UENUM(BlueprintType)
enum class ELootRarity : uint8
{
	Common UMETA(DisplayName = "Common"),
	Uncommon UMETA(DisplayName = "Uncommon"),
	Rare UMETA(DisplayName = "Rare"),
	Epic UMETA(DisplayName = "Epic"),
	Legendary UMETA(DisplayName = "Legendary")
};

UCLASS()
class FPSARENA_API ALootItem : public AActor
{
	GENERATED_BODY()

public:
	ALootItem();

	// ========== LOOT PROPERTIES ==========

	/** Type of loot item */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot")
	ELootItemType ItemType = ELootItemType::Ammo;

	/** Rarity tier */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Loot")
	ELootRarity Rarity = ELootRarity::Common;

	/** Display name for this loot */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	FString ItemName = TEXT("Ammo");

	/** Quantity (ammo count, health amount, etc) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 Quantity = 30;

	/** Value for scoring */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	int32 PointValue = 0;

	// ========== VISUAL PROPERTIES ==========

	/** Color for rarity display */
	UPROPERTY(BlueprintReadOnly, Category = "Loot")
	FLinearColor RarityColor = FLinearColor::White;

	/** Icon for UI display */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	class UTexture2D* LootIcon;

	// ========== PICKUP PROPERTIES ==========

	/** Pickup radius */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float PickupRadius = 200.0f;

	/** Time before loot despawns (in seconds) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float DespawnTime = 30.0f;

	/** Rotation speed for visual effect */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float RotationSpeed = 90.0f;

	/** Bounce height when spawned */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float BounceHeight = 300.0f;

	// ========== LIFECYCLE ==========

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ========== PICKUP LOGIC ==========

	/**
	 * Apply loot effect to player
	 * @param Player Player to apply loot to
	 * @return True if pickup was successful
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	bool ApplyLootToPlayer(AFPSArenaPlayerCharacter* Player);

	/**
	 * Get description of this loot item
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	FString GetLootDescription() const;

	/**
	 * Get color for this rarity level
	 */
	UFUNCTION(BlueprintCallable, Category = "Loot")
	FLinearColor GetRarityColor() const;

protected:
	/** Mesh component for the loot item */
	class UStaticMeshComponent* LootMesh;

	/** Sphere for pickup detection */
	class USphereComponent* PickupSphere;

	/** Timer for despawning */
	FTimerHandle DespawnTimerHandle;

	/** Spawn time for rotation effect */
	float SpawnTime = 0.0f;

	/**
	 * Called when sphere overlaps with player
	 */
	UFUNCTION()
	void OnPickupSphereBeginOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult
	);

	/**
	 * Despawn this loot item
	 */
	void Despawn();

	/**
	 * Apply ammo loot
	 */
	void ApplyAmmoLoot(AFPSArenaPlayerCharacter* Player);

	/**
	 * Apply health loot
	 */
	void ApplyHealthLoot(AFPSArenaPlayerCharacter* Player);

	/**
	 * Apply armor loot
	 */
	void ApplyArmorLoot(AFPSArenaPlayerCharacter* Player);

	/**
	 * Apply powerup loot
	 */
	void ApplyPowerupLoot(AFPSArenaPlayerCharacter* Player);
};
