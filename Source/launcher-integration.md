# Launcher integration

The shipped `recomplauncher.json` supplies the shared RecompLauncher and Quiver
setup/settings profile. The catalog fragment under `Source/launcher/` is a local
submission template; editing it does not update Quiver's live catalog.

## Automated installation

Automated setup accepts files, rather than extracted folders:

- Base game: NUP, NSP or XCI, required for a fresh installation.
- Keys: the user's decryption key file, for NSP and XCI only. An optional title.keys is read alongside it.
- Update: an optional Western 1.0.1 or 1.0.1a NUP or NSP. An update inside the game's NUP is used
  by itself, and a NUP game can't take an NSP update. Japanese and Chinese/Korean installations
  completely ignore an update path without opening it.

The optional **Download Russian translation (133 MB)** checkbox in Easy Setup
adds `--download-russian` to `--prepare`. Catherine downloads and verifies the
pack from GitHub in the launcher data directory, alongside assets.pak.
Existing packs are retained. Manual installation beside the executable still works.

Both launchers invoke the same game executable with these paths:

```text
Catherine.exe --prepare --game=GAME.nup [--update=UPDATE.nup]
Catherine.exe --prepare --game=GAME.nsp --keys=KEYS_FILE [--update=UPDATE.nsp]
```

Linux uses `catherine` with the same arguments. Separate flag/value arguments also
work. An empty optional update argument is harmless. The converter reads the
containers directly, applies an update while reading, and streams assets.pak;
it never unpacks a full second copy of the game first. The installer and reader
are embedded in the executable. Keys are not copied into the package or release.

`--prepare` exits after preparation and reports `progress <0..1> <message>` lines.
A normal launch with supplied paths prepares a missing package behind the scenes
and then starts the game. A normal standalone Windows launch without a package
opens the file-selection wizard, including the Decrypted Files option. Linux's
standalone folder picker remains available.

## Existing packages and game data

With assets.pak present, installation is skipped. The program identifies its region
from distinctive filenames in the RomFS index, generates missing shaders if needed,
and launches. Original NUP/NSP/XCI, update and keys files are not needed afterward.
The archive reader validates its directory and checks CRCs as content is read;
launch does not compare the package against known original-file fingerprints.

`RECOMPLAUNCHER_DATA` selects the portable data directory for packages, saves,
settings, logs and caches. Both launchers use the game's recompdata directory.
When launching directly without a launcher data path or explicit package, the
game checks for assets.pak beside the executable. If absent, recompdata/assets.pak
selects recompdata as the working folder for the translation pack, INI files,
saves, logs and caches. No existing files are moved.
Supplied runtime libraries and artwork remain beside the executable. Preparation
never changes the user's original game files, keys, saves or settings.

## Profiles and external launcher testing

The game input accepts NUP files, and NSP/XCI files that require the keys input. The update input
has `optional: true`; it is never required. No unverified dump hashes are advertised.
The Quiver catalog template uses corresponding file inputs and `portInput` names.
Current Quiver versions can run the shared profile's prepare step before Play.

The shared profile is validated against the official RecompLauncher JSON schema.
Local checks cover native argument forwarding, optional updates, missing original
sources after installation, direct conversion, region probes, shader generation,
quiet cancellation, and the existing-pak path. The Linux C# installer also builds.
Testing the external launchers' actual UI and publishing catalog changes are
separate steps; neither is implied by these local checks.

References:
- https://github.com/elripalda/RecompLauncher/blob/main/docs/SETUP-INPUTS.md
- https://github.com/QuiverLauncher/quiver-launcher
