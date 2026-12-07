# Beta Branch: native motion

The Beta Branch replaces saved 30 Hz presentation-pose blending with native
animation and transform evaluation at the actual frame rate. Game speed and
authored timing are compared with 30 FPS with presentation interpolation off.

## Acceptance checks

- Compare action duration, travelled distance, landing and collision state at
  30, 60, 120, 240 FPS and uncapped.
- Check real input as well as autoplay; autoplay does not cover manual controls.
- Check transitions, interruption, pause, undo, reload, object deletion and reuse.
- Check attachments and effects against the updated parent transform.
- Record the destination, difficulty, actor/action, evidence and unresolved gaps.
- Do not mark a system complete from a stationary scene or a successful load.

## Current status

The earlier puzzle prototype is ported into this branch. Its previous private
tests cover ordinary player/character motion, turns, block push/pull/drop,
incoming rows and campaign pickups. The new branch build and broader coverage
are still being verified.

The intermittent overlapping blocks seen above Sheep Test 2-2 remain under
investigation. The temporary forced-camera diagnostic is separate from the
normal Beta build.

Boss-specific motion, hazards, other game modes, bar and other field cameras,
standing up, scenery, attachments, and effects require individual audit and
timing comparisons. They are not yet claimed to be converted or validated.

Run `python Source/tools/native_motion_inventory.py` to regenerate the active
presentation-path and developer-destination inventory under Build/native-motion.
Loading a destination is only setup for a test, not proof of full coverage.

## Local progress on 2026-12-07

Beta is based on production main 25b64d8 (1.2.2). Native motion changes remain local to Beta. See KNOWN-ISSUES.md for the independently reproduced returned-title bug, deferred by the user.

The corrected South-button autoplay smoke test exercises actual player, sheep, block and camera updates in 2-2. The campaign sweep contains 33 direct floors and the separate 5000 earned-entry destination; observation is not phase/timing acceptance. The Rin tutorial in 3-2 requires longer dialogue advancement.

The opt-in CATHERINE_NATIVE_FIELD=1 path publishes current walking state directly in the bar and landings, advances the church camera producer without restoring saved poses, and replaces scripted field yaw sampling with current-state elapsed response and speed limits. It remains opt-in during timing and transition verification. Initial manual tests compare bar standing/walking and landing walking at 30 and 240 FPS; published moving positions increase from 28 to 213 in the bar and from 26 to 201 in the landing. This does not establish every field action or NPC as validated.

The maximum-up falling-row audit reached height 44 in 2-2. A continuous physical snapshot stream found no overlapping incoming rows in that run. Exact final C3 uploads are now captured through both legacy and native material paths, including provenance bypasses; visual overlap remains unresolved until geometry and capture review. The camera override requires CATHERINE_QA_NATIVE_CAMERA and an explicit QA mode; normal Beta play is unaffected.

The static inventory now includes 258 authored-clock gates as well as 431 presentation candidates. Gates must be reviewed individually: authored waits and logical events must not accelerate when their visual motion is converted.

## Falling-block topology candidate

The original 240 FPS trace beta-falling-240-1796684286780733600 captured 18 spacing candidates, including the same column at Y=4350 with a second block descending through it. The physical stream confirmed two settled instances sharing grid (3,29,18). The incoming-row-only spacing check missed this normal settling path.

The candidate defers endpoint topology commits for shake/settle, slides, incoming rows and freefall to the authored ordered stage pass while continuing to evaluate and publish visual endpoints every render. Fractional visual phase is clamped to the authored duration; logical counters remain separate. The first candidate 240 FPS run beta-falling-240-1796684800636358200 reached height44, recorded 18248 coherent frames and 673524 draw submissions, with zero settled duplicate-cell frames and zero spacing candidates. The 30 FPS reference beta-falling-30-1796684778882247300 also reached height44 with zero duplicate cells and zero spacing candidates. Both draw traces contain only raw native matrices, with no interpolation-clock flag. Uncapped and manual regression checks remain pending; do not call the rare report fully resolved from one run.

Field response tests additionally cover 60 and 120 FPS manual bar/landing walking. Scripted NPC yaw now has a native current-state response, wrap handling and an authored angular speed limit; 30 FPS is preserved exactly. Field mode is still opt-in while broader scene/action validation is pending.
