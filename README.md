# Catherine: Full Body PC Port

The main branch contains the **2.0 source**, with native gameplay movement, animation and cameras, expanded installation options, and ten optional text translations.

Based on the Switch version of the game.

## Features

- Native Windows and Linux support.
- 60 FPS by default but up to uncapped option. 100% Fully native Gameplay movement, animation and cameras support everywhere!
- Full keyboard and mouse support. 
- Native 21:9 and 32:9 ultrawide support, with proportioned gameplay, HUD, menus, dialogue, tutorials and cutscenes. Rapunzel retains its centred cabinet layout. If a cutscene appears twice, select **Display > Aspect ratio > 16:9** in RecompLauncher or set `AspectRatio=1` under `[Catherine]` in `catherine-settings.ini`. Restart the game to use a centred 16:9 picture with black side bars in ultrawide fullscreen.
- Button prompts switch automatically between keyboard and mouse icons and the active controller’s icons.
- Updated Menus, Xbox controllers and more now have updated tutorials.
- Real game configuration options that are inside of the game like a real PC game. Includes things like MSAA anti-aliasing and FMV smoothing.
- Separate Rebind-able keys for both Player 1 and Player 2.
- **Online confessional voting has been restored.** See how other players answered each question. The game shows built-in results when there are too few votes or the service is offline.
- Local co-op. Online play is planned. For now: Babel Pair and Colosseum automatically use local co-op and stay greyed out until two distinct input devices are connected and assigned.
- Optional AI translations include Arabic (Modern Standard), Bengali, Hindi, Portuguese (Brazil and Portugal), Punjabi (Gurmukhi), Russian, Spanish (Mexico), Turkish and Urdu. (Picked based on the most popular languages)

## Screenshots

Piano menu and gameplay captured at 3840×2160 with all the bells and whistles.

![The piano-key main menu at 4K](screenshots/piano-main-menu-4k-rc1.webp)

<details>
<summary>Configuration and bindings (4K)</summary>

| | |
| --- | --- |
| ![Game](screenshots/config-game-4k-beta2.webp)<br>Game | ![Display](screenshots/config-display-4k-beta2.webp)<br>Display |
| ![Advanced Graphics](screenshots/config-advanced-graphics-4k-beta2.webp)<br>Adv. Graphics | ![Controls](screenshots/config-controls-4k-beta2.webp)<br>Controls |
| ![Audio](screenshots/config-audio-4k-beta2.webp)<br>Audio | ![Player 1 bindings](screenshots/config-player-1-bindings-4k-beta2.webp)<br>Player 1 bindings |
| ![Player 2 bindings](screenshots/config-player-2-bindings-4k-beta2.webp)<br>Player 2 bindings |  |

</details>

<details>
<summary>Eight puzzle stages and two confessional landings (4K)</summary>

| | |
| --- | --- |
| ![Stage 1, Floor 1](screenshots/puzzle-stage-01-floor-01-rc1.webp)<br>Stage 1, Floor 1 | ![Stage 2, Floor 2](screenshots/puzzle-stage-02-floor-02-rc1.webp)<br>Stage 2, Floor 2 |
| ![Stage 4, Floor 2](screenshots/puzzle-stage-04-floor-02-rc1.webp)<br>Stage 4, Floor 2 | ![Stage 5, Floor 3](screenshots/puzzle-stage-05-floor-03-rc1.webp)<br>Stage 5, Floor 3 |
| ![Stage 6, Floor 4](screenshots/puzzle-stage-06-floor-04-rc1.webp)<br>Stage 6, Floor 4 | ![Stage 7, Floor 3](screenshots/puzzle-stage-07-floor-03-rc1.webp)<br>Stage 7, Floor 3 |
| ![Stage 8, Floor 1](screenshots/puzzle-stage-08-floor-01-rc1.webp)<br>Stage 8, Floor 1 | ![Stage 9, Floor 6](screenshots/puzzle-stage-09-floor-06-rc1.webp)<br>Stage 9, Floor 6 |
| ![Day 9, third landing](screenshots/landing-day-09-third-rc1.webp)<br>Day 9, third landing | ![Quadrangle landing after Stage 5, Floor 1](screenshots/landing-quadrangle-05-01-rc1.webp)<br>Quadrangle landing after Stage 5, Floor 1 |

</details>

## Supported game versions and installation files

Windows setup accepts a base-game `.nup` (no keys needed), an NSP or XCI using keys supplied by you, or an already decrypted folder. Keys are read locally and are never included in the game package. RecompLauncher and Quiver use NUP/NSP/XCI paths for automated setup on Windows and Linux; Linux's standalone folder picker remains available.

| Region | Game files | 
|---|---|
| Western (North America / Europe) | 1.0 base game | 
| Western (North America / Europe) | 1.0 base game + optional 1.0.1 or 1.0.1a update |
| Japanese | 1.0 base game only | 
| Chinese / Korean | 1.0 base game only | 
| Optional translations | [Ten optional language packs](#optional-text-languages) for Western, Japanese, and Chinese/Korean game data. Legacy Russian packs and merged Russian assets remain supported. |

Example layout for the game:

```text
ExtractedGame/
├── exefs/
│   ├── ...
└── romfs/
|   └── ...
```
The Western update (1.0.1 or 1.0.1a) is **optional**. With container installation, select its NUP or NSP in the optional update field; an update inside the game's `.nup` is used by itself. A `.nup` game needs its update as a `.nup` too. With extracted files, extract the update together with the base game if you want to use it.

Neither Western update is compatible with the Japanese or Chinese/Korean release.

For decrypted-folder installation, select `ExtractedGame`. Files such as extraction reports, movie-viewer error logs, and `main.npdm` are not required.


### Optional text languages

Windows and Linux setup offer ten optional AI translations for Western, Japanese, and Chinese/Korean game data. Choose the packs to keep after selecting the game files, or check them individually in RecompLauncher Easy Setup. These translations may contain mistakes. Save your choice under Text Language in the game.

Setup downloads and verifies the separate language archive before offering language choices. If the download is unavailable, setup skips the language page and continues installing the game. RecompLauncher downloads the archive when a language is selected.

Setup extracts only the selected packs into `LanguagePacks` and preserves existing packs. Japanese and Chinese/Korean installations require a restart after switching to or from an added language. Added languages use the Western confessional questions and answer ordering, with online votes grouped into the Western poll. Native Japanese and Chinese/Korean text selections retain their regional polls. Added languages mute only the final spoken question before the answers appear; the surrounding dialogue remains voiced.

**Manual installation**

1. Download `Catherine-Languages.zip` from the [GitHub release](https://github.com/ThreeToucansInATrenchcoat/catherinefullbody/releases/latest) and open it.
2. Extract the `.pak` file for your preferred language directly into the installation folder, beside the game executable.
3. Restart the game, select your language under **Text Language** and save your settings.

On startup, the game copies missing language packs from the installation folder into `recompdata/` if that folder exists. Originals and existing packs are preserved. To disable automatic copying, set `CopyLanguagePacks=false` under `[Catherine]` in `catherine-settings.ini`.

The included Russian translation is `ru.pak`. If you supply the older Russian.pak in the data folder (recompdata for RecompLauncher) or beside the executable, it takes priority on the next launch. Remove it to use the bundled version again. The older pack still supports Japanese and Chinese/Korean assets, where switching to or from Russian requires a restart.

### Game updates

Normal desktop launches check the GitHub repository's latest stable release. If a newer version is available, choose Yes to download, verify, apply and restart, or No to play the installed version. Prereleases are excluded. An unavailable network or failed check does not prevent play. Updates retain game packages, `Russian.pak`, settings and saves. Downloaded runtime files are staged and checked before replacement, with rollback and a recovery journal for interrupted updates. Launcher preparation and headless tests skip the prompt; development/Beta version labels are not automatically replaced by stable builds. The game doesn't check for updates when RecompLauncher or Quiver starts it (`RECOMPLAUNCHER` is set); they come from the launcher.

## Installation

1. Launch `Catherine.exe` on Windows and choose **NUP / XCI / NSPs** or **Decrypted Files**. For containers, select your decryption key file (not needed for a `.nup`), then the base game, and optionally the Western 1.0.1 or 1.0.1a update.

2. Setup builds `assets.pak`, then generates the Vulkan shaders.

The Linux tarball also needs SPIRV-Tools and either KDialog or Zenity. See the [Windows setup guide](Source/resources/INSTALL-ASSETS.txt) for more details.

### Linux Flatpak (x86-64)

Download the `.flatpak` file from [GitHub Releases](https://github.com/ThreeToucansInATrenchcoat/catherinefullbody/releases). Open it with your software manager or run these commands from the folder containing the download.

```sh
flatpak install --user ./Catherine-Full-Body-PC-*-x86_64.flatpak
flatpak run io.github.ThreeToucansInATrenchcoat.CatherineFullBody
```

On first install, let Flatpak fetch the Freedesktop runtime from Flathub if prompted. The app includes the shader tools and uses the desktop file picker. Select your own game files in setup. For an existing installation, you can instead copy your prepared `assets.pak` into the data folder before launch. The optional `Russian.pak`, settings and saves also live here.

```text
~/.var/app/io.github.ThreeToucansInATrenchcoat.CatherineFullBody/data/
```

For updates, install the newer bundle from GitHub. The in-game updater is disabled in this package. If an older Flatpak client says the app is already installed, run `flatpak uninstall --user io.github.ThreeToucansInATrenchcoat.CatherineFullBody` without deleting app data, then install the new file. For gamepad access, use a Flatpak version with the [input device permission](https://docs.flatpak.org/en/latest/sandbox-permissions.html), such as 1.16 or newer.

## Launcher integration

Release packaging includes `recomplauncher.json` for [Recomp Launcher](https://recomplauncher.com)
and compatible [Quiver Launcher](https://quiverlauncher.com) versions. Recomp Launcher runs setup without a separate setup window. 
Quiver reads the same launch/settings profile. Automated setup passes the base-game path, the keys path for an NSP or XCI, and an optional Western update to the main executable. The converter streams directly into assets.pak and prepares shaders behind the scenes.

## Reporting low FPS

Press **F7** when the game slows down. Keep playing for 15 seconds, or press F7 again to finish early. Each capture creates a separate text report in the **Performance** folder beside your save file. With RecompLauncher, look in **recompdata/Performance**.

Send the latest report with your bug report and mention what you were doing. It includes frame timings, game settings, hardware and driver information. The game does not upload it automatically.

## Compile from source

Clone the repository and run these commands from its folder. Game files are not needed to compile.

### Linux

Install Git, Python 3, Clang, LLD, **.NET SDK 10.0.203** (the exact version pinned in `global.json`), pkg-config, make, xz, and development packages for Vulkan, SDL2, Cairo, and OpenSSL. The CI build uses Ubuntu 24.04.

Fetch the matching Vulkan headers, then build FFmpeg and the game from the repository root:

```sh
mkdir -p Build
git clone --depth 1 --branch v1.4.363 https://github.com/KhronosGroup/Vulkan-Headers.git Build/vulkan-headers
export CATHERINE_VULKAN_INCLUDE="$PWD/Build/vulkan-headers/include"
python3 Source/tools/check_ci_toolchain.py
bash Source/tools/build_bundled_ffmpeg.sh 2
python3 build.py --jobs 2
./Build/catherine
```

The header clone is a one-time setup step. System Vulkan headers alone must be version 1.4.363 or newer. Keep `ffmpeg-runtime/` beside the executable for bundled playback. Linux requires x86-64-v2 plus base AVX; AVX2 and FMA are optional, selected only when the CPU and OS support them. The default Linux build uses O3 and ThinLTO. Use `--pgo` with a [locally trained Linux profile](Source/native-renderer/README.md#linux-profile-guided-builds).

#### Optional Flatpak packaging

On x86-64 Ubuntu 24.04, run the following after the Linux build with Python 3.12. GitHub Actions uses the same packaging script. It verifies the Linux archive and its checksum and writes the bundle and a new checksum to `Build/flatpak/`.

```sh
sudo apt-get install flatpak desktop-file-utils spirv-tools
flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo
flatpak install --user --no-related flathub org.freedesktop.Platform//25.08
python3 Source/tools/package_ci_release.py
python3 Source/tools/package_flatpak.py Build/release/*-Linux-x86_64.tar.gz
```

### Windows

Install Git, Python 3, CMake, **.NET SDK 10.0.203** (pinned in `global.json`), and Visual Studio with the C++ desktop workload, LLVM/Clang tools and Windows SDK. The selected compiler profile was produced with LLVM 22.1.3; use that version for the matching local toolchain. The Windows build statically links the setup backend and SPIRV-Tools into the game. Its first build fetches pinned SPIRV-Tools and SPIRV-Headers sources into `Build/`.

The recorded Windows recipes require the repository at `C:\catherine\recomp` (or a directory junction there pointing to your checkout). In that checkout, open Developer PowerShell and run:

```powershell
New-Item -ItemType Directory -Force Build\obj | Out-Null
git clone --depth 1 --branch v1.4.363 https://github.com/KhronosGroup/Vulkan-Headers.git Build/vulkan-headers
$vswhere = "${env:ProgramFiles(x86)}/Microsoft Visual Studio/Installer/vswhere.exe"
$vs = & $vswhere -latest -products '*' -property installationPath
$clang = "$vs/VC/Tools/Llvm/x64/bin/clang.exe"
& $clang --version
python Source/tools/prepare_windows_ci.py --clang "$clang"
python Source/tools/check_ci_toolchain.py
python build.py --jobs 2
```

The header clone is a one-time setup step. If LLVM is installed separately, set `$clang` to its `clang.exe` before running `prepare_windows_ci.py`; `clang++.exe` and `llvm-rc.exe` must be in the same directory. That script updates the local build manifest for your compiler and downloaded Vulkan headers.

The executable is `Build\catherine.exe`.

The Windows build also compiles `Build\CatherineInterpolation.dll` from
[`Source/interpolation/catherine_interpolation.cpp`](Source/interpolation/catherine_interpolation.cpp).
This adapter provides optional FMV smoothing through the third-party open-svpflow
backend. Its source, interface, dependency details and standalone build command
are documented in [the adapter build notes](Source/interpolation/README.md).
Release packaging uses the newly compiled adapter rather than an older binary.

The default build uses CPU-only character skinning, the selected CPU/rendering
optimizations and higher-resolution shadows. The O3 + ThinLTO compiler profile is
included in the repository; a separate experimental source folder is unnecessary.
See [the native renderer build notes](Source/native-renderer/README.md) for source
layout and verification commands.

## Planned Updates in Order of Importance

- Implement multiplayer (In progress)
- More configuration options like FSR and DLSS.
- A custom level editor.

## AI

<img width="244" height="394" alt="image" src="https://github.com/user-attachments/assets/3bb8e7af-bc77-4e6d-b2b1-a63202bbcd04" />

They better not find out that I'm really a flamingo... I mean, yes.
