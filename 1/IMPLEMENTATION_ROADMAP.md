# FPS Arena Shooter - Implementation Roadmap & Tips

## Phase 1: Foundation (Weeks 1-3)

### Week 1: Project Setup & Player Movement

**Goals:**
- Set up project structure
- Implement basic player movement
- Get player visible and moving in 3D space

**Tasks:**
1. Create project in Unity/Unreal
2. Import or create basic player model
3. Implement PlayerController.cs with basic WASD movement
4. Add camera control with mouse look
5. Implement jumping with gravity
6. Create simple test arena (empty scene with ground)

**Implementation Tips:**
```
PlayerMovement Pseudocode:
- Cache input this frame: forward, right, sprint flag
- Calculate desired velocity: forward * moveSpeed + right * moveSpeed
- Add gravity: velocity.y -= gravity * deltaTime
- Check if grounded and allow jump
- Apply velocity to character controller or rigidbody
- Rotate player based on mouse input

Key values to tune:
- moveSpeed = 5 m/s
- sprintSpeed = 10 m/s
- jumpForce = 5 m/s
- gravity = 9.81 m/s²
- mouseSensitivity = 2.0
```

**Deliverables:**
- [ ] Can move forward/back/strafe
- [ ] Can jump
- [ ] Can look around with mouse
- [ ] Camera doesn't clip through ground

---

### Week 2: Climbing System & Combat Foundation

**Goals:**
- Implement climbable surface detection
- Get climbing working
- Start weapon firing

**Tasks:**
1. Create ClimbingSystem.cs
2. Add climbable surface tag/layer detection
3. Implement climbing state in player controller
4. Create basic weapon firing (hitscan)
5. Add damage system basics
6. Create simple bot placeholder (cube)

**Implementation Tips:**
```
Climbing Detection:
- Use raycast downward + forward from player
- If climbable surface detected within range: allow climb
- When climb starts: disable gravity, change player state to CLIMBING
- Update position based on input (up/down) + forward input
- Exit climb: jump away or drop down

Weapon Firing:
- When Fire button pressed:
  - Check ammo > 0
  - Create raycast from camera forward
  - Store maxDistance from weapon config
  - Check if hit something
  - If hit player/bot: apply damage
  - Play muzzle flash effect
  - Reduce ammo by 1
  - Start reload timer
```

**Deliverables:**
- [ ] Can climb detected surfaces
- [ ] Can fire weapon (instant hit)
- [ ] Damage is applied to bots
- [ ] Basic bot takes damage and dies

---

### Week 3: Bot Spawning & Basic AI

**Goals:**
- Get bots spawning in arena
- Implement basic bot AI
- Create weapon system foundation

**Tasks:**
1. Create BotController.cs and BotFactory.cs
2. Implement basic BotAI state machine (Idle → Patrol → Attacking)
3. Create BotPerception (line of sight detection)
4. Implement bot movement toward player
5. Add bot weapon firing at player
6. Create BotMovement.cs with basic pathfinding

**Implementation Tips:**
```
Simple Bot AI Loop:
```python
def BotUpdate():
    if bot.health <= 0:
        return  # Bot is dead
    
    # Update perception
    canSeePlayer = LineOfSight(player.position)
    playerDistance = Vector3.Distance(bot.position, player.position)
    
    if canSeePlayer and playerDistance < bot.perceptionRange:
        bot.state = ATTACKING
    elif bot.state == ATTACKING:
        bot.state = IDLE
    
    # Execute state behavior
    if bot.state == IDLE:
        Patrol()
    elif bot.state == ATTACKING:
        if playerDistance > bot.preferredRange:
            MoveTo(player.position)
        if CanFireAtPlayer():
            FireAt(player.position)
    
    # Handle reloading
    if bot.ammo == 0:
        Reload()
```

**Simple Pathfinding:**
- Use NavMesh (built-in Unity feature)
- Just set destination: `navMeshAgent.SetDestination(targetPos)`
- Let engine handle path calculation
- Check agent.remainingDistance to know when arrived

**Deliverables:**
- [ ] Bots spawn at start
- [ ] Bots detect player when visible
- [ ] Bots move toward player
- [ ] Bots fire at player
- [ ] Can destroy bots
- [ ] Game ends when bot dies (or survives X seconds)

---

## Phase 2: Core Systems (Weeks 4-6)

### Week 4: Multiple Bot Types & Weapon Variety

**Goals:**
- Implement different bot types with unique properties
- Create multiple weapon types
- Get weapon switching working

**Tasks:**
1. Create BotType configuration system
2. Implement Scout, Soldier, Tank bot types
3. Create Weapon base class with variants (Rifle, Shotgun, SMG)
4. Implement WeaponManager.cs for weapon switching
5. Add weapon reload mechanics
6. Create weapon UI (ammo counter)

**Implementation Tips:**
```
Bot Type Architecture:
public class BotType {
    public string name;
    public float healthMax = 100;
    public float speedMultiplier = 1.0f;
    public float accuracy = 0.8f;  // 80% hit chance
    public string[] weaponNames;
    public float perceptionRange = 25;
}

Weapon Switching:
- Store array of weapons in WeaponManager
- Track currentWeaponIndex
- Switching takes 0.3 seconds (play switch animation)
- During switch, can't fire

Reload System:
- Track reloadTimer per weapon
- When ammo = 0 or player presses R:
  - Set state to RELOADING
  - Start timer = weapon.reloadTime
  - When timer expires: ammo = magazine size
  - Show reload progress on UI
```

**Deliverables:**
- [ ] 3+ bot types with different health/speed
- [ ] 4+ weapon types with unique stats
- [ ] Can switch weapons with number keys
- [ ] Reload mechanic works
- [ ] Ammo display updates correctly

---

### Week 5: Loot & Inventory System

**Goals:**
- Bots drop loot when killed
- Player can pick up and use loot
- Inventory system works

**Tasks:**
1. Create LootItem.cs and LootTable.cs
2. Implement LootDropper.cs (drops items on death)
3. Create ItemPickup.cs (detects proximity and auto-pickups)
4. Build inventory UI showing items
5. Implement consumable items (health packs, ammo)
6. Add equipment drops (armor, shields)

**Implementation Tips:**
```
Loot Generation (on bot death):
```python
def GenerateLoot(botType):
    lootTable = LootTables[botType.name]
    
    # Roll for drop
    randomValue = Random(0, 1)
    cumulativeProbability = 0
    
    for item in lootTable:
        cumulativeProbability += item.probability
        if randomValue <= cumulativeProbability:
            return item
    
    return None  # No drop

# Example:
# Scout drop table:
# [40% ammo, 30% health, 20% armor, 10% weapon]
```

Rarity System:
- Store rarity on LootItem
- Color code UI by rarity
- Rarer items = better stats or unique properties

**Deliverables:**
- [ ] Bots drop loot on death
- [ ] Items appear in world with physics
- [ ] Auto-pickup when near items
- [ ] Inventory shows items
- [ ] Can use consumable items

---

### Week 6: Health, Armor & Damage System

**Goals:**
- Full damage pipeline working
- Player health, armor, shields
- Bot health tracking
- Game ends when player dies

**Tasks:**
1. Create HealthComponent.cs for all entities
2. Implement DamageSystem.cs with:
   - Damage calculation
   - Armor mitigation
   - Distance falloff
   - Headshot bonus
3. Add player health bar UI
4. Implement bot health bars
5. Create death/respawn system
6. Add damage direction indicators

**Implementation Tips:**
```
Damage Application Pipeline:
```python
def ApplyDamage(target, damage, source, hitType):
    # 1. Calculate base damage
    dmg = damage
    
    # 2. Distance falloff
    distance = Vector3.Distance(source.position, target.position)
    if distance > weapon.minDamageRange:
        ratio = weapon.minDamageRange / distance
        dmg *= ratio  # Reduces damage with distance
    
    # 3. Headshot bonus
    if hitType == HEADSHOT:
        dmg *= 1.5
    
    # 4. Armor mitigation
    if target.armor > 0:
        dmgToArmor = dmg * 0.5  # Armor absorbs 50%
        armorRemaining = target.armor - dmgToArmor
        if armorRemaining > 0:
            target.armor = armorRemaining
            dmg *= 0.5  # Remaining 50% goes through
        else:
            dmg -= target.armor * 2
            target.armor = 0
    
    # 5. Apply to health
    target.health -= dmg
    
    # 6. Handle death
    if target.health <= 0:
        target.Die()

Health Bar Logic:
- Background red bar (max health)
- Foreground green bar (current health)
- When damaged: green shrinks
- Optional: yellow armor layer on top
```

**Deliverables:**
- [ ] Player has health bar
- [ ] Bots have health bars
- [ ] Armor reduces damage
- [ ] Headshots deal extra damage
- [ ] Player dies when health = 0
- [ ] Game over screen appears
- [ ] Can see damage direction

**Phase 2 status:**
- Phase 2 core systems are complete: weapon switching, reload, loot, inventory, health, armor, damage, and wave score tracking.
- Remaining Phase 3 work will begin with AI polish, arena layout, and visual feedback.

---

## Phase 3: Polish & Balance (Weeks 7-9)

### Week 7: Advanced AI & Pathfinding

**Goals:**
- AI feels more challenging and intelligent
- Bots use obstacles effectively
- Bots can climb

**Tasks:**
1. Enhance BotAI with behavior tree
2. Implement strafing during combat
3. Add fleeing when health low
4. Implement bot climbing
5. Add bot reload behavior
6. Improve obstacle avoidance

**Implementation Tips:**
```
Behavior Tree Structure:
Root
├─ Sequence: Combat Active
│  ├─ Condition: CanSeePlayer
│  └─ Sequence: AttackSequence
│     ├─ Condition: CanReach
│     │  ├─ Action: MoveTo(player)
│     │  └─ Action: Strafe()
│     └─ Sequence: Fire
│        ├─ Condition: IsNotReloading
│        ├─ Action: AimAt(player)
│        └─ Action: Fire()
├─ Sequence: Flee
│  ├─ Condition: HealthLow
│  └─ Action: MoveAwayFrom(player)
└─ Action: Patrol()

Strafing Logic:
- While attacking, orbit around player
- Use perpendicular vector to player direction
- Randomize strafe direction occasionally
- Stop strafing if too close
```

**Deliverables:**
- [ ] Bots strafe during combat
- [ ] Bots flee when health < 30%
- [ ] Bots can climb obstacles
- [ ] Bots reload when ammo empty
- [ ] Bots use cover (position behind obstacles)
- [ ] Combat feels challenging but fair

---

### Week 8: Arena & Level Design

**Goals:**
- Arena environment is complete and interesting
- Multiple zones with unique gameplay
- Climbable obstacles throughout

**Tasks:**
1. Build arena with multiple zones
2. Create varied obstacles (walls, platforms, ladders)
3. Add hazards (pits, lava, etc.)
4. Mark climbable surfaces with tags/materials
5. Place spawn points strategically
6. Add ambient props and detail
7. Lighting pass for atmosphere
8. Each game has obsitcles, walls, ladders, enemy spawns, ect, randomized. the main arena layout stays the same or similar.
**Arena Layout Suggestions:**
```
Central Arena (open area):
- Good for mid-range combat
- Some scattered cover
- Open to all sky

Industrial Complex (narrow corridors):
- Close-quarters fighting
- Limited sightlines
- Tight spaces favor scouts

Upper Platforms:
- Sniper positions
- Requires climbing
- Good for long-range weapons

Underground Tunnels:
- Covered area
- Maze-like
- Tank-friendly (wide corridors)

Crater/Pit (high-value area):
- Center of arena
- Hazardous (environmental damage)
- High-value loot spawns here
```

**Deliverables:**
- [ ] Arena is complete
- [ ] Multiple distinct zones
- [ ] Climbable routes between zones
- [ ] Hazards are clearly marked
- [ ] Spawn points are safe
- [ ] Lighting is atmospheric
- [ ] No obvious exploits or stuck spots

---

### Week 9: Polish, Particles & Effects

**Goals:**
- Visual and audio feedback for all actions
- Game feels satisfying and responsive
- Polish pass on all visuals

**Tasks:**
1. Add muzzle flash particles to weapons
2. Create impact effects (bullet holes, explosions)
3. Add death effects and giblets
4. Implement damage numbers floating above hits
5. Blood splatter on impacts
6. Weapon recoil animation
7. Footstep sounds for all entities
8. Sound effects for UI interactions

**Effects Implementation Tips:**
```
Muzzle Flash:
- Instantiate particle prefab at gun barrel
- Auto-destroy after duration
- Use object pool for reuse

Impact Effects:
- Create hole/decal at hit point
- Spawn debris particles
- Play impact sound
- Add screen shake on large impacts (rockets)

Death Effects:
- Play death animation
- Spawn blood/dust
- Play death sound
- Hide body after delay (or ragdoll)
- Drop loot

Damage Indicator:
- Floating text "25" above hit point
- Color: red for damage, green for healing
- Float upward and fade
- Use text mesh pro for performance
```

**Deliverables:**
- [ ] All weapons have muzzle flashes
- [ ] All impacts have visual effects
- [ ] Deaths look satisfying
- [ ] Sounds for firing, impacts, deaths
- [ ] Screen shake on big hits
- [ ] Floating damage numbers
- [ ] UI is responsive and polished

---

## Phase 4: Features & Content (Weeks 10+)

### Week 10+: Game Modes & Features

**Goals:**
- Multiple game modes available
- Difficulty settings work
- Scoring system complete

**Tasks:**
1. Implement Wave system (ArenaManager)
2. Create difficulty selector
3. Build wave progression system
4. Add score tracking and leaderboards
5. Create pause menu
6. Implement game over screen
7. Add main menu with options

**Game Mode Examples:**

**Survival Mode:**
```
Wave 1: 3 Scouts
Wave 2: 5 Scouts + 2 Soldiers
Wave 3: 2 Soldiers + 1 Tank + 3 Scouts
Wave 4: 2 Tanks + 4 Soldiers
Wave 5+: Random bot mix with increasing difficulty
```

**Scoring System:**
```
Points = KillScore + SurvivalBonus + AccuracyBonus

KillScore:
- Scout kill = 100 points
- Soldier kill = 150 points
- Tank kill = 250 points
- Assassin kill = 300 points
- Engineer kill = 200 points

SurvivalBonus:
- +1 point per second survived
- Wave completion: 500 points

AccuracyBonus:
- (Hits / Shots) > 70% = +1000 bonus
```

**Deliverables:**
- [ ] Wave system works
- [ ] Difficulty affects bot behavior
- [ ] Score tracking works
- [ ] Game over summary shows stats
- [ ] Pause menu functional
- [ ] Main menu with game start
- [ ] Settings menu for audio/graphics

---

## Implementation Priority Matrix

**Must Have (Core):**
- Player movement and shooting
- Bot spawning and basic AI
- Health and damage system
- Weapon variety
- One game mode (survival)

**Should Have (Polish):**
- Multiple bot types with personality
- Loot system
- Advanced AI behaviors
- Arena with hazards
- Particle effects

**Nice to Have (Extra):**
- Multiple game modes
- Difficulty settings
- Leaderboards
- Cosmetics
- Advanced audio design
- Networked multiplayer

---

## Debugging & Testing Checklist

### Daily Testing
- [ ] Can move and jump smoothly
- [ ] Combat feels responsive
- [ ] No physics glitches
- [ ] Game doesn't crash

### Feature Testing (after each feature)
- [ ] New feature works in isolation
- [ ] New feature doesn't break old features
- [ ] Performance acceptable

### Balance Testing
- [ ] Each bot type feels unique
- [ ] No weapon is overpowered
- [ ] Difficulty progression feels right
- [ ] Loot drops feel rewarding

### Gameplay Testing
- [ ] Game is fun for 5+ minutes
- [ ] Difficulty is appropriately scaled
- [ ] Victory feels earned
- [ ] Defeat doesn't feel cheap

---

## Common Pitfalls & Solutions

| Problem | Solution |
|---------|----------|
| Bots get stuck in geometry | Use NavMesh + proper collider setup |
| Game feels sluggish | Profile with profiler, optimize hot spots |
| Bots never attack | Check line of sight, perception distance |
| Weapon feels weak | Adjust damage per weapon, check falloff |
| Climbing feels janky | Fine-tune climbing speed, acceleration |
| Players get frustrated | Reduce bot accuracy on Easy mode |
| Loot never drops | Check drop table probability, rarity tiers |
| Performance tanks with 20 bots | Use LOD system, object pooling, frustum culling |

---

## Tools & Assets Needed

### Essential
- 3D Character models (player + 5 bot types)
- Weapon models (8-10 types)
- Arena environment (modular pieces)
- UI sprites (buttons, bars, icons)

### Recommended
- Animation package (humanoid rig)
- Particle system assets
- Sound effects pack
- AI navigation tools

### Optional
- Visual scripting tool (Bolt, PlayMaker)
- Level streaming tools
- Stat tracking tools
- A/B testing framework

---

## Performance Targets Summary

| Metric | Target | Acceptable |
|--------|--------|-----------|
| FPS | 120 | 60 |
| Memory | 1GB | 2GB |
| Bot Count | 20+ | 15+ |
| Load Time | <5s | <10s |
| Latency (future MP) | <100ms | <200ms |

---

## Estimated Timeline

- **Week 1-3**: Foundation (movement, combat, basic bot)
- **Week 4-6**: Core systems (types, weapons, loot)
- **Week 7-9**: Polish (AI, arena, effects)
- **Week 10+**: Features & content (modes, difficulty)

**Total for MVP**: ~8-10 weeks
**Total for polished product**: ~12-16 weeks

