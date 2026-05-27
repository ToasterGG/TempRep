# Test Arena: Suggested Spawn & Patrol Points

Use these coordinates to place `TargetPoint` (patrol) and `SpawnPoint` actors in the TestArena level. Coordinates are workspace-relative world positions (X, Y, Z) in Unreal units (cm).

Recommended spawn points (good separation from player start at (0,0,100)):
- SpawnPoint 0: (500, 500, 150)
- SpawnPoint 1: (-500, 500, 150)
- SpawnPoint 2: (500, -500, 150)
- SpawnPoint 3: (-500, -500, 150)
- SpawnPoint 4: (0, 800, 150)

Recommended patrol `TargetPoint`s (centered around arena floor):
- TP_0: (200, 0, 100)
- TP_1: (-200, 0, 100)
- TP_2: (0, 200, 100)
- TP_3: (0, -200, 100)
- TP_4: (0, 0, 300)  # elevated center platform

Optional high/cover points (for variety):
- HighPlatform_Left: (-300, 100, 300)
- HighPlatform_Right: (300, -100, 300)
- Crate_Cover_A: (30, 30, 50)
- Crate_Cover_B: (-30, -30, 50)

Quick usage notes:
- To add these in-editor quickly: place a `TargetPoint` or `SpawnPoint` actor and set its `Location` to the chosen coordinates.
- Or place a single `ASpawnPointGenerator` actor at the arena center, set `NumPoints` and `Radius`, and call `GeneratePoints()` (CallInEditor) to get a circular distribution.
- In `World Settings` set `GameMode Override` to `FPSArenaGameMode` and verify `BotSpawnPoints` or placed `SpawnPoint` actors are visible to the GameMode.

Tuning tips:
- Use the `PopulateDefaultSpawnPoints()` GameMode helper to auto-fill `BotSpawnPoints` at BeginPlay if nothing is configured.
- If bots spawn too close, increase `MinSpawnDistanceFromPlayer` in `FPSArenaGameMode`.
- Adjust `BotPoolSize`, `BotsPerWave`, and `SpawnInterval` in GameMode for performance and balancing.

Saved: `ARENA_TEST_POINTS.md`
