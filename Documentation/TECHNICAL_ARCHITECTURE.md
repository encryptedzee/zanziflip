# ZanziFlip - Technical Architecture

## Engine and module

- Engine target: Unreal Engine 5.9.
- Game module: `ZanziFlip`.
- Language: C++ for core gameplay; Blueprints for tuning, UI and content authoring once the editor workflow is available.
- Target: PC first, Windows packaging initially.

## Runtime classes

- `AZanziFlipGameMode`: configures pawn, player state and HUD; spawns the prototype environment.
- `AZanziFlipCharacter`: third-person movement, camera, sprint, dive initiation, trick input and dive completion.
- `AZanziFlipDivePlatform`: overlap volume and launch-direction source.
- `AZanziFlipWaterZone`: detects entry into the game water volume.
- `AZanziFlipPlayerState`: coins, reputation, latest score and personal best.
- `AZanziFlipCollectible`: optional pickup that awards coins.
- `AZanziFlipPrototypeEnvironment`: runtime greybox construction for the first milestone.
- `AZanziFlipHUD`: temporary on-screen controls and progression stats.

## Data flow

1. Platform overlap sets the nearby dive platform on the player character.
2. E starts the dive and launches the character toward the water zone.
3. Q increments the current attempt's trick count (up to five in this scaffold).
4. Water-zone overlap completes the attempt.
5. The character calculates the prototype score and calls `PlayerState.RecordDive`.
6. PlayerState updates latest score, best score, coins and reputation.
7. The character returns to the saved launch transform after a short delay.

## Future systems

- Data assets for missions, challenge definitions, collectible catalogs and unlocks.
- SaveGame/local profile first; optional online account/cloud save later.
- Animation Blueprint, motion matching or authored locomotion, MetaHuman close-up characters and custom NPC rigs.
- Niagara water entry splash, shoreline foam, underwater transition and sound layers.
- Navigation mesh and AI behaviour trees or StateTree for NPC routines.
- World Partition only when the map genuinely expands; the first prototype should remain a compact level.
- Performance profiling on target hardware before enabling expensive rendering features.

## Source control policy

- `main`: stable reviewed baseline.
- `prototype/vertical-slice`: active first playable work.
- Use pull requests for integration.
- Git LFS for Unreal binary assets.
- Never commit secrets, generated builds, caches, `Binaries`, `Intermediate`, `Saved` or `DerivedDataCache`.
