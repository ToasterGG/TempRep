# 3D FPS Arena Shooter - Technical Architecture

## Project Structure

```
FPS_Arena_Shooter/
├── Assets/
│   ├── Models/
│   │   ├── Player/
│   │   ├── Bots/
│   │   │   ├── Scout/
│   │   │   ├── Soldier/
│   │   │   ├── Tank/
│   │   │   ├── Assassin/
│   │   │   └── Engineer/
│   │   ├── Weapons/
│   │   ├── Environment/
│   │   └── Props/
│   ├── Materials/
│   ├── Animations/
│   ├── Audio/
│   │   ├── Weapons/
│   │   ├── Ambient/
│   │   └── Music/
│   ├── UI/
│   │   └── Sprites/
│   └── Prefabs/
│       ├── Bots/
│       ├── Weapons/
│       ├── Items/
│       └── Environment/
├── Scripts/
│   ├── Player/
│   │   ├── PlayerController.cs
│   │   ├── PlayerMovement.cs
│   │   ├── PlayerCombat.cs
│   │   ├── ClimbingSystem.cs
│   │   └── InventoryManager.cs
│   ├── Bot/
│   │   ├── BotController.cs
│   │   ├── BotAI.cs
│   │   ├── BotPerception.cs
│   │   ├── BotMovement.cs
│   │   └── BotFactory.cs
│   ├── Weapon/
│   │   ├── Weapon.cs
│   │   ├── ProjectileWeapon.cs
│   │   ├── HitscanWeapon.cs
│   │   ├── Ammo.cs
│   │   └── WeaponManager.cs
│   ├── Combat/
│   │   ├── DamageSystem.cs
│   │   ├── HealthComponent.cs
│   │   ├── ArmorSystem.cs
│   │   └── HitDetection.cs
│   ├── Loot/
│   │   ├── LootItem.cs
│   │   ├── LootDropper.cs
│   │   ├── LootTable.cs
│   │   └── ItemPickup.cs
│   ├── Arena/
│   │   ├── ArenaManager.cs
│   │   ├── WaveManager.cs
│   │   ├── ArenaSpawner.cs
│   │   └── ObstacleManager.cs
│   ├── UI/
│   │   ├── HUDManager.cs
│   │   ├── HealthBar.cs
│   │   ├── AmmoDisplay.cs
│   │   ├── ScoreUI.cs
│   │   └── MenuManager.cs
│   ├── Core/
│   │   ├── GameManager.cs
│   │   ├── InputManager.cs
│   │   ├── AudioManager.cs
│   │   └── GameConfig.cs
│   └── Utilities/
│       ├── ObjectPool.cs
│       ├── EventSystem.cs
│       ├── Pathfinding.cs
│       └── MathHelpers.cs
├── Scenes/
│   ├── MainMenu.unity
│   ├── Arena.unity
│   └── LoadingScreen.unity
├── Resources/
│   ├── Configs/
│   │   ├── BotTypes.json
│   │   ├── Weapons.json
│   │   ├── LootTables.json
│   │   └── GameSettings.json
│   └── Localization/
└── README.md
```

---

## Core Systems Design

### 1. Player System

#### PlayerController (Main Orchestrator)
- Handles input delegation
- Manages state (alive, dead, respawning)
- Coordinates between subsystems

```
Components:
- PlayerMovement: Handles locomotion
- PlayerCombat: Handles weapon firing
- ClimbingSystem: Handles vertical movement
- InventoryManager: Handles inventory state
- HealthComponent: Tracks health/armor
```

#### PlayerMovement
```
Input: WASD, Space (jump), Ctrl (crouch)
Output: Position, Velocity, Animation state

Key Functions:
- Move(direction, speed)
- Jump()
- Sprint(duration)
- Crouch(active)
- ApplyGravity()
- CheckGround()
- HandleSliding()
```

#### ClimbingSystem
```
Detection: Raycast for climbable surfaces
States: Grounded, Climbing, Falling

Key Functions:
- TryStartClimb(surface)
- UpdateClimbPosition(input)
- ReleaseClimb()
- StaminaCost: 10/sec
- MaxClimbSpeed: 3 m/s
```

#### PlayerCombat
```
Manages:
- Current weapon
- Firing
- Reloading
- Aiming

Key Functions:
- FireWeapon()
- ReloadWeapon()
- SwitchWeapon(index)
- TakeAim()
- StopAim()
```

#### InventoryManager
```
Tracks:
- Equipped weapon
- Weapon list
- Ammo count per weapon
- Consumable items
- Equipment (armor, shields)

Key Functions:
- AddItem(item)
- UseItem(item)
- EquipWeapon(weapon)
- GetAmmoCount(weaponType)
```

---

### 2. Bot System

#### BotController (Bot Orchestrator)
- Spawns and manages bots
- Routes commands to bot AI
- Handles bot death and cleanup

#### BotFactory
```
Creates bot instances from BotType configs
Returns: Fully initialized bot prefab with:
- Model and animations
- Weapon loadout
- AI behavior tree
- Drop table
- Health/armor values
```

#### BotAI (Behavior Tree)
```
Root Decision Tree:
├── IsDead → Cleanup
├── IsAlerted
│   ├── CanSeePlayer
│   │   ├── InRange → Attack()
│   │   ├── CanReach → Approach()
│   │   └── Else → Strafe()
│   ├── CanHearPlayer → SearchForPlayer()
│   └── Timeout → ReturnToIdle()
├── IsHealthLow → Retreat() or Heal()
├── IsReloading → WaitForReload()
└── Idle → Patrol()

State Machine:
Idle ↔ Alerted ↔ Attacking ↔ Fleeing → Dead
```

#### BotPerception
```
Tracks:
- Sight range (varies by bot type)
- Hearing range
- Last known player position
- Can see player (raycast check)

Key Functions:
- DetectPlayer(): bool
- GetPlayerDistance(): float
- HasLineOfSight(): bool
- HeardSound(location): void
```

#### BotMovement
```
Handles:
- Pathfinding to targets
- Navigation around obstacles
- Climbing (ability varies by bot type)
- Strafing during combat
- Knockback from damage

Key Functions:
- MoveTo(target)
- Strafe(direction)
- TryClimb(target)
- ApplyKnockback(force)
- GetAvoidanceVector()
```

---

### 3. Weapon System

#### Weapon (Base Class)
```
Properties:
- name: string
- damage: float
- fireRate: float (shots/sec)
- magazineSize: int
- reloadTime: float
- ammoType: string
- spread: float (degrees)
- range: float (max distance)
- currentAmmo: int

Methods:
- Fire(origin, direction): bool
- Reload(): void
- IsReadyToFire(): bool
- GetAmmoType(): string
```

#### ProjectileWeapon (Extends Weapon)
```
Additional Properties:
- projectilePrefab: GameObject
- projectileSpeed: float
- isExplosive: bool
- explosionRadius: float (if explosive)

Methods:
- CreateProjectile(origin, direction)
- HandleImpact(hit)
```

#### HitscanWeapon (Extends Weapon)
```
Fires instantly using raycasts
Checks:
- Raycast for hit
- Apply damage
- Visual effects
- Knockback to target
```

#### WeaponManager (Per Entity)
```
Manages:
- Current weapon slot
- All equipped weapons
- Ammo reserves per weapon type
- Reload state

Key Functions:
- EquipWeapon(index)
- GetCurrentWeapon(): Weapon
- AddAmmo(type, count)
- CanFire(): bool
```

---

### 4. Combat System

#### DamageSystem
```
Processes damage:
1. Calculate base damage
2. Apply distance falloff
3. Check armor mitigation
4. Apply shields
5. Apply effects (bleeding, burn, etc.)
6. Apply knockback
7. Return final damage

Key Function:
- ApplyDamage(target, damage, source, hitType)
```

#### HealthComponent
```
Properties:
- maxHealth: float
- currentHealth: float
- armor: float
- shield: float

Methods:
- TakeDamage(amount)
- Heal(amount)
- AddArmor(amount)
- IsDead(): bool
- OnDeath(): void
```

#### HitDetection
```
Raycast from weapon
Check colliders on entities
Identify hit point
Send damage to HealthComponent
```

---

### 5. Loot System

#### LootItem
```
Properties:
- itemType: ItemType (Ammo, Health, Armor, Weapon, etc.)
- rarity: Rarity (Common, Uncommon, Rare, Epic, Legendary)
- quantity: int
- value: float
- uniqueProperty: string (optional)

Methods:
- GetPickupValue(): float
- Apply(player): void
```

#### LootTable
```
Configuration for each bot type
Array of items with:
- Item type
- Probability
- Rarity tier
- Quantity

Example:
[
  { itemType: Ammo, probability: 0.4, rarity: Common, quantity: 30 },
  { itemType: Health, probability: 0.3, rarity: Common, quantity: 25 },
  { itemType: Armor, probability: 0.2, rarity: Uncommon, quantity: 1 },
  { itemType: Weapon, probability: 0.1, rarity: Rare, quantity: 1 },
]
```

#### LootDropper
```
When bot dies:
1. Roll loot from drop table
2. Create loot item
3. Apply physics
4. Add to world
5. Set pickup radius
6. Set despawn timer

Key Functions:
- DropLoot(botType, position)
- GenerateLoot(lootTable): LootItem
- HandleTimeout()
```

#### ItemPickup
```
Detects player proximity
Auto-pickup when in range
Applies item effect
Removes from world
Plays pickup effects
```

---

### 6. Arena System

#### ArenaManager (Main Controller)
```
Manages:
- Spawn points
- Wave progression
- Difficulty scaling
- Score tracking
- Game state

Key Functions:
- StartGame()
- NextWave()
- SpawnBots(count, type)
- EndGame()
```

#### WaveManager
```
Defines waves:
- Bot count per type
- Difficulty multiplier
- Time between spawns
- Rewards for completion

Methods:
- GetWaveConfig(waveNumber): WaveConfig
- CalculateDifficulty(waveNumber): float
```

#### ArenaSpawner
```
Locations: Multiple predefined spawn points
Ensures: Bots don't spawn on top of player
Methods:
- GetSpawnPoint(): Vector3
- SpawnBot(type, position)
```

---

### 7. UI System

#### HUDManager
```
Overlay elements:
- Health bar
- Ammo counter
- Minimap/compass
- Kill count
- Wave counter
- Crosshair
- Damage indicators

Methods:
- UpdateHealth(current, max)
- UpdateAmmo(current, magazine)
- DisplayDamageIndicator(direction)
- ShowNotification(text)
```

#### ScoreUI
```
Tracks:
- Kills
- Deaths
- Accuracy
- Time survived
- Damage dealt
- Damage taken

Updates on:
- Bot kill
- Wave completion
- Game end
```

---

### 8. Core Game Systems

#### GameManager
```
Singleton responsible for:
- Game state (Menu, Playing, Paused, GameOver)
- Scene management
- Pause/Resume
- Settings application

States:
- MENU
- PLAYING
- PAUSED
- GAME_OVER
- WAVE_COMPLETE

Key Functions:
- SetGameState(state)
- PauseGame()
- ResumeGame()
- RestartArena()
```

#### InputManager
```
Centralizes all input
Supports:
- Keyboard/Mouse
- Controller (optional)
- Rebindable controls

Key Bindings:
- WASD: Movement
- Space: Jump
- Ctrl: Crouch
- Shift: Sprint
- Mouse Click: Fire
- R: Reload
- 1-9: Weapon select
- Tab: Inventory
```

#### AudioManager
```
Handles:
- Master volume
- Category mixing (SFX, Music, Ambient)
- Spatial audio for bots
- Distance attenuation
- Weapon fire sounds
- Footsteps

Key Functions:
- PlaySound(clip, position, volume)
- PlayMusic(track, loop)
- SetCategoryVolume(category, volume)
```

#### GameConfig
```
Centralizes all game parameters:
- Player movement speed
- Jump height
- Sprint duration
- Bot health values
- Weapon stats
- Loot tables
- Arena dimensions

Loads from:
- JSON config files
- In-game settings menu

Allows:
- Difficulty adjustment
- Balance tweaking
- Quick iteration
```

---

## System Interactions Diagram

```
INPUT (Keyboard/Controller)
    ↓
INPUT_MANAGER
    ├─→ PlayerController
    │       ├─→ PlayerMovement
    │       ├─→ PlayerCombat
    │       │       └─→ WeaponManager
    │       │           └─→ DamageSystem
    │       ├─→ ClimbingSystem
    │       └─→ InventoryManager
    │
    └─→ GameManager
            ├─→ ArenaManager
            │       ├─→ BotController
            │       │       ├─→ BotFactory
            │       │       ├─→ BotAI
            │       │       │   ├─→ BotPerception
            │       │       │   └─→ BotMovement
            │       │       └─→ LootDropper
            │       ├─→ WaveManager
            │       └─→ ArenaSpawner
            ├─→ AudioManager
            ├─→ HUDManager
            └─→ GameConfig

DAMAGE FLOW:
Weapon.Fire() → HitDetection → DamageSystem.ApplyDamage() → 
HealthComponent.TakeDamage() → OnDeath → LootDropper.DropLoot() → 
ItemPickup (player) → InventoryManager
```

---

## Configuration-Driven Design

All balance values stored in JSON configs for easy tweaking:

### BotTypes.json
```json
{
  "Scout": {
    "health": 60,
    "speedMultiplier": 1.3,
    "weapons": ["DualPistols", "SMG"],
    "accuracy": 0.75,
    "perceptionRange": 25,
    "dropTable": "scout_drops"
  },
  "Soldier": {
    "health": 100,
    "speedMultiplier": 1.0,
    "weapons": ["AssaultRifle", "Shotgun"],
    "accuracy": 0.85,
    "perceptionRange": 30,
    "dropTable": "soldier_drops"
  }
  // ... more bot types
}
```

### Weapons.json
```json
{
  "AssaultRifle": {
    "damage": 25,
    "fireRate": 10,
    "magazineSize": 30,
    "reloadTime": 2.0,
    "spread": 1.5,
    "range": 100,
    "ammoType": "RifleAmmo"
  }
  // ... more weapons
}
```

### LootTables.json
```json
{
  "scout_drops": [
    { "itemType": "Ammo", "rarity": "Common", "probability": 0.4 },
    { "itemType": "Health", "rarity": "Common", "probability": 0.3 }
    // ... more items
  ]
}
```

---

## Performance Optimization Strategies

1. **Object Pooling**
   - Reuse bot instances
   - Reuse projectiles
   - Reuse UI elements

2. **LOD System**
   - Far bots: Lower poly model
   - Mid bots: Normal model
   - Close bots: High detail model

3. **Frustum Culling**
   - Don't render off-screen objects
   - Don't update AI for hidden bots

4. **Pathfinding Optimization**
   - Cache paths
   - Use simplified navmesh
   - Only update periodically

5. **Physics Optimization**
   - Use trigger colliders where possible
   - Minimize rigidbody count
   - Use kinematic rigidbodies for bots

---

## Data Flow Example: Bot Attack Sequence

```
1. BotAI.Update()
   └─> Evaluate behavior tree
       └─> AttackPlayer() selected

2. BotAI.AttackPlayer()
   └─> CurrentWeapon.Fire()
       └─> Check ammo
           └─> Create raycast
               └─> HitDetection.CheckHit()

3. HitDetection confirms hit
   └─> DamageSystem.ApplyDamage(player, damage)
       └─> Calculate with falloff
           └─> PlayerHealthComponent.TakeDamage(dmg)
               └─> Check armor
                   └─> Reduce health
                       └─> Update HUDManager
                           └─> Refresh health bar

4. If player dies:
   └─> PlayerHealthComponent.OnDeath()
       └─> GameManager.EndGame()
           └─> Display game over screen
               └─> Show final score
```

---

## Network-Ready Architecture (Future)

Current design already supports:
- Centralized game state (GameManager)
- Deterministic bot spawning (ArenaSpawner)
- Event-based communication (EventSystem)
- Configurable values (GameConfig)

For multiplayer:
1. Implement NetworkManager
2. Sync bot positions via RPCs
3. Send damage events via network
4. Sync loot drops across clients
5. Use server authority for critical events (deaths, loot)

