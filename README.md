# Catherine: Full Body PC Port

The main branch contains the **2.0 source**, with native gameplay movement, animation and cameras, expanded installation options, and bundled Russian language support.

Windows and Linux packages are built by [GitHub Actions](https://github.com/ThreeToucansInATrenchcoat/catherinefullbody/actions/workflows/release.yml). Version 2.0 is being tested before publication; the [latest published release](https://github.com/ThreeToucansInATrenchcoat/catherinefullbody/releases/latest) remains available. See the [2.0 changelog](.github/2.0-notes.md).

Based on the Switch version of the game, there was a shadps4 wrapper of this game available but that version is still locked to 30fps and is more of a no-frill type of recomp. I'm still going to thank and appreciate its existence though, because this was what got me interested in the game again.

## Features

- Native Windows and Linux support.
- 60 FPS by default, with an optional 40 FPS cap and an uncapped option. Gameplay movement, animation and cameras update natively at the running frame rate while preserving normal game speed.
- Full keyboard and mouse support.
- Native 21:9 and 32:9 ultrawide support, with proportioned gameplay, HUD, menus, dialogue, tutorials and cutscenes. Rapunzel retains its centred cabinet layout.
- Button prompts switch automatically between keyboard and mouse icons and the active controller’s icons.
- Updated Menus, Xbox controllers and more now have updated tutorials.
- Real game configuration options that are inside of the game like a real PC game. Includes things like MSAA anti-aliasing and FMV smoothing.
- Separate Rebind-able keys for both Player 1 and Player 2.
- Local co-op. Online play had to be removed. Babel Pair and Colosseum automatically use local co-op and stay greyed out until two distinct input devices are connected and assigned.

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

Windows setup accepts a base-game NSP or XCI using keys supplied by you, or an already decrypted folder. Keys are read locally and are never included in the game package. RecompLauncher and Quiver use NSP/XCI paths for automated setup on Windows and Linux; Linux's standalone folder picker remains available.

| Region | Game files | 
|---|---|
| Western (North America / Europe) | 1.0 base game | 
| Western (North America / Europe) | 1.0 base game + optional 1.0.1 update | 
| Japanese | 1.0 base game only | 
| Chinese / Korean | 1.0 base game only | 
| Russian translation (included) | The bundled `Russian.pak` adds Russian to any supported region. Existing merged Russian asset packages also remain supported. |

Example layout for the game:

```text
ExtractedGame/
├── exefs/
│   ├── ...
└── romfs/
|   └── ...
```
The Western 1.0.1 update is **optional**. With container installation, select its NSP in the optional update field. With extracted files, extract the update together with the base game if you want to use it.

Do **NOT** attempt to use the 1.01 update for the Japanese or Korean of the game, it is not compatible.

For decrypted-folder installation, select `ExtractedGame`. Files such as extraction reports, movie-viewer error logs, and `main.npdm` are not required.


### Russian language

Windows and Linux downloads include the runtime-ready `Russian.pak` beside the executable. Select Russian under Text Language and save settings to use it. It works with Western 1.0, Western 1.01, Japanese and Chinese/Korean assets. The original languages and `assets.pak` are retained, and bundling the pack does not change your selected language. On Japanese and Chinese/Korean installations, switching to or from Russian takes effect after restarting the game; a translated note appears in the language menu. Western language switches keep their live behavior.

The source copy of `Russian.pak` uses Git LFS. Install Git LFS and run `git lfs pull` before packaging a source checkout. The pack is translation data, not a standalone game; users still supply their original game files.

### Game updates

Normal desktop launches check the GitHub repository's latest stable release. If a newer version is available, choose Yes to download, verify, apply and restart, or No to play the installed version. Prereleases are excluded. An unavailable network or failed check does not prevent play. Updates retain game packages, `Russian.pak`, settings and saves. Downloaded runtime files are staged and checked before replacement, with rollback and a recovery journal for interrupted updates. Launcher preparation and headless tests skip the prompt; development/Beta version labels are not automatically replaced by stable builds.

## Installation

1. If `assets.pak` already exists, the installer is skipped. The game identifies its region, generates missing shaders if needed, and launches.

2. Otherwise, launch `Catherine.exe` on Windows and choose **XCI / NSPs** or **Decrypted Files**. For containers, select your decryption key file, then the base game, and optionally the Western 1.01 update NSP. Put `title.keys` beside your decryption key file if your dump needs it. For decrypted files, select the folder containing `exefs` and `romfs`. On Linux, launch `./catherine` and select your extracted folder.

3. Setup builds `assets.pak`, then generates the Vulkan shaders.

Linux setup also needs SPIRV-Tools and either KDialog or Zenity. See the [Windows setup guide](Source/resources/INSTALL-ASSETS.txt) for more details.

## Launcher integration

Release packaging includes `recomplauncher.json` for [Recomp Launcher](https://recomplauncher.com)
and compatible [Quiver Launcher](https://quiverlauncher.com) versions. Recomp Launcher runs setup without a separate setup window. 
Quiver reads the same launch/settings profile. Automated setup passes the base-game and keys paths, plus an optional Western update NSP, to the main executable. The converter streams directly into assets.pak and prepares shaders behind the scenes.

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

The default build uses CPU-only character skinning, the selected CPU/rendering
optimizations and higher-resolution shadows. The O3 + ThinLTO compiler profile is
included in the repository; a separate experimental source folder is unnecessary.
See [the native renderer build notes](Source/native-renderer/README.md) for source
layout and verification commands.

## Planned Updates in Order of Importance

- More configuration options like FSR and DLSS.
- Restore the voting system. Other online features are outside my plans, but forks and pull requests are welcome.
- A custom level editor.

## AI

<img width="244" height="394" alt="image" src="https://github.com/user-attachments/assets/3bb8e7af-bc77-4e6d-b2b1-a63202bbcd04" />

They better not find out that I'm really a flamingo... I mean, yes.
