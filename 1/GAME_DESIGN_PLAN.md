# 3D FPS Arena Shooter - Development Plan

## Project Overview
A competitive 3D first-person shooter set in a dynamic arena environment where the player fights multiple bot types with unique AI behaviors, weapons, and loot drops. The arena features climbable obstacles that create vertical gameplay dynamics.

---

## 1. Core Game Systems

### 1.1 Game Loop
- **Frame Rate**: 60+ FPS target
- **Input System**: Keyboard/mouse controls (WASD movement, mouse look)
- **Physics**: Continuous collision detection, gravity-based movement
- **Tick Rate**: Separate physics tick from render frame (optional for network-ready architecture)

### 1.2 Core Mechanics
- **Combat**: Hit detection, damage calculation, knockback
- **Movement**: Sprint, slide, jump, wall climb
- **Inventory**: Weapon switching, ammo management, item pickup
- **Health System**: Player health, bot health, damage mitigation (armor)

---

## 2. Bot System

### 2.1 Bot Types (Suggested)

#### Type 1: Scout
- **Health**: 60 HP
- **Speed**: Very Fast (multiplier: 1.3x)
- **Weapons**: Dual pistols or SMG
- **Behavior**: Aggressive, kiting (maintains distance), uses obstacles for cover
- **Drops**: Ammo (common), Health potions (uncommon), Speed boost (rare)
- **AI Traits**: Dodge-heavy, prefers range

#### Type 2: Soldier
- **Health**: 100 HP
- **Speed**: Normal (1.0x)
- **Weapons**: Rifle, shotgun
- **Behavior**: Balanced offense/defense, holds ground
- **Drops**: Rifle ammo (common), Medkits (common), Weapon upgrade (rare)
- **AI Traits**: Steady aim, reactive cover usage

#### Type 3: Tank
- **Health**: 200 HP
- **Speed**: Slow (0.7x)
- **Weapons**: Heavy machine gun, minigun
- **Behavior**: Defensive, suppressive fire, slow positioning
- **Drops**: Heavy ammo (common), Armor plates (uncommon), Shield generator (rare)
- **AI Traits**: Slow movement but high damage output, blocks paths

#### Type 4: Assassin
- **Health**: 50 HP
- **Speed**: Fast (1.2x)
- **Weapons**: Sniper rifle, silenced pistol
- **Behavior**: Stealth positioning, high-risk, hit-and-run attacks
- **Drops**: Rare ammo, Cloaking device (rare), Precision damage boost (epic)
- **AI Traits**: Prefers high ground, punishes stationary targets

#### Type 5: Engineer
- **Health**: 80 HP
- **Speed**: Slow (0.8x)
- **Weapons**: Plasma gun, railgun
- **Behavior**: Sets traps/turrets, area denial
- **Drops**: Energy cells (common), Turret parts (uncommon), Tech upgrades (rare)
- **AI Traits**: Defensive positioning, uses environmental traps

### 2.2 Bot AI Architecture
```
Decision Tree:
├── Perception (See player? Hear sounds?)
├── Goal Selection (Attack/Defend/Reposition)
├── Path Planning (Navigate to goal, use obstacles)
├── Combat Decision (Attack/Reload/Heal/Retreat)
└── Animation & Movement
```

**Key AI Features:**
- Line-of-sight detection with perception range (varies by bot type)
- Pathfinding using A* or similar (account for climbable obstacles)
- Behavior State Machine: Idle → Alerted → Attacking → Fleeing → Dead
- Difficulty modulation: Bot accuracy, reaction time, aggressiveness scales with difficulty

---

## 3. Weapon System

### 3.1 Weapon Categories

#### Pistols
- Fast fire rate, low damage per shot
- Good for precise targets
- Unlimited ammo (or very cheap)

#### Rifles
- Medium fire rate, medium damage
- Accurate at range
- Moderate ammo consumption

#### Shotguns
- Slow fire rate, high damage per shot
- Close range only
- High ammo consumption

#### SMG/Submachine Guns
- Very fast fire rate, low-medium damage
- Medium range
- High ammo consumption

#### Sniper Rifles
- Slow fire rate, very high damage
- Long range, requires precision
- Rare ammo

#### Special Weapons
- **Rocket Launcher**: Area damage, slow fire rate
- **Plasma Gun**: Explosive projectiles, energy ammo
- **Railgun**: Pierces targets, high energy cost
- **Minigun**: Spin-up time, sustained damage, heavy ammo

### 3.2 Weapon Properties
- Damage per shot
- Fire rate (shots per second)
- Magazine size
- Reload time
- Weapon spread/accuracy
- Damage falloff at range
- Special effects (explosive, electric, etc.)

### 3.3 Weapon Modifications (Optional)
- Scopes/sights
- Extended magazines
- Silencers
- Damage amplifiers

---

## 4. Loot & Drops System

### 4.1 Drop Categories

#### Ammunition
- Weapon-specific ammo types
- Restore portion of magazine
- Different rarity levels

#### Health Items
- Small health packs (+25 HP)
- Medium medkits (+50 HP)
- Large medical supplies (+100 HP)
- Healing over time effects

#### Armor/Defense
- Armor plates (+50 armor)
- Shield generators (temporary shield)
- Damage reduction multiplier boost

#### Consumable Powerups
- **Speed Boost**: +30% movement speed for 10s
- **Damage Boost**: +50% damage for 10s
- **Invulnerability**: Temporary god mode (5s)
- **Vision Enhancement**: See through walls briefly

#### Rare Equipment
- Better weapons
- Ammo regeneration devices
- Drones/turrets to assist player

### 4.2 Drop Mechanics
- **Drop Probability**: Each bot type has a drop table
- **Rarity Tiers**: Common → Uncommon → Rare → Epic → Legendary
- **Drop Location**: Items appear at bot death location with physics
- **Pickup Radius**: Player must be within range to auto-pickup
- **Timer**: Items disappear after 30 seconds if not picked up

### 4.3 Rarity Distribution (Example)
| Rarity | Probability | Example |
|--------|-------------|---------|
| Common | 60% | Ammo, small health |
| Uncommon | 25% | Medium health, armor |
| Rare | 10% | Weapon upgrade, special ammo |
| Epic | 4% | Powerful equipment |
| Legendary | 1% | Unique items |

---

## 5. Arena Design

### 5.1 Core Features
- **Size**: Medium arena (200m x 200m x 100m high)
- **Theme**: Industrial/sci-fi complex with multiple levels
- **Respawn Points**: Multiple locations for bots and player
- **Visual Design**: Clear sightlines mixed with cover opportunities

### 5.2 Obstacle Types

#### Climbable Surfaces
- **Vertical Walls**: 3-4m tall, climbable sections
- **Ladders**: Traditional ladder climbs (slower but reliable)
- **Ledges/Handholds**: Parkour-style progression
- **Vines/Ropes**: Dynamic, swinging movement
- **Angled Surfaces**: Climbable at 45° angles

#### Non-Climbable Obstacles
- **Crates/Boxes**: Cover and movement blockers
- **Walls**: Hard cover
- **Pillars**: Mid-range cover
- **Vehicles**: Wrecked vehicles as environmental elements

#### Hazards
- **Lava/Acid Pits**: Instant kill zones with glowing indicators
- **Electric Fields**: Damage over time, pushback
- **Falling Objects**: Environmental damage
- **Moving Platforms**: Timing-based challenges

### 5.3 Level Design Zones
1. **Central Arena**: Open space, medium difficulty
2. **Industrial Complex**: Narrow corridors, high walls
3. **Upper Platforms**: Sniper-friendly, requires climbing
4. **Underground Tunnels**: Close-quarters combat
5. **Crater/Pit**: Risk/reward high-value loot area

---

## 6. Player Mechanics

### 6.1 Movement
- **Walk**: Base speed (5 m/s)
- **Sprint**: +100% speed for 5s, drain stamina
- **Jump**: Standard jump with direction control
- **Crouch**: Reduced profile, slower speed
- **Climbing**: 
  - Automatic when approaching climbable surface
  - Can climb up/down/across
  - Climbing drains stamina
  - Falls cause damage based on height

### 6.2 Combat Mechanics
- **Aiming**: Precise crosshair system
- **Hip Fire**: Larger spread, faster fire
- **ADS** (Aim Down Sights): Reduced spread, slower handling
- **Reload**: Time-based reload with animation
- **Ammo Management**: Limited ammo per weapon, must manage resources

### 6.3 Health & Damage
- **Max Health**: 100 HP
- **Armor**: Absorbs 50% of incoming damage (up to cap)
- **Shields**: Regenerable protection layer (if equipped)
- **Damage Falloff**: Damage decreases with distance for some weapons
- **Headshots**: Deal 1.5-2x damage multiplier

### 6.4 Stamina System
- **Max Stamina**: 100
- **Sprint Cost**: 20/second
- **Climb Cost**: 10/second
- **Regeneration**: 30/second when not using

---

## 7. Game Modes

### 7.1 Arena Survival (Primary Mode)
- Player vs N bots spawning in waves
- Survive as long as possible
- Each wave increases bot count and difficulty
- Score based on kills, time survived, accuracy

### 7.2 Death Match Arena (Alternative)
- Player + 2-3 friendly bots vs enemy bot team
- First to X kills wins
- Loot is shared/competitive

### 7.3 Time Attack
- Defeat all bots in arena as fast as possible
- Leaderboard based on completion time

### 7.4 Endless Waves
- Bots spawn indefinitely
- Difficulty escalates continuously
- Classic high-score mode

---

## 8. Technical Architecture

### 8.1 Engine & Framework
- **Recommended**: Unity or Unreal Engine 5
- **Physics**: Built-in physics engine with custom climbing system
- **Networking** (Optional for future): Dedicated server or P2P multiplayer

### 8.2 Core Systems to Build

#### Input System
- Action mapping (movement, shoot, reload, climb, etc.)
- Controller support

#### Physics & Movement
- Character controller with climbing state
- Slope detection and slide mechanics
- Damage-based knockback

#### Weapon System
- Weapon manager with equip/unequip
- Projectile/hitscan firing
- Ammo tracking and reload

#### AI System
- Bot spawner and manager
- Behavior tree or state machine
- Pathfinding with obstacle awareness
- Perception and targeting

#### UI System
- HUD (health, ammo, compass/minimap)
- Inventory/weapon display
- Score and wave counter
- Death screen and respawn timer

#### Audio System
- Weapon fire sounds (with distance falloff)
- Impact sounds
- Bot communication/dialogue
- Ambient arena sounds
- Music tracks (combat, victory, defeat)

#### Particle & Effects
- Weapon muzzle flashes
- Impact effects (bullet holes, explosions)
- Blood/death effects
- Climbing dust

### 8.3 Data Structures

#### Bot Type Configuration
```
class BotType {
    name: string
    healthMax: int
    speedMultiplier: float
    weapons: Weapon[]
    aiPersonality: AIPersonality
    dropTable: LootDrop[]
    model: 3DModel
}
```

#### Weapon Configuration
```
class Weapon {
    name: string
    damage: float
    fireRate: float
    magazineSize: int
    reloadTime: float
    ammoType: string
    spread: float
    range: float
}
```

#### Loot Drop Configuration
```
class LootDrop {
    itemType: ItemType
    rarity: Rarity
    probability: float
    quantity: int
}
```

---

## 9. Development Phases

### Phase 1: Foundation (Weeks 1-3)
- [ ] Set up project and basic scene
- [ ] Implement player controller with movement
- [ ] Basic climbing mechanic
- [ ] Simple bot spawner with placeholder AI
- [ ] Weapon and firing system (hitscan)

### Phase 2: Core Systems (Weeks 4-6)
- [ ] Multiple bot types with distinct properties
- [ ] Advanced AI with decision trees
- [ ] Full weapon variety and ammo system
- [ ] Loot drop system with UI pickup
- [ ] Player health, armor, and damage system

### Phase 3: Polish & Balance (Weeks 7-9)
- [ ] Arena level design with multiple zones
- [ ] Obstacle variety (climbable surfaces, hazards)
- [ ] Sound design and music
- [ ] Particle effects and visual polish
- [ ] Game balance and difficulty tuning

### Phase 4: Features & Content (Weeks 10+)
- [ ] Multiple game modes
- [ ] Difficulty settings
- [ ] Leaderboards and scoring
- [ ] Advanced AI behaviors
- [ ] Cosmetics and customization

---

## 10. Performance Targets

- **Frame Rate**: 60 FPS minimum (120 FPS target)
- **Bot Limit**: 20+ simultaneous bots
- **Draw Calls**: Optimized through instancing and culling
- **Memory**: <2GB for comfortable play
- **Load Time**: <10 seconds to start arena

---

## 11. Art & Audio Direction

### 11.1 Visual Style
- Semi-realistic sci-fi aesthetic
- Bold color coding for bot types and rarity
- Clear visual feedback for all actions
- Neon/industrial arena lighting

### 11.2 Audio Design
- Distinct weapon sounds (signature audio per weapon)
- Bot callouts and dialogue
- Environmental audio (humming generators, wind)
- Dynamic music that intensifies during combat

---

## 12. Balancing Guidelines

### 12.1 Bot Difficulty Scaling
- **Easy**: 60% bot accuracy, slower reaction time
- **Normal**: 80% bot accuracy, average reaction time
- **Hard**: 95% bot accuracy, instant reactions
- **Nightmare**: 100% accuracy, predictive aiming, aggressive tactics

### 12.2 Loot Distribution Balance
- Ensure power-ups don't trivialize gameplay
- Rare items should feel earned
- Common drops sustain long-term play
- Balance between weapon and consumable drops

### 12.3 Map Control
- No single zone dominates
- Multiple viable paths between areas
- Climbing routes reward exploration
- Hazard zones punish carelessness

---

## 13. Future Expansion Ideas

- **Multiplayer PvP**: Player vs Player arenas
- **Campaign Mode**: Story-driven missions
- **Bot Customization**: Cosmetic skins for bots
- **Weapon Crafting**: Combine drops to create custom weapons
- **Weekly Challenges**: Limited-time game mode variations
- **Leaderboards**: Global and friend-based rankings
- **Mod Support**: Custom maps and bot types

---

## 14. Success Metrics

- Player can spawn and survive for 5+ minutes
- Bot AI feels challenging but fair
- Loot drops feel rewarding and impact gameplay
- Arena feels dynamic and replayable
- Game runs at stable 60 FPS with 20+ bots

