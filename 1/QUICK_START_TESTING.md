# Quick Start - Testing Phase 2 Implementation

## What Was Implemented

Your FPS Arena game has been enhanced with:

✅ **Bot Type System** - 5 unique bot types (Scout, Soldier, Tank, Assassin, Engineer)  
✅ **Dynamic Spawning** - Different bots spawn each wave  
✅ **Loot System** - Each bot type drops unique loot  
✅ **Wave Progression** - Difficulty increases per wave  
✅ **Configuration System** - Easy tweaking of bot properties  

## How to Test

### Step 1: Build the Project
1. Open your FPS Arena project in Visual Studio
2. Rebuild the solution (should compile without errors)
3. Or use Unreal's **Compile** button in the editor

### Step 2: Create Test Arena Level
Follow [ARENA_SETUP_GUIDE.md](ARENA_SETUP_GUIDE.md) to:
- Create a new level named "TestArena"
- Add ground plane and platforms
- Set up player spawn point
- Define bot spawn points
- Configure lighting

⏱️ **Time:** ~30 minutes to create a basic arena

### Step 3: Configure Game Mode
1. Open the TestArena level in editor
2. Click **World Settings** (in the toolbar)
3. Set:
   - **Game Mode Override:** FPSArenaGameMode
   - Alternatively, drag your GameMode to the level
4. In **Details** → Search for GameMode properties:
   - **BotCharacterClass:** Your bot character class
   - **BotSpawnPoints:** Add 4-5 spawn points around the arena
   - **BotsPerWave:** 3
   - **SpawnInterval:** 2.0

### Step 4: Play!
1. Press **Play** (or Alt+P) in the editor
2. You should see:
   - Player spawns with health/ammo
   - After 2 seconds, first bot spawns
   - Bot can see you and attacks
   - When bot dies, loot drops
   - Console shows bot type info

## What to Look For

### Console Output (Window → Developer Tools → Output Log)
You'll see logs like:
```
"Starting Wave 1 - Spawning 3 bots (Difficulty: 1.00)"
"Bot spawned: Scout (Type: Scout, Health: 60.0, Accuracy: 0.9)"
"Spawned bot: Scout (Type: Scout, Health: 60.0, Accuracy: 0.9)"
"Wave Complete! Starting wave 2 in 5 seconds..."
```

### Gameplay Features to Test
- [ ] Bots spawn with different types (check console for type)
- [ ] Scout bots move faster than Tank bots
- [ ] Bots of different types have different health values
- [ ] When you kill a bot, loot appears nearby
- [ ] After killing all bots, wave completes and new wave starts
- [ ] Wave 2 has more bots and higher difficulty
- [ ] Bots get stronger (more health/accuracy) each wave

## Adjust Difficulty

Want to test different difficulty settings? Edit these in GameMode:

```
BotsPerWave = 3           → Start with 3 bots (increase for harder)
BotIncreasePerWave = 2    → +2 bots each wave (increase for faster ramp)
bMixBotTypesInWaves = true → Random types (set false to rotate)
```

## Common Issues & Solutions

### Bots not spawning
- [ ] Check BotCharacterClass is assigned in GameMode
- [ ] Verify BotSpawnPoints array has locations filled
- [ ] Check console for error messages

### Bots falling off platforms
- [ ] Ensure all platform cubes have collision enabled
- [ ] Check World Settings → Collision

### Can't see loot
- [ ] Loot spawns near where bot died
- [ ] Check it's not clipped under the ground
- [ ] Try adding a Platform near spawn point

### Game crashes
- [ ] Make sure BotCharacterClass is properly set
- [ ] Check all bot types are defined in BotTypeConfig
- [ ] Verify includes are correct (recompile)

## Next Steps After Testing

Once you confirm everything works:

1. **Refine Arena Layout** - Adjust platforms for better flow
2. **Balance Bots** - Tweak health/accuracy if too easy/hard
3. **Add More Variety** - Create visual differences for each bot type
4. **Move to UI** - Start implementing HUD system (health bar, ammo, etc.)

## Key Files to Know

| File | Purpose |
|------|---------|
| [BotTypeConfig.h/cpp](Source/FPSArena/Public/Bot/BotTypeConfig.h) | Bot type configurations |
| [FPSArenaGameMode.cpp](Source/FPSArena/Private/Game/FPSArenaGameMode.cpp) | Game flow and spawning |
| [BotCharacter.cpp](Source/FPSArena/Private/Bot/BotCharacter.cpp) | Bot behavior |
| [PHASE2_WEEK3_4_SUMMARY.md](PHASE2_WEEK3_4_SUMMARY.md) | Detailed implementation docs |
| [ARENA_SETUP_GUIDE.md](ARENA_SETUP_GUIDE.md) | How to create the test level |

## Questions or Issues?

Check the documentation files for detailed explanations:
- **How do bot types work?** → See PHASE2_WEEK3_4_SUMMARY.md
- **How do I set up the arena?** → See ARENA_SETUP_GUIDE.md
- **How is loot configured?** → See BotTypeConfig.cpp (ConfigureLootDropsForBot)
- **How does wave progression work?** → See FPSArenaGameMode.cpp (GetBotsForWave, GetDifficultyForWave)

---

**Ready to test?** 🎮 Press Play and enjoy your enhanced FPS Arena!
