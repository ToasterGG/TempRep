# FPS Arena Shooter - Implementation Status & Setup Guide

## 🎮 Project Overview

This is a fully 3D FPS arena shooter built in Unreal Engine 5 with C++. The game features unique bot types, climbing mechanics, diverse weapons, and dynamic loot drops.

**Current Phase:** Week 1 of Phase 1 (Foundation)

---

## ✅ Completed Components

### Week 1 Implementation Complete

#### Player System ✓
- [x] `AFPSArenaPlayerCharacter` - Main player character class
- [x] Movement system (WASD, strafing, directional input)
- [x] Jump mechanics with gravity
- [x] Sprint system with stamina drain and recovery
- [x] Crouch system with height adjustment
- [x] Camera control with mouse look
- [x] Health & armor system with damage mitigation
- [x] First-person camera setup

#### Climbing System (Partial) ✓
- [x] Climbing detection (raycast for climbable surfaces)
- [x] Climbing state machine
- [x] Stamina drain while climbing
- [x] Surface detection with "Climbable" tag

#### Game Management ✓
- [x] `AFPSArenaGameMode` - Main game loop and state management
- [x] Wave system foundation (wave number tracking)
- [x] Difficulty scaling per wave
- [x] Game state management (Menu, Playing, Paused, GameOver)
- [x] Score calculation system
- [x] Game pause/resume functionality

#### Weapon System ✓
- [x] `AWeapon` - Base weapon class with hitscan firing
- [x] Damage system with falloff mechanics
- [x] Reload system with timers
- [x] Ammo management (magazine + reserve)
- [x] Aiming down sights (ADS) with spread reduction
- [x] `UWeaponManager` - Weapon equipping and switching
- [x] Weapon equip/unequip animations (framework)

#### Project Structure ✓
- [x] UE5 project files (.uproject, .Build.cs)
- [x] Module setup (FPSArena module)
- [x] Proper folder structure (Source/Public/Private, Content)
- [x] Build configuration files

---

## 📋 Next Steps: Week 2 (Climbing & Basic Bot)

### Climbing System Completion
- [ ] Integrate climbing input with movement
- [ ] Create climbable surface materials/meshes
- [ ] Implement climbing animation state machine
- [ ] Add ladder variant for climbing
- [ ] Test climbing over obstacles

### Basic Bot Implementation
- [ ] Create `ABotCharacter` class inheriting from ACharacter
- [ ] Implement basic bot spawning in GameMode
- [ ] Create simple bot AI state machine (Idle, Patrol, Attacking)
- [ ] Implement bot perception (line of sight detection)
- [ ] Basic bot movement and pathfinding
- [ ] Bot firing at player
- [ ] Health and death handling for bots
- [ ] Kill detection and scoring

### Simple Test Arena
- [ ] Create test map with basic ground
- [ ] Add spawn points for player and bots
- [ ] Create simple climbable wall
- [ ] Add basic obstacles for cover
- [ ] Lighting setup

---

## 🔧 How to Set Up the Project

### Prerequisites
- **Unreal Engine 5.3** or later
- **Visual Studio 2022** (or compatible C++ compiler)
- **Windows 10/11** (can work on other platforms with modifications)

### Initial Setup

1. **Open the Project**
   ```
   Right-click FPSArena.uproject → Generate Visual Studio project files
   Open FPSArena.sln in Visual Studio
   Build the solution (Build → Build Solution)
   ```

2. **Open in Unreal Engine**
   ```
   Double-click FPSArena.uproject
   Wait for the editor to compile shaders
   ```

3. **Create Test Level**
   - File → New Level → Select "Basic" or "Blank"
   - Save as `Arena` (Content/Maps/Arena)
   - Select `AFPSArenaGameMode` in World Settings

4. **Create Player Pawn Blueprint**
   - Right-click in Content Browser → Blueprint Class
   - Search and select `AFPSArenaPlayerCharacter`
   - Name it `BP_PlayerCharacter`
   - Set in World Settings as Default Pawn Class

5. **Set Up Input System**
   - Edit → Project Settings → Input
   - Add the following action mappings:
     - `IA_Move` (WASD keys)
     - `IA_Look` (Mouse X/Y axes)
     - `IA_Jump` (Spacebar)
     - `IA_Sprint` (Left Shift)
     - `IA_Crouch` (Left Ctrl)
   - Add these to the player character's input mapping context

6. **Create Test Weapon**
   - Right-click in Content Browser → Blueprint Class
   - Search and select `AWeapon`
   - Name it `BP_Rifle`
   - Customize properties in Details panel
   - Add to WeaponManager's weapon array in player blueprint

### Compiling & Running

**From Visual Studio:**
```
Build → Build Solution (or Ctrl+Shift+B)
Debug → Start Without Debugging (or Ctrl+F5)
```

**From Unreal Editor:**
```
Tools → Compile
Play (Alt+P) to test
```

---

## 📁 Project File Structure

```
FPSArena/
├── Source/
│   ├── FPSArena/
│   │   ├── Public/
│   │   │   ├── Player/
│   │   │   │   └── FPSArenaPlayerCharacter.h
│   │   │   ├── Game/
│   │   │   │   └── FPSArenaGameMode.h
│   │   │   ├── Weapon/
│   │   │   │   ├── Weapon.h
│   │   │   │   └── WeaponManager.h
│   │   │   └── FPSArena.h
│   │   └── Private/
│   │       ├── Player/
│   │       │   └── FPSArenaPlayerCharacter.cpp
│   │       ├── Game/
│   │       │   └── FPSArenaGameMode.cpp
│   │       ├── Weapon/
│   │       │   ├── Weapon.cpp
│   │       │   └── WeaponManager.cpp
│   │       └── FPSArena.cpp
│   ├── FPSArenaTarget.cs
│   └── FPSArenaEditorTarget.cs
├── Content/
│   ├── Characters/
│   │   └── (Player and bot models go here)
│   ├── Weapons/
│   │   └── (Weapon models go here)
│   └── Maps/
│       └── Arena.umap
├── FPSArena.uproject
└── README.md (this file)
```

---

## 🎮 Controls (Week 1 Implementation)

| Action | Input |
|--------|-------|
| Move Forward | W |
| Move Back | S |
| Strafe Left | A |
| Strafe Right | D |
| Look Around | Mouse |
| Jump | Space |
| Sprint | Left Shift |
| Crouch | Left Ctrl |
| Fire Weapon | Left Click (needs binding) |
| Reload | R (needs binding) |

---

## 🔍 Key Classes Overview

### AFPSArenaPlayerCharacter
- Main player character
- Handles movement, camera, health, stamina
- Input processing
- Climbing system
- **File:** Player/FPSArenaPlayerCharacter.h/.cpp

### AFPSArenaGameMode
- Game state management
- Wave and difficulty progression
- Bot spawning coordination
- Score tracking
- **File:** Game/FPSArenaGameMode.h/.cpp

### AWeapon
- Base weapon class
- Hitscan firing system
- Damage calculation with falloff
- Reload mechanics
- Ammo management
- **File:** Weapon/Weapon.h/.cpp

### UWeaponManager
- Weapon equipping/switching
- Ammo management
- Firing coordination
- Attached to player character
- **File:** Weapon/WeaponManager.h/.cpp

---

## 🛠️ Debugging Tips

### Common Issues

**Issue: Project won't compile**
- Delete `Binaries`, `Intermediate`, `Saved` folders
- Right-click .uproject → Generate Visual Studio project files
- Rebuild in Visual Studio

**Issue: Player character doesn't appear**
- Verify `BP_PlayerCharacter` is set as Default Pawn Class in World Settings
- Check that the player start is in the level

**Issue: Camera rotates strangely**
- Verify `bUseControllerRotationPitch` and `bUseControllerRotationYaw` are false on character
- Check that camera is attached to camera boom correctly

**Issue: Weapons don't fire**
- Verify weapon is being equipped in WeaponManager
- Check input actions are bound correctly
- Verify fire origin and direction are being passed correctly

---

## 📊 Performance Targets

| Metric | Target | Current |
|--------|--------|---------|
| FPS | 120 | Testing phase |
| Memory | <1GB | Testing phase |
| Bot Count | 20+ | Not yet tested |
| Load Time | <5s | N/A |

---

## 🚀 Next Implementation Tasks (Priority Order)

### Week 2: Climbing & Basic Bot
1. Finish climbing system with proper input integration
2. Create ABotCharacter class
3. Implement bot spawning in GameMode
4. Basic bot AI with state machine
5. Bot line-of-sight detection
6. Bot firing and health system

### Week 3: Weapon Variety & Ammo
1. Create specific weapon subclasses (Rifle, Shotgun, SMG, etc.)
2. Implement projectile weapons (rockets, grenades)
3. Different damage properties per weapon
4. Ammo drops from bots
5. Weapon pickup system

### Week 4-6: Core Systems
1. Multiple bot types (Scout, Soldier, Tank, Assassin, Engineer)
2. Complete loot system with rarity tiers
3. Advanced AI behaviors
4. Arena hazards
5. UI system (health bar, ammo counter, score)

---

## 📝 Notes for Developers

- **Use blueprints for:**
  - Weapon variations (extend BP_Rifle, BP_Shotgun, etc.)
  - Bot types (extend BP_Scout, BP_Soldier, etc.)
  - Level design and testing

- **Keep in C++ for:**
  - Core systems (player, game mode, weapons)
  - Performance-critical code
  - Complex logic

- **Configuration:**
  - All balance values (health, damage, speed) are exposed as `UPROPERTY(EditAnywhere)`
  - Adjust these in blueprints without recompiling

- **Testing:**
  - Always test with multiple bots to ensure AI works properly
  - Monitor frame rate with `stat unit` in console
  - Use `stat unit` and `stat raw` for performance profiling

---

## 🎯 Development Philosophy

- **Iterate quickly:** Get core gameplay working before polish
- **Balance continuously:** Adjust game parameters as you test
- **Modular design:** Each system can be developed independently
- **Test frequently:** Play the game regularly to catch issues early

---

## 📞 Quick Reference

**Useful Console Commands:**
```
stat unit           - Show frame time
stat raw            - Show detailed timing
pause               - Pause the game
show collision      - Toggle collision visualization
show navmesh        - Show pathfinding mesh
showdebug ai        - Show AI debug info
```

**Building/Running:**
```
Visual Studio: Ctrl+Shift+B (build), Ctrl+F5 (run)
Editor: Play (Alt+P)
Package: File → Package Project
```

---

## 📄 Document Version

- **Created:** May 22, 2026
- **Last Updated:** May 22, 2026
- **Status:** Phase 1, Week 1 Complete
- **Next Review:** After Week 2 completion

