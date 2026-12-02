# Catherine: Full Body PC Port

Based on the Switch version of the game, there was a shadps4 wrapper of this game available but that version is still locked to 30fps and is more of a no-frill type of recomp. I'm still going to thank and appreciate its existence though, because this was what got me interested in the game again.

I will say this has been a way more complicated port than anything else I've released so I'm less confident about this one.

## Features

- Native Windows and Linux support.
- 60 FPS by default, with an optional 40 FPS cap and an uncapped option. Code patches and interpolation enable higher frame rates, You'd be surprised just how many things broke when you go over 30 fps, most have been fixed but there may be minor things left that still run at the wrong speed.
- Full keyboard and mouse support.
- Native 21:9 and 32:9 ultrawide support, with proportioned gameplay, HUD, menus, dialogue, tutorials and cutscenes. Rapunzel retains its centred cabinet layout.
- Button prompts switch automatically between keyboard and mouse icons and the active controller’s icons.
- Updated Menus, Xbox controllers and more now have updated tutorials.
- Real game configuration options that are inside of the game like a real PC game. Includes things like MSAA anti-aliasing and FMV smoothing.
- Separate Rebind-able keys for both Player 1 and Player 2.
- Local co-op. Online play had to be removed. Babel Pair and Colosseum automatically use local co-op and stay greyed out until two distinct input devices are connected and assigned.

Borderless fullscreen is the default. Config also offers Windowed and Exclusive Fullscreen, with a confirmation preview that restores the previous mode if it fails or times out. F11 toggles windowed/fullscreen. Automatic window sizing uses 75% of display width. Adv. Graphics follows Display and contains nine image-quality controls in alphabetical order. Graphics edits remain pending until Confirm; the live preview can be kept or reverted without restarting. VSync is available on Display in every window mode.

Windows and Linux each use one executable for AVX and AVX2 CPUs. Its common code targets x86-64-v2 plus base AVX (including SSE4.2 and POPCNT); AVX2 and FMA are not required. At startup, the renderer checks the CPU and operating system's AVX support and automatically selects AVX2 versions of five graphics preparation routines when available. Older CPUs use the AVX-safe versions. Native GPU skinning remains available on both paths. Optional FMV interpolation uses frame blending on CPUs without its required AVX2/FMA features. The usual Vulkan GPU and driver requirements still apply.

Build the Windows executable with `python build.py --jobs 6`, then package it with `python Source/tools/package_release.py`. There is one Windows release ZIP and one Linux package, each with automatic AVX/AVX2 selection. Recent changes are recorded in [the changelog](Source/CHANGELOG.md).

On Windows, errors and crashes create `catherine-error.log` beside the game, or in the launcher's data folder. Send that file when reporting a problem: it includes Windows, CPU, GPU/driver, build and available function/stack details. Clean play creates no log; asset setup messages are excluded. If the install folder is unwritable, the fallback is `%LOCALAPPDATA%\Catherine Full Body\catherine-error.log`. The previous log is retained as `catherine-error.previous.log` when the file rotates.

For a fixed picture shape, set `AspectRatio` under `[Catherine]` in `catherine-settings.ini` to `0` for Auto, `1` for 16:9, `2` for 21:9, or `3` for 32:9, then restart.

Choose Text Language beside Voice Language on the Audio page. Confirm Save Settings to apply the selected text language.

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

## Installation

1. Decrypt and extract your own North American or European Switch copy (`0100BF00112C0000`) with update **1.0.1**,

   or Japanese base game (`0100BAE0077E4000`, version 0),

   or Chinese/Korean base game (`0100BC4010896000`, version 0).

   Western update files should be unpacked together with the base game for smoothest installation.

2. Launch `Catherine.exe` on Windows or `./catherine` from the extracted Linux release folder, then select the extracted folder.

3. Setup builds `assets.pak`, then generates the Vulkan shaders.

One executable supports Western, Japanese and Chinese/Korean assets. Setup identifies extracted versions using file sizes and small content fingerprints. 

Linux setup also needs SPIRV-Tools and either KDialog or Zenity. See the [Windows setup guide](Source/resources/INSTALL-ASSETS.txt) for more details.

## A word on encryption and what your files should look like

Why are you not decrypting the files yourself you ask? Good question! Nintendo are pretty litigious about these kind of things, I don't want to give them any reason to take this project down. You can use an external tool to unpack your game files or use an emulator to copy the folder, its a little bit more work but its not that hard.


Example layout for the game:

```text
ExtractedGame/
├── exefs/
│   ├── main
│   └── ...
└── romfs/
    └── data/
        └── ...
```

Select `ExtractedGame`, keeping all files inside it. `...` means other files are omitted from this example.


## Launcher integration

Release packaging includes `recomplauncher.json` for [Recomp Launcher](https://recomplauncher.com)
and compatible [Quiver Launcher](https://quiverlauncher.com) versions. Select your extracted game folder;
select the extracted 1.0.1 update separately only if it is not already merged.
Recomp Launcher runs setup without a separate setup window. Quiver reads the
same launch/settings profile; its catalog supplies the game/update selections and
save-backup locations, and Catherine's own setup window handles the first launch.

Launcher-managed sessions use `RECOMPLAUNCHER_DATA` for `assets.pak`, saves,
settings and logs, with disposable caches under `cache/`. Ordinary launches keep
using the folder beside the executable. Existing standalone saves are not moved
or overwritten; copy `save.dat` and `catherine-settings.ini` into the launcher's
`recompdata` folder to continue an existing game there.

The same executable supports `--prepare --game=FOLDER --update=FOLDER` for setup
without starting the game. Omit `--update` when the update is merged. Without
`RECOMPLAUNCHER_DATA`, setup uses the executable's folder. No game files or keys
are included in the release. See [launcher integration notes](Source/launcher-integration.md)
for validation and the remaining optional integrations.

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

Install Git, Python 3, **.NET SDK 10.0.203** (pinned in `global.json`), and Visual Studio with the C++ desktop workload, LLVM/Clang tools and Windows SDK. The selected compiler profile was produced with LLVM 22.1.3; use that version for the matching local toolchain.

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

The default build now includes native GPU skinning, the selected CPU/rendering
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
