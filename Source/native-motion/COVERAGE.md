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
- The Class7 boss recursive-colour response now preserves its actual two-stage (squared-gain) 30 Hz recurrence. Six complete live curves matched 62 authored boundaries at 240 FPS, with 675 real updates versus 87 reference updates. This verified colour-job path is enabled by default in Beta; CATHERINE_NATIVE_EFFECTS=0 retains its fallback. Unverified environment work has a separate opt-in flag. Exact vtable/caller/model ownership replaces incorrect category-field assumptions in the native path; the old fallback guard is preserved.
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

The campaign catalog contains 33 direct floors plus a separate earned-entry destination 5000. The first short autoplay sweep observed motion on 28 destinations. Floor 3-2 needs dialogue then autoplay reactivation; Stage 10 does not offer ordinary autoplay. Manual turn/move comparisons passed on 10-1 and 10-4. The correct 10-3 direction performs a skeletal-root climb; 30/240 matched its endpoint and timing, with 11/66 fresh clip times. 10-2 passes with matched endpoints, phase timing and robust measured speed (473.31 versus 473.28 units/s). The original least-squares metric weighted held 30 Hz poses by Python polling frequency; distinct-pose long-interval slopes remove that sampling bias. None of these gaps is marked complete.

Run Source/tools/native_motion_inventory.py for the effective-source inventory: 432 presentation candidates and 260 authored-clock gates. Review each gate to separate logical waits/events from spatial/visual evaluation. See Build/native-motion for live traces and validation reports. Media frame interpolation is a separate decoder feature, not native game animation.

See KNOWN-ISSUES.md for the returned-title character disappearance reported in main 1.2.2, deferred at the user’s request. Native Beta work stays local; no Beta changes have been published.

The uncapped pillow regression also passed on the latest primary Beta executable, including a further field-exit observation. The recursive-colour kernel and six complete live curves pass the 30 Hz recurrence comparison. Concurrent-job cases remain distinct from isolated curve acceptance.

Scripted-camera work now evaluates authored key tables directly from the script clock, without rendered-pose history. It is enabled by default in Beta (CATHERINE_NATIVE_SCRIPT_CAMERAS=0 retains the old sampler); clock/reset/key-channel tests pass at 30/60/120/240/1000 FPS. Live bar sampling reached static authored mode 2; real animated modes 25 and 26 have been exercised with 913/808 fresh poses over four seconds versus 120/119 at 30 FPS. Their live poses match their authored key evaluation to roughly 0.00002 units at the 95th percentile; asynchronous outliers remain distinguishable from coherent curve acceptance. Full-duration modes 11/25/26 reached their authored endpoints with 1964/2882/1542 fresh positions and 95th-percentile key-evaluation errors below 0.00005 units. These are the only three multikey modes in the 27-entry camera table; the remaining entries are static. Natural story interruption acceptance remains separate. Native field mode retires renderer history for field scopes while leaving puzzle-only actor policies separate.

Class9 environment response is a new unverified candidate. Its byte-valued RGB property keeps fractional producer state and preserves authored quantization at 30 Hz boundaries, rather than losing each high-rate fractional change. Float environment properties use current-state elapsed response. Unit comparisons against independent 30 Hz float/byte arithmetic pass within one byte; live phase and interruption checks remain open.

The 14 candidate boss-floor probes completed. Observed clip rates matched at 30/240 on 11 floors, covering 27 shared clips. Stages 10-1/2/3 did not expose a boss actor in the short probes (10-1 reached a death screen); those probes are not animation acceptance. The Archangel idle clip on 10-4 matched. Every attack and transition still needs separate coverage.

The catalog now expands actual includes and macros: 594 destinations, including 8 Babel, 11 Colosseum, 272 Rapunzel and 238 movie/event targets. Encoded movies are a separate decoder feature. Catalog presence is not coverage.

Babel initially remained at seven root positions at 240 FPS because the caption-derived scope rejected stage 301. Native admission now includes verified Babel stage 301 / floors 1-4 and Colosseum stage 501 / floors 1-11, while preserving actor/vtable/stage lifetime guards and leaving ordinary caption classification unchanged. Manual Babel single and pair-player-two comparisons passed (59/60 native root positions versus 7 reference positions), as did Colosseum stage 1 (54 versus 7). Speeds and endpoints match; remaining floors and pair interactions still need exercise.

Class9 environment probes, including a queued finale command, did not reach the environment routine. QA confirms zero calls to that specific function despite active boss skeletal motion; its runtime transition/dispatch still needs investigation. The candidate remains unverified and isolated behind CATHERINE_NATIVE_ENVIRONMENT=1, off by default.

The full optional-floor sweep caught the selector's actual representation: Babel uses stage 301 with floors 1-4, and Colosseum uses stage 501 with floors 1-11. The first prototype had admitted floor 1 only; the scope and boundary fixture have been corrected. A high-rate manual comparison now explicitly checks native scope admission, including skeletal-root actions that would otherwise hide this gap. Earlier optional-floor failures are preserved until rerun with the corrected candidate.

The scalar visual callback at 0x7000252200 now has an opt-in native continuation (CATHERINE_NATIVE_VISUALS=1). Its live scalar advances by elapsed time, while expiry and RNG reset remain on the authored clock. A fixture executes the actual guest callback and verifies two complete lifetimes, reset counts, values and pause at 30/60/120/240 FPS. Live owner identification is still pending; this candidate remains off by default.
