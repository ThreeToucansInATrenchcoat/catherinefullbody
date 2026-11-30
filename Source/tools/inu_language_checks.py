"""Portable Inu stream checks and ownership of the ninth live font variant."""
from pathlib import Path
import json
import subprocess


def main():
    root = Path(__file__).resolve().parents[2]
    manifest = json.loads((root / "Source/build-manifest.json").read_text())
    output = root / "Build/inu-checks"
    output.mkdir(exist_ok=True)
    include = root / "Source/imports/base/guest-timing/include"
    exe = output / "inu_language_test.exe"
    subprocess.run([manifest["linker"], "-std=c++20", "-O2", "-I" + str(include),
                    "-I" + str(root / "Source/imports/graphics/src"),
                    str(root / "Source/tests/inu_language_test.cpp"), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)
    unit = next(unit for unit in manifest["units"] if unit["id"] == 6)
    exe = output / "live_language_font_test.exe"
    subprocess.run([manifest["compiler"], "-O2", *[arg for arg in unit["command"] if arg.startswith("-I")],
                    str(root / "Source/tests/live_language_font_test.c"), "-o", str(exe)], check=True)
    subprocess.run([str(exe)], check=True)

    exe = output / "inu_voice_audio_test.exe"
    subprocess.run([manifest["linker"], "-std=c++20", "-O2", "-D_CRT_SECURE_NO_WARNINGS",
                    "-I" + str(root / "Source/imports/graphics/src"),
                    str(root / "Source/tests/inu_voice_audio_test.cpp"), "-o", str(exe)], check=True)
    subprocess.run([str(exe), str(root / "Source/CathAssets/Inu/barks.pcm")], check=True)


if __name__ == "__main__":
    main()
