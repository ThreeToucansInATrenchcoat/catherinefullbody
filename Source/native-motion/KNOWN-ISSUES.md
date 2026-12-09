# Beta Branch: known issues

Current Beta source now includes the previously local runtime changes. Older entries below describe historical snapshots; see the current snapshot section in COVERAGE.md for the latest verification limits. Broader main-campaign coverage and performance work remain in progress.

## Current loading and confessional coverage (2026-12-09)

The large results screen has bounded natural native-widget CPU evidence, including exact selected-guest sine evaluation. Its transparent map path has a reviewed local optimisation, with performance benefit still unmeasured. The separate startup icon now has paired30/60 natural native CPU draw-input acceptance in local56e25bed, with original parameters and the30-FPS output preserved. GPU verification and its initial held-age0 case remain separate. Small confessional highlights are naturally confirmed to hold their authored palette between updates; a native causal model is still being evaluated. The bar observer now has paired natural typed-job/pack/submit evidence in427c685e, including the full rise/fall and held buffers at60. Its native correction remains a Build-only prototype; eight independent global snapshots remain unclassified. Broader boss attacks and campaign-wide final rendering remain open. Older entries below describe earlier snapshots.

## Latest local opacity status (2026-12-09)

The older authored-only opacity entries below describe previous images. Local ee724724 now has bounded Normal1 stage2-2 native-alpha CPU acceptance at30/60/120/240/uncapped with original state/cleanup preserved. It is absent from the published Beta. Age0, natural pause and other campaign routes remain separate; no GPU or visible fade timing claim is made. See the latest COVERAGE.md entry.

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


Follow-up on 2026-12-08: complete real-input captures reproduce reset at about 6.42-6.46 seconds at 240 FPS versus 6.667 seconds at 30 FPS, including the retained legacy comparison. The typed root task is ad96b8 and stage ad96e0. Its terminal phases are 53/55/56/50/51/47 before reset/13. The real Colosseum flow uses root 3, pzl_00_00_dead_2, calling colo_goal3; its observed waits at PCs 2194/2296/2299 are 50/50/20 ticks. It is not one of the existing story death-flow profiles. The scene's completion controller is ad4cb0, with state/elapsed fields at +0x1c/+0x2c; the scene points to it at +0x6a28. Colosseum has no campaign I/O signal object in this capture.

A guard-only terminal-phase candidate preserved native fall publications but still reset in 6.499 seconds. It failed the complete timing comparison and was archived, with its source/header/fixture/image, under Build/native-motion/rejected-terminal-phase-7439216a. The guard is not retained in Beta source. No fixed delay or broader VM/fingerprint change was applied. Further work must distinguish authored script/task handoffs from their native visual producers. Evidence: pair-terminal-phase-discovery.json, pair-terminal-phase-candidate.json, pair-terminal-scene-discovery.json and colosseum-table-discovery.json. Failed I/O-object probing is retained separately; it does not count as game behaviour or acceptance. The diagnostic runner now records resource/controller identity and immutable-snapshot/user-data validation; its obsolete health environment variable was removed.


## Native boss camera neutral recovery differs from authored timing

A private Normal(1) stage9-6 controller comparison on local8d78dc0c confirms current-state view and matrix updates at native cadence, but its neutral stick recovery is not accepted. Authored30 yaw/pitch return to exact zero after six neutral callbacks (about0.217s after the observed guest-neutral transition). Native60 retains residuals for approximately2.415s yaw and2.581s pitch; near0.10s pitch is about9.36 offset units versus about1e-5 at30. Negative yaw also retains its sign while the original neutral branch squares it positive.

The source neutral branches196c60/196e5c compute ordered float32 p*(p/denominator*gain), whereas the current generic native response assumes a linear fixed-gain update. Active input and neutral recovery need separate handling. A Build-only candidate and exact-source fixtures are being developed; no fix or all-camera timing acceptance is claimed yet. Constants are pitch denominator750, yaw denominator1.5707963705062866 and gain0.10000000149. Both private captures close with unchanged userdata and snapshots. Evidence: team-reference-30/boss-view-live-1796761479112773500/paired-boss-view-analysis-1796761708349307200.json and boss-view-residual-and-current-cadence-1796761760192822700.json.


A reviewed neutral-camera candidate is now installed in local Source, with live verification pending. It preserves the finite negative sign-fold amplitude and uses a producer-event timer, without saved scalar output history. Some extreme-rate exact-zero endpoints remain outside one native interval; no forced-zero threshold is added. The published Beta and earlier8d78 executable do not contain this candidate.


The local710 Goal candidate remains on its authored fallback because of an over-wide stage+28 mode guard. The corrected local Source uses the proven byte field; neighboring-byte positive regressions and old-width rejection pass. New-image live acceptance is still pending. Positive710 activation/actualGrab continuation supplies reachability only, not a native Goal fix or confessional acceptance.


## Current local follow-up status (2026-12-08)

The earlier pending entries above are historical. Local710 natural stage9-6 testing accepts the reviewed neutral-camera recovery for the observed flag0x150 route: its former multi-second tail is removed, while extreme finite-zero endpoints and other boss views remain open. Local8d494 natural stage2-1 testing accepts the corrected Goal byte-mode guard and native presentation buffers; the broader33-floor Source guard in local4fd still needs natural acceptance outside2-1. These fixes are local and are absent from the published Beta snapshot.

Stage-entry opacity is still authored-rate in local4fd. The paired30/60 trace confirms19 common authored values and16 held multi-epoch native groups without changing the original fade counter or cleanup. A native final-alpha candidate is being developed separately. Loading-screen ornaments and confessional highlights remain unaccepted in a naturally active campaign owner. Do not label these remaining items fixed from controlled fixtures alone.
