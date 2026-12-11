# Focused Babel checks — 11 December 2026

This supplements the earlier optional-floor entry-action sweep. Tests use private hidden games, fixed QA controllers, separate saves/settings and infinite health explicitly disabled. The reference is 30 FPS with native motion disabled; gameplay checks use 60 FPS with native motion enabled, plus a short 240 FPS action sample. No full-tower completion is claimed.

## Gameplay and cameras

- All four solo targets (Altar, Menhir, Obelisk, Axis Mundi) and all four Pair targets load and respond at both rates.
- Solo walking, turning, climbing, ledge hangs, outside corners, shimmy, pushing and pulling have matching action families and endpoints. Actual unsupported blocks fall, freeze during Babel pause phase 33 and resume correctly. The 240 FPS sample also retains normal movement timing.
- Pair players respond independently. Occupied ledges prevent climbing; moving the partner away allows it. Single and simultaneous falls reach Game Over. Retry restores both players and both remain controllable. No eligible separate assist/attack animation was established, so those are not claimed.
- All 13 selectable character rigs passed short real-input 60 FPS movement/ledge checks, with actual model identities, advancing native counters and changing skeletal palettes recorded.
- All eight camera presets have paired actual eye/target observations. Manual look, neutral recovery and pause/resume work. Natural Altar entry also reaches playable phase 32 without a loading overlay; its overview was observed at 60 FPS, without a paired natural-entry timing claim.
- Babel's special kind-4 push/pull retains its original long effort animation and full block slide at both rates. Controlled block-type setup is labelled in the evidence. The Rapunzel-specific short-effort exception was deliberately not extended to Babel.
- The normally granted Climb 2 Steps bottle consumes one charge and follows the same drink/ascent/fall/landing sequence at both rates. Drink and ascent take approximately 0.533 and 0.500 seconds respectively; native 60 FPS has twice the observed distinct moving Model positions. Ordinary movement still works afterwards.

## Entry, records and retry timing

Ordinary title → Babel → Single plays/skips the first-visit introductions through the original Start → Skip path, then enters character/tower selection and Altar. A normally earned six-step Altar run wrote its score/time to the private save through the original loss/results path. The Records screen displayed it, and an independent cold launch restored and displayed the exact same record. User saves/settings remained unchanged.

Pair Game Over arrives about 0.2 seconds sooner at 60 FPS in the tested drop sequence. Crossovers reproduce that difference with native gameplay disabled at 60 FPS and retain the slower pipeline with native enabled at 30 FPS. Source task phases poll script/job readiness; no incorrectly scaled authored death timer was demonstrated. No artificial delay or actor timing change was added.

## Clear-screen ornament presentation

The four calls in `f216010` describe 64 logical ornament parameters and a 16×4 presentation byte buffer. The local correction evaluates their current Source curves at native presentation cadence, after the original byte writes. Original logical/RNG callbacks, ages, initialization and Cpu state remain unchanged. The typed Babel clear owner, real resource/buffer identities, stage/floor, lifecycle, frame continuity, pause and legacy policies qualify the private parameter clock. No rendered-pose history is used.

The asset-free regression executes the actual producer, actual shared curve/byte writer and actual timing publisher across 30/60/120/240 FPS and uneven/zero-delta clocks. It verifies complete Cpu, guest stack, logical records, RNG and logical store order against frozen authored callbacks; only the 64 presentation bytes may change. Admission/lifecycle controls and deliberately broken variants are included. Shared campaign Goal and Q&A ornament regressions also pass.

The rebuilt local executable is `a89e80e2544c254bc42e6354d8379710679de001ab2a1b0688a49b9ef4a3ea25`. A controlled fixture replays exactly the two writes of native `f214a90` on the existing real clear widget, then lets its normal initialization/update/render lifecycle run through phases 0→3→4→6. Real Stage Clear artwork appears correctly at 30 and 60 FPS. A 60 FPS native-off crossover holds the effect bytes between authored updates; native-on supplies fresh bytes while the logical ages stay held. Independent review of a stricter 282 coherent-epoch active/exit subset finds 133 changed buffers across adjacent held-age epochs, versus zero with native presentation disabled. No memory errors were recorded.

Artificial activation of a real widget is a controlled UI fixture, not a completed Babel run or unlock proof. Setting the actor goal bit alone did not satisfy the original goal-job prerequisites; that incomplete setup is not treated as a game bug or natural clear acceptance.

## Local evidence

- `C:/catherine/experiments/babel-gameplay-20261211/`: solo, blocks, special blocks, roster and item checks.
- `C:/catherine/experiments/babel-pair-20261211/RESULTS.md`: co-op inputs, captures and exact boundaries.
- `C:/catherine/experiments/babel-pair-20261211/DEATH_SOURCE_AUDIT.md`: readiness source classification and crossover runs.
- `C:/catherine/experiments/babel-main-20261211/RESULTS.md`: natural menu entry, earned record and cold restart.
- `C:/catherine/experiments/babel-presentation-20261211/`: eight camera comparisons and natural overview.
- `Build/native-babel-clear-test/result.json`: current-source curve/producer regression and input hashes.

Remaining limits include full-tower clears, tower unlocks, every procedural arrangement and all possible co-op combinations. These focused checks are not universal Babel completion coverage.

The verified executable is installed locally as `Build/Catherine.exe`; nothing was pushed or released. Completed private QA binaries/maps/raw frames (14,555,667,331 bytes across 79 fixtures) were moved to `C:/catherine/old/babel-qa-2026-12-11/` with a manifest. PNG/JSON/save evidence remains at its original paths, with archive notices beside it. All owned test games are closed.
