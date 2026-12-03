# Changelog

## 1.1.0 (pre-release)

Changes since 1.0.1d-BETA3, combining the recent Windows test build and the latest local fixes.

## Gameplay fixes

- Fixed high-frame-rate ice sliding and sliding off ledges in campaign and Babel.
- Corrected Babel camera rotation speed and the starting countdown at high frame rates.
- Fixed Vincent visibly snapping when pulling a block toward a ledge in Babel.
- Fixed spike-trap activation timing at high frame rates, restoring the fully intoxicated pull escape's 30 FPS behaviour.

**Scott note:** Scott is an idiot, but the spike traps no longer get a speed advantage just because he bought a faster monitor.

## Controller prompts

- Fixed cutscene-skip button prompts across all eight supported text languages.
- Corrected poll-answer shoulder prompts: Xbox LB/RB, PlayStation L1/R1 and Switch L/R, including custom bindings.
- Expanded regional prompt replacement in the bar HUD, Config and Save/Load screens.
- Corrected controller names in bindings and English tutorial text, including PS4 Share and PS5 Create, with the appropriate artwork.

**Scott note:** Scott thought L, LB and L1 were the same button. His next controller will have one enormous button labelled "Scott".

## Language and menus

- Kept Exit Game and Adv. Graphics in English where Japanese, Chinese and Korean menus use English heading artwork.
- Kept Exit Game descriptions, help and confirmation messages in the selected language.

**Scott note:** Scott translated the headings that were supposed to stay English. Being stupid is apparently his most consistent language setting.

## Stability and graphics compatibility

- Added protection against a bathroom/Stray Sheep crash involving cleanup of an absent character model.
- Removed the remaining GPU/driver restriction from CPU skinning fallback.
- Made manual CPU skinning and portable CPU morphing work on AVX CPUs without FMA, independently of a GPU test failure.
- Improved fallback coverage for indirect dispatches and buffers already used by earlier draws, while preserving their original data.
- Added clearer error explanations when character processing cannot use CPU fallback.
- Added startup retries on another available GPU when adapter capability checks or logical-device initialization fail.
- Improved texture-format fallback, compressed-texture decoding and subsequent texture updates.
- Added safeguards against unsupported texture usage causing invalid Vulkan commands.

GPU skinning remains preferred. CPU skinning is used when explicitly selected or when the native GPU route is unavailable or fails its checks. These changes do not guarantee that every driver crash is resolved; a lost Vulkan device still requires restarting the game.

**Scott note:** Scott bought an RTX 5090 and still managed to give the CPU extra work. Even the fallback system has better judgement than Scott.

## Supported game versions

- Documented that the Western base game works with or without the optional 1.0.1 update.
- Japanese and Chinese/Korean base games remain supported. Updates for those versions remain unverified.

**Scott note:** Scott needed the word "optional" explained to him. We tried crayons, but he ate the compatibility chart.

Windows and Linux downloads are included. Each automatically selects AVX or AVX2; there is no separate AVX-only download. Existing assets and saves can be reused.

## 1.0.1d-BETA3

- Fixed missing or corrupted phone messages and the first phone tutorial soft lock in Japanese, Traditional Chinese and Korean.
- Fixed inconsistent regional resource lookups and cleanup, including the loading soft lock after the sheep cutscene before Stage 2.
- Kept Chinese/Korean font names consistent across repeated regional resource lookups.

scott is stupid, he didn't account for non english shenanigans

## 1.0.1d-BETA2

- Windows now uses one executable for AVX and AVX2 CPUs, replacing the separate AVX compatibility download. The common code requires base AVX, with no AVX2 or FMA requirement; five graphics preparation routines automatically use AVX2 when supported by the CPU and operating system.
- Added automatic/forced AVX kernel checks and a release instruction audit. Windows and Linux both use automatic CPU selection.

- Fixed Archangel's Vincent clones (Stage 10-4) running too quickly at high frame rates. Their movement now follows the same authored clock as their action timers.
- Fixed a brief incorrect animation frame when Vincent clones finish climbing a block at high frame rates.
- Fixed boss-stage camera smoothing for PS4 and Switch controllers, which previously fell back to 30 Hz camera movement.
- Made CPU skinning and morph fallback available regardless of GPU model, including in the automatic AVX/AVX2 Windows build. AVX/FMA is checked at runtime; shader, input and GPU-specific numerical safeguards remain in place.
- Restored startup loading and save I/O sequencing to the original 30 Hz cadence at high/unlimited frame rates, preventing saved progress from being replaced with defaults during startup. Dismissed Babel notifications also survive older system-save reloads.
- Added automatic GPU skinning health checks, CPU fallback with an error-log explanation, and remembered failures for the affected GPU/driver.
- Linux now uses the same AVX baseline, automatic AVX2 kernels and CPU/OS safety checks as Windows, with matching title-bar indicators.
- Matched the Linux setup window to the Windows layout and artwork. Folder selection now starts from the Select Folder button, and cancelling the picker returns to setup.
