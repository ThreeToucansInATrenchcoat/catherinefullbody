# Rapunzel focused gameplay checks — 11 December 2026

Initial focused gameplay executable: `3982c7032b22652918bb27f01de8fb3919e25ed2bb880765e7185d4d520fd701`. The later lifecycle correction below is included in the current local `f7e1f2d5` main executable.

The reference uses 30 FPS with native motion disabled. Native comparisons use 60 FPS, with additional 240 FPS movement/fall checks. Tests run in hidden private copies with infinite health disabled. Ordinary gameplay acceptance uses real controller input; controlled setup exceptions are identified separately.

## Accepted checks

| Part | Coverage |
| --- | --- |
| Developer entry | Visible floor 1/2 loading, ordinary title and campaign-stage entry, repeated floor changes, movement after loading. |
| Player movement | Turning, walking, pushing, pulling, hanging sideways, ledge climbing, stepping up/down and outside-corner hanging turns in both directions. Matching endpoints and authored timing. |
| Ordinary blocks | Complete 150-unit push/pull trajectories, standing support, edge/drop behavior and falling speed at 30/60/240 FPS. |
| Cracked blocks | Red one-use and purple two-use blocks: traversal, deterioration, collapse and correct support after returning. |
| Other blocks/hazards | Immovable push/pull rejection, ice sliding and black-hole failure at 30/60 FPS. |
| Buried special interaction | Controlled kind-4 setup covers all four special push/pull clips, including authored low-ceiling geometry. Full slide, early actor release, 150-unit endpoints, power and undo agree at 30/60 FPS. |
| Connected Remix pieces | Horizontal pull; mixed settling/freefall; pause/resume; upper-member transition into freefall; complete landing with matching grid, group and positions. |
| Camera | Natural right-stick look and natural floor-clear-to-next-floor overview. Same path/endpoints, more fresh native positions. |
| Rules | Power consumption, undo restoration/history limit, pause/cancel, fall failure, zero-power behavior and Continue/No at zero credits. |
| Completion | Classic floor 1 completed normally: three pulls, seven power remaining, 1,000 grade bonus plus 350 power bonus, total score 1,350. Natural floor 2 entry and movement passed. |
| Pickup | Natural Remix ribbon collection at 30/60 FPS: score 0→300, pickup disappears, expected position and power. |
| Cabinet and saving | Ordinary Night 6 cabinet entry, initial credit setup, Free Play Continue, floor completion, quit back to bar, normal campaign save, cold load and re-entry with floor 2 still unlocked. |
| Finite credits | Separate controlled clone clears only the Free Play flag; ordinary Play spends 3→2 and Continue spends 2→1, with a correct playable respawn. |
| Campaign regression | Campaign 2-2 manual push/pull, early next-move request, occupancy/support checks and finite transforms passed after the shared block changes. |

## Fixes found during these checks

Native blocks could continue falling during the native puzzle pause phase. Extra block updates now respect the typed puzzle task's pause state.

A connected Remix piece could shear because its lower members used continuous freefall while an upper member used cell-by-cell settling. The final native transform publication now preserves the original cell-height offsets against the lowest member's current native transform throughout the linked fall lifetime. This includes the transition where the upper member also enters freefall. Topology and collision clocks retain their original transactions.

The first candidate fixed pause and settling but failed the later freefall transition. That failed evidence is retained. Candidate `19095700` maintains exactly 150 units of separation across 263 coherent resumed samples, including 215 samples after the upper member becomes freefall. Its linked landing matches the 30 FPS endpoint; the observed moving span is 1.2945 versus 1.2971 seconds. The latest `3982c703` repeats the full T pause/resume check: 134 frozen pause samples and 254 coherent resumed samples maintain exactly 150 units, including 216 samples after the upper member becomes freefall.

A controlled kind-4 interaction test also exposed a timing error. Its block has an authored long slide, while the character's effort clip and release are much shorter. The Rapunzel-specific qualification now preserves that original ordering instead of normalizing the whole slide to the clip. Fixed-window 30/60 comparisons match the 150-unit endpoint, roughly 1.58-second slide and roughly 0.4-second actor release; native motion supplies 93 positions versus 47. Only the accessible test block's type field was changed in each private setup. The original kind-4 mesh appearance and a natural encounter with its buried cells are not part of that assertion.

## Evidence

- `Build/native-motion/rapunzel-parts-comparison.json`
- `Build/native-motion/rapunzel-corner-comparison.json`
- `Build/native-motion/rapunzel-loader-fixed-result.json`
- `Build/native-motion/rapunzel-candidate-campaign-interactions/interaction-60-validation.json`
- `C:/catherine/experiments/rapunzel-rules-20261211/RESULTS.json`
- `C:/catherine/experiments/rapunzel-rules-20261211/NATURAL_RESULTS.md`
- `C:/catherine/experiments/rapunzel-parts-special-20261211/FINDINGS.md`
- `C:/catherine/experiments/rapunzel-parts-special-20261211/final-acceptance.json`
- `C:/catherine/experiments/rapunzel-parts-special-20261211/latest-linked-smoke-3982c703.json`
- `C:/catherine/experiments/rapunzel-linked-fix-20261211/final-focused.patch`
- `C:/catherine/experiments/rapunzel-linked-fix-20261211/kind4-controlled-final-comparison.json`

Earlier all-272-destination results cover one entry action per destination on an older executable. They do not establish complete solutions or visual acceptance on every floor.

## Remaining verification limits

The six kind-4 cells in Classic Extra floor 24 are buried beneath immovable structure. Their natural interaction and original mesh appearance have not been exercised; the distinct interaction logic is covered by controlled private fixtures.

The developer-warp lifecycle regression below now covers changing floors from the actual failure/Continue screen at both 30 and 60 FPS.

The normal cabinet/save cycle and the separate controlled finite-credit setup are recorded in NATURAL_RESULTS.md. The 1,350-point run did not beat the existing 151,400 high score, so high-score replacement is not asserted. Complete book endings and every possible hazard/action combination are outside this representative check.

Disposable executable/map/raw-PPM copies from the completed private Rapunzel fixtures are archived under `C:/catherine/old/rapunzel-qa-2026-12-11`, with a file manifest there. PNG and JSON evidence remains at its recorded location. The current executable and the genuinely earned private save are retained.

## Repeated developer-warp lifecycle correction

The later `c923d55a` baseline reproduced a real crash at both rates: enter a ledge hang on Classic floor 1, then use the developer overlay to load floor 2. Rapunzel retains its player/model across puzzle roots. The direct warp bypassed ordinary native stage-restore cleanup, so a timed hanging effect could expire after its referenced scene had already been recycled.

The direct loader now drains that retained player's native timed-effect list before enqueueing the scene change, using the same native operation as ordinary restore. Typed world/stage/player/effect ownership guards restrict the operation to a live Rapunzel puzzle. A full copied Cpu preserves the caller context; unrelated roots, stages, empty lists and pending transitions retain their original path.

Candidate `a6461a4f` passes 20 shared-session developer warps: ten each at 30 native-off and 60 native-default. This includes repeated real ledge hangs, a pull followed by a warp, loading while the natural Remix T group falls, and loading from the visible failure/Continue screen. Every destination becomes playable; final screenshots show Stage 3 without a loading cover, and post-warp input enters a fresh hang. Private user-data validations pass. This does not assert interruption during the short pull animation itself.

Evidence: `C:/catherine/experiments/functional-rapunzel-warp-20261211/RESULTS.md`, `acceptance.json`, and the actual-wrapper/full-Cpu fixture in `Source/tests/rapunzel_warp_lifecycle_test.py`.

The final combined `f7e1f2d5` image repeats the formerly fatal hang-to-floor-2 load, clears the actual nonempty retained effect list, reaches playable phase 32 and responds to fresh directional input. The final screenshot shows the visible Stage 2 board without a loading cover; private user data is unchanged. Evidence: `final-f7e1f2-smoke-60.json` beside the report above.
