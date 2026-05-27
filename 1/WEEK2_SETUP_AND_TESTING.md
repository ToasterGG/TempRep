# Week 2 Implementation - Setup & Testing Guide

## ✅ Week 2 Complete - Bot System & Combat Ready

### New Implementations (Week 2)

#### Bot Character System ✓
- `ABotCharacter.h/.cpp` - Full bot AI implementation
  - 5 bot types (Scout, Soldier, Tank, Assassin, Engineer)
  - State machine (Idle → Patrolling → Alert → Attacking → Fleeing → Dead)
  - Line-of-sight perception
  - Combat logic (approach, strafe, fire)
  - Fleeing when health is low (< 30%)
  - Health and armor system
  - Weapon equipping and firing

#### Bot AI Controller ✓
- `ABotAIController.h/.cpp` - Bot AI management
  - Possess and control bot characters
  - Setup for behavior tree integration (future)

#### Game Mode Updates ✓
- Actual bot spawning implementation
- Configurable spawn points
- Difficulty scaling applied to spawned bots
- Bot kill detection and wave management

#### Player Weapon Integration ✓
- Fire weapon with left click (or bound input)
- Reload weapon with R key (or bound input)
- Aim down sights (hold button)
- Weapon switching (next/previous)
- Fire origin from camera

### Files Created This Week
- Bot/BotCharacter.h/.cpp
- Bot/BotAIController.h/.cpp
- Updated Game/FPSArenaGameMode
- Updated Player/FPSArenaPlayerCharacter with firing

---

## 🎮 Setting Up Your First Test

### Step 1: Create a Basic Test Level

1. **In Unreal Editor:**
   - File → New Level → Blank Level
   - Save as `TestArena` in `Content/Maps/`

2. **Add Ground Plane:**
   - Create → Basic → Cube
   - Scale to (50, 50, 0.5) to make a flat ground
   - Position at (0, 0, 0)
   - Material: Set to basic gray material

3. **Add Player Start:**
   - Create → Gameplay → Player Start
   - Position at (0, 0, 100)

4. **Add Bot Spawn Points (Optional):**
   - Create → Basic → Cylinder (small)
   - Position at (500, 500, 100)
   - Duplicate and place 2-3 more at different locations
   - These cylinders act as visual spawn point markers

### Step 2: Configure Game Mode

1. **Select World Settings:**
   - Window → World Settings
   - Set Default Pawn Class to `AFPSArenaPlayerCharacter`
   - Set Game Mode Override to `AFPSArenaGameMode`
   - Set AI Controller Class to `ABotAIController`

2. **Configure Game Mode Properties:**
   - In World Settings, find AFPSArenaGameMode section
   - Bot Character Class: Select `ABotCharacter`
   - Bots Per Wave: 3
   - Bot Increase Per Wave: 1
   - Spawn Interval: 2.0
   - Difficulty Multiplier: 1.0 (will be calculated per wave)

3. **Add Bot Spawn Points (if using):**
   - For each spawn point cylinder you created:
     - Note its location (e.g., 500, 500, 100)
     - In Game Mode, add to Bot Spawn Points array
     - Use the cylinder's location

### Step 3: Create Player Character Blueprint

1. **Create Blueprint:**
   - Right-click in Content Browser → Blueprint Class
   - Search for `AFPSArenaPlayerCharacter`
   - Name it `BP_PlayerCharacter`

2. **Setup Weapon Manager:**
   - Select the `BP_PlayerCharacter`
   - In Details, find Weapon Manager section
   - Create weapon blueprints:
     - Right-click → Blueprint Class → Search `AWeapon`
     - Name: `BP_Pistol`
     - Name: `BP_Rifle`
   - In WeaponManager's WeaponClasses array:
     - Add `BP_Pistol` and `BP_Rifle`

3. **Compile and Save**

### Step 4: Create Bot Character Blueprint

1. **Create Blueprint:**
   - Right-click → Blueprint Class → Search `ABotCharacter`
   - Name it `BP_Soldier`

2. **Configure Properties:**
   - Bot Type: Soldier
   - Bot Name: "Soldier"
   - Max Health: 100
   - Accuracy: 0.8
   - Fire Range: 1000
   - Preferred Combat Distance: 500

3. **Compile and Save**

4. **Set in Game Mode:**
   - Open `BP_PlayerCharacter` World Settings
   - Find AFPSArenaGameMode
   - Set Bot Character Class to `BP_Soldier`

### Step 5: Set Up Input

**Create Enhanced Input System Assets:**

1. File → New → Input Action
   - Name: `IA_Move`
2. File → New → Input Action
   - Name: `IA_Look`
3. File → New → Input Action
   - Name: `IA_Fire`
4. File → New → Input Action
   - Name: `IA_Reload`
5. File → New → Input Action
   - Name: `IA_Aim`
6. Repeat for: `IA_Jump`, `IA_Sprint`, `IA_Crouch`, `IA_WeaponNext`, `IA_WeaponPrev`

**Create Input Mapping Context:**
1. File → New → Input Mapping Context
2. Name it `IMC_Default`
3. Double-click to edit
4. Add Mappings:
   | Action | Input |
   |--------|-------|
   | IA_Move | WASD (Value Type: Axis2D) |
   | IA_Look | Mouse X/Y (Value Type: Axis2D) |
   | IA_Fire | Left Mouse Button |
   | IA_Reload | R |
   | IA_Aim | Right Mouse Button |
   | IA_Jump | Space |
   | IA_Sprint | Left Shift |
   | IA_Crouch | Left Ctrl |
   | IA_WeaponNext | E |
   | IA_WeaponPrev | Q |

**Assign to Player Character:**
1. Open `BP_PlayerCharacter`
2. In Details, find Input section
3. Default Mapping Context: Set to `IMC_Default`
4. Move Action: Set to `IA_Move`
5. Look Action: Set to `IA_Look`
6. Fire Action: Set to `IA_Fire`
7. Reload Action: Set to `IA_Reload`
8. Aim Action: Set to `IA_Aim`
9. Jump Action: Set to `IA_Jump`
10. Sprint Action: Set to `IA_Sprint`
11. Crouch Action: Set to `IA_Crouch`
12. Weapon Next Action: Set to `IA_WeaponNext`
13. Weapon Prev Action: Set to `IA_WeaponPrev`

---

## 🚀 First Test Run

1. **Compile and Package:**
   ```
   Visual Studio: Ctrl+Shift+B (build solution)
   ```

2. **Open in Editor:**
   - Double-click `FPSArena.uproject`
   - Wait for shader compilation

3. **Open TestArena:**
   - Content Browser → Content/Maps → Double-click `TestArena`

4. **Play:**
   - Click Play button (Alt+P)
   - Or click the dropdown and select "New Player Start"

5. **Test Controls:**
   - **WASD**: Move around
   - **Mouse**: Look around
   - **Space**: Jump
   - **Left Shift**: Sprint (notice stamina bar mentally)
   - **Left Ctrl**: Crouch
   - **Left Click**: Fire weapon
   - **R**: Reload
   - **Right Click**: Aim down sights
   - **E/Q**: Switch weapons

6. **Observe Bot Behavior:**
   - First bot spawns after 2 seconds
   - After detection, it should move toward you
   - Bot will fire back at you
   - If you damage the bot enough, it will flee
   - When bot dies, next one spawns

---

## 🐛 Debugging Tips

### Common Issues & Solutions

**Issue: Bots don't spawn**
- Check: Is `BP_Soldier` set as Bot Character Class in World Settings?
- Check: Console log for error messages (View → Developer Tools → Output Log)
- Fix: Ensure bot blueprint is properly derived from `ABotCharacter`

**Issue: Player can't fire**
- Check: Are Input Actions created and assigned?
- Check: Is `WeaponManager` properly initialized?
- Fix: Open `BP_PlayerCharacter` and verify weapon array is populated

**Issue: Bots don't see player**
- Check: Is player within perception range (3000 units)?
- Check: Is there line of sight (no obstacles)?
- Debug: Enable `showdebug ai` in console to see debug info

**Issue: Player/Bot movement feels wrong**
- Check: Character movement max speed (should be 600)
- Check: Gravity is enabled (GetCharacterMovement()->GravityScale = 1.0)
- Debug: Use `stat unit` to check frame time

### Useful Console Commands
```
show collision          - Show collision shapes (good for debugging)
showdebug ai            - Show bot perception and state
stat unit               - Show frame time and FPS
stat raw                - Detailed performance metrics
pause                   - Pause gameplay
```

---

## 📊 Expected Behavior

### Startup
- [ ] Game starts in arena
- [ ] Player can move and look around
- [ ] Weapons are equipped and ready

### Wave 1
- [ ] 3 soldiers spawn (one every 2 seconds)
- [ ] When player is within 3000 units and visible, bots attack
- [ ] Bots strafe and return fire
- [ ] Player can damage bots
- [ ] Bots die and despawn after taking enough damage

### Wave Complete
- [ ] After all 3 bots are defeated
- [ ] Screen should change (or console message)
- [ ] Next wave starts after 5 seconds
- [ ] Difficulty increases

### Player Death
- [ ] When health reaches 0
- [ ] Game over state
- [ ] No more input accepted
- [ ] Character disappears or becomes invisible

---

## 📈 Performance Expectations

**Week 2 Implementation:**
- **FPS**: 120+ FPS on modern hardware (with 3-5 bots)
- **Memory**: ~400-600 MB
- **CPU**: Most time spent in bot AI updates
- **Profiling**: Use `stat unit` to verify

**If FPS drops below 60:**
- Reduce bots per wave
- Reduce bot perception check frequency
- Profile with `stat unit` to identify bottleneck

---

## 🔄 Next Steps (Week 3)

1. **Test with multiple bot types:**
   - Create Scout, Tank, Assassin blueprints
   - Vary their properties
   - See how they play differently

2. **Add Arena obstacles:**
   - Create walls for cover
   - Add height variations
   - Create climbable surfaces

3. **Implement loot system:**
   - Drop items on bot death
   - Create pickup system
   - Add ammo and health drops

4. **Add UI system:**
   - Health bar display
   - Ammo counter
   - Kill counter
   - Wave indicator

---

## 📝 Important Notes

- **Blueprints are your friend:** Create variations using blueprints, not C++ code changes
- **Use World Settings:** Configure game defaults in World Settings, not in code
- **Test frequently:** Play regularly to catch AI or gameplay issues
- **Balance is important:** Adjust difficulty, accuracy, and health as you test

---

## ✍️ Document Version

- **Created:** May 22, 2026
- **Last Updated:** May 22, 2026
- **Status:** Phase 1, Week 2 - Testing & Debugging

