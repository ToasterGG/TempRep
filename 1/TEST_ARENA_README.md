# Test Arena Quick Setup

This file provides concise steps to create a playable TestArena level in Unreal Editor using the helpers in this repository.

1) Create level
- File → New Level → Empty Level
- Save as `Content/Maps/TestArena` (or similar)

2) Add ground and platforms
- Place a large `Plane` or scaled `Cube` as ground at Z=0
- Add several `Cube` actors scaled and positioned per `ARENA_TEST_POINTS.md` (platforms at Z=100/200/300)

3) Add Player Start
- Place `Player Start` actor at (0,0,100)

4) Add SpawnPoints / TargetPoints
- Option A (manual): Add `TargetPoint` actors and set locations from `ARENA_TEST_POINTS.md`.
- Option B (quick): Place `ASpawnPointGenerator` actor at center (0,0,100), set `NumPoints=5`, `Radius=800`, `Height=150`, click `GeneratePoints()` in Details.

5) Set GameMode and spawn settings
- Window → World Settings → GameMode Override: `FPSArenaGameMode`
- In GameMode defaults (or World Settings) set:
  - `BotCharacterClass` to the bot class
  - `BotsPerWave`: 3
  - `BotIncreasePerWave`: 2
  - `SpawnInterval`: 2.0
  - Optionally tweak `BotPoolSize`, `MinSpawnDistanceFromPlayer`

6) Build navigation (important for AI movement)
- In the Modes panel → Volumes → add `Nav Mesh Bounds Volume` covering the playable area
- Build → Navigation (or press P to view nav mesh in editor)

7) Play and tune
- Play in editor (PIE), observe spawn behavior
- Use `ARENA_TEST_POINTS.md` to reposition spawn or patrol points as needed

Notes
- The GameMode includes pooling, spawn balancing, and default-population helpers to make testing faster.
- Full visual polish, animations, and sound remain for future phases.

Saved: `TEST_ARENA_README.md`
