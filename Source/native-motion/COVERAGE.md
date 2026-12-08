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
- Registered-player falls preserve the authored initial downward impulse across fractional renders. Real controller knock-offs pass at 60/120/240/uncapped and for the second player at 240; the later death-placement mismatch remains separate.
- Field walking publishes the live component directly. Church camera response advances its native producer without restoring saved poses. Scripted field yaw uses current-state elapsed response, angular wrap and the authored minimum angular step. The validated field producers now default on in Beta; CATHERINE_NATIVE_FIELD=0 retains the legacy path. Default-configuration live checks and broader natural story coverage continue.
- The Class7 boss recursive-colour response now preserves its actual two-stage (squared-gain) 30 Hz recurrence. Six complete live curves matched 62 authored boundaries at 240 FPS, with 675 real updates versus 87 reference updates. This verified colour-job path is enabled by default in Beta; CATHERINE_NATIVE_EFFECTS=0 retains its fallback. The environment response has a separate override; its actual callback property/lifecycle tests pass, while natural boss-phase coverage remains open. Exact vtable/caller/model ownership replaces incorrect category-field assumptions in the native path; the old fallback guard is preserved.
- Opt-in QA can lock the real maximum-up camera direction and capture exact final C3 submissions through native and legacy material paths. Ordinary Beta play has no camera override.

## Current scope and limitations

The current Beta defaults enable puzzle motion/camera/blocks/characters, field producers, scripted camera tables, the verified Class7 colour response, Class9 environment properties and the ranking-screen scalar callback. Each has an explicit override for the legacy comparison. The environment and scalar callback fixtures do not replace natural phase coverage; the live Class9 recovery sequence remains unobserved. The new waypoint camera passes its actual-callback fixture but has not been reached by the live request probe.

Default field operation passed six live bar/landing cases with interpolation disabled and coherent component/model positions equal. Four further live cases with CATHERINE_NATIVE_FIELD=0 confirm zero native updates and restoration of the high-rate legacy presentation clock. See field-default-admission-acceptance.json, field-default-phase-acceptance.json and field-legacy-override-acceptance.json under Build/native-motion.

The all-floor Rapunzel run uses a fixed executable and resumable fresh processes. Reference capture alone is not native acceptance. Keep its reports and running process intact; do not overwrite Catherine2.exe or its map until that run ends.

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

See KNOWN-ISSUES.md for the returned-title character disappearance reported in main 1.2.2, deferred at the user's request. Native Beta work stays local; no Beta changes have been published.

## Investigation history (older defaults are superseded above)

The uncapped pillow regression also passed on the latest primary Beta executable, including a further field-exit observation. The recursive-colour kernel and six complete live curves pass the 30 Hz recurrence comparison. Concurrent-job cases remain distinct from isolated curve acceptance.

Scripted-camera work now evaluates authored key tables directly from the script clock, without rendered-pose history. It is enabled by default in Beta (CATHERINE_NATIVE_SCRIPT_CAMERAS=0 retains the old sampler); clock/reset/key-channel tests pass at 30/60/120/240/1000 FPS. Live bar sampling reached static authored mode 2; real animated modes 25 and 26 have been exercised with 913/808 fresh poses over four seconds versus 120/119 at 30 FPS. Their live poses match their authored key evaluation to roughly 0.00002 units at the 95th percentile; asynchronous outliers remain distinguishable from coherent curve acceptance. Full-duration modes 11/25/26 reached their authored endpoints with 1964/2882/1542 fresh positions and 95th-percentile key-evaluation errors below 0.00005 units. These are the only three multikey modes in the 27-entry camera table; the remaining entries are static. Natural story interruption acceptance remains separate. Native field mode retires renderer history for field scopes while leaving puzzle-only actor policies separate.

Class9 environment response is a new unverified candidate. Its byte-valued RGB property keeps fractional producer state and preserves authored quantization at 30 Hz boundaries, rather than losing each high-rate fractional change. Float environment properties use current-state elapsed response. Unit comparisons against independent 30 Hz float/byte arithmetic pass within one byte; live phase and interruption checks remain open.

The 14 candidate boss-floor probes completed. Observed clip rates matched at 30/240 on 11 floors, covering 27 shared clips. Stages 10-1/2/3 did not expose a boss actor in the short probes (10-1 reached a death screen); those probes are not animation acceptance. The Archangel idle clip on 10-4 matched. Every attack and transition still needs separate coverage.

The catalog now expands actual includes and macros: 594 destinations, including 8 Babel, 11 Colosseum, 272 Rapunzel and 238 movie/event targets. Encoded movies are a separate decoder feature. Catalog presence is not coverage.

Babel initially remained at seven root positions at 240 FPS because the caption-derived scope rejected stage 301. Native admission now includes verified Babel stage 301 / floors 1-4 and Colosseum stage 501 / floors 1-11, while preserving actor/vtable/stage lifetime guards and leaving ordinary caption classification unchanged. Manual Babel single and pair-player-two comparisons passed (59/60 native root positions versus 7 reference positions), as did Colosseum stage 1 (54 versus 7). Speeds and endpoints match; remaining floors and pair interactions still need exercise.

Class9 environment probes, including a queued finale command, did not reach the environment routine. QA confirms zero calls to that specific function despite active boss skeletal motion; its runtime transition/dispatch still needs investigation. The candidate remains unverified and isolated behind CATHERINE_NATIVE_ENVIRONMENT=1, off by default.

The full optional-floor sweep caught the selector's actual representation: Babel uses stage 301 with floors 1-4, and Colosseum uses stage 501 with floors 1-11. The first prototype had admitted floor 1 only; the scope and boundary fixture have been corrected. A high-rate manual comparison now explicitly checks native scope admission, including skeletal-root actions that would otherwise hide this gap. Earlier optional-floor failures are preserved until rerun with the corrected candidate.

The scalar visual callback at 0x7000252200 now has an opt-in native continuation (CATHERINE_NATIVE_VISUALS=1). Its live scalar advances by elapsed time, while expiry and RNG reset remain on the authored clock. A fixture executes the actual guest callback and verifies two complete lifetimes, reset counts, values and pause at 30/60/120/240 FPS. Live owner identification is still pending; this candidate remains off by default.

## Performance pass after native coverage

User request, 2026-12-08: once native coverage is complete, optimise the Beta. The user reports roughly 200 FPS lost in the first test level. Preserve native movement, timing and input behaviour; do not reintroduce render-pose interpolation to regain FPS.

Benchmark released 1.2.2 versus the final native candidate on the initial puzzle cases (1-1, blocks 2-1, sheep 2-2) using identical assets, resolution, graphics, camera and input sequences. Measure frame time and CPU/GPU work, not just FPS. Run these benchmarks sequentially with no concurrent QA games. Profile moving characters/blocks and idle scenes separately, then target the measured costs. Main remains unchanged.

A concrete performance hypothesis for the later optimisation pass: direct_speed.cpp currently uses catherine_host_read (ReadProcessMemory on Windows) for every guarded read, including repeated actor-policy and per-frame scope checks. Existing renderer paths already have a guarded in-process copy leaf. Profile the syscall/read count and compare an equivalent guarded reader before deciding; this is not yet a measured explanation of the reported regression.

All 34 optional single-action floor/player comparisons now pass: 8 Babel P1, 4 Babel P2, 11 Colosseum P1 and 11 Colosseum P2. This includes stationary-anchor hanging clips on Colosseum floors 3/8 and the valid upward climb on floor 7. Pair interactions remain separate. Evidence: Build/native-motion/optional-manual-acceptance.json.

Live controlled NPC targets in both bar 5100 and landing 5001 now pass 30/240 position and yaw timing. The first comparison exposed a maximum-versus-minimum angular-step error; the corrected response preserves the proportional turn and constant-speed tail. The 240 FPS runs published 674/713 fresh positions versus 91 at 30 FPS. Natural story paths remain separate, and the field candidate remains opt-in.

Optional reaction-counter admission now includes Babel stage 301/floors 1-4 and Colosseum stage 501/floors 1-11. Campaign, actor registration, vtable, authored-tick, NPC-stack and mode guards remain intact. The production guard fixture passes 168000 cases across both players and all stage/floor boundaries; live reaction coverage is still in progress.

The real two-player Colosseum edge-approach exercise reaches a knock-off, hanging and death sequence in both 30/240 runs. A difference in post-knock-off vertical placement requires investigation before accepting this path. Keep it separate from the already validated single-player movements and block landings; no speculative gameplay fix has been applied.

The raised-platform Colosseum contact regression now passes with each player taking the hit. The original native struck reaction lasted about 0.01 seconds versus 0.10 seconds at 30 FPS because action 13 was omitted from the contact guard. The exact registered-player contact signature now admits actions 12/13; other actions retain their previous policy. Both real-input mirrored sequences compare reaction, attack, movement and climb timing plus both final positions. Evidence: Build/native-motion/pair-contact-corrected-p1.json and pair-contact-corrected-p2.json. The earlier off-edge/death observation remains separate.

The full 19-destination field stand/walk sweep completed: 14 passed. Earned day-2 bar 8304071 timed out in readiness at 30 FPS; landing 5976709 needs a loader/actor-lifetime follow-up. Landings 3247609, 3452446 and 7678067 exceeded the strict endpoint comparison by 20.4/23.1/21.2 units. Their first motion begins earlier at high refresh, so input latency and camera-relative trajectory need to be separated from speed before deciding whether these are producer defects. No tolerance was relaxed, and field mode stays opt-in.

NPC clip-clock acceptance now covers 41 shared model/clip combinations in bar 5100 and landing 5001, all within 1% of the 30 FPS rate. These are independently grouped live owners; stale roster entries and short discontinuous clips are excluded. Evidence: Build/native-motion/field-npc-clip-validation.json. A broader field actor sweep is in progress.

A longer 160-second stage 9-6 autoplay observation reached player height 15375 and captured 35009 boss updates / 24865 distinct positions. The actor's clip remained 0, so this does not add attack-clip acceptance or prove the environment finale. Boss phase coverage remains open.

The broader 14-destination field roster completed at 30/240 FPS. Eleven populated scenes supplied 183 shared NPC model/clip combinations; all measured clip rates match within 2.82%. Three earned landing fixtures exposed only the player and do not count as NPC coverage. Evidence: Build/native-motion/field-npc-14-scene-clip-validation.json.

The current candidate also passed the precise manual 2-2 push/pull regression with 170 distinct slide positions and matching final occupancy. The acceptance tool now compares tuple/list vectors consistently; its saved live trace passes the same semantic assertions.

The Class9 diagnostic now records callback entry/exit and native phase state without changing gameplay. A controlled transition reached real init/update once, then the ordinary controller restored idle before the fade. That forced-transition hook has been removed from the candidate and archived under Build/native-motion/old. Natural goal-sequence follow-up remains in progress; this path is still not accepted or enabled.

A natural 65-second hard-mode stage 9-6 observation without autoplay also recorded zero Class9 environment callbacks. The forced transition remains removed. Earlier autoplay reached an intermediate goal/checkpoint prompt, not verified complete boss-phase coverage; these runs do not justify enabling the environment candidate.

The first Rapunzel manual comparison found a real scope gap: Classic floor 2 uses stage 701/floor 2, with the same registered player/vtable/methods as other puzzles, but native scope was rejected. A 12-destination discovery across all four books confirms stages 701/702, mode 2, ordinary floors through 64 and alternate layouts starting at 65. Native admission now includes their bounded 1-68 range, while ordinary caption classification remains unchanged. The corresponding player reaction stage guard retains all registration/clock/mode checks. Boundary fixtures now cover 806400 reaction cases; live Rapunzel movement acceptance is pending the new build.

Coherent producer-thread field snapshots replace mixed-frame position/clip reads in the follow-up walk probe. They confirm a start-up path discrepancy still needs review. Manual field yaw had been scaling an already-clamped step; the candidate now uses the same authored proportional/minimum-step response already validated for NPC yaw, restricted to the exact registered walking owners. Field mode stays opt-in pending live comparisons.

The actual Class9 recovery callback fixture exposed a further byte-rounding bug in the opt-in candidate: display brightness diverged at 60 FPS by the second authored boundary even though RGB kept fractional state. Brightness now retains its own fractional response with authored 30 Hz rounding, owner/model lifetime and once-per-frame publication. The real callback matches RGB, brightness, fog and light over 90 authored boundaries at 30/60/120/240 FPS, including pause. This is callback/property acceptance; natural boss transition/interruption coverage remains open, and the environment flag stays off by default.

The corrected manual field yaw comparison observes roughly 220 native poses versus 27 reference poses in the three late landings, with component and published positions exactly equal in coherent snapshots. Measured distance per animation second differs by about 1-2% on those paths; fixed wall-time input endpoints still differ because start-up/camera timing has not been accepted. The bar endpoint differs by 0.57 units. Field mode remains opt-in.

All 16 Rapunzel boundary/layout cases across Classic, Classic Extra, Remix and Remix Extra now pass real-input 30/240 comparisons. Seven first attempts faced a blocked direction at 30 FPS and passed after selecting a usable reference direction; those blocked attempts remain recorded. Native scope is admitted, action timing/endpoints match, and native positions or stationary-anchor clip clocks are fresh. Evidence: Build/native-motion/rapunzel-boundary-acceptance.json. This covers the tested actions on these 16 cases, not all 272 floors or every action. A shared-session sweep is being prepared to cover the remaining floors and reload lifetime reuse.

The recovery callback fixture additionally exercises the real init, completion-to-pending-idle and exit reset branches, and verifies pause freezes all four properties. The production brightness wrapper fixture independently checks duplicate-frame publication, an external source change, owner model reuse, invalid byte inputs, vtable rejection and reset. Natural scene-transition coverage remains separate.

The three-case shared-session Rapunzel smoke passed. The attempted full shared-session sweep later crashed on repeated developer warps in its 30 FPS reference with native motion disabled; it did not reach high-rate acceptance. See KNOWN-ISSUES.md. The all-floor runner now supports fresh isolated processes by default and hash-checked resume, preserving failures and completed observations. This avoids treating a developer-loader failure as a native animation mismatch.

A separate puzzle waypoint-camera callback (f_7000132e10) still held its active traversal at 30 Hz. The candidate now advances its current waypoint phase by elapsed time, publishes native positions, and keeps waypoint handoffs on the ordered authored tick. A fixture runs the actual callback over five path geometries at 30/60/120/240 FPS, checking endpoints, reference timing within one authored tick, fresh off-tick positions and pause. Natural live camera-path acceptance remains pending.

The landing follow-up identified the exact sampling order: adjacent coherent records show the SDK advances by the preceding publication's recorded delta. Comparing completed animation phases, rather than a pre-SDK clock against a post-producer root, passes the unchanged 20-unit authored-step limit on all four measured landing paths. Measured path rates differ by at most 2.3%; all recorded component/model positions agree. Evidence: Build/native-motion/field-landing-phase-acceptance.json. Input-to-stop latency remains deliberately separate from clip timing. The verified field producers now default on in Beta; explicit override 0 still works, and default live checks are in progress.

After the stronger real-callback tests exposed and fixed brightness rounding, the Class9 environment and scalar visual producers now default on in Beta. Their override flags remain available with value 0. Environment tests cover all four properties plus init/pause/completion/exit and owner/model/source lifetime guards; scalar tests cover two full authored lifetimes, RNG resets and pause. Neither test is presented as observation of every natural boss phase or identification of every scalar owner. Earlier entries describe the previous opt-in stage of this work.

The scalar callback metadata is now identified: the owner is an embedded ranking-screen visual, and the containing task registers as ranking_coliseum. Its parent dispatch reaches f_7000252800 from f_7000253220, with per-object virtual calls to f_7000252200. The task name and vtable were read from a private process (Build/native-motion/scalar-metadata.json). Natural leaderboard invocation/cadence is still pending; earlier puzzle/bar probes were the wrong scenes and do not count as scalar coverage.

The original edge knock-off still reproduces on the current Beta after the separate raised-platform contact fix. At 30/240, the player enters the same fall/action/clip family, but the death-transition height can differ by a whole grid cell. This is not accepted as equivalent timing. A new opt-in producer-thread player trace records state, logical grid, current position, clip and delta together before/after the update; it does not modify actor state. The QA command supports --coherent --observe-only to retain these failed sequences without reporting a pass.

The coherent edge trace confirms that fall speed 30 is replaced with speed 10 before the next high-rate actor update, whereas the reference consumes the initial 30 for a full authored frame. The candidate preserves the remaining impulse time in the velocity producer, restricted to the registered player fall/action signature. Kernel comparisons at 30/60/120/240/1000 FPS match the analytic 30 Hz piecewise displacement, including pause; live fall acceptance remains pending. The separate death placement discrepancy is not marked fixed.

The environment wrapper tests found another ordering issue: brightness and RGB shared the same frame marker, so publishing brightness first could suppress that frame's RGB update. Each property now tracks its own publication epoch, and RGB respects an external colour change in the same frame. The added test failed on the old wrapper and passes with the correction at 60/120/240 FPS. The actual recovery-callback lifecycle test still passes.

The first live impulse candidate did not reproduce the kernel's intended response: the exact production admission/dispatch still falls back during this Colosseum sequence. Keep that live test failed (Build/native-motion/pair-edge-impulse-analysis.json). The added coherent diagnostic now also records the fall callback's internal state, so the cause can be identified before changing its ownership guards. No claim is made that the live fall discrepancy is fixed.

The internal fall trace explains the failed impulse admission: the live callback temporarily sets bit 0 of its flags while querying death eligibility, then clears it before the outer update snapshot. The exact fall signature now admits flags 0/1 while still rejecting every other flag and keeping registered-player/vtable/model/state/action checks. The production wrapper test now reproduces that internal flags transition rather than testing only the outer flags. Live validation is being rerun.

The admitted fall impulse now passes coherent live comparisons against the unchanged 30 FPS authored displacement at 60/120/240/uncapped. P1 supplies 16/32/62/216 fresh fall frames respectively, with maximum continuous-path error below 0.009 units; the mirrored P2 240 FPS case supplies 61 fresh frames and error below 0.004. Every comparison retains shared authored boundaries and zero missing coherent records. Evidence: pair-edge-impulse-p1-acceptance.json and pair-edge-impulse-p2-acceptance.json. These checks deliberately stop before the separate death-placement transition; they do not accept the final ongoing-freefall endpoint.

The additional bar stand/walk default-settings probe confirms that this specific booth transition uses a static authored camera mode 2: both 30/240 observe the same two camera positions, rather than a hidden moving curve. The native scripted sampler runs at 240 and field presentation history remains disabled. This fixture is not presented as coverage of every stool/seat or natural animated camera transition. Evidence: bar-stand-native-defaults.json.

The natural boss hold sweep (autoplay off, ordinary AI running) is in progress. Its first four floors (2-3, 3-3, 4-2, 5-3) compare five shared clips each with no rate failures and substantially more native position/clip samples. This adds natural observed phases, not every attack/death. The fixed C1 test build predates the unrelated fall-impulse correction; its boss paths match the current candidate.
