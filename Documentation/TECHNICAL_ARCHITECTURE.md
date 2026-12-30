# ZanziFlip - Technical Architecture

## Engine and module

- Engine target: Unreal Engine 5.9, subject to remote build environment validation.
- Game module: `ZanziFlip`.
- Language: C++ for core gameplay; Blueprints for tuning, UI and content authoring once the editor workflow is available.
- Target: PC first, Windows packaging initially; Linux development/build support to be validated separately.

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

## Rendering and testing architecture

### Local low-scalability testing

- Gameplay systems must not depend on graphics quality.
- Provide Low/Medium/High/Epic/Cinematic presets using Unreal scalability groups and a project-level graphics settings UI.
- Expose resolution, screen percentage, frame-rate cap, shadows, effects, post-processing, foliage and view distance where appropriate.
- Low settings are intended for functional testing on supported hardware, not a guarantee that every machine can run the Unreal Editor.
- Test a packaged build separately from editor performance.

### Remote high-fidelity testing: Pixel Streaming

- The Unreal application runs on a remote GPU workstation or cloud GPU instance.
- Unreal renders and encodes the live application; the browser receives the stream through WebRTC and sends keyboard, mouse, gamepad or supported touch input back to the game.
- The user's laptop acts as a video decoder and input device; it does not render the 3D scene.
- Use Pixel Streaming for internal demonstrations, remote QA and invited playtests.
- Measure network latency, bitrate, resolution, packet loss and GPU utilization. Poor internet can still make the experience unplayable.
- Cloud GPU time, storage, bandwidth and streaming infrastructure incur costs; stop instances when not testing.
- Browser access does not make the game a native web game and does not remove the need for a real Unreal build.

### Native browser build: separate experimental track

Unreal Engine 5.9 introduces experimental WebAssembly/WebGPU web-platform support with desktop and mobile rendering tiers. This is a separate, constrained target and should not be treated as equivalent to full desktop rendering or the main GTA-style visual target. Evaluate it only after the desktop prototype is stable.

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
