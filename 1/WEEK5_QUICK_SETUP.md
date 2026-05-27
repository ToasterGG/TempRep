# Week 5 Quick Setup Guide

## What's New

You now have:
✅ **8 Weapon Types** - Rifle, Shotgun, SMG, Sniper, Pistol, Rocket, Plasma, Minigun  
✅ **HUD System** - Health bar, ammo counter, crosshair, score display  
✅ **Weapon Configuration System** - Easy tweaking of weapon stats  
✅ **Dynamic Crosshair** - Expands when firing, scales with weapon spread  

## Quick Start (15 minutes)

### Step 1: Compile Code
1. Open Visual Studio
2. **Rebuild Solution** (should compile without errors)
3. Or use **Compile** button in Unreal Editor

### Step 2: Create HUD Widget Blueprint

1. **Content Browser** → **New** → **Widget Blueprint**
2. Name it: `WBP_GameHUD`
3. Parent Class: **User Widget**
4. Click **Create**

5. **Double-click** WBP_GameHUD to open Designer

### Step 3: Add Health Section (Top-Left)

1. **Hierarchy** → **Canvas Panel** → Right-click → **Add Child** → **Vertical Box**
   - Name: `HealthPanel`
   - Anchor: **Top-Left**
   - Position: X=20, Y=20
   - Size: 300 x 80

2. In HealthPanel, add:
   - **Text Block**
     - Name: Leave blank (just for label)
     - Text: "HEALTH"
     - Font Size: 16
   - **Progress Bar**
     - Name: `HealthBar` (IMPORTANT - must match C++ name exactly!)
     - Size: 250 x 20
   - **Text Block**
     - Name: `HealthText`
     - Text: "100 / 100"
     - Font Size: 14

3. Add Armor section same way:
   - **Text Block**: "ARMOR"
   - **Progress Bar**: `ArmorBar`
   - **Text Block**: `ArmorText` with "50"

### Step 4: Add Ammo Section (Bottom-Left)

1. **Canvas** → Add **Vertical Box**
   - Name: `AmmoPanel`
   - Anchor: **Bottom-Left**
   - Offset: X=20, Y=-100
   - Size: 300 x 100

2. In AmmoPanel:
   - **Text Block**: `WeaponNameText` → "Rifle"
     - Font Size: 18
   - **Text Block**: `CurrentAmmoText` → "30"
     - Font Size: 24
   - **Text Block**: (just for spacing) → " / "
   - **Text Block**: `ReserveAmmoText` → "90"
     - Font Size: 18
   - **Text Block**: `ReloadText` → "RELOADING..."
     - Visibility: Hidden
     - Color: Yellow

### Step 5: Add Score Section (Top-Right)

1. **Canvas** → Add **Vertical Box**
   - Anchor: **Top-Right**
   - Offset: X=-250, Y=20
   - Size: 240 x 120

2. Add Text Blocks (right-aligned):
   - `KillsText` → "Kills: 0"
   - `ScoreText` → "Score: 0"
   - `TimeText` → "Time: 00:00"
   - `WaveText` → "Wave: 1"
   - `BotsText` → "Bots: 3"

### Step 6: Add Crosshair (Center)

1. **Canvas** → Add **Image**
   - Name: `CrosshairImage`
   - Anchor: **Center**
   - Size: 64 x 64
   - Image: (Use a crosshair texture, or leave blank for now)

2. Optional: Create simple crosshair
   - Can use a "+", "X", or circle shape
   - Or import a crosshair texture

### Step 7: Add Status Message (Center Top)

1. **Canvas** → Add **Text Block**
   - Name: `StatusMessageText`
   - Anchor: **Top-Center**
   - Offset Y: 100
   - Font Size: 20
   - Visibility: **Hidden** (initially)

### Step 8: Compile & Save

1. Click **Compile** (bottom right)
2. Click **Save**

## Critical: Widget Names MUST Match!

Your C++ code looks for widgets by these exact names. **If names don't match, widgets won't update:**

| C++ Property | Widget Name (in Designer) |
|-------------|--------------------------|
| HealthBar | `HealthBar` |
| HealthText | `HealthText` |
| ArmorBar | `ArmorBar` |
| ArmorText | `ArmorText` |
| CurrentAmmoText | `CurrentAmmoText` |
| ReserveAmmoText | `ReserveAmmoText` |
| WeaponNameText | `WeaponNameText` |
| KillsText | `KillsText` |
| ScoreText | `ScoreText` |
| TimeText | `TimeText` |
| WaveText | `WaveText` |
| BotsText | `BotsText` |
| CrosshairImage | `CrosshairImage` |
| ReloadText | `ReloadText` |
| StatusMessageText | `StatusMessageText` |

## Integrate HUD into Player Character

### Option A: C++ (If using C++ player character)

In Player Character's `BeginPlay()`:
```cpp
void AFPSArenaPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();
    
    // ... other setup ...
    
    // Create and add HUD
    if (HUDWidgetClass)
    {
        UFPSArenaHUD* HUD = CreateWidget<UFPSArenaHUD>(GetWorld(), HUDWidgetClass);
        if (HUD)
        {
            HUD->AddToViewport(0);  // Z-order 0 (bottom)
            UGameplayStatics::GetPlayerController(GetWorld(), 0)->bShowMouseCursor = false;
        }
    }
}
```

### Option B: Blueprint (If using Blueprint player character)

1. Open Player Character Blueprint
2. **Event BeginPlay**
3. Add **Create Widget** node
   - Class: WBP_GameHUD
4. Connect to **Add to Viewport**
   - ZOrder: 0

## Test It!

1. **Play** the game (Alt+P)
2. You should see:
   - Health bar at top-left (green)
   - Ammo counter at bottom-left ("30 / 90")
   - Crosshair in center (white "+")
   - Score at top-right ("Kills: 0")
   - Weapon name ("Rifle")

3. Fire weapon:
   - Ammo should decrease
   - Crosshair should scale larger
   - Reload indicator should appear when empty

4. Take damage:
   - Health bar should decrease
   - Color should change (yellow, then red)

## Testing Checklist

- [ ] HUD appears on screen
- [ ] Health bar shows (green)
- [ ] Ammo counter decreases when firing
- [ ] Weapon name displays correctly
- [ ] Crosshair visible in center
- [ ] Kill counter increments when bot dies
- [ ] Score increases
- [ ] Time counter runs
- [ ] Wave number displays
- [ ] Bot count shows active enemies
- [ ] No console errors

## Weapon Testing

Weapons are now configured. To test:

1. Fire different weapons
2. Verify damage differences:
   - Pistol (15 dmg) - weak
   - Rifle (25 dmg) - balanced
   - Shotgun (50 dmg) - strong
   - Sniper (80 dmg) - very strong

3. Check fire rates:
   - SMG fires fastest (20 fps)
   - Minigun (25 fps) fastest overall
   - Sniper slowest (1.5 fps)

4. Test magazine sizes:
   - Pistol: 15
   - Rifle: 30
   - Shotgun: 8
   - SMG: 35
   - Minigun: 200 (huge!)

## Common Issues

### HUD Not Appearing
- [ ] Widget blueprint compiled successfully
- [ ] Player character creates widget on BeginPlay
- [ ] Added to viewport
- Check console: Window → Developer Tools → Output Log

### Widgets Not Updating
- [ ] Widget name exactly matches C++ property
  - Case sensitive! `HealthBar` not `healthbar`
- [ ] Widget is visible (not hidden)
- [ ] Verify C++ code compiled

### Crosshair Missing
- [ ] CrosshairImage widget created and named correctly
- [ ] Image texture assigned (or blank is OK for now)
- [ ] Not hidden (Visibility: Visible)

### Ammo Counter Wrong
- [ ] Verify current weapon is assigned
- [ ] Check weapon's CurrentAmmo and ReserveAmmo properties
- [ ] Make sure not reloading when checking

## Next: Week 6

After confirming everything works:
1. Fine-tune weapon balance (damage vs health)
2. Add visual effects (muzzle flash, hit effects)
3. Add sound effects
4. Create pause menu
5. Add main menu

---

**Estimated Setup Time:** 15-20 minutes  
**Estimated Testing Time:** 10-15 minutes  
**Total Time to Playable HUD:** ~30 minutes  

Ready to test? Follow steps 1-8 above and you'll have a working HUD! 🎮
