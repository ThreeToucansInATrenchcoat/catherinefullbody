# Title return fixes — 11 December 2026

The reported missing characters reproduce on both current native main and the published 1.2.2 executable. Enable Skip Intro, start New Game, skip every preceding cinematic normally, reach stage 1, Return to Title and press controller Start once. The retained New Game selection incorrectly enters the piano continuation while the camera remains on the floor title view.

The Skip Intro scene-entry branch now performs the original two native 16-bit piano-selection resets before title setup. Movie returns keep their separate continuation. No actor respawn, camera override or input delay is added. The exact natural route passes at 30 native-off and 60 native-default on candidate `99754d62`: selections are FFFF before Start, then the visible piano menu and Vincent appear with the correct camera. The final image retains that same reset and changes only the separate movie fade predicate described below.

A continuation check also found a separate developer-movie return defect. After movie 30005 fully retires, the quote is absent and the piano is active, but its global fader can remain opaque. The original title entry bypassed its native reveal when no piano selection was committed, including this movie-return case. That one predicate now permits the existing native 0.75-second reveal for movie returns. Ordinary title entries retain their previous fade decision.

Clean image `f7e1f2d5` passes actual movie returns at both rates. The movie/task/standalone request and quote are retired, the fader reaches mode 3 with target alpha zero, and the piano/Vincent are visible. Protected user-file validations pass.

Focused tests compare the actual native reset ledger across 262,144 selection/entry combinations and the actual fade gate/native-call prefix across 131,072 combinations. Missing hooks, wrong widths/order, changed continuation scope, wrong fader/duration and omitted reveals are rejected. The existing Skip Intro setting default/save/discard/next-launch test passes too; its isolated asset-service stubs now match the current API. These are bounded checks, not every possible title/movie route.

Production changes are in `title_scene_entry.h` and two narrow main19 entry predicates, with a tracked header dependency. Evidence is in `C:/catherine/experiments/functional-title-20261211/FINDINGS.md`, `TITLE_ACCEPTANCE.json`, `MOVIE_FINDINGS.md` and `MOVIE_ACCEPTANCE.json`.
