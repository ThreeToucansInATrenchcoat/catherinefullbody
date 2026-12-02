# Changelog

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
