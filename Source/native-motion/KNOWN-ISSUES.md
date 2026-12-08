# Beta Branch: known issues

## Returned title loses its characters (main 1.2.2 too)

User reproduction: start New Game, return to title from gameplay, wait for the wine-glass/title animation, then press controller Start (PS5 Options / three-line button), possibly several times. The title characters disappear, leaving the piano background and Press Any Button screen; the menu remains accessible. Reported again after Fast Skip was removed, so removing that feature did not resolve this issue. Skip-logo startup alone does not reproduce it. Screenshot: C:/Users/scott/AppData/Local/Temp/codex-clipboard-b3e12c0c-62c2-4fe1-8c49-0993f18d9974.jpg.

Deferred at the userâ€™s request on 2026-12-07. Keep this issue separate from the native-motion conversion; do not claim it fixed.

## Repeated Rapunzel developer warps can crash at 30 FPS

A shared-session QA sequence loaded Classic floors 1/2/3, including direction retries from hanging states, then crashed while loading the next floor. Native motion was disabled at 30 FPS. The null read occurred in f_700009cf50 through f_700029acf0/f_700023e360 during puzzle phase 31. This is not currently attributed to the native conversion. The full floor comparison uses fresh private processes; shared-session coverage remains separate and incomplete. Evidence: Build/ultrawide/rapunzel-sweep-30-1796697815138526500-en/catherine-error.log. The test validation confirms user data was unchanged.

## Colosseum off-edge death placement differs

Private Colosseum floor 1, real controller input: P1 right twice, then P2 left twice knocks the hanging P1 off; the mirrored sequence reproduces with P2 falling. The separate initial fall impulse now has matching authored displacement at native rates. The later transition from clip 20 to death clip 62 can still choose a different vertical placement, sometimes by a whole grid cell. Do not treat an ongoing falling endpoint measured after a fixed wall interval as an accepted stationary endpoint. Coherent captures are in Build/native-motion/pair-edge-coherent.json, pair-edge-impulse-admitted.json and pair-edge-impulse-p2.json. This remains open for scene/death transition investigation.
