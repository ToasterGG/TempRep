# Arena Test Level Setup Guide

## Overview
This guide explains how to create the test arena level for FPS Arena Shooter in Unreal Engine 5.3.

## Level Creation Steps

### 1. Create the Level
- **File** → **New Level** (or Ctrl+N)
- Select **"Empty Level"**
- **Save As:** `Content/Maps/TestArena` (or similar)

### 2. Basic Ground Plane
1. Add a **Plane** mesh to the level
   - **Place Actor** → Search "Plane" or drag from Content
   - Set **Scale** to roughly **100 x 100 x 1** (creates a large ground area)
   - Position Z to 0 to serve as the arena floor
   - Apply a material or set color for visibility

2. Configure Physics:
   - Select the Plane
   - In **Details**, enable **Collision** 
   - Set **Collision Presets** to "BlockAll"

### 3. Platform Variations (Create Height Variety)
Create several platforms at different heights using **Cubes**:

**Platform 1 (High Platform - Left side)**
- Add Cube
- Scale: 20 x 20 x 2
- Position: (-50, 0, 300)
- Add stairs leading up (use smaller cubes or a slope)

**Platform 2 (Medium Platform - Right side)**
- Add Cube
- Scale: 20 x 20 x 2
- Position: (50, -50, 200)

**Platform 3 (Low Platform - Center)**
- Add Cube
- Scale: 30 x 30 x 2
- Position: (0, 50, 100)

### 4. Climbable Surfaces
Since your game has a climbing system, add surfaces at various angles:

**Climbing Wall 1**
- Add Cube
- Scale: 10 x 30 x 2
- Position: (-30, 30, 150)
- Rotate on X-axis: 45 degrees (creates an angled wall)

**Climbing Wall 2**
- Add Cube
- Scale: 10 x 30 x 2
- Position: (40, 40, 200)
- Rotate on X-axis: 30 degrees

### 5. Cover Objects
Add obstacles for tactical gameplay:

**Crate 1** (provides cover)
- Add Cube
- Scale: 5 x 5 x 10
- Position: (0, 0, 50)

**Crate 2**
- Add Cube
- Scale: 5 x 5 x 10
- Position: (30, 30, 50)

**Crate 3**
- Add Cube
- Scale: 5 x 5 x 10
- Position: (-30, -30, 50)

**Wall (Long cover)**
- Add Cube
- Scale: 50 x 3 x 10
- Position: (-50, 50, 50)

### 6. Player Spawn Point
1. Search for **"Player Start"** in Place Actors
2. Add it to the level
3. Position it somewhere safe: **Position: (0, 0, 100)**
4. This is where the player character will spawn

### 7. Bot Spawn Points
For proper bot spawning, you should:

**Option A: Manual Spawn Points (Simple)**
1. Create **Actors** at various locations around the arena (away from player)
2. In the **FPSArenaGameMode**, populate the **BotSpawnPoints** array with these positions

**Option B: Using Spawn Boxes (More organized)**
1. Create **Target Points** at spawn locations
2. Positions: 
   - (500, 500, 150)
   - (-500, 500, 150)
   - (500, -500, 150)
   - (-500, -500, 150)
   - (0, 800, 150)

### 8. Lighting (Important!)
- Add **Directional Light** for main lighting
  - Position it high above the arena
  - Set **Intensity** to 2.0
  - Make sure shadows are visible

- Add **Skylight** for ambient lighting
  - This prevents dark corners
  - Set **Intensity** to 1.0

### 9. Game Mode Configuration
After creating the level:

1. **Open Project Settings** → **Maps & Modes**
2. Set **Default Map**:
   - **Editor Startup Map:** TestArena
   - **Game Default Map:** TestArena
3. Set **Default GameMode Class** to your `FPSArenaGameMode`

Alternatively, in the Level:
- Select **World Settings** (in the toolbar)
- Set **GameMode Override** to `FPSArenaGameMode`
- Set **Player Start Class** to your player character class

### 10. Configure Game Mode for Testing
In the **World Details** or via Blueprint:

1. Set **BotCharacterClass** to your Bot character
2. Set **BotSpawnPoints** array to the spawn locations
3. Configure:
   - **BotsPerWave:** 3
   - **BotIncreasePerWave:** 2
   - **SpawnInterval:** 2.0 seconds
   - **bMixBotTypesInWaves:** true (to spawn different types)

### 11. Test Arena Layout Visualization

```
                    Platform 1 (High)
                         (300Z)
                          /\
                         /  \
    Bot Spawn ----------- Arena Floor ----------- Player Start
        Points                                     (Ground Level)
                          /\ Platform 2
                         /  \   (200Z)
                      
    Platform 3 (100Z)        Climbing Walls
    Cover Objects (50Z)      Angled at 30-45°
```

## Testing Checklist

- [ ] Player can spawn and move around the arena
- [ ] Bots spawn at designated spawn points
- [ ] Bots can navigate platforms (if navigation set up)
- [ ] Player can climb the angled walls
- [ ] Bots can detect and shoot at player
- [ ] Multiple bot types spawn (Scout, Soldier, Tank, etc.)
- [ ] Wave progression works (new bots spawn after killing them)
- [ ] No physics overlaps or collision issues

## Common Issues & Solutions

### Bots falling off platforms
- Ensure platforms have proper collision
- Add side walls to prevent accidental falls
- Test bot movement manually in the editor

### Player stuck in geometry
- Check collision on all cubes
- Use **Collision** debugging:
  - **Show** → **Collision**
  - Look for overlapping collision boxes

### Poor visibility
- Increase lighting intensity
- Add more lights to dark areas
- Adjust Skylight intensity

### Bots not spawning
- Check **BotCharacterClass** is set in GameMode
- Verify **BotSpawnPoints** array has locations
- Check console for error messages

## Next Steps

1. Run the game (Play in Editor)
2. Test basic gameplay
3. Adjust platform heights and positions for good flow
4. Add more visual variety (different materials/colors)
5. Refine bot spawn points based on gameplay feel
6. Once satisfied, move to loot system implementation
