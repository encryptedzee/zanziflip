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
- Runtime graphics settings menu and tested quality presets.
- Pixel Streaming deployment and browser playtest page.
- Packaged Windows executable.

## Development machine assessment (reported 2026-12-30)

The current development computer reports:

- OS: Fedora Linux 45 Workstation.
- CPU: Intel Core i5-7300U, 4 cores / 4 threads, 2.60 GHz.
- RAM: 7.4 GiB total.
- GPU: Intel HD Graphics 620 integrated graphics; no discrete NVIDIA GPU detected.
- Root storage: 156 GiB available.

This machine is suitable for source editing, documentation, Git operations and lightweight tooling. It is not a suitable local workstation for compiling and running the intended Unreal Engine 5.9 editor workflow or evaluating target photoreal rendering.

Epic's UE 5.9 Linux development guidance recommends a substantially more capable workstation. The Intel HD Graphics 620 does not meet the stated GPU feature requirements for Lumen. Do not assume a low graphics preset will make the Unreal Editor or packaged UE5 build run acceptably on this hardware.

## Agreed testing strategy

1. Keep source-code and documentation work in GitHub on the Fedora laptop.
2. Use a remote/cloud GPU workstation to compile, run and profile Unreal Engine when available.
3. Use Unreal scalability presets for local functional testing on supported PCs: Low, Medium, High, Epic and Cinematic. Graphics settings must not change game rules, scoring or progression.
4. Use Pixel Streaming to let the owner and invited testers play the remotely rendered Unreal application through a browser. The remote GPU performs rendering; the local laptop receives video/audio and sends controls.
5. Track cloud GPU rental, storage, bandwidth, network latency and stream quality. This is not free hosting; stop remote instances when not in use.
6. Treat Unreal 5.9 native WebAssembly/WebGPU support as a separate experimental browser-build investigation, not as the primary path for full desktop-quality graphics.

## Verification status

The C++ scaffold has been committed but has not been compiled, launched or performance-tested in Unreal Engine. Pixel Streaming has not been configured or deployed. Do not describe the repository as a verified playable build. Verification requires access to a compatible Unreal Engine workstation or remote build machine.

## Next production steps

- Review and compile the current C++ scaffold on a compatible remote UE5.9 workstation.
- Fix compiler/runtime issues before adding art assets.
- Add project-level graphics settings and scalable presets.
- Create the first authored Forodhani-inspired level.
- Configure Pixel Streaming for private browser-based QA after a working packaged/editor build exists.

## Source update - 2026-12-31

- Added a tested Ready / Diving / Recovering lifecycle to prevent overlapping attempts and recovery input conflicts.
- Preserved the original scoring and PlayerState reward rules; added airborne-only trick gating and explicit timer cleanup.
- Added contextual debug HUD prompts and a retry path if restoring the saved return transform fails.
- Added 15 engine-independent C++ test cases, including all twelve scoring combinations and 1,000 replay cycles. All passed with GCC, Clang and a GCC undefined-behavior sanitizer run.
- These tests do not compile or validate Unreal movement, collision, UHT, HUD rendering or packaging. The full Unreal build and remote GPU playtest remain pending. No cloud resources were provisioned and main was not changed.

See `Documentation/REPLAY_HARDENING.md` for scope, test commands, limitations and the required Unreal verification checklist.
