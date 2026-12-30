# ZanziFlip - Prototype Setup

## Current package status

This repository package is a C++ starter scaffold with a runtime greybox environment and first-pass gameplay systems. It is not a compiled or packaged game. It must be opened and built with Unreal Engine 5.9 on a compatible development PC before it can be called playable.

## Required software

- Unreal Engine 5.9 through the Epic Games Launcher.
- Windows 11 for the primary Windows build target.
- Visual Studio 2026 with the C++ desktop development workload and Windows SDK, or a supported IDE/toolchain for the installed Unreal version.
- Git and Git LFS.

## Recommended development hardware

Epic's UE 5.9 documentation recommends Windows 11, a quad-core Intel or AMD CPU at 2.5 GHz or faster, 32 GB RAM, a DirectX 12-compatible graphics card and 8 GB or more graphics memory. Lumen and Nanite have additional feature-specific requirements. These are development recommendations, not a guarantee that every high-end setting will run smoothly.

## Open and build

1. Install Unreal Engine 5.9 from the Epic Games Launcher.
2. Install Visual Studio 2026 and the C++ desktop development workload.
3. Install Git LFS and run `git lfs install` once.
4. Clone the repository and run `git lfs pull`.
5. Right-click `ZanziFlip.uproject` and generate project files if the context menu is available.
6. Open `ZanziFlip.uproject` in Unreal Editor.
7. Allow Unreal to compile the C++ module. If prompted, build the project from the IDE.
8. Press Play. The current game mode spawns a temporary primitive greybox and a third-person pawn.

## Controls

- W/A/S/D: Move.
- Mouse: Camera.
- Left Shift: Sprint.
- Space: Jump.
- E: Start a dive when inside the platform interaction zone.
- Q: Register a trick while airborne in a dive.

## Known limitations of this scaffold

- The environment uses basic engine primitives, not photoreal Zanzibar assets.
- No MetaHuman or final character mesh is included.
- No final dive animation, skeletal trick animation or cinematic camera is included.
- The water is represented by a non-colliding visual plane plus an invisible trigger; it is not a fluid simulation.
- The UI is a debug HUD, not final UI design.
- The map uses an engine entry map and runtime-spawned greybox. A production project should replace this with authored levels and data assets.
- The C++ source has not been compiled in this environment because Unreal Engine is not installed here.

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
- Player can repeat the loop without restarting the game.

## Hardware check

Before choosing final graphics settings, record CPU model, RAM, GPU model and VRAM, OS version and free SSD space. Use scalable settings until the hardware is confirmed.
