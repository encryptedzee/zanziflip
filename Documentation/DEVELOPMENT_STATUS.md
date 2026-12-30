# ZanziFlip - Development Status

## Current baseline

- Repository: `encryptedzee/zanziflip`.
- Stable baseline: `main`.
- Active work: `prototype/vertical-slice`.
- Engine target: Unreal Engine 5.9, subject to build-machine compatibility.
- Target platform: PC first; Windows release remains the initial distribution target.
- Stage: C++ scaffold and runtime greybox, pending Unreal Editor compilation and playtest.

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
- Project documentation covering game design, characters, world blockout, art direction, setup and architecture.

## Not yet implemented

- Final photorealistic Forodhani environment.
- Rigged realistic player character and MetaHuman supporting cast.
- Final dive trick animations, camera choreography and water simulation.
- Authored level/map asset, final HUD, dialogue and mission scripting.
- Ferry chapter, cultural side missions, underwater discovery, save system and multiplayer.
- Packaged Windows executable.

## Development machine assessment (reported 2026-12-30)

The current development computer reports:

- OS: Fedora Linux 45 Workstation.
- CPU: Intel Core i5-7300U, 4 cores / 4 threads, 2.60 GHz.
- RAM: 7.4 GiB total.
- GPU: Intel HD Graphics 620 integrated graphics; no discrete NVIDIA GPU detected.
- Root storage: 156 GiB available.

This machine is useful for source editing, documentation, Git operations and lightweight tooling. It is not a suitable local workstation for compiling and running the intended Unreal Engine 5.9 editor workflow or evaluating the target photoreal rendering.

Epic's UE 5.9 Linux development guidance recommends Ubuntu 22.04 or Rocky Linux 8 for the 5.7-5.9 toolchain, clang 20.1.8, 32 GB RAM, a GeForce 2080-class GPU and 8 GB or more graphics memory. Fedora is not listed among the tested/recommended development distributions in that version matrix. UE5 Lumen requirements list NVIDIA RTX 2000-series or newer, AMD RX 6000-series or newer, or Intel Arc A-series or newer; Intel HD Graphics 620 does not meet that stated feature requirement.

## Verification status

The C++ scaffold has been committed but has not been compiled, launched or performance-tested in Unreal Engine. Do not describe it as a verified playable build. Verification requires access to a compatible Unreal Engine 5.9 workstation or remote build machine.

## Next production decision

Continue source, documentation and gameplay-system work on `prototype/vertical-slice`. Before editor compilation, choose one of:
1. A more capable local development PC with a supported Linux setup and dedicated GPU; or
2. A remote/cloud workstation with Unreal Engine 5.9, adequate RAM and a supported GPU.

Do not spend time installing the full editor on the current laptop before confirming a viable hardware path.
