#include "Bot/BotTypeConfig.h"
#include "Bot/BotCharacter.h"
#include "Weapon/Weapon.h"
#include "Loot/LootDropper.h"

// Initialize static members
TMap<EBotType, FBotTypeConfig> UBotTypeConfig::ConfigCache;
bool UBotTypeConfig::bConfigsInitialized = false;

FBotTypeConfig UBotTypeConfig::GetBotTypeConfig(EBotType BotType)
{
	// Initialize configs on first call
	if (!bConfigsInitialized)
	{
		InitializeDefaultConfigs();
		bConfigsInitialized = true;
	}

	// Return cached config or default
	if (ConfigCache.Contains(BotType))
	{
		return ConfigCache[BotType];
	}

	// Return default soldier config if not found
	return ConfigCache[EBotType::Soldier];
}

void UBotTypeConfig::ApplyBotTypeConfig(ABotCharacter* BotCharacter, EBotType BotType)
{
	if (!BotCharacter)
	{
		return;
	}

	FBotTypeConfig Config = GetBotTypeConfig(BotType);

	// Apply health
	BotCharacter->MaxHealth = Config.MaxHealth;
	BotCharacter->CurrentHealth = Config.MaxHealth;

	// Apply armor
	BotCharacter->CurrentArmor = Config.StartingArmor;

	// Apply combat properties
	BotCharacter->Accuracy = Config.Accuracy;
	BotCharacter->FireInterval = Config.FireInterval;
	BotCharacter->PreferredCombatDistance = Config.PreferredCombatDistance;
	BotCharacter->FleeHealthThreshold = Config.FleeHealthThreshold;

	// Apply perception
	BotCharacter->PerceptionRange = Config.PerceptionRange;

	// Apply movement
	BotCharacter->SpeedMultiplier = Config.SpeedMultiplier;
	BotCharacter->bCanClimb = Config.bCanClimb;

	// Apply bot type and name
	BotCharacter->BotType = BotType;
	BotCharacter->BotName = Config.DisplayName;
	BotCharacter->ScoreReward = Config.ScoreReward;
}

void UBotTypeConfig::InitializeDefaultConfigs()
{
	// ===== SCOUT =====
	{
		FBotTypeConfig ScoutConfig;
		ScoutConfig.BotType = EBotType::Scout;
		ScoutConfig.DisplayName = TEXT("Scout");
		ScoutConfig.Description = TEXT("Fast and accurate, but fragile");
		ScoutConfig.MaxHealth = 60.0f;
		ScoutConfig.StartingArmor = 0.0f;
		ScoutConfig.Accuracy = 0.9f;
		ScoutConfig.FireInterval = 0.15f;
		ScoutConfig.PreferredCombatDistance = 800.0f;
		ScoutConfig.FleeHealthThreshold = 0.4f;
		ScoutConfig.PerceptionRange = 3500.0f;
		ScoutConfig.ReactionTime = 0.05f;
		ScoutConfig.SpeedMultiplier = 1.5f;
		ScoutConfig.bCanClimb = true;
		ScoutConfig.MagazineSize = 25;
		ScoutConfig.LootDropChance = 0.7f;
		ScoutConfig.LootDropCount = 1;
		ScoutConfig.ScoreReward = 150;
		ConfigCache.Add(EBotType::Scout, ScoutConfig);
	}

	// ===== SOLDIER =====
	{
		FBotTypeConfig SoldierConfig;
		SoldierConfig.BotType = EBotType::Soldier;
		SoldierConfig.DisplayName = TEXT("Soldier");
		SoldierConfig.Description = TEXT("Balanced all-rounder");
		SoldierConfig.MaxHealth = 100.0f;
		SoldierConfig.StartingArmor = 25.0f;
		SoldierConfig.Accuracy = 0.8f;
		SoldierConfig.FireInterval = 0.2f;
		SoldierConfig.PreferredCombatDistance = 500.0f;
		SoldierConfig.FleeHealthThreshold = 0.3f;
		SoldierConfig.PerceptionRange = 3000.0f;
		SoldierConfig.ReactionTime = 0.1f;
		SoldierConfig.SpeedMultiplier = 1.0f;
		SoldierConfig.bCanClimb = true;
		SoldierConfig.MagazineSize = 30;
		SoldierConfig.LootDropChance = 0.8f;
		SoldierConfig.LootDropCount = 1;
		SoldierConfig.ScoreReward = 100;
		ConfigCache.Add(EBotType::Soldier, SoldierConfig);
	}

	// ===== TANK =====
	{
		FBotTypeConfig TankConfig;
		TankConfig.BotType = EBotType::Tank;
		TankConfig.DisplayName = TEXT("Tank");
		TankConfig.Description = TEXT("Slow and heavily armored");
		TankConfig.MaxHealth = 200.0f;
		TankConfig.StartingArmor = 75.0f;
		TankConfig.Accuracy = 0.7f;
		TankConfig.FireInterval = 0.3f;
		TankConfig.PreferredCombatDistance = 300.0f;
		TankConfig.FleeHealthThreshold = 0.2f;
		TankConfig.PerceptionRange = 2500.0f;
		TankConfig.ReactionTime = 0.15f;
		TankConfig.SpeedMultiplier = 0.7f;
		TankConfig.bCanClimb = false;
		TankConfig.MagazineSize = 40;
		TankConfig.LootDropChance = 0.9f;
		TankConfig.LootDropCount = 2;
		TankConfig.ScoreReward = 200;
		ConfigCache.Add(EBotType::Tank, TankConfig);
	}

	// ===== ASSASSIN =====
	{
		FBotTypeConfig AssassinConfig;
		AssassinConfig.BotType = EBotType::Assassin;
		AssassinConfig.DisplayName = TEXT("Assassin");
		AssassinConfig.Description = TEXT("Deadly sniper, extremely fragile");
		AssassinConfig.MaxHealth = 50.0f;
		AssassinConfig.StartingArmor = 0.0f;
		AssassinConfig.Accuracy = 0.95f;
		AssassinConfig.FireInterval = 0.4f;
		AssassinConfig.PreferredCombatDistance = 1500.0f;
		AssassinConfig.FleeHealthThreshold = 0.5f;
		AssassinConfig.PerceptionRange = 4000.0f;
		AssassinConfig.ReactionTime = 0.08f;
		AssassinConfig.SpeedMultiplier = 1.3f;
		AssassinConfig.bCanClimb = true;
		AssassinConfig.MagazineSize = 12;
		AssassinConfig.LootDropChance = 0.75f;
		AssassinConfig.LootDropCount = 1;
		AssassinConfig.ScoreReward = 250;
		ConfigCache.Add(EBotType::Assassin, AssassinConfig);
	}

	// ===== ENGINEER =====
	{
		FBotTypeConfig EngineerConfig;
		EngineerConfig.BotType = EBotType::Engineer;
		EngineerConfig.DisplayName = TEXT("Engineer");
		EngineerConfig.Description = TEXT("Support bot with moderate stats");
		EngineerConfig.MaxHealth = 80.0f;
		EngineerConfig.StartingArmor = 40.0f;
		EngineerConfig.Accuracy = 0.75f;
		EngineerConfig.FireInterval = 0.25f;
		EngineerConfig.PreferredCombatDistance = 600.0f;
		EngineerConfig.FleeHealthThreshold = 0.35f;
		EngineerConfig.PerceptionRange = 2800.0f;
		EngineerConfig.ReactionTime = 0.12f;
		EngineerConfig.SpeedMultiplier = 0.9f;
		EngineerConfig.bCanClimb = true;
		EngineerConfig.MagazineSize = 35;
		EngineerConfig.LootDropChance = 0.85f;
		EngineerConfig.LootDropCount = 2;
		EngineerConfig.ScoreReward = 120;
		ConfigCache.Add(EBotType::Engineer, EngineerConfig);
	}
}

void UBotTypeConfig::ConfigureLootDropsForBot(ABotCharacter* BotCharacter, EBotType BotType)
{
	if (!BotCharacter || !BotCharacter->LootDropper)
	{
		return;
	}

	ULootDropper* Dropper = BotCharacter->LootDropper;
	Dropper->LootDropTable.Empty();

	if (!bConfigsInitialized)
	{
		InitializeDefaultConfigs();
		bConfigsInitialized = true;
	}

	const FBotTypeConfig* Config = ConfigCache.Find(BotType);
	if (Config)
	{
		Dropper->BaseDropChance = Config->LootDropChance;
	}

	// Configure loot drops based on bot type
	switch (BotType)
	{
		case EBotType::Scout:
		{
			// Scout - light armor, low ammo
			FLootDropEntry AmmoEntry;
			AmmoEntry.ItemType = ELootItemType::Ammo;
			AmmoEntry.Rarity = ELootRarity::Common;
			AmmoEntry.ItemName = TEXT("Rifle Ammo");
			AmmoEntry.Quantity = 20;
			AmmoEntry.DropProbability = 0.9f;
			Dropper->LootDropTable.Add(AmmoEntry);

			FLootDropEntry HealthEntry;
			HealthEntry.ItemType = ELootItemType::Health;
			HealthEntry.Rarity = ELootRarity::Uncommon;
			HealthEntry.ItemName = TEXT("Small Health Pack");
			HealthEntry.Quantity = 25;
			HealthEntry.DropProbability = 0.5f;
			Dropper->LootDropTable.Add(HealthEntry);

			Dropper->LootDropCount = 1;
			break;
		}

		case EBotType::Soldier:
		{
			// Soldier - balanced loot
			FLootDropEntry AmmoEntry;
			AmmoEntry.ItemType = ELootItemType::Ammo;
			AmmoEntry.Rarity = ELootRarity::Common;
			AmmoEntry.ItemName = TEXT("Rifle Ammo");
			AmmoEntry.Quantity = 30;
			AmmoEntry.DropProbability = 1.0f;
			Dropper->LootDropTable.Add(AmmoEntry);

			FLootDropEntry HealthEntry;
			HealthEntry.ItemType = ELootItemType::Health;
			HealthEntry.Rarity = ELootRarity::Common;
			HealthEntry.ItemName = TEXT("Health Pack");
			HealthEntry.Quantity = 50;
			HealthEntry.DropProbability = 0.6f;
			Dropper->LootDropTable.Add(HealthEntry);

			FLootDropEntry ArmorEntry;
			ArmorEntry.ItemType = ELootItemType::Armor;
			ArmorEntry.Rarity = ELootRarity::Uncommon;
			ArmorEntry.ItemName = TEXT("Armor Plate");
			ArmorEntry.Quantity = 25;
			ArmorEntry.DropProbability = 0.4f;
			Dropper->LootDropTable.Add(ArmorEntry);

			Dropper->LootDropCount = 1;
			break;
		}

		case EBotType::Tank:
		{
			// Tank - heavy loot (good rewards for killing)
			FLootDropEntry AmmoEntry;
			AmmoEntry.ItemType = ELootItemType::Ammo;
			AmmoEntry.Rarity = ELootRarity::Uncommon;
			AmmoEntry.ItemName = TEXT("Heavy Ammo");
			AmmoEntry.Quantity = 50;
			AmmoEntry.DropProbability = 1.0f;
			Dropper->LootDropTable.Add(AmmoEntry);

			FLootDropEntry HealthEntry;
			HealthEntry.ItemType = ELootItemType::Health;
			HealthEntry.Rarity = ELootRarity::Uncommon;
			HealthEntry.ItemName = TEXT("Large Health Pack");
			HealthEntry.Quantity = 75;
			HealthEntry.DropProbability = 0.8f;
			Dropper->LootDropTable.Add(HealthEntry);

			FLootDropEntry ArmorEntry;
			ArmorEntry.ItemType = ELootItemType::Armor;
			ArmorEntry.Rarity = ELootRarity::Rare;
			ArmorEntry.ItemName = TEXT("Heavy Armor");
			ArmorEntry.Quantity = 50;
			ArmorEntry.DropProbability = 0.7f;
			Dropper->LootDropTable.Add(ArmorEntry);

			Dropper->LootDropCount = 2;
			break;
		}

		case EBotType::Assassin:
		{
			// Assassin - rare drops (hard to kill)
			FLootDropEntry AmmoEntry;
			AmmoEntry.ItemType = ELootItemType::Ammo;
			AmmoEntry.Rarity = ELootRarity::Rare;
			AmmoEntry.ItemName = TEXT("Sniper Ammo");
			AmmoEntry.Quantity = 12;
			AmmoEntry.DropProbability = 0.8f;
			Dropper->LootDropTable.Add(AmmoEntry);

			FLootDropEntry HealthEntry;
			HealthEntry.ItemType = ELootItemType::Health;
			HealthEntry.Rarity = ELootRarity::Rare;
			HealthEntry.ItemName = TEXT("Medkit");
			HealthEntry.Quantity = 50;
			HealthEntry.DropProbability = 0.9f;
			Dropper->LootDropTable.Add(HealthEntry);

			Dropper->LootDropCount = 1;
			break;
		}

		case EBotType::Engineer:
		{
			// Engineer - support loot
			FLootDropEntry AmmoEntry;
			AmmoEntry.ItemType = ELootItemType::Ammo;
			AmmoEntry.Rarity = ELootRarity::Common;
			AmmoEntry.ItemName = TEXT("Standard Ammo");
			AmmoEntry.Quantity = 35;
			AmmoEntry.DropProbability = 1.0f;
			Dropper->LootDropTable.Add(AmmoEntry);

			FLootDropEntry HealthEntry;
			HealthEntry.ItemType = ELootItemType::Health;
			HealthEntry.Rarity = ELootRarity::Common;
			HealthEntry.ItemName = TEXT("Health Pack");
			HealthEntry.Quantity = 60;
			HealthEntry.DropProbability = 0.7f;
			Dropper->LootDropTable.Add(HealthEntry);

			FLootDropEntry ArmorEntry;
			ArmorEntry.ItemType = ELootItemType::Armor;
			ArmorEntry.Rarity = ELootRarity::Common;
			ArmorEntry.ItemName = TEXT("Armor Plate");
			ArmorEntry.Quantity = 30;
			ArmorEntry.DropProbability = 0.6f;
			Dropper->LootDropTable.Add(ArmorEntry);

			Dropper->LootDropCount = 2;
			break;
		}

		default:
			break;
	}

	if (const FBotTypeConfig* Config = ConfigCache.Find(BotType))
	{
		Dropper->LootDropCount = Config->LootDropCount;
	}
}
