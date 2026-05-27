#include "Player/FPSArenaPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Game/FPSArenaGameMode.h"
#include "Loot/LootItem.h"
#include "Weapon/WeaponManager.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputActionDelegates.h"
#include "Kismet/GameplayStatics.h"

AFPSArenaPlayerCharacter::AFPSArenaPlayerCharacter()
{
	PrimaryActorTick.TickInterval = 0.0f;
	PrimaryActorTick.TickRate = 0.0f;

	// Don't rotate character with camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.0f;

	// Create camera boom
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 0.0f;
	CameraBoom->bUsePawnControlRotation = true;

	// Create first person camera
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FirstPersonCamera->bUsePawnControlRotation = false;
	FirstPersonCamera->FieldOfView = CameraFOV;

	// Create weapon manager
	WeaponManager = CreateDefaultSubobject<UWeaponManager>(TEXT("WeaponManager"));

	// Initialize stamina
	CurrentStamina = MaxStamina;
	CurrentHealth = MaxHealth;

	// Store default eye height
	DefaultCrouchEyeHeight = GetBaseEyeHeight();
}

void AFPSArenaPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			PlayerController->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}
	}

	// Initialize health
	CurrentHealth = MaxHealth;
	CurrentArmor = 0.0f;
	CurrentStamina = MaxStamina;
}

void AFPSArenaPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update climbing
	if (bIsClimbing)
	{
		UpdateClimbing(DeltaTime);
	}

	// Update stamina
	UpdateStamina(DeltaTime);

	// Update active powerups
	if (bHasPowerupActive)
	{
		PowerupTimeRemaining -= DeltaTime;
		if (PowerupTimeRemaining <= 0.0f)
		{
			bHasPowerupActive = false;
			PowerupTimeRemaining = 0.0f;
			if (GetCharacterMovement())
			{
				if (bIsCrouching)
				{
					GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * CrouchSpeedMultiplier;
				}
				else if (bIsSprinting)
				{
					GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * SprintSpeedMultiplier;
				}
				else
				{
					GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
				}
			}
			UE_LOG(LogTemp, Warning, TEXT("Powerup expired"));
		}
	}
}

void AFPSArenaPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent)
	{
		return;
	}

	// Moving
	if (MoveAction)
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AFPSArenaPlayerCharacter::Move);
	}

	// Looking
	if (LookAction)
	{
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AFPSArenaPlayerCharacter::Look);
	}

	// Jumping
	if (JumpAction)
	{
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
	}

	// Sprinting
	if (SprintAction)
	{
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::StartSprinting);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &AFPSArenaPlayerCharacter::StopSprinting);
	}

	// Crouching
	if (CrouchAction)
	{
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::StartCrouching);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Completed, this, &AFPSArenaPlayerCharacter::StopCrouching);
	}

	// Combat
	if (FireAction)
	{
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Triggered, this, &AFPSArenaPlayerCharacter::FireWeapon);
		EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Completed, this, &AFPSArenaPlayerCharacter::StopFiringWeapon);
	}

	if (ReloadAction)
	{
		EnhancedInputComponent->BindAction(ReloadAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::ReloadWeapon);
	}

	if (AimAction)
	{
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::StartAiming);
		EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &AFPSArenaPlayerCharacter::StopAiming);
	}

	if (PauseAction)
	{
		EnhancedInputComponent->BindAction(PauseAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::TogglePause);
	}

	if (WeaponNextAction)
	{
		EnhancedInputComponent->BindAction(WeaponNextAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::SwitchToNextWeapon);
	}

	if (WeaponPrevAction)
	{
		EnhancedInputComponent->BindAction(WeaponPrevAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::SwitchToPreviousWeapon);
	}

	if (SelectNextItemAction)
	{
		EnhancedInputComponent->BindAction(SelectNextItemAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::SelectNextInventoryItem);
	}

	if (SelectPreviousItemAction)
	{
		EnhancedInputComponent->BindAction(SelectPreviousItemAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::SelectPreviousInventoryItem);
	}

	if (UseItemAction)
	{
		EnhancedInputComponent->BindAction(UseItemAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::UseSelectedInventoryItem);
	}

	if (ClimbAction)
	{
		EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::StartClimbing);
		EnhancedInputComponent->BindAction(ClimbAction, ETriggerEvent::Completed, this, &AFPSArenaPlayerCharacter::StopClimbing);
	}

	if (RestartAction)
	{
		EnhancedInputComponent->BindAction(RestartAction, ETriggerEvent::Started, this, &AFPSArenaPlayerCharacter::RestartGame);
	}
}

void AFPSArenaPlayerCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller)
		return;

	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (MovementVector.X != 0.0f || MovementVector.Y != 0.0f)
	{
		// Find forward direction
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// Add movement
		if (MovementVector.Y != 0.0f)
		{
			AddMovementInput(ForwardDirection, MovementVector.Y);
		}

		if (MovementVector.X != 0.0f)
		{
			AddMovementInput(RightDirection, MovementVector.X);
		}
	}
}

void AFPSArenaPlayerCharacter::Look(const FInputActionValue& Value)
{
	if (!Controller)
		return;

	const FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (LookAxisVector.X != 0.0f)
	{
		AddControllerYawInput(LookAxisVector.X * MouseSensitivity);
	}

	if (LookAxisVector.Y != 0.0f)
	{
		AddControllerPitchInput(LookAxisVector.Y * MouseSensitivity);
	}
}

void AFPSArenaPlayerCharacter::StartSprinting()
{
	if (!bIsSprinting && CurrentStamina > 0.0f)
	{
		bIsSprinting = true;
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * SprintSpeedMultiplier;
	}
}

void AFPSArenaPlayerCharacter::StopSprinting()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AFPSArenaPlayerCharacter::UpdateStamina(float DeltaTime)
{
	if (bIsSprinting && CurrentStamina > 0.0f)
	{
		CurrentStamina -= StaminaDrainRate * DeltaTime;
		if (CurrentStamina <= 0.0f)
		{
			CurrentStamina = 0.0f;
			StopSprinting();
		}
	}
	else if (!bIsSprinting && CurrentStamina < MaxStamina)
	{
		CurrentStamina = FMath::Min(CurrentStamina + StaminaRecoveryRate * DeltaTime, MaxStamina);
	}

	// Climbing stamina drain
	if (bIsClimbing)
	{
		CurrentStamina -= ClimbingStaminaDrainRate * DeltaTime;
		if (CurrentStamina <= 0.0f)
		{
			CurrentStamina = 0.0f;
			StopClimbing();
		}
	}
}

bool AFPSArenaPlayerCharacter::HasInventorySpace() const
{
	return InventoryItems.Num() < MaxInventorySize;
}

int32 AFPSArenaPlayerCharacter::GetInventoryCount() const
{
	return InventoryItems.Num();
}

bool AFPSArenaPlayerCharacter::AddInventoryItem(ALootItem* LootItem)
{
	if (!LootItem)
	{
		UE_LOG(LogTemp, Warning, TEXT("Invalid loot item"));
		return false;
	}

	for (FInventoryItem& Item : InventoryItems)
	{
		if (Item.ItemType == LootItem->ItemType && Item.ItemName == LootItem->ItemName && Item.Rarity == LootItem->Rarity)
		{
			Item.Quantity += LootItem->Quantity;
			UE_LOG(LogTemp, Warning, TEXT("Stacked loot item into inventory: %s x%d"), *Item.ItemName, Item.Quantity);
			return true;
		}
	}

	if (!HasInventorySpace())
	{
		UE_LOG(LogTemp, Warning, TEXT("Inventory full, could not add loot item"));
		return false;
	}

	FInventoryItem NewItem;
	NewItem.ItemType = LootItem->ItemType;
	NewItem.ItemName = LootItem->ItemName;
	NewItem.Quantity = LootItem->Quantity;
	NewItem.Rarity = LootItem->Rarity;
	NewItem.Icon = LootItem->LootIcon;

	InventoryItems.Add(NewItem);
	UE_LOG(LogTemp, Warning, TEXT("Added loot to inventory: %s x%d"), *NewItem.ItemName, NewItem.Quantity);
	return true;
}

void AFPSArenaPlayerCharacter::RemoveInventoryItem(int32 ItemIndex)
{
	if (InventoryItems.IsValidIndex(ItemIndex))
	{
		InventoryItems.RemoveAt(ItemIndex);
	}
}

bool AFPSArenaPlayerCharacter::UseInventoryItem(int32 ItemIndex)
{
	if (!InventoryItems.IsValidIndex(ItemIndex))
	{
		return false;
	}

	FInventoryItem Item = InventoryItems[ItemIndex];
	bool bUsed = false;

	switch (Item.ItemType)
	{
		case ELootItemType::Ammo:
			if (WeaponManager)
			{
				WeaponManager->AddAmmo(WeaponManager->CurrentWeaponIndex, Item.Quantity);
				UE_LOG(LogTemp, Warning, TEXT("Used ammo item: %s x%d"), *Item.ItemName, Item.Quantity);
				bUsed = true;
			}
			break;
		case ELootItemType::Health:
			Heal(Item.Quantity);
			UE_LOG(LogTemp, Warning, TEXT("Used health item: %s x%d"), *Item.ItemName, Item.Quantity);
			bUsed = true;
			break;
		case ELootItemType::Armor:
			AddArmor(Item.Quantity);
			UE_LOG(LogTemp, Warning, TEXT("Used armor item: %s x%d"), *Item.ItemName, Item.Quantity);
			bUsed = true;
			break;
		case ELootItemType::Powerup:
			bUsed = true;
			PowerupTimeRemaining = FMath::Max(Item.Quantity, 5);
			bHasPowerupActive = true;
			if (GetCharacterMovement())
			{
				GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * 1.6f;
			}
			UE_LOG(LogTemp, Warning, TEXT("Activated powerup item: %s for %d seconds"), *Item.ItemName, Item.Quantity);
			break;
		default:
			UE_LOG(LogTemp, Warning, TEXT("Cannot use inventory item type: %d"), (int32)Item.ItemType);
			break;
	}

	if (bUsed)
	{
		RemoveInventoryItem(ItemIndex);
		if (SelectedInventoryIndex >= InventoryItems.Num())
		{
			SelectedInventoryIndex = FMath::Max(0, InventoryItems.Num() - 1);
		}
	}

	return bUsed;
}

void AFPSArenaPlayerCharacter::StartCrouching()
{
	if (!bIsCrouching)
	{
		bIsCrouching = true;
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * CrouchSpeedMultiplier;
		GetMesh()->SetRelativeLocation(FVector(0, 0, -30));
		FirstPersonCamera->SetRelativeLocation(FVector(0, 0, CrouchedEyeHeight - DefaultCrouchEyeHeight));
	}
}

void AFPSArenaPlayerCharacter::StopCrouching()
{
	if (bIsCrouching)
	{
		bIsCrouching = false;
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
		GetMesh()->SetRelativeLocation(FVector::ZeroVector);
		FirstPersonCamera->SetRelativeLocation(FVector::ZeroVector);
	}
}

bool AFPSArenaPlayerCharacter::DetectClimbableSurface()
{
	FVector StartPos = GetActorLocation() + GetActorForwardVector() * 50.0f;
	FVector EndPos = StartPos + GetActorForwardVector() * ClimbDetectionDistance;

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		StartPos,
		EndPos,
		ECC_Visibility,
		QueryParams
	);

	if (bHit)
	{
		// Check if surface is tagged as climbable
		AActor* HitActor = HitResult.GetActor();
		if (HitActor && HitActor->ActorHasTag(FName("Climbable")))
		{
			return true;
		}
	}

	return false;
}

void AFPSArenaPlayerCharacter::StartClimbing()
{
	if (!bIsClimbing && DetectClimbableSurface())
	{
		bIsClimbing = true;
		// Disable character movement gravity
		GetCharacterMovement()->SetMovementMode(MOVEMENTMODE_Flying);
	}
}

void AFPSArenaPlayerCharacter::StopClimbing()
{
	if (bIsClimbing)
	{
		bIsClimbing = false;
		// Re-enable gravity
		GetCharacterMovement()->SetMovementMode(MOVEMENTMODE_Walking);
	}
}

void AFPSArenaPlayerCharacter::UpdateClimbing(float DeltaTime)
{
	if (!Controller)
		return;

	// Check if still on climbable surface
	if (!DetectClimbableSurface())
	{
		StopClimbing();
		return;
	}

	// Get climbing input
	FVector MovementDirection = FVector::ZeroVector;

	// TODO: Get climbing input from input system
	// For now, allow basic up/down movement during climb
	FVector UpVector = FVector::UpVector;
	FVector ForwardVector = GetActorForwardVector();

	// Move along the surface (forward/backward)
	// and vertical (up/down)
	FVector ClimbVelocity = (ForwardVector * 0.5f + UpVector * 0.5f) * ClimbingSpeed;
	GetCharacterMovement()->Velocity = ClimbVelocity;
}

float AFPSArenaPlayerCharacter::GetStaminaPercent() const
{
	return MaxStamina > 0 ? (CurrentStamina / MaxStamina) : 0.0f;
}

float AFPSArenaPlayerCharacter::GetHealthPercent() const
{
	return MaxHealth > 0 ? (CurrentHealth / MaxHealth) : 0.0f;
}

bool AFPSArenaPlayerCharacter::IsMoving() const
{
	return GetCharacterMovement()->Velocity.Length() > 0.1f;
}

bool AFPSArenaPlayerCharacter::CanClimb() const
{
	return DetectClimbableSurface();
}

bool AFPSArenaPlayerCharacter::IsAlive() const
{
	return CurrentHealth > 0.0f;
}

float AFPSArenaPlayerCharacter::ApplyArmorMitigation(float IncomingDamage)
{
	if (CurrentArmor > 0.0f)
	{
		// Armor absorbs 50% of damage
		float DamageToArmor = IncomingDamage * 0.5f;
		float DamageRemaining = IncomingDamage * 0.5f;

		if (CurrentArmor >= DamageToArmor)
		{
			CurrentArmor -= DamageToArmor;
			return DamageRemaining;
		}
		else
		{
			// Leftover armor reduction
			DamageRemaining += (DamageToArmor - CurrentArmor);
			CurrentArmor = 0.0f;
			return DamageRemaining;
		}
	}

	return IncomingDamage;
}

float AFPSArenaPlayerCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float FinalDamage = ApplyArmorMitigation(DamageAmount);

	CurrentHealth -= FinalDamage;

	if (CurrentHealth <= 0.0f)
	{
		Die();
	}

	return FinalDamage;
}

void AFPSArenaPlayerCharacter::Heal(float HealAmount)
{
	CurrentHealth = FMath::Min(CurrentHealth + HealAmount, MaxHealth);
}

void AFPSArenaPlayerCharacter::AddArmor(float ArmorAmount)
{
	CurrentArmor += ArmorAmount;
}

void AFPSArenaPlayerCharacter::Die()
{
	CurrentHealth = 0.0f;
	GetCharacterMovement()->DisableMovement();
	SetActorEnableCollision(false);

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		DisableInput(PlayerController);
	}

	if (AFPSArenaGameMode* GameMode = Cast<AFPSArenaGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GameMode->OnPlayerDeath();
	}

	// TODO: Play death animation
	// TODO: Show game over UI

	// For now, hide the character
	GetMesh()->SetVisibility(false, true);
}

void AFPSArenaPlayerCharacter::ResetPlayer()
{
	CurrentHealth = MaxHealth;
	CurrentArmor = 0.0f;
	CurrentStamina = MaxStamina;
	bIsSprinting = false;
	bIsCrouching = false;
	bIsClimbing = false;

	StopCrouching();
	StopClimbing();
	StopSprinting();

	GetCharacterMovement()->SetMovementMode(MOVEMENTMODE_Walking);
	GetMesh()->SetVisibility(true, true);
	SetActorEnableCollision(true);
}

void AFPSArenaPlayerCharacter::FireWeapon()
{
	if (!WeaponManager || !IsAlive() || bIsClimbing)
	{
		return;
	}

	// Get fire origin from camera
	FVector FireOrigin = FirstPersonCamera->GetComponentLocation();
	FVector FireDirection = FirstPersonCamera->GetForwardVector();

	WeaponManager->FireCurrentWeapon(FireOrigin, FireDirection);
}

void AFPSArenaPlayerCharacter::StopFiringWeapon()
{
	// In semi-auto weapons, fire is controlled by input
	// In full-auto weapons, this would stop the fire
	// For now, this is a placeholder
}

void AFPSArenaPlayerCharacter::ReloadWeapon()
{
	if (WeaponManager)
	{
		WeaponManager->ReloadCurrentWeapon();
	}
}

void AFPSArenaPlayerCharacter::StartAiming()
{
	if (WeaponManager)
	{
		WeaponManager->StartAimingCurrentWeapon();
	}
}

void AFPSArenaPlayerCharacter::StopAiming()
{
	if (WeaponManager)
	{
		WeaponManager->StopAimingCurrentWeapon();
	}
}

void AFPSArenaPlayerCharacter::SwitchToNextWeapon()
{
	if (WeaponManager)
	{
		WeaponManager->SwitchToNextWeapon();
	}
}

void AFPSArenaPlayerCharacter::SwitchToPreviousWeapon()
{
	if (WeaponManager)
	{
		WeaponManager->SwitchToPreviousWeapon();
	}
}

bool AFPSArenaPlayerCharacter::SelectNextInventoryItem()
{
	if (InventoryItems.Num() == 0)
	{
		return false;
	}

	SelectedInventoryIndex = (SelectedInventoryIndex + 1) % InventoryItems.Num();
	UE_LOG(LogTemp, Warning, TEXT("Selected inventory item %d"), SelectedInventoryIndex);
	return true;
}

bool AFPSArenaPlayerCharacter::SelectPreviousInventoryItem()
{
	if (InventoryItems.Num() == 0)
	{
		return false;
	}

	SelectedInventoryIndex = (SelectedInventoryIndex - 1 + InventoryItems.Num()) % InventoryItems.Num();
	UE_LOG(LogTemp, Warning, TEXT("Selected inventory item %d"), SelectedInventoryIndex);
	return true;
}

bool AFPSArenaPlayerCharacter::UseSelectedInventoryItem()
{
	if (InventoryItems.Num() > 0 && InventoryItems.IsValidIndex(SelectedInventoryIndex))
	{
		return UseInventoryItem(SelectedInventoryIndex);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("No selected inventory item to use"));
	return false;
}

FString AFPSArenaPlayerCharacter::GetSelectedInventoryItemDescription() const
{
	if (!InventoryItems.IsValidIndex(SelectedInventoryIndex))
	{
		return TEXT("No item selected");
	}

	const FInventoryItem& SelectedItem = InventoryItems[SelectedInventoryIndex];
	return FString::Printf(TEXT("%s x%d"), *SelectedItem.ItemName, SelectedItem.Quantity);
}

void AFPSArenaPlayerCharacter::TogglePause()
{
	if (AFPSArenaGameMode* GameMode = Cast<AFPSArenaGameMode>(GetWorld()->GetAuthGameMode()))
	{
		if (GameMode->GetGameState() == EGameState::Playing)
		{
			GameMode->PauseGame();
		}
		else if (GameMode->GetGameState() == EGameState::Paused)
		{
			GameMode->ResumeGame();
		}
	}
}

void AFPSArenaPlayerCharacter::RestartGame()
{
	if (AFPSArenaGameMode* GameMode = Cast<AFPSArenaGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GameMode->RestartGame();
	}
}
