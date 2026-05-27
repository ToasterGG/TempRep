# Week 5: UI System & Weapon Variety Implementation Guide

## Overview

This guide covers implementing the HUD system and weapon variety for your FPS Arena game.

## Part 1: Weapon Variety (Completed in Code)

### Weapon Types Available

Your game now supports 8 weapon types with unique stats:

| Weapon | Damage | Fire Rate | Magazine | Spread | Best For |
|--------|--------|-----------|----------|--------|----------|
| **Pistol** | 15 | 8 fps | 15 | 2.5° | Emergency backup |
| **Rifle** | 25 | 10 fps | 30 | 1.5° | Balanced all-purpose |
| **Shotgun** | 50 (x8 pellets) | 2 fps | 8 | 8.0° | Close range carnage |
| **SMG** | 15 | 20 fps | 35 | 2.0° | High DPS at medium range |
| **Sniper Rifle** | 80 | 1.5 fps | 5 | 0.2° | Long range precision |
| **Rocket Launcher** | 150 | 1 fps | 6 | 0.5° | Area denial |
| **Plasma Gun** | 35 | 12 fps | 50 | 1.2° | High-tech alternative |
| **Minigun** | 18 | 25 fps | 200 | 3.0° | Sustained fire |

### How Weapons Work

1. **Weapon Configuration System** (WeaponConfig.h/cpp)
   - Centralized configuration for all weapon types
   - Easy tweaking of stats in code
   - Can be extended to use data tables for blueprint configuration

2. **Applying Weapon Config**
   ```cpp
   // In C++ code:
   UWeaponConfig::ApplyWeaponConfig(MyWeapon, EWeaponType::Rifle);
   ```

3. **Weapon Switching**
   - Already implemented in WeaponManager
   - Players can switch with number keys (1-8)
   - Switching takes 0.3 seconds

### Testing Weapons

1. Compile code
2. In test level, assign different weapons to player
3. Verify fire rate, damage, and reload times are correct
4. Test weapon switching

---

## Part 2: HUD System (UI)

### HUD Components Created

The HUD system consists of:

- **FPSArenaHUD.h/cpp** - C++ backend handling all HUD logic
- **Widget Blueprint** - Visual layout (created in editor)

### HUD Features

#### 1. Health & Armor Display
- Health bar (color-coded: green → yellow → red)
- Health text display (e.g., "85 / 100")
- Armor bar (blue color)
- Armor value text

#### 2. Ammo Counter
- Current ammo in magazine (red if empty)
- Reserve ammo in inventory
- Reload indicator when reloading
- Color changes based on ammo availability

#### 3. Weapon Display
- Current weapon name
- Shows "[ADS]" indicator when aiming

#### 4. Crosshair
- Dynamic crosshair that expands when shooting
- Turns green when aiming
- Scales based on weapon spread

#### 5. Score & Statistics
- Kill counter
- Total score
- Time survived (MM:SS format)
- Current wave
- Active bots count

#### 6. Status Messages
- Shows temporary messages (reload, etc.)
- Auto-hide after duration

### Creating the HUD Widget in Editor

#### Step 1: Create Widget Blueprint

1. **Content Browser** → **New** → **Widget Blueprint**
2. Name it: `WBP_GameHUD` (or similar)
3. Select parent: **User Widget**
4. Click **Create**

#### Step 2: Set Up Canvas Panel

In the widget designer:
1. The root will be a **Canvas Panel** (auto-created)
2. This holds all HUD elements

#### Step 3: Add Health Section (Top Left)

1. **Hierarchy** → Right-click Canvas → **Add Child** → **Vertical Box**
   - Name: `HealthPanel`
   - Position: Anchor at **Top-Left** with offset (20, 20)
   - Size: 300 x 80

2. Inside HealthPanel, add:
   - **Text Block** (Label)
     - Name: `HealthLabel`
     - Text: "Health"
     - Font Size: 16
   
   - **Progress Bar**
     - Name: `HealthBar`
     - Size: 250 x 20
     - Fill Color: Green (0, 1, 0)
   
   - **Text Block** (Value)
     - Name: `HealthText`
     - Text: "100 / 100"
     - Font Size: 14

3. Below health, add armor similarly:
   - Label: "Armor"
   - Progress Bar: `ArmorBar`
   - Value Text: `ArmorText`

#### Step 4: Add Ammo Section (Bottom Left)

1. **Canvas** → Add **Vertical Box**
   - Name: `AmmoPanel`
   - Anchor: **Bottom-Left** with offset (20, -100)
   - Size: 300 x 100

2. Inside AmmoPanel:
   - **Text Block**
     - Name: `WeaponNameText`
     - Text: "Rifle"
     - Font Size: 18
     - Color: White

   - **Horizontal Box** (for ammo display)
     - Text Block: `CurrentAmmoText` → "30" (font 24, red/yellow/white)
     - Text Block: " / "
     - Text Block: `ReserveAmmoText` → "90" (font 18)

   - **Text Block**
     - Name: `ReloadText`
     - Text: "RELOADING..."
     - Visibility: Hidden (initially)
     - Color: Yellow

#### Step 5: Add Score Section (Top Right)

1. **Canvas** → Add **Vertical Box**
   - Name: `ScorePanel`
   - Anchor: **Top-Right** with offset (-250, 20)
   - Size: 240 x 120

2. Inside ScorePanel (right-aligned text):
   - **Text Block**: `KillsText` → "Kills: 0"
   - **Text Block**: `ScoreText` → "Score: 0"
   - **Text Block**: `TimeText` → "Time: 00:00"
   - **Text Block**: `WaveText` → "Wave: 1"
   - **Text Block**: `BotsText` → "Bots: 3"

#### Step 6: Add Crosshair (Center)

1. **Canvas** → Add **Image**
   - Name: `CrosshairImage`
   - Anchor: **Center**
   - Position: (0, 0) - center of screen
   - Size: 64 x 64
   - Image: Use a crosshair texture (or create simple one)
   - Color: White

2. Optional: Create a simple crosshair texture:
   - Use a texture with a crosshair pattern
   - Or use UMG's built-in simple designs

#### Step 7: Add Status Message (Center Top)

1. **Canvas** → Add **Text Block**
   - Name: `StatusMessageText`
   - Anchor: **Top-Center**
   - Position: (0, 100)
   - Text: "" (empty initially)
   - Font Size: 20
   - Visibility: Hidden (initially)

### Step 8: Compile Widget

1. Click **Compile** button (bottom right)
2. Click **Save**

### Setting Up HUD in Player Character

1. **Open your Player Character Blueprint** (or create one if using C++)
2. In **Event BeginPlay**:
   - **Create Widget** (Class: WBP_GameHUD)
   - **Add to Viewport**
   - **Set Input Mode Game and UI** (so UI doesn't block input)

3. Verify HUD is in viewport (should appear on screen when game runs)

### Widget Binding (Important!)

The HUD C++ code uses **BindWidget** meta property. This means:

- **BindWidget elements** are automatically found by name from the designer
- Element must have **exact matching name** in Blueprint
- Example: C++ property `UProgressBar* HealthBar` → must be named `HealthBar` in designer

**Key Names to Match:**
```
HealthBar, HealthText
ArmorBar, ArmorText
CurrentAmmoText, ReserveAmmoText
WeaponNameText
KillsText, ScoreText, TimeText, WaveText, BotsText
CrosshairImage
ReloadText, StatusMessageText
```

### Testing the HUD

1. Compile C++ code
2. Create widget blueprint (WBP_GameHUD)
3. Set up player character to create HUD
4. Press **Play**
5. You should see:
   - Health bar updating as you take damage
   - Ammo counter changing as you fire
   - Score updating as you kill bots
   - Crosshair in center of screen
   - Wave counter showing current wave

### Customizing HUD Appearance

**Colors:**
- Change in **Designer** → Select widget → Details → Color and Opacity

**Fonts:**
- Select text widget → Details → Font → Choose different size/style

**Positioning:**
- Use **Anchor** to position relative to screen edges
- Use **Offset** for fine-tuning

**Visibility:**
- Toggle visibility with **Visibility** property
- In code: `Widget->SetVisibility(ESlateVisibility::Visible/Hidden/Collapsed)`

### Advanced: Using Data Tables for Weapon Config

To make weapon configs editable in editor without recompiling:

1. **Content Browser** → **New** → **Data Table**
2. Select **Row Structure**: `FWeaponConfig`
3. In the data table, add rows for each weapon type
4. Modify weapon stats directly in editor

Then update WeaponConfig.cpp to load from data table:
```cpp
if (WeaponConfigTable)
{
    FWeaponConfig* ConfigRow = WeaponConfigTable->FindRow<FWeaponConfig>(*WeaponName, TEXT("GetWeaponConfig"));
    if (ConfigRow)
    {
        return *ConfigRow;
    }
}
```

---

## Troubleshooting

### HUD Not Appearing
- [ ] Widget blueprint created with correct name (WBP_GameHUD)
- [ ] Player character creating widget in BeginPlay
- [ ] Added to viewport with correct Z-order
- [ ] Check console for errors

### Widget Elements Blank/Not Updating
- [ ] Check C++ property names match blueprint widget names exactly
- [ ] Verify widgets are not hidden (Visibility: Visible)
- [ ] Check that Update functions are being called
- [ ] Add debug logs in Update functions to verify they're running

### Crosshair Not Scaling
- [ ] Ensure CrosshairImage widget exists and is named correctly
- [ ] Check if UpdateCrosshair() is being called
- [ ] Verify weapon's GetCurrentSpread() returns valid values

### Weapon Stats Not Applied
- [ ] Compile C++ code before testing
- [ ] Check that ApplyWeaponConfig() is called when weapon spawns
- [ ] Verify weapon type enum value is set correctly

---

## Next Steps (Week 6+)

1. **Health/Damage System Polish**
   - Headshot detection
   - Damage direction indicators
   - Death/respawn system

2. **More Visual Polish**
   - Weapon fire effects
   - Damage feedback (screen shake, color flash)
   - Kill notifications

3. **Sound System**
   - Weapon firing sounds
   - Reload sounds
   - Hit/kill sounds
   - Background music

4. **Menu System**
   - Main menu
   - Pause menu
   - Settings

---

**Total Implementation:**
- Weapon Config: ~300 lines
- HUD System: ~400 lines
- Total: ~700 lines C++ code
- Files: 4 new files (2 weapon config + 2 HUD)

**Status:** ✅ Week 5 Implementation Complete - Ready for Testing!
