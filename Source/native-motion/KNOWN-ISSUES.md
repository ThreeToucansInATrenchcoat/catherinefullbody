# Beta Branch: known issues

## Native Stage 9-6 autoplay can stop at an intermediate point

In the private Safety 9-6 comparison on the same f3f95f1e build, 240 FPS shows the type-84 end-of-autoplay notice at progress 103 / player (1200,15375,5850). The 30 FPS route continues to the progress-114 test stop without that notice. Confirming and starting autoplay again lets the native route continue higher, so the notice does not establish full floor completion. Treat this as a route/decision timing regression candidate until traced; the successful natural boss recovery comparison does not validate it. Evidence: Build/native-motion/class9-natural-recovery-acceptance.json and its raw 30/240 captures.

## Reported native-motion performance loss remains open

The user reported roughly 200 FPS less in the first tested level. Short private background starting-platform idle/hop comparisons at 720p and the captured current graphics settings do not reproduce that loss. They do not establish foreground performance or cover heavy block, climbing, NPC and boss workloads. Keep the report open for the requested optimisation pass after native coverage; no performance fix is claimed. Evidence and executable/settings identities are recorded in COVERAGE.md and Build/native-motion/performance.

## Returned title loses its characters (main 1.2.2 too)

User reproduction: start New Game, return to title from gameplay, wait for the wine-glass/title animation, then press controller Start (PS5 Options / three-line button), possibly several times. The title characters disappear, leaving the piano background and Press Any Button screen; the menu remains accessible. Reported again after Fast Skip was removed, so removing that feature did not resolve this issue. Skip-logo startup alone does not reproduce it. Screenshot: C:/Users/scott/AppData/Local/Temp/codex-clipboard-b3e12c0c-62c2-4fe1-8c49-0993f18d9974.jpg.

Deferred at the userâ€™s request on 2026-12-07. Keep this issue separate from the native-motion conversion; do not claim it fixed.

## Repeated Rapunzel developer warps can crash at 30 FPS

A shared-session QA sequence loaded Classic floors 1/2/3, including direction retries from hanging states, then crashed while loading the next floor. Native motion was disabled at 30 FPS. The null read occurred in f_700009cf50 through f_700029acf0/f_700023e360 during puzzle phase 31. This is not currently attributed to the native conversion. The full floor comparison uses fresh private processes; shared-session coverage remains separate and incomplete. Evidence: Build/ultrawide/rapunzel-sweep-30-1796697815138526500-en/catherine-error.log. The test validation confirms user data was unchanged.

## Colosseum off-edge death transition timing remains open

Private Colosseum floor 1, real controller input: P1 right twice, then P2 left twice knocks the hanging P1 off; the mirrored sequence reproduces with P2 falling. The separate initial fall impulse now has matching authored displacement at native rates. Earlier fixed-wall-time samples suggested a whole-cell death-placement mismatch, but those samples included ongoing falling and cannot establish a stationary endpoint.

The coherent follow-up is more specific: all eight captured 30/60/120/240/uncapped P1/P2 death entries start the common update at exactly (1050,225,-150). Their post-update heights differ by the expected single elapsed fall step. This does not reproduce a distinct death-entry placement defect. A further coherent audit shows that the transient 0x1400001 contact state changes to 0x801 within the same common update, rather than imposing a two-render-frame wait. All eight captures at 30/60/120/240/uncapped retain the same initial contact position and an authored/native first fall step within 0.009 units. This handoff is accepted without adding a delay (pair-edge-handoff-acceptance.json). The later terminal death/expiry sequence remains unaccepted; do not infer a placement defect from an ongoing falling endpoint or claim the complete sequence fixed. Evidence: Build/native-motion/pair-edge-coherent.json, pair-edge-impulse-admitted.json, pair-edge-impulse-extra-rates.json and pair-edge-impulse-p2.json.
