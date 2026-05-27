#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "FPSArenaHUD.generated.h"

class AFPSArenaPlayerCharacter;
class AFPSArenaGameMode;
class UProgressBar;
class UTextBlock;
class UImage;

/**
 * Main HUD widget for FPS Arena
 * Displays health, ammo, crosshair, score, wave info
 */
UCLASS()
class FPSARENA_API UFPSArenaHUD : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	// ========== REFERENCE CACHING ==========

	/** Cached player character reference */
	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	AFPSArenaPlayerCharacter* PlayerCharacter;

	/** Cached game mode reference */
	UPROPERTY(BlueprintReadOnly, Category = "HUD")
	AFPSArenaGameMode* GameMode;

	// ========== HEALTH & AMMO PROPERTIES ==========

	/** Health bar progress bar widget */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "HUD|Health")
	UProgressBar* HealthBar;

	/** Health value text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Health")
	UTextBlock* HealthText;

	/** Armor bar progress bar */
	UPROPERTY(meta = (BindWidget), BlueprintReadOnly, Category = "HUD|Armor")
	UProgressBar* ArmorBar;

	/** Armor value text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Armor")
	UTextBlock* ArmorText;

	/** Current ammo text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Ammo")
	UTextBlock* CurrentAmmoText;

	/** Reserve ammo text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Ammo")
	UTextBlock* ReserveAmmoText;

	/** Inventory item text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Inventory")
	UTextBlock* InventoryText;

	/** Weapon name text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Weapon")
	UTextBlock* WeaponNameText;

	// ========== SCORE & WAVE ==========

	/** Kill counter text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Score")
	UTextBlock* KillsText;

	/** Score text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Score")
	UTextBlock* ScoreText;

	/** Time survived text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Score")
	UTextBlock* TimeText;

	/** Wave counter text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Wave")
	UTextBlock* WaveText;

	/** Active bots counter text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Wave")
	UTextBlock* BotsText;

	/** Next bot spawn countdown text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Debug")
	UTextBlock* SpawnCountdownText;

	// ========== CROSSHAIR ==========

	/** Crosshair image */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Crosshair")
	UImage* CrosshairImage;

	/** Crosshair spread multiplier (increases when firing) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD|Crosshair")
	float CrosshairSpreadMultiplier = 1.0f;

	/** Max crosshair spread scale */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD|Crosshair")
	float MaxCrosshairSpread = 2.0f;

	/** Crosshair spread decay rate */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD|Crosshair")
	float CrosshairSpreadDecayRate = 5.0f;

	// ========== STATUS MESSAGES ==========

	/** Status message text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Status")
	UTextBlock* StatusMessageText;

	/** Reload indicator text */
	UPROPERTY(meta = (BindWidgetOptional), BlueprintReadOnly, Category = "HUD|Status")
	UTextBlock* ReloadText;

	// ========== PUBLIC INTERFACE ==========

	/**
	 * Update health display
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateHealthDisplay();

	/**
	 * Update ammo display
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateAmmoDisplay();

	/**
	 * Update score display
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateScoreDisplay();

	/**
	 * Update debug overlay for wave and spawn timing
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateDebugInfo();

	/**
	 * Update weapon display
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateWeaponDisplay();

	/**
	 * Update inventory display
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateInventoryDisplay();

	/**
	 * Update crosshair size based on weapon spread
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Update")
	void UpdateCrosshair();

	/**
	 * Display a status message
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Messages")
	void ShowStatusMessage(const FString& Message, float Duration = 3.0f);

	/**
	 * Show reload indicator
	 */
	UFUNCTION(BlueprintCallable, Category = "HUD|Messages")
	void ShowReloadIndicator(float ReloadDuration);

protected:
	/** Current status message duration remaining */
	float StatusMessageDuration = 0.0f;

	/**
	 * Update all HUD elements
	 */
	void UpdateAllElements();

	/**
	 * Decay status message
	 */
	void UpdateStatusMessage(float DeltaTime);
};
