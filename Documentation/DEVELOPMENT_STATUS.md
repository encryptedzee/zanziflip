# ZanziFlip - Development Status

## Current baseline

- Repository: `encryptedzee/zanziflip`.
- Stable baseline: `main`.
- Active work: `prototype/vertical-slice`.
- Engine target: Unreal Engine 5.9.
- Platform: Windows PC first.
- Stage: C++ scaffold and runtime greybox, pending editor compilation and playtest.

## Implemented in source scaffold

- Third-person pawn with spring-arm camera.
- Keyboard movement, mouse look, jump and sprint mappings.
- Dive platform proximity detection.
- Dive launch and timeout handling.
- Trick input counter (up to five inputs per attempt; not yet skeletal trick animation).
- Water-zone overlap completion.
- Prototype score, coins, reputation and best score.
- One collectible pickup.
- Runtime greybox construction with separate land collision and a non-colliding sea surface.

## Not yet implemented

- Final photorealistic Forodhani environment.
- Rigged realistic player character and MetaHuman supporting cast.
- Final dive trick animations, camera choreography and water simulation.
- Authored level/map asset, final HUD, dialogue and mission scripting.
- Ferry chapter, cultural side missions, underwater discovery, save system and multiplayer.
- Packaged Windows executable.

## Verification status

The source has been reviewed for structure, but Unreal Engine is not installed in the build environment. Therefore the module has not been compiled, launched or performance-tested. The first external verification must happen on a compatible Windows PC with Unreal Engine 5.9 and Visual Studio 2026.
