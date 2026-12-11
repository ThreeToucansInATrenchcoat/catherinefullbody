# Changelog

## 2.0

**This is a large update. Please report any bugs you find so I can promptly fix them.**

I gave in and decided I was being too paranoid about installation, so NSP/XCI installation is now supported using your own keys. Getting the game set up should be much easier.

Changes since 1.2.2.

### Gameplay and controls

- Removed gameplay interpolation. Gameplay movement, animations and cameras now update natively at the running frame rate while preserving normal game speed and timing. Includes Vincent, blocks, falling blocks, pickups, sheep, campaign characters and bosses. This massively reduces input lag and makes the main puzzle gameplay feel much better to play.
- Further reduced CPU/rendering overhead.
- Made cinematic pause-screen Resume and Skip/Ctrl clickable using the mouse, further expanding the mouse and keyboard control scheme.

*Scott's train of thought still runs at three frames per second. We're investigating.*

### Installation and setup

- Added installation from NSP/XCI files using user-supplied keys, while retaining decrypted-folder installation.
- Folder installation automatically corrects selections inside romfs or exefs, searches nested folders for valid game sets and provides a chooser when multiple sets are found.
- Improved missing/invalid-file reports and added Open Full Log.
- Restyled setup with Catherine-themed artwork and grey-to-pink brush highlights.
- Updated RecompLauncher and Quiver installation inputs for containers, keys and optional updates.

*Setup now finds the correct folder automatically, because Scott couldn't be trusted to find it himself.*

### Russian language support

- Included Russian.pak with Windows and Linux downloads, adding Russian across supported game regions while retaining the original languages.
- Japanese and Chinese/Korean installations require restarting when switching to or from Russian.

*Another language added. Scott still barely understands compiler errors.*

### Automatic updates

- Added automatic checks for newer stable GitHub releases, excluding prereleases.
- Updates ask for confirmation before downloading, verifying, applying and restarting.
- Updates preserve game assets, an existing Russian pack, settings and saves, with recovery handling for interrupted installations. The bundled Russian pack is installed if missing.
- Fast update checks remain invisible.
- Checks taking longer than one second display Checking for updates... with a Skip button.
- Failed checks briefly display an error, then launch the installed game. Play Now continues immediately.

*The game can now update itself. Scott is still waiting for his first useful patch.*

### Bug fixes

- Fixed title-screen characters disappearing after returning from gameplay with Skip Intro enabled.
- Fixed the black menu after returning from developer movie previews.

*Fixed disappearing characters. Scott still disappears whenever someone mentions testing.*


<img src="https://raw.githubusercontent.com/ThreeToucansInATrenchcoat/catherinefullbody/v2.0/.github/release-art/2.0-flamingos-vs-toucan-kraken.png" alt="A flamingo army fighting a toucan-faced kraken" width="50%">

*This image has nothing to do with this project, but we haven't defeated it yet.*

## 1.2.2

- ~~Added **Fast FMV/Cutscene Skip**, enabled by default. Press the normal skip button without pausing first; the original “Skipped” voice line still plays. Available beside Skip Intro in Advanced, with translations for every supported language.~~
- Removed fast skip because it turned out to be a really unstable option, breaking multiple parts of the game if used at the wrong time. Scott really is a dum dum.
- Fixed FMV subtitles ignoring the selected text language in Japanese, Traditional Chinese and Korean.
- Fixed FMV subtitle selection for the Western languages, including French, German, Italian and Spanish.
- Fixed the original Western FMV subtitles when using the Russian asset package.
- Restored the English **Advanced** heading artwork in Japanese, Traditional Chinese and Korean.
- Fixed runtime compatibility with Russian asset packages built from Western 1.0 and 1.01.
- Fixed developer puzzle jumps for both Russian variants.

## 1.2.1

- Added **Fast FMV/Cutscene Skip**, enabled by default. Press the normal skip button without pausing first; the original “Skipped” voice line still plays. Available beside Skip Intro in Advanced, with translations for every supported language.
- Fixed FMV subtitles ignoring the selected text language in Japanese, Traditional Chinese and Korean.
- Fixed FMV subtitle selection for the Western languages, including French, German, Italian and Spanish.
- Fixed the original Western FMV subtitles when using the Russian asset package.
- Restored the English **Advanced** heading artwork in Japanese, Traditional Chinese and Korean.
- Fixed runtime compatibility with Russian asset packages built from Western 1.0 and 1.01.
- Fixed developer puzzle jumps for both Russian variants.

## 1.2

## Russian translation support

- Added support for the FaceOff Team Switch Russian translation mod as an unofficial Western + patch variant.
- Setup detects the four replacement CPKs and matching IPS inside a `patch` folder beside `exefs` and `romfs`, then prepares the translated asset package automatically.
- Russian is a separate text language; the original Western languages remain available. Russian becomes the default only when no text-language preference is already saved.
- Added Russian translations for the PC Config options and corrected the Config/Exit Game menu captions.
- Fixed keyboard and controller prompts in the Russian interface, including the phone, bathroom, Ideal Voice and cutscene skipping.

## Audio and voices

- Fixed Japanese cutscene voices being shifted by one position in versions without English audio tracks. All 14 Catherine voices now map to the correct movie tracks.
- Fixed Ideal Voice being unavailable in Japanese and Asian bathroom menus when Japanese is the only audio language.
- Fixed phone-tutorial Ideal Voice selections being ignored in those versions while preserving the saved Catherine voice.
- Fixed missing regional audio, including music, dialogue and streamed sound banks.
- Fixed Vincent retaining Japanese exertion sounds after switching to English during puzzles.
- Fixed audio-language changes restarting title-screen and piano-menu music.

## Controls and menus

- Added an optional Classic font for supported Western languages and Russian. Enable Classic Font in Advanced and save settings to apply it without restarting. The INI option is `classicfont=true` under `[Catherine]` in `catherine-settings.ini`. Off by default.
- Renamed Advanced Graphics to Advanced, with an original brush-lettered heading, normal-sized text and grouped Image Quality/General options.
- Matched Advanced's grey selection backgrounds and value-column alignment to Display, and moved its scrollbar beside the values.
- Fixed Advanced scrolling missing rapid wheel steps or fighting small mouse movements. Keyboard navigation skips group headings and keeps every option visible.
- Added translated group headings, with bilingual headings where English is retained to match the interface style.
- Added Skip Intro to Advanced. Off by default; skips startup logos and opening videos on the next launch. Uses the existing `SkipStartupLogos` INI setting.
- Fixed Classic Font changes not applying during play or before loading a save. Saving Config applies the change without restarting.
- Fixed garbled French and Spanish names in the Text Language choices.

- Fixed keyboard defaults failing to reset Camera to Mouse.
- Improved translation consistency across Config and bindings pages. Technical option values, device choices, language names and control names use English where appropriate to match the existing interface style.
- Added matching Backspace/Esc keycaps on the bindings page, with consistent translated action labels and unchanged bindings.
- Fixed phone-tutorial mouse hover, clicks and scrolling bypassing locked messages and causing a softlock.

## Animation

- Fixed Stage 7, Floor 5 boss face/mask flickering and clipping while preserving the intended mask damage.

**Scott note:** Catherine now uses the voice Scott selected, rather than generously recommending the next one.

## 1.1.2b

- Fixed mouse hover and clicks bypassing the phone tutorial's navigation locks, including hover changing the message opened by an automatic confirmation.
- Fixed missing regional audio by routing CRI sound-bank and streaming-wave loads to the installed Japanese/Asian files.
- Fixed Ideal Voice availability in Japanese and Asian bathroom menus, and phone-tutorial voice choices being ignored when Japanese is the only audio language.

## 1.1.2

## Mouse and keyboard

- Added phone mouse controls for messages, replies, send confirmations, awards and movie options.
- Fixed reply hitboxes selecting the wrong answer or missing the last option.
- Improved phone scrolling and added button hover highlights and sounds.
- Added direct mouse selection for active Config choices, including vibration, camera axes, subtitles and voice language.
- Added **Camera** below Movement, cycling between Mouse, Arrow Keys and Numpad 4/8/6/2.
- Key camera modes use full-stick input and snap-back. Mouse camera movement is disabled while menu hover and clicks remain available.
- Arrow movement reserves those keys and resets an active arrow-camera selection to Mouse.
- Fixed bar mouse-camera ownership and walking camera follow.

**Scott note:** Scott can now operate his phone with a mouse. We're hoping this eventually extends to his actual phone, but the cable keeps getting caught in his pocket.

## Audio, voices and prompts

- Enabled voice-language switching during gameplay.
- Fixed switching languages restarting music or leaving dialogue silent.
- Preserved the saved Catherine voice when switching back to Japanese.
- Fixed Ideal Voice selections being ignored, including Aoi Yuki, and ensured selections survive saving and loading.
- Fixed voice sample playback.
- Added correct keyboard and controller prompts to the bathroom and Ideal Voice screens, including the Sample Voice action.
- Added mouse selection to the Ideal Voice confirmation.
- Added the selected Catherine voice to the title bar when using Japanese audio.

**Scott note:** Scott went to the bathroom to hear voices and complained when nothing happened. For once, this was a software problem.

## Menus and presentation

- Restored original Config wording instead of applying extra translations over existing interface text.
- Made added translations follow the original interface's language conventions.
- Added a matching heart-and-brush Text Language heading and compacted Japanese-only layouts.
- Shortened Config selection backgrounds and centred their text.
- Added custom brush-lettered AUDIO artwork for Japanese, Chinese and Korean.
- Added an INI option to skip startup logos and opening videos, going straight to the Press Any Button screen.

To enable logo skipping, close the game and open your `catherine-settings.ini`. Under its existing `[Catherine]` section, add or change:

```ini
[Catherine]
SkipStartupLogos=1
```

Save the file and relaunch the game. Set `SkipStartupLogos=0` to restore the normal startup sequence. If the settings file does not exist yet, launch the game once to create it.

**Scott note:** Scott spent several hours explaining that the word "Audio" needed to look more like the word "Audio." Unfortunately, he was right.

## Animation fixes

- Fixed Rin's and Katherine's animations.
- Fixed remaining sheep climb-to-idle snapping, including giant, hammer and axe sheep.
- Fixed boss-door scenery incorrectly moving with Vincent's head while preserving his face and head corrections.

**Scott note:** The doors no longer follow Vincent's head. Scott briefly considered calling it head tracking and putting it on the feature list.

## 1.1.1

## Gameplay and controls

- Fixed the Rapunzel prince snapping forward and back when landing after climbing or dropping between blocks.
- Fixed the missing hover indicators and mouse interaction on Rapunzel's alternating Title/Quit card.
- Updated Rapunzel's menu, cabinet instructions and flashing start prompt to match the active controls.
- Fixed drink-selection prompts in the bar and regional phone prompts to match the active keyboard or controller.
- Improved keyboard and controller prompt rendering at high resolutions.
- Removed overlapping original button artwork from question-and-answer prompts.
- Fixed missing Catherine voice lines caused by incorrect voice-resource configuration in Japanese and Asian versions.

**Scott note:** Scott couldn't operate an imaginary arcade machine without technical support.

## Performance and stability

- Removed GPU skinning and disabled the extra renderer recording thread for stability. Character processing now uses the CPU.
- Reduced CPU rendering overhead. In our comparisons, these optimisations made the build faster than the older build with GPU skinning enabled.
- Expanded error logs with the current location, stage/floor and graphics settings.

**Scott note:** Scott bought a 5090, then gave its homework to the CPU. Somehow, the CPU finished first.

## Display tools

- Added an optional FPS counter with four corner positions, saved between launches.
- Added FPS counter size, colour and font customisation through the INI.
- Added F12 screenshots saved as clean PNGs in the screenshots folder, without the FPS counter.

**Scott note:** Scott can now measure his bad decisions in frames per second.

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
