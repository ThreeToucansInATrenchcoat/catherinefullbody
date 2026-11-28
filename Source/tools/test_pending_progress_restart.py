"""Earn the opening movie in a normal new game, close the window, then verify a cold boot.

The fixture uses a copy of a shipped checkpoint with its opening-movie bit cleared.
All input goes to this process's named test pad. No developer destination is used.
"""
import argparse
import json
import os
import re
from pathlib import Path
import shutil
import subprocess
import time
import zipfile

from ultrawide_game_check import B, Pad, Probe, hardlink, hidden_window, sha, u

CHECKPOINT = "checkpoints/B63FB8A17760215966B2EE1FEB890D8B471E938A67900CF8DB1ADC11ED6E00D8.dat"
SYSTEM = 0xc8000
RECORD = 0x9810
MOVIE_BYTE = 0x20  # BIT_ON(0x700), native game+0x28
WM_CLOSE = 0x10


def play(exe, phase):
    folder = exe.parent
    environment = {k: v for k, v in os.environ.items()
                   if not k.startswith(("NX_", "CATHERINE_")) and k != "RECOMPLAUNCHER_DATA"}
    environment.update(NX_HEADLESS="1", NX_MUTE="1", CATHERINE_PERF_BACKGROUND="1",
                       TEMP=str(folder), TMP=str(folder))
    with (folder / f"{phase}.log").open("wb") as log:
        proc = subprocess.Popen([exe, "--assets-pak", B / "assets.pak"], env=environment,
                                cwd=folder, stdout=log, stderr=log, creationflags=subprocess.CREATE_NO_WINDOW)
        probe = pad = None
        try:
            probe = Probe(proc.pid, exe.with_suffix(".map"))
            text = exe.with_suffix(".map").read_text(errors="replace")
            def address(fragment):
                line = next(line for line in text.splitlines() if fragment in line)
                return int(re.match(r"\s*\S+\s+\S+\s+([0-9a-fA-F]+)", line)[1], 16)
            loader = next(line for line in text.splitlines() if "?state@" in line and "CatherineDevLoadStatus" in line)
            slide = probe.loader - address(loader)
            page_address = slide + address(" catherine_piano_mouse.5 ")
            menu_address = slide + address(" catherine_piano_mouse.0 ")
            deadline = time.monotonic() + 120
            while time.monotonic() < deadline and proc.poll() is None:
                try:
                    hwnd = hidden_window(proc.pid)
                except AssertionError:
                    time.sleep(.05)
                    continue
                if phase == "early":
                    break
                try:
                    owner = probe.q(probe.q(0x7000cc9f60))
                    record = probe.read(owner + 8, RECORD)
                except OSError:
                    time.sleep(.05)
                    continue
                if record[MOVIE_BYTE] & 1:
                    # Finish this guest update before asking its window to quit.
                    time.sleep(.12)
                    break
                if phase == "earn":
                    if not pad:
                        pad = Pad(proc.pid)
                    page = int.from_bytes(probe.read(page_address, 4), "little")
                    menu = probe.q(menu_address)
                    # An existing campaign defaults to Continue on the story submenu.
                    row = int.from_bytes(probe.read(menu + 0xb2, 2), "little") if menu and page == 0xb2 else 0
                    pad.key(ord("W") if row else 32)
                time.sleep(.25)
            else:
                raise AssertionError(f"{phase} did not reach its native state, process={proc.poll()}")
            u.SendMessageW(hwnd, WM_CLOSE, 0, 0)
            assert proc.wait(15) == 0
            return proc.pid
        finally:
            if pad:
                pad.close()
            if probe:
                probe.close()
            if proc.poll() is None:
                proc.terminate()
                proc.wait(15)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", default="Catherine.exe")
    parser.add_argument("--tag", required=True)
    args = parser.parse_args()
    if Path(args.tag).name != args.tag or args.tag in (".", ".."):
        parser.error("Use a new folder name for --tag")
    folder = B / "system-progress-restart" / args.tag
    folder.mkdir(parents=True, exist_ok=False)
    source = B / args.exe
    exe = folder / "Catherine.exe"
    shutil.copyfile(source, exe)
    shutil.copyfile(source.with_suffix(".map"), exe.with_suffix(".map"))
    for name in ("assets-required.json", "assets-verification.json", "CatherineInterpolation.dll",
                 "open_svpflow.dll", "svpflow1_vs.dll", "svpflow2_vs.dll"):
        shutil.copyfile(B / name, folder / name)
    shutil.copytree(B / "CathAssets", folder / "CathAssets", copy_function=hardlink)
    (folder / "catherine-settings.ini").write_text(
        "[Catherine]\nVersion=7\nFps=60\nFullscreen=false\nWindowHeight=720\n"
        "VSync=false\nMovieInterpolation=0\nP1Device=keyboard\nP2Device=none\n")
    with zipfile.ZipFile(B / "dev-checkpoints.pak") as archive:
        original = bytearray(archive.read(CHECKPOINT))
    assert len(original) == SYSTEM + 0xa000
    original[SYSTEM + MOVIE_BYTE] &= 0xfe
    save = folder / "save.dat"
    save.write_bytes(original)
    report = dict(exe_sha256=sha(exe), checkpoint=CHECKPOINT, phases={})
    for phase in ("early", "earn", "restart"):
        # AssetSetup locks the shared installed pack while it checks startup.
        # Other isolated QA processes can momentarily hold that lock.
        for attempt in range(6):
            errors = folder / "assets-errors.log"
            before = errors.stat().st_mtime_ns if errors.exists() else None
            try:
                pid = play(exe, phase)
                break
            except AssertionError:
                if (attempt == 5 or not errors.exists() or errors.stat().st_mtime_ns == before
                        or "assets.pak.setup-lock" not in errors.read_text(errors="replace")):
                    raise
                time.sleep(1.5 + attempt)
        disk = save.read_bytes()
        assert disk[:SYSTEM] == original[:SYSTEM], f"{phase} modified a campaign slot"
        assert len(disk) == len(original)
        if phase == "early":
            assert disk == original, "Closing during startup changed the save"
        else:
            assert disk[SYSTEM + MOVIE_BYTE] & 1, "Opening movie disappeared after ordinary close"
            assert disk[SYSTEM + RECORD:] == original[SYSTEM + RECORD:], "Profile update changed native padding"
        report["phases"][phase] = dict(pid=pid, save_sha256=sha(save))
        print(f"{phase} passed", flush=True)
    (folder / "result.json").write_text(json.dumps(report, indent=2))
    print(json.dumps(report))

if __name__ == "__main__":
    main()
