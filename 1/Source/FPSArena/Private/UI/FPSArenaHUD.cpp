#include "UI/FPSArenaHUD.h"
#include "Player/FPSArenaPlayerCharacter.h"
#include "Game/FPSArenaGameMode.h"
#include "Weapon/Weapon.h"
#include "Weapon/WeaponManager.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"

void UFPSArenaHUD::NativeConstruct()
{
	Super::NativeConstruct();

	// Get player character reference
	PlayerCharacter = Cast<AFPSArenaPlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	// Get game mode reference
	GameMode = Cast<AFPSArenaGameMode>(UGameplayStatics::GetGameMode(GetWorld()));

	// Verify widgets are bound
	if (HealthBar == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFPSArenaHUD: HealthBar widget not bound! Ensure it's named 'HealthBar' in designer."));
	}
	if (CrosshairImage == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFPSArenaHUD: CrosshairImage widget not bound! Ensure it's named 'CrosshairImage' in designer."));
	}

	// Initial update
	UpdateAllElements();

	if (SpawnCountdownText == nullptr)
	{
		UE_LOG(LogTemp, Warning, TEXT("UFPSArenaHUD: SpawnCountdownText widget not bound. Bind a text block named 'SpawnCountdownText' for debug overlay."));
	}

	UE_LOG(LogTemp, Warning, TEXT("UFPSArenaHUD constructed and initialized"));
}

void UFPSArenaHUD::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!PlayerCharacter || !GameMode)
	{
		return;
	}

	// Update HUD elements
	UpdateAllElements();

	// Update crosshair
	UpdateCrosshair();

	// Update status message
	UpdateStatusMessage(InDeltaTime);
}

void UFPSArenaHUD::UpdateAllElements()
{
	UpdateHealthDisplay();
	UpdateAmmoDisplay();
	UpdateScoreDisplay();
	UpdateWeaponDisplay();
	UpdateInventoryDisplay();
	UpdateDebugInfo();
}

void UFPSArenaHUD::UpdateHealthDisplay()
{
	if (!PlayerCharacter)
	{
		return;
	}

	// Update health bar
	if (HealthBar)
	{
		float HealthPercent = PlayerCharacter->CurrentHealth / PlayerCharacter->MaxHealth;
		HealthPercent = FMath::Clamp(HealthPercent, 0.0f, 1.0f);
		HealthBar->SetPercent(HealthPercent);

		// Color code: green -> yellow -> red
		if (HealthPercent > 0.5f)
		{
			HealthBar->SetFillColorAndOpacity(FLinearColor(0.0f, 1.0f, 0.0f, 0.8f));
		}
		else if (HealthPercent > 0.25f)
		{
			HealthBar->SetFillColorAndOpacity(FLinearColor(1.0f, 1.0f, 0.0f, 0.8f));
		}
		else
		{
			HealthBar->SetFillColorAndOpacity(FLinearColor(1.0f, 0.0f, 0.0f, 0.8f));
		}
	}

	// Update health text
	if (HealthText)
	{
		FString HealthStr = FString::Printf(TEXT("%.0f / %.0f"), PlayerCharacter->CurrentHealth, PlayerCharacter->MaxHealth);
		HealthText->SetText(FText::FromString(HealthStr));
	}

	// Update armor bar
	if (ArmorBar)
	{
		float ArmorPercent = PlayerCharacter->CurrentArmor / 100.0f;  // Assume max armor is 100
		ArmorPercent = FMath::Clamp(ArmorPercent, 0.0f, 1.0f);
		ArmorBar->SetPercent(ArmorPercent);
		ArmorBar->SetFillColorAndOpacity(FLinearColor(0.5f, 0.5f, 1.0f, 0.8f));  // Blue
	}

	// Update armor text
	if (ArmorText)
	{
		FString ArmorStr = FString::Printf(TEXT("%.0f"), PlayerCharacter->CurrentArmor);
		ArmorText->SetText(FText::FromString(ArmorStr));
	}
}

void UFPSArenaHUD::UpdateAmmoDisplay()
{
	if (!PlayerCharacter || !PlayerCharacter->WeaponManager)
	{
		return;
	}

	AWeapon* CurrentWeapon = PlayerCharacter->WeaponManager->GetCurrentWeapon();
	if (!CurrentWeapon)
	{
		return;
	}

	// Update current ammo
	if (CurrentAmmoText)
	{
		FString AmmoStr = FString::Printf(TEXT("%d"), CurrentWeapon->CurrentAmmo);
		CurrentAmmoText->SetText(FText::FromString(AmmoStr));

		// Color ammo text based on availability
		if (CurrentWeapon->CurrentAmmo == 0)
		{
			CurrentAmmoText->SetColorAndOpacity(FLinearColor::Red);
		}
		else if (CurrentWeapon->CurrentAmmo < CurrentWeapon->MagazineSize * 0.3f)
		{
			CurrentAmmoText->SetColorAndOpacity(FLinearColor::Yellow);
		}
		else
		{
			CurrentAmmoText->SetColorAndOpacity(FLinearColor::White);
		}
	}

	// Update reserve ammo
	if (ReserveAmmoText)
	{
		FString ReserveStr = FString::Printf(TEXT("%d"), CurrentWeapon->ReserveAmmo);
		ReserveAmmoText->SetText(FText::FromString(ReserveStr));
	}

	// Show reload indicator if reloading
	if (ReloadText)
	{
		if (CurrentWeapon->bIsReloading)
		{
			ReloadText->SetText(FText::FromString(TEXT("RELOADING...")));
			ReloadText->SetColorAndOpacity(FLinearColor::Yellow);
			ReloadText->SetVisibility(ESlateVisibility::Visible);
		}
		else
		{
			ReloadText->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void UFPSArenaHUD::UpdateScoreDisplay()
{
	if (!GameMode)
	{
		return;
	}

	// Update kills
	if (KillsText)
	{
		FString KillsStr = FString::Printf(TEXT("Kills: %d"), GameMode->TotalKills);
		KillsText->SetText(FText::FromString(KillsStr));
	}

	// Update score and accuracy
	if (ScoreText)
	{
		int32 Score = GameMode->GetCurrentScore();
		float Accuracy = GameMode->GetAccuracy();
		FString ScoreStr = FString::Printf(TEXT("Score: %d  Acc: %.0f%%"), Score, Accuracy);
		ScoreText->SetText(FText::FromString(ScoreStr));
	}

	// Update time
	if (TimeText)
	{
		int32 Minutes = (int32)GameMode->TimeSurvived / 60;
		int32 Seconds = (int32)GameMode->TimeSurvived % 60;
		FString TimeStr = FString::Printf(TEXT("Time: %02d:%02d"), Minutes, Seconds);
		TimeText->SetText(FText::FromString(TimeStr));
	}

	// Update wave info
	if (WaveText)
	{
		FString WaveStr = FString::Printf(TEXT("Wave: %d"), GameMode->CurrentWave);
		WaveText->SetText(FText::FromString(WaveStr));
	}

	if (BotsText)
	{
		FString BotsStr = FString::Printf(TEXT("Bots: %d"), GameMode->ActiveBotCount);
		BotsText->SetText(FText::FromString(BotsStr));
	}
}

void UFPSArenaHUD::UpdateDebugInfo()
{
	if (!GameMode || !SpawnCountdownText)
	{
		return;
	}

	float Countdown = GameMode->GetNextSpawnCountdown();
	int32 Remaining = GameMode->GetBotsRemainingInWave();
	FString DebugStr = FString::Printf(TEXT("Next spawn: %.1fs\nRemaining bots: %d"), Countdown, Remaining);
	SpawnCountdownText->SetText(FText::FromString(DebugStr));
}

void UFPSArenaHUD::UpdateWeaponDisplay()
{
	if (!PlayerCharacter || !PlayerCharacter->WeaponManager)
	{
		return;
	}

	AWeapon* CurrentWeapon = PlayerCharacter->WeaponManager->GetCurrentWeapon();
	if (!CurrentWeapon || !WeaponNameText)
	{
		return;
	}

	FString WeaponStr = CurrentWeapon->WeaponName;
	if (CurrentWeapon->bIsAiming)
	{
		WeaponStr += TEXT(" [ADS]");
	}
	WeaponNameText->SetText(FText::FromString(WeaponStr));
}

void UFPSArenaHUD::UpdateInventoryDisplay()
{
	if (!PlayerCharacter || !InventoryText)
	{
		return;
	}

	if (PlayerCharacter->InventoryItems.Num() == 0)
	{
		InventoryText->SetText(FText::FromString(TEXT("Inventory: Empty\nUse item key to consume pickups.")));
		return;
	}

	FString InventorySummary = TEXT("Inventory:\n");
	int32 DisplayCount = FMath::Min(PlayerCharacter->InventoryItems.Num(), 3);

	for (int32 Index = 0; Index < DisplayCount; ++Index)
	{
		const FInventoryItem& Item = PlayerCharacter->InventoryItems[Index];
		FString Prefix = (Index == PlayerCharacter->SelectedInventoryIndex) ? TEXT("> ") : TEXT("  ");
		InventorySummary += FString::Printf(TEXT("%s%s x%d\n"), *Prefix, *Item.ItemName, Item.Quantity);
	}

	if (PlayerCharacter->InventoryItems.Num() > DisplayCount)
	{
		InventorySummary += FString::Printf(TEXT("+%d more"), PlayerCharacter->InventoryItems.Num() - DisplayCount);
	}

	if (PlayerCharacter->InventoryItems.IsValidIndex(PlayerCharacter->SelectedInventoryIndex))
	{
		const FInventoryItem& SelectedItem = PlayerCharacter->InventoryItems[PlayerCharacter->SelectedInventoryIndex];
		InventorySummary += FString::Printf(TEXT("Selected: %s x%d"), *SelectedItem.ItemName, SelectedItem.Quantity);
	}

	InventoryText->SetText(FText::FromString(InventorySummary));
}

void UFPSArenaHUD::UpdateCrosshair()
{
	if (!CrosshairImage || !PlayerCharacter || !PlayerCharacter->WeaponManager)
	{
		return;
	}

	AWeapon* CurrentWeapon = PlayerCharacter->WeaponManager->GetCurrentWeapon();
	if (!CurrentWeapon)
	{
		return;
	}

	// Calculate spread based on weapon
	float CurrentSpread = CurrentWeapon->GetCurrentSpread();
	float MaxSpread = CurrentWeapon->Spread * MaxCrosshairSpread;

	if (CurrentSpread > 0.0f)
	{
		// Scale crosshair based on spread
		CrosshairSpreadMultiplier = FMath::Clamp(CurrentSpread / (CurrentWeapon->Spread * 2.0f), 0.5f, MaxCrosshairSpread);
	}

	// Decay spread when not firing
	CrosshairSpreadMultiplier = FMath::FInterpTo(CrosshairSpreadMultiplier, 1.0f, GetWorld()->DeltaTimeSeconds, CrosshairSpreadDecayRate);

	// Apply scale to crosshair
	CrosshairImage->SetRenderScale(FVector2D(CrosshairSpreadMultiplier, CrosshairSpreadMultiplier));

	// Change color if aiming
	if (CurrentWeapon->bIsAiming)
	{
		CrosshairImage->SetColorAndOpacity(FLinearColor::Green);
	}
	else
	{
		CrosshairImage->SetColorAndOpacity(FLinearColor::White);
	}
}

void UFPSArenaHUD::ShowStatusMessage(const FString& Message, float Duration)
{
	if (StatusMessageText)
	{
		StatusMessageText->SetText(FText::FromString(Message));
		StatusMessageText->SetVisibility(ESlateVisibility::Visible);
		StatusMessageDuration = Duration;
	}
}

void UFPSArenaHUD::ShowReloadIndicator(float ReloadDuration)
{
	ShowStatusMessage(TEXT("RELOADING..."), ReloadDuration);
}

void UFPSArenaHUD::UpdateStatusMessage(float DeltaTime)
{
	if (!StatusMessageText)
	{
		return;
	}

	if (StatusMessageDuration > 0.0f)
	{
		StatusMessageDuration -= DeltaTime;
	}
	else
	{
		StatusMessageText->SetVisibility(ESlateVisibility::Hidden);
	}
}
