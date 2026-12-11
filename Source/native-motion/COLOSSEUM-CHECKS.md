# Focused Colosseum checks — 11 December 2026

These checks use private hidden games, separate saves/settings, two fixed QA controllers and infinite health explicitly disabled. The gameplay/camera reference executable is `a89e80e2544c254bc42e6354d8379710679de001ab2a1b0688a49b9ef4a3ea25`. The rebuilt presentation candidate is `c923d55a4ec3432bc44501add00d32ebc7ec5b7bb24c87f0e7f00242f11a9994`.

## Gameplay and rounds

All eleven developer targets, 21001–21011 (native stage 501 / floors 1–11), load two controllable actors at 30 FPS with native gameplay disabled and at 60 FPS with defaults. The 44 basic movement requests have matching endpoints. Additional representative real-input checks cover turning, climbing, ledge hangs, outside-corner wrap/reversal, pushing, pulling, unsupported block falls, incoming blocks and pause/resume. A short 240 FPS raised-platform sample is included.

Both players' mirrored raised-platform strikes, struck reactions, ledge recovery, knockoffs and complete fall/round-reset paths pass. Simultaneous ordinary Drop reaches the tie branch and resets both players; both can move afterwards. Both controllers can pause and resume. Retry is disabled in this mode and was not forced.

Natural special-tile routes on floors 3/5/10/11 and the floor-6 kind-4 push/pull match the reference. A floor-7 kind-11 tile produces the same raw high-bit death state and clip 47 at both rates. A previous low-bit-only trace obscured its death classification; it was not a demonstrated movement bug. Start during the busy kind-4 effort is ignored at both rates, so that particular request is not counted as a moving-block pause test. The successful incoming/freefall pause checks are separate.

An exploratory long route appeared to chain extra movement at 60 FPS. Instrumented repeats, including raw and mapped neutral input and a zero autoplay pointer, settled correctly at both rates. No production movement correction was justified.

## Natural menus and complete matches

Ordinary title → Colosseum → original intro/pause-skip → character selection enters stage 1 normally. Through normal controller inputs, P1 won two rounds, the Rematch confirmation reset the score, P2 won two rounds, and Stage Select returned to the normal selector. Back returned to character selection. No gameplay fields or saved progress were changed. Some early capture labels describe intended actions before a menu was ready; their screenshots and phase records, rather than their labels, determine acceptance.

The rebuilt candidate also completed two real-input rounds at both 30 native-off and 60 native-default, reaching the actual phase-58 match menu with P1 at the same winner position `[1200,700,150]`. These latter fixtures use developer setup for stage 1, then intentional ordinary P2 movement/Drop twice; they are not full climbing-race routes. All native presentation counters remain zero at 30 FPS, while the 60 FPS match admits start/result roles 0–7 naturally.

## Cameras

All eleven two-player camera presets have finite actual eye/target observations at both rates. Manual stick look is ignored at both rates in this shared-camera mode. Pause freezes output and resume works in all eleven presets; these stationary observations alone do not prove follow cadence.

A separate real-input floor-1 climb raises P1 by 300 units with P2 stationary, reaching the same endpoint at both rates. Follow produces approximately twice as many actual poses at 60 FPS in the measured windows (36/72, 37/73 and 46/91). Moving follow freezes during pause and resumes afterwards. Natural 60 FPS round/winner camera motion is also recorded. No camera correction was needed.

## Native start/result effects

The remaining 36 authored-rate ornament call sites are now covered by a scoped current-curve presentation helper: eight actual producers, ten byte-buffer roles and 544 presentation bytes, under two exact typed Colosseum roots. Role 0/1 share displayed curve storage but retain distinct descriptors and parameter clocks. The final results producer has separate P1/P2 instances.

The original ages, random resets, logical callbacks, original stores and Cpu effects remain unchanged. The helper writes only each final presentation byte after the original writer, using the existing Source curve on a copied Cpu/private stack. Root/resource/descriptor/buffer identities, normalized stage/floor, lifecycle, current clock, pause, native policy and legacy guards qualify it. No rendered-pose history is used. The actual importing translation unit tracks the header dependency.

The focused regression executes all eight actual producers and the real curve/byte writer/timing publisher: 17,100 frames, 503,744 oracle evaluations and 513 edge cases. Each role independently refreshes between authored ticks. Complete Cpu, guest stack, root logical records, RNG and logical store order remain exact; only observed private helper stack ranges and the exact presentation bytes are excluded from the ledger. Inactive buffers and unused tails are checked. All fourteen deliberate broken variants are rejected. Independent source review/rerun passes. Existing Babel-clear and campaign-Goal ornament regressions also pass after integration.

Controlled real-widget fixtures replay exact native UI activation and kind/player-selector writes, then allow the original initialization/update/render lifecycle. All ten roles admit with real resources and correct visible start/advantage/victory artwork. Frame/root/sink-stable observations show native byte refreshes while complete logical records remain held. Native-off controls have zero such refreshes. These controlled UI fixtures are not match completion claims; the separate real-input candidate matches supply normal progression and natural roles 0–7 admission.

## Round-end timing correction and limits

The later source audit isolated three authored-clock omissions: the six-visit death-decision counter, terminal task/VM handoffs, and the result controller's three-second float wait (91 original visits). Those logical operations now preserve their authored visits. Spatial/resource/widget producers remain native, with no fixed total delay or saved output-pose history. VM completion uses the resolved VM, flow and retained native job as identity; its callback argument is a reused stack reference and cannot identify a persistent job.

The first combined candidate exposed that reused-reference mistake and stalled at the completed VM. It was rejected, then covered by the actual native scheduler caller with interleaved jobs sharing the same scratch reference. The corrected full callback suite passes 185 cases and eleven negative controls; counter and results suites pass 82 and 79 cases respectively. The existing ten-role native ornament suite still passes its exact logical/Cpu/RNG/store ledger checks.

Clean image `f7e1f2d5` passes nine serial live cases: ordinary 30/60/240, native-off 60, mirrored P2 knockoff, draws at 30/60, and two successive natural rounds through the final match menu at both rates. Roots 3/4/5 retire and completion caches empty. Contact-to-reset is 200 authored ticks at 30 and 199 at 60/240, within one original tick of input/sampling alignment. Ordinary root-3 phase 55 is exactly 123 ticks at each rate; actual root-5 draws use 77 ticks at both 30/60. Root 4 runs under task 57 and retains its original fallback: its final-menu lifecycle passes, with no normalized-timing claim. Roles 4/5 each change on 113 non-authored render frames in the 60 FPS capture, preserving native presentation. All owned games close with protected data unchanged. Final evidence: `C:/catherine/experiments/functional-colosseum-terminal-20261211/RESULTS.md` and `acceptance.json`.

Reset-to-playable readiness still varies slightly with render cadence. The source polls start-controller/resource/widget readiness and existing SDK-delta thresholds there; no further incorrectly scaled countdown was demonstrated. It is not padded to force identical load-ready timestamps. Full matches/climbing goals on every layout, every contact combination and simultaneous strike priority are not claimed. Controlled item-use follow-up is recorded below.

One parallel presentation reference failed before game initialization when Windows could not reserve guest heap/alias ranges (error 487); its log is retained, and a fresh serial reference passed. It is excluded from functional acceptance. Preliminary non-coherent observer records are likewise retained separately, not treated as gameplay failures.

## Evidence

- `C:/catherine/experiments/colosseum-gameplay-20261211/`: floor sweep, blocks, special tiles and input-quality evidence.
- `C:/catherine/experiments/colosseum-contact-20261211/RESULTS.md`: mirrored strikes, falls, ties and terminal crossover.
- `C:/catherine/experiments/colosseum-presentation-20261211/FINDINGS.md`: camera profiles, exact roles, controlled setup and live buffer evidence.
- `C:/catherine/experiments/colosseum-main-20261211/`: ordinary menu journal/captures, complete candidate matches, `match-acceptance.json` and independently recomputed `root-live-review.json`.
- `Build/native-colosseum-test/result.json`: actual-source regression, fourteen negative controls and input hashes.

All accepted game fixtures protect and validate user saves/settings. No GitHub push or release is part of this local check.

The final combined `f7e1f2d5` candidate is installed as `Build/Catherine.exe`. All owned test games are closed. Completed private executable/map/raw-frame copies from the earlier presentation pass (13,512,757,643 bytes across 73 fixtures) were moved to `C:/catherine/old/colosseum-qa-2026-12-11/`, with a manifest. Later functional-check artifacts are under `C:/catherine/old/functional-qa-2026-12-11/`. PNG/JSON/save evidence remains at its original paths with archive notices.

## Shared item-use correction and controlled acceptance

Later checks construct native pickups on a player's actual supporting block through the existing QA mailbox, then collect/use them with ordinary input. They do not write player, inventory or save fields. This closes the interaction coverage gap above for seven exact usable types; natural item availability on a particular Colosseum layout is not asserted.

The baseline exposed a shared high-refresh omission: item IDs 6, 21, 25 and 26 reached the use event after about 0.267 seconds at 60 FPS instead of 0.533 seconds at 30. IDs 4, 5 and 7 already used the correct authored clock. Native-off 60 reproduced the defect. The original shared item-age guard now admits the four source-proven missing branches, retaining its existing player/state/stage/lifecycle qualifications. Clip and spatial producers remain native.

Candidate `9ccae8b0` passes nine clean serial live cases at measured near-60 SDK deltas: seven P1 types, native-off item 6, and P2 item 26. All sixteen authored age values occur before exactly one consume event. Existing stock, follow-on jump/recovery and final endpoints agree with the 30 FPS references. The four corrected intervals are 0.5166–0.5353 seconds, within the expected authored tick alignment; P2 item 26 is 0.53290 versus 0.53285 seconds. Protected per-file save/settings hashes remain unchanged. Earlier overloaded parallel attempts and failed shared-hash validations are excluded.

The actual main8 item-update branch, actual native counter and actual spatial classifier pass 56 paired P1/P2/native-on/off cases. The broader guard matrix checks all item IDs 0–31 and clock/type/registration/stage exclusions. Evidence: `C:/catherine/experiments/functional-items-20261211/ITEM-FIX.md`, `item-fix-acceptance.json`, `Source/tests/native_item_use_test.py` and `Source/tests/native_motion_reaction_test.py`.

A final source check found a fifth omitted item: stored type 2 uses the separate clip 74 / `0x10000001` branch. Its natural use requires an empty target cell; moving Right once establishes that condition. The old paired action lasts 0.69717 seconds at 30 and 0.35029 at 60, with all 21 authored age values. Type 2 now shares the existing type-1 authored counter qualification. The actual callback suite includes its native event/placement prefix and now passes 64 cases. Full live acceptance of this last branch is recorded separately on the final combined image.

On final `f7e1f2d5`, that complete type-2 action takes 0.71601 seconds at measured near-60 SDK cadence, within one original tick of the 0.69717 reference. All 21 ages occur, one item is consumed, a real native block appears in the previously empty target cell, and the player returns idle at the matching endpoint. Private user data is unchanged. Evidence: `C:/catherine/experiments/functional-items-20261211/id2-final-acceptance.json`.
