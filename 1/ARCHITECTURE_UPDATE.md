# Phase 2 Architecture Update

## System Overview

Your FPS Arena now uses a **configuration-driven bot system** that allows easy customization and spawning of different bot types.

```
┌─────────────────────────────────────────────────────┐
│           FPSArenaGameMode (Game Flow)              │
│                                                     │
│  • StartGame() → StartNextWave()                    │
│  • GetBotTypeForWave() → Select random/rotating     │
│  • SpawnBot() → SpawnBotOfType(EBotType)            │
└──────────────────┬──────────────────────────────────┘
                   │
                   ↓
        ┌──────────────────────────────┐
        │  ABotCharacter (Bot Instance)│
        │                              │
        │  • BotType (Scout, Soldier..)│
        │  • Health, Armor, Speed      │
        │  • LootDropper component     │
        └──────────────────┬───────────┘
                           │
            ┌──────────────┴──────────────┐
            ↓                             ↓
   ┌─────────────────────┐    ┌──────────────────────┐
   │  BotTypeConfig      │    │  LootDropper         │
   │  (Configuration)    │    │  (Loot Management)   │
   │                     │    │                      │
   │  • MaxHealth        │    │  • LootDropTable[]   │
   │  • Speed, Accuracy  │    │  • DropLoot()        │
   │  • Perception Range │    │  • GenerateLootDrop()│
   │  • Loot Config      │    │                      │
   └─────────────────────┘    └──────────────────────┘
```

## Data Flow

### 1. Wave Initialization
```cpp
GameMode::StartNextWave()
├── Calculate BotsToSpawn = GetBotsForWave(CurrentWave)
├── Calculate DifficultyMultiplier = GetDifficultyForWave(CurrentWave)
├── Initialize BotTypesForWaves[] if empty
└── Start spawn timer
```

### 2. Bot Spawning
```cpp
GameMode::SpawnBot()
├── Get BotTypeToSpawn = GetBotTypeForWave(CurrentWave)
└── Call SpawnBotOfType(BotTypeToSpawn)
    ├── Spawn ABotCharacter actor
    ├── Set BotType before BeginPlay
    └── Schedule next spawn

ABotCharacter::BeginPlay()
├── Apply BotTypeConfig
│   └── Set Health, Speed, Accuracy, etc.
├── Configure Loot Drops
│   └── Set LootDropTable[] for this type
└── Initialize Weapon
```

### 3. Bot Death & Loot
```cpp
ABotCharacter::Die()
└── LootDropper::DropLoot(Location)
    └── GenerateLootDrop() [Random from LootDropTable]
        └── Spawn ALootItem actor with properties
```

## Configuration System Details

### Bot Type Configuration (BotTypeConfig.h/cpp)
Provides default configs for each bot type:

```cpp
struct FBotTypeConfig
{
    // Identity
    EBotType BotType;
    FString DisplayName;
    
    // Combat Stats
    float MaxHealth;
    float Accuracy;
    float FireInterval;
    
    // Movement
    float SpeedMultiplier;
    
    // Loot
    float LootDropChance;
    int32 LootDropCount;
    int32 ScoreReward;
};
```

**Usage:**
```cpp
// Get config for a bot type
FBotTypeConfig Config = UBotTypeConfig::GetBotTypeConfig(EBotType::Scout);

// Apply config to bot
UBotTypeConfig::ApplyBotTypeConfig(MyBot, EBotType::Soldier);

// Setup loot for bot type
UBotTypeConfig::ConfigureLootDropsForBot(MyBot, EBotType::Tank);
```

### Dynamic Spawning

**GameMode Properties:**
```cpp
UPROPERTY(EditAnywhere) TArray<EBotType> BotTypesForWaves;
UPROPERTY(EditAnywhere) bool bMixBotTypesInWaves = true;
```

**Behavior:**
- If `bMixBotTypesInWaves = true`: Random bot type each spawn
- If `bMixBotTypesInWaves = false`: Cycles through types per wave

```cpp
EBotType GetBotTypeForWave(int32 WaveNumber)
{
    if (bMixBotTypesInWaves)
        return RandomType();  // Scout, Soldier, Tank, etc.
    else
        return CycleType(WaveNumber);  // Wave 1: Scout, Wave 2: Soldier...
}
```

## Difficulty System

### Difficulty Multiplier Calculation
```cpp
float DifficultyForWave(int32 WaveNumber)
{
    // Increases 10% per wave, capped at 2.0x
    return FMath::Min(1.0f + (WaveNumber - 1) * 0.1f, 2.0f);
}

// Applied to bots during spawn:
NewBot->MaxHealth *= DifficultyMultiplier;
NewBot->Accuracy *= DifficultyMultiplier;  // Clamped 0-1
```

### Wave Progression
```
Wave 1: 3 bots (1.0x difficulty)
Wave 2: 5 bots (1.1x difficulty)
Wave 3: 7 bots (1.2x difficulty)
Wave 4: 9 bots (1.3x difficulty)
...
Wave 11+: 23 bots (2.0x difficulty - capped)
```

## Loot Drop System

### Per-Bot-Type Configuration
Each bot type has unique loot drops:

```cpp
void ConfigureLootDropsForBot(ABotCharacter* Bot, EBotType BotType)
{
    ULootDropper* Dropper = Bot->LootDropper;
    Dropper->LootDropTable.Empty();
    
    // Scout drops light loot
    // Soldier drops balanced
    // Tank drops heavy loot (2 items)
    // Assassin drops rare items
    // Engineer drops support items (2 items)
}
```

### Loot Table Structure
```cpp
struct FLootDropEntry
{
    ELootItemType ItemType;  // Ammo, Health, Armor, Weapon, Powerup
    ELootRarity Rarity;      // Common, Uncommon, Rare, Epic, Legendary
    int32 Quantity;          // Amount of this item
    float DropProbability;   // 0-1, chance to drop
    FString ItemName;        // Display name
};
```

## Extension Points

### Adding a New Bot Type

1. **Add to enum** (BotCharacter.h):
   ```cpp
   enum class EBotType : uint8
   {
       Scout, Soldier, Tank, Assassin, Engineer,
       Brute  // New type!
   };
   ```

2. **Add configuration** (BotTypeConfig.cpp):
   ```cpp
   void UBotTypeConfig::InitializeDefaultConfigs()
   {
       // ... existing types ...
       
       FBotTypeConfig BruteConfig;
       BruteConfig.BotType = EBotType::Brute;
       BruteConfig.DisplayName = TEXT("Brute");
       BruteConfig.MaxHealth = 250.0f;
       // ... more properties
       ConfigCache.Add(EBotType::Brute, BruteConfig);
   }
   ```

3. **Add loot drops** (BotTypeConfig.cpp):
   ```cpp
   case EBotType::Brute:
   {
       // Add ammo, health, armor entries
       break;
   }
   ```

### Modifying Difficulty Curve

Edit GameMode properties or calculation:

```cpp
// Simple: Change these properties
BotsPerWave = 4;          // Start with 4 instead of 3
BotIncreasePerWave = 3;   // Faster progression

// Advanced: Modify GetDifficultyForWave()
float DifficultyForWave(int32 WaveNumber)
{
    // Custom curve: exponential growth
    return FMath::Min(FMath::Pow(1.15f, WaveNumber - 1), 3.0f);
}
```

### Custom Spawn Logic

Replace `SpawnBotOfType()` with custom logic:

```cpp
void AFPSArenaGameMode::SpawnBotOfType(EBotType BotType)
{
    // Custom spawn behavior per type
    if (BotType == EBotType::Assassin)
    {
        // Spawn higher up on platforms
        SpawnLocation.Z += 200.0f;
    }
    
    // ... rest of spawn logic
}
```

## Performance Considerations

### Bot Updates
- Each bot runs `UpdateAI()` every frame (perception, targeting, firing)
- Perception checks occur every 0.1 seconds (configurable)
- Firing intervals vary by bot type (0.15-0.4 seconds)

### Optimization Opportunities
1. **Object Pooling** - Reuse bot actors instead of spawning/destroying
2. **Perception Culling** - Only update perception for visible bots
3. **LOD System** - Reduce AI frequency for distant bots
4. **Batch Updates** - Group bot updates by state

## Testing Recommendations

### Unit Tests
- [ ] Verify each bot type config loads correctly
- [ ] Test loot generation for each type
- [ ] Validate difficulty multiplier calculation

### Integration Tests
- [ ] Spawn bots in sequence, verify type distribution
- [ ] Kill bots, verify loot drops match type
- [ ] Complete multiple waves, verify difficulty increases
- [ ] Test with different `bMixBotTypesInWaves` settings

### Balance Tests
- [ ] Scout: Can player kill it without taking damage?
- [ ] Tank: Is it appropriately challenging?
- [ ] Assassin: Does high accuracy feel dangerous?
- [ ] Loot: Are rewards proportional to difficulty?

## Code Statistics

- **New Lines:** ~1200 (BotTypeConfig, GameMode updates, this doc)
- **Files Modified:** 5 (GameMode.h/cpp, BotCharacter.cpp, FPSArena.Build.cs)
- **Files Created:** 3 (BotTypeConfig.h/cpp, documentation)
- **Total Project Size:** ~4700 C++ lines

---

**Last Updated:** May 25, 2026  
**Status:** Phase 2 Week 3-4 Complete ✅
