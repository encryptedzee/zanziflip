# Dive replay hardening - 2026-12-31

## Scope

Continue the existing PC-first Unreal vertical slice on `prototype/vertical-slice`.
This is a source-code update, not a packaged game, visual demo, cloud deployment,
or confirmation that the Unreal module compiles.

## Changes

- `FZanziFlipDiveAttempt` owns the Ready -> Diving -> Recovering -> Ready lifecycle.
  The character's existing Blueprint-readable active/trick properties remain as
  presentation snapshots, not a second gameplay authority.
- Starting requires a valid nearby platform and grounded movement. Another start
  cannot replace an active attempt or interrupt its recovery.
- Movement, sprint initiation and jump initiation are gated to the Ready phase;
  camera look remains available. Pending jump/input/launch forces are cleared
  before returning to the saved transform.
- Trick input requires the Diving phase and falling movement, capped at five.
- Water, land and timeout completion share one guarded completion path. Only an
  accepted completion calls the existing `RecordDive` reward method.
- The original scoring is unchanged: 250 base + 150 per trick + 300 for clean
  water entry. Failed/timeout attempts still use the existing base/trick scoring;
  this patch does not redesign the economy or reputation rules.
- Recovery unlocks only after a successful return operation. If it fails, the HUD
  explains the failure and E retries the return without starting or rewarding a
  new dive. Dynamic obstacles at the saved location are not collision-validated
  by the existing non-swept return; that remains an engine-playtest concern.
- The debug HUD distinguishes exploration, ready, diving, returning and failed
  return states. It is not a final graphics/UI redesign.
- Dive timers are explicitly cleared on EndPlay.

## Checks actually executed

The engine-independent rules header used by the character was compiled and run
with both GCC and Clang using C++17, warnings enabled and warnings as errors.
All 15 named test cases passed on both compilers. A further GCC run with the
undefined-behavior sanitizer and non-recovering failures passed the same suite.

Coverage includes invalid starts, active/recovery input rejection, the five-trick
cap, all twelve clean/unclean scoring combinations for zero to five tricks,
duplicate completion, failed-return gating, counter reset and 1,000 consecutive
replay cycles. These are logic simulations, not rendered or physics playtests.

Run from the repository root on Linux/macOS with a C++17 compiler installed:

```sh
sh Tests/run_dive_tests.sh
CXX=clang++ sh Tests/run_dive_tests.sh
```

Unreal Editor and UnrealBuildTool were not available in this execution environment.
The character, movement integration, HUD and generated Unreal reflection code
were not compiled here. No Windows executable, Pixel Streaming instance or live
playable preview was produced. `main` is not changed by this source pass.

## Required Unreal verification before merging or describing the game as playable

1. Compile the full module using the project's compatible UE5 toolchain; resolve
   compiler/UHT issues, then run standalone Play.
2. Check initial spawn, promenade/platform collision and camera behavior.
3. Confirm E starts only when grounded inside the platform volume; Q only counts
   while airborne. Hold/spam E, Q, Space, Shift and movement through recovery.
4. Complete clean water entry, land entry and timeout attempts. Confirm exactly
   one result/reward and an unchanged score for each accepted attempt.
5. Verify the return restores movement and platform overlap; run at least 20
   consecutive dives without restarting Play.
6. Exercise a failed return in a controlled test and verify the HUD/E retry path.
7. End Play or destroy the pawn during a dive and during recovery; verify no late
   timer callback or residual input affects a later play session.
8. Visually inspect prompts on the target display and verify F1-F4 graphics
   controls still work. No graphics-preset changes were made in this patch.

Walking into water outside an active dive, authored level creation, final art,
trick animations, graphics settings UI and browser streaming remain separate work.
