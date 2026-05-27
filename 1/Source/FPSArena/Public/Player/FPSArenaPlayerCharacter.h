#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
#include "Loot/LootItem.h"
#include "FPSArenaPlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;
class UInputAction;
class UCharacterMovementComponent;
class AFPSArenaGameMode;
class ALootItem;
class UTexture2D;

USTRUCT(BlueprintType)
struct FInventoryItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    ELootItemType ItemType = ELootItemType::Ammo;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    FString ItemName = TEXT("Item");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 Quantity = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    ELootRarity Rarity = ELootRarity::Common;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    UTexture2D* Icon = nullptr;
};

/**
 * Main player character class for FPS Arena Shooter
 * Handles movement, jumping, camera control, and input
 */
UCLASS()
class FPSARENA_API AFPSArenaPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AFPSArenaPlayerCharacter();

	/** Weapon manager component */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UWeaponManager* WeaponManager;

protected:
	// ========== COMPONENTS ==========
	
	/** Camera component for first-person view */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* FirstPersonCamera;

	/** Spring arm for camera positioning */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* CameraBoom;

	// ========== INPUT SYSTEM ==========
	
	/** Enhanced Input System mapping context */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	/** Move action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MoveAction;

	/** Look action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* LookAction;

	/** Jump action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* JumpAction;

	/** Sprint action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* SprintAction;

	/** Crouch action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* CrouchAction;

	/** Fire action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* FireAction;

	/** Reload action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* ReloadAction;

	/** Aim action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* AimAction;

	/** Pause / resume action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* PauseAction;

	/** Weapon switch next action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* WeaponNextAction;

	/** Weapon switch previous action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* WeaponPrevAction;

	/** Use inventory item action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* UseItemAction;

	/** Select next inventory item action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* SelectNextItemAction;

	/** Select previous inventory item action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* SelectPreviousItemAction;

	/** Climb action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* ClimbAction;

	/** Restart game action */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* RestartAction;

	// ========== MOVEMENT PARAMETERS ==========
	
	/** Base walk speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 600.0f;

	/** Sprint speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeedMultiplier = 1.5f;

	/** Crouch speed multiplier */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float CrouchSpeedMultiplier = 0.6f;

	/** Jump force */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float JumpForce = 600.0f;

	/** Max stamina for sprinting */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MaxStamina = 100.0f;

	/** Stamina drain per second while sprinting */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float StaminaDrainRate = 20.0f;

	/** Stamina recovery per second while not sprinting */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float StaminaRecoveryRate = 15.0f;

	// ========== STATE VARIABLES ==========
	
	/** Current stamina */
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	float CurrentStamina;

	/** Is player currently sprinting */
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting = false;

	/** Is player currently crouching */
	UPROPERTY(BlueprintReadOnly, Category = "Movement")
	bool bIsCrouching = false;

	/** Stored default eye height for crouch */
	float DefaultCrouchEyeHeight;

	/** Eye height while crouch */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float CrouchedEyeHeight = 40.0f;

	// ========== CLIMBING SYSTEM ==========
	
	/** Is player currently climbing */
	UPROPERTY(BlueprintReadOnly, Category = "Climbing")
	bool bIsClimbing = false;

	/** Climbing speed */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Climbing")
	float ClimbingSpeed = 200.0f;

	/** Detection distance for climbable surfaces */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Climbing")
	float ClimbDetectionDistance = 100.0f;

	/** Climbing stamina drain per second */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Climbing")
	float ClimbingStaminaDrainRate = 10.0f;

	// ========== CAMERA PARAMETERS ==========
	
	/** Mouse sensitivity */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MouseSensitivity = 1.0f;

	/** Camera FOV */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float CameraFOV = 90.0f;

	// ========== HEALTH & DAMAGE ==========
	
	/** Max health points */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;

	/** Current health points */
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	/** Armor protection */
	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurrentArmor = 0.0f;

// ========== INVENTORY SYSTEM ==========

/** Maximum number of inventory slots */
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
int32 MaxInventorySize = 12;

/** Stored inventory items */
UPROPERTY(BlueprintReadOnly, Category = "Inventory")
TArray<FInventoryItem> InventoryItems;

/** Index of the currently selected inventory item */
UPROPERTY(BlueprintReadOnly, Category = "Inventory")
int32 SelectedInventoryIndex = 0;

/** Whether a temporary powerup is currently active */
UPROPERTY(BlueprintReadOnly, Category = "Powerup")
bool bHasPowerupActive = false;

/** Remaining duration for an active powerup */
UPROPERTY(BlueprintReadOnly, Category = "Powerup")
float PowerupTimeRemaining = 0.0f;

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool AddInventoryItem(ALootItem* LootItem);

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool UseInventoryItem(int32 ItemIndex);

UFUNCTION(BlueprintCallable, Category = "Inventory")
void RemoveInventoryItem(int32 ItemIndex);

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool SelectNextInventoryItem();

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool SelectPreviousInventoryItem();

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool UseSelectedInventoryItem();

UFUNCTION(BlueprintCallable, Category = "Inventory")
FString GetSelectedInventoryItemDescription() const;

UFUNCTION(BlueprintCallable, Category = "Inventory")
int32 GetInventoryCount() const;

UFUNCTION(BlueprintCallable, Category = "Inventory")
bool HasInventorySpace() const;

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	// ========== GETTERS ==========
	
	UFUNCTION(BlueprintCallable, Category = "Player")
	float GetStaminaPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Player")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Player")
	bool IsMoving() const;

	UFUNCTION(BlueprintCallable, Category = "Player")
	bool IsAlive() const;

	// ========== MOVEMENT FUNCTIONS ==========

private:
	/**
	 * Handle movement input
	 * @param Value Input value from Enhanced Input System
	 */
	void Move(const FInputActionValue& Value);

	/**
	 * Handle look input
	 * @param Value Input value from Enhanced Input System
	 */
	void Look(const FInputActionValue& Value);

	/**
	 * Start sprinting
	 */
	void StartSprinting();

	/**
	 * Stop sprinting
	 */
	void StopSprinting();

	/**
	 * Update stamina
	 * @param DeltaTime Frame time
	 */
	void UpdateStamina(float DeltaTime);

	/**
	 * Start crouching
	 */
	void StartCrouching();

	/**
	 * Stop crouching
	 */
	void StopCrouching();

	/**
	 * Fire the current weapon
	 */
	void FireWeapon();

	/**
	 * Stop firing the current weapon
	 */
	void StopFiringWeapon();

	/**
	 * Reload the current weapon
	 */
	void ReloadWeapon();

	/**
	 * Start aiming with current weapon
	 */
	void StartAiming();

	/**
	 * Stop aiming with current weapon
	 */
	void StopAiming();

	/**
	 * Switch to next weapon
	 */
	void SwitchToNextWeapon();

	/**
	 * Switch to previous weapon
	 */
	void SwitchToPreviousWeapon();

	/**
	 * Restart the current game session
	 */
	void RestartGame();

	/**
	 * Toggle pause / resume
	 */
	void TogglePause();

	/**
	 * Update climbing state and movement
	 * @param DeltaTime Frame time
	 */
	void UpdateClimbing(float DeltaTime);

	/**
	 * Check for climbable surface in front of player
	 * @return True if climbable surface detected
	 */
	bool DetectClimbableSurface();

	/**
	 * Start climbing
	 */
	void StartClimbing();

	/**
	 * Stop climbing
	 */
	void StopClimbing();

	/**
	 * Apply movement velocity
	 * @param MovementDirection Direction to move
	 * @param SpeedMultiplier Speed multiplier to apply
	 * @param DeltaTime Frame time
	 */
	void ApplyMovement(FVector MovementDirection, float SpeedMultiplier, float DeltaTime);

public:
	// ========== DAMAGE & HEALTH ==========

	/**
	 * Take damage from a source
	 * @param DamageAmount Amount of damage
	 * @param DamageType Type of damage
	 * @param InstigatedBy Who caused the damage
	 * @param DamageCauser What caused the damage
	 */
	virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

	/**
	 * Get damage after armor mitigation
	 * @param IncomingDamage Raw damage amount
	 * @return Damage after armor reduction
	 */
	float ApplyArmorMitigation(float IncomingDamage);

	/**
	 * Die and handle cleanup
	 */
	void Die();

	/**
	 * Heal the player
	 * @param HealAmount Amount to heal
	 */
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	/**
	 * Add armor to the player
	 * @param ArmorAmount Amount of armor to add
	 */
	UFUNCTION(BlueprintCallable, Category = "Health")
	void AddArmor(float ArmorAmount);

	/**
	 * Reset player to starting state
	 */
	UFUNCTION(BlueprintCallable, Category = "Player")
	void ResetPlayer();

};
