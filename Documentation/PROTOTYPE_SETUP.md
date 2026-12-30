# ZanziFlip - Prototype Setup

## Current package status

This repository package is a C++ starter scaffold with a runtime greybox environment and first-pass gameplay systems. It is not a compiled or packaged game. It must be opened and built with Unreal Engine 5.9 on a compatible development PC or remote workstation before it can be called playable.

## Required software

- Unreal Engine 5.9 on a supported Linux or Windows development workstation.
- For Linux development, use a distribution and compiler toolchain supported by the matching Unreal 5.9 release notes. The current Fedora laptop is for source editing and Git, not Unreal compilation/rendering.
- Git and Git LFS.
- Visual Studio is not required for Linux; use the compiler/toolchain supported by the selected Unreal Linux build.

## Recommended development hardware

The current developer laptop reports Fedora Linux 45, Intel Core i5-7300U, 7.4 GiB RAM, Intel HD Graphics 620 and 156 GiB free storage. It is not suitable for compiling/running this target UE5.9 editor and high-fidelity graphics. Use a capable remote workstation with sufficient memory and a supported discrete GPU.

## Open and build

1. Provision a compatible Unreal Engine 5.9 workstation.
2. Install Git and Git LFS; run `git lfs install` once.
3. Clone the repository and check out `prototype/vertical-slice`.
4. Run `git lfs pull`.
5. Generate project files using the workflow supported by the chosen UE5.9 toolchain.
6. Open `ZanziFlip.uproject` in Unreal Editor and allow the C++ module to compile.
7. Press Play. The current game mode spawns a temporary primitive greybox and a third-person pawn.

## Controls

- W/A/S/D: Move.
- Mouse: Camera.
- Left Shift: Sprint.
- Space: Jump.
- E: Start a dive when inside the platform interaction zone.
- Q: Register a trick while airborne in a dive.
- F1: Low scalability preset.
- F2: Medium scalability preset.
- F3: High scalability preset.
- F4: Epic scalability preset.

The graphics hotkeys are prototype controls. A proper in-game graphics menu, resolution selector, frame-rate cap and save/apply flow are still to be implemented. The current laptop is not expected to run the UE5 editor or full game reliably even at Low.

## Known limitations of this scaffold

- The environment uses basic engine primitives, not photoreal Zanzibar assets.
- No MetaHuman or final character mesh is included.
- No final dive animation, skeletal trick animation or cinematic camera is included.
- The water is represented by a non-colliding visual plane plus an invisible trigger; it is not a fluid simulation.
- The UI is a debug HUD, not final UI design.
- The map uses an engine entry map and runtime-spawned greybox. A production project should replace this with authored levels and data assets.
- The C++ source has not been compiled in Unreal Engine.

## First verification checklist

- Project opens in UE 5.9 without upgrade prompts.
- C++ module compiles cleanly.
- Game launches in standalone mode.
- Character moves and camera behaves correctly.
- Dive platform overlap activates E interaction.
- Dive launches toward the game water zone.
- Q registers trick inputs.
- Water entry completes the attempt and awards score/coins.
- Collectible overlap awards coins.
- F1-F4 change scalability settings.
- Player can repeat the loop without restarting the game.

## Browser testing

Use Pixel Streaming after a working Unreal application is built on the remote GPU workstation. The browser is a remote display/input client, not a replacement for the Unreal editor or a guarantee of low-latency play. Network quality and streaming costs must be tested before inviting external players.
