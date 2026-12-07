# Beta Branch: native motion

This branch replaces saved 30 Hz presentation-pose blending with native animation and transform evaluation at the actual frame rate. Preserve authored speed, collision state and timing against 30 FPS with presentation interpolation off. Production main remains separate.

## Acceptance checks

- Compare duration, distance, endpoints and collision state at 30, 60, 120, 240 FPS and uncapped.
- Exercise real inputs as well as autoplay; a successful load or stationary scene is not animation coverage.
- Check pause, interruption, undo, reload, object deletion/reuse, attachments and effects.
- Keep evidence by destination, actor/action and build; record untested phases explicitly.

## Current implementation

- Puzzle player/character spatial motion, turns, block slides, settling, incoming rows, freefall, pickup following and puzzle camera response are ported from the earlier private prototype. Puzzle saved-pose and camera presentation interpolation are disabled.
- Native visual block endpoints continue to update every render. Settling, incoming-row and freefall topology commits stay inside the ordered authored stage update. Slides retain their established interaction/grid handoff. Fractional visual phases stop at their authored endpoint.
- Field walking publishes the live component directly. Church camera response advances its native producer without restoring saved poses. Scripted field yaw uses current-state elapsed response, angular wrap and authored speed limits. This work remains opt-in with CATHERINE_NATIVE_FIELD=1 while broader field/NPC validation continues.
- The Class7 boss recursive-colour response has a native elapsed-time kernel that preserves the 30 Hz recurrence at its original boundaries. Its game integration remains opt-in with CATHERINE_NATIVE_EFFECTS=1 pending live job/curve verification. Do not claim it validated from a stationary boss scene.
- Opt-in QA can lock the real maximum-up camera direction and capture exact final C3 submissions through native and legacy material paths. Ordinary Beta play has no camera override.

## Verified evidence

- Policy fixture: 280320 movement evaluations across action states, input flags and rates, plus turn, camera, field yaw, recursive fade, pause, invalid delta and lifetime checks.
- Manual common movement comparison at 30/60/120/240 FPS: matched endpoints, authored timing and fresh native positions. Autoplay discovery across campaign destinations is recorded separately; it does not validate every boss phase.
- The old 2-2 overlap trace captured two settled blocks sharing grid (3,29,18), and submitted transforms passing through the same height. Checking only incoming-row flags had missed the normal settling path.
- Ordered-commit candidate climbs at 240 FPS and uncapped reached height 44 with zero duplicate settled cells and zero draw-spacing candidates. The uncapped run captured 49424 coherent frames and 1916816 raw native submissions. A repeat with slide handoff unchanged captured 681182 submissions and also found zero candidates. The 30 FPS reference reached the same height with zero candidates.
- Precise manual 2-2 pull/push/early-next-move regression passed against 30 FPS: matching final player and block positions, no premature climb/fall, and 168-171 native slide positions versus 28 reference positions. The authored pull ending is preserved.
- All 16 campaign pickup variants passed push, pull, drop and undo at 240 FPS. They stayed attached and visible through drops of roughly 9-10 blocks; maximum attachment error was 0.0001221 units.
- Manual bar standing/walking and landing walking observed at 30/60/120/240 FPS. Fresh published positions scale with frame rate. Broader NPC, field action and camera timing acceptance remains pending.

## Remaining coverage

Boss-specific motion and phases, hazards, other modes, all field/story cameras and standing transitions, scenery, attachments, effects and interruption paths still require individual review and timing comparisons. The rare look-up overlap report needs continued regression coverage and user confirmation despite passing automated reproductions.

The campaign catalog contains 33 direct floors plus a separate earned-entry destination 5000. The first short autoplay sweep observed motion on 28 destinations. Floor 3-2 needs dialogue then autoplay reactivation; Stage 10 does not offer ordinary autoplay. Manual turn/move comparisons passed on 10-1 and 10-4; 10-2 had a fixture I/O failure, and the tested direction in 10-3 led off an edge. None of these gaps is marked complete.

Run Source/tools/native_motion_inventory.py for the effective-source inventory: 431 presentation candidates and 258 authored-clock gates. Review each gate to separate logical waits/events from spatial/visual evaluation. See Build/native-motion for live traces and validation reports. Media frame interpolation is a separate decoder feature, not native game animation.

See KNOWN-ISSUES.md for the returned-title character disappearance reported in main 1.2.2, deferred at the userâ€™s request. Native Beta work stays local; no Beta changes have been published.

The uncapped pillow regression also passed on the latest primary Beta executable, including a further field-exit observation. The recursive-colour kernel passes its 30 Hz recurrence tests; the first boss probe did not observe that job, so live acceptance is still open.
