"""Exercise native progress writes and cold loads using isolated, earned campaign saves.

python Source/tools/test_system_progress_restart.py --tag NEW_NAME --scenario intro-close
The game runs normally with a private copy of an earned checkpoint at 60 FPS.
"""
import argparse
from contextlib import contextmanager
import ctypes
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import time
import zipfile

from ultrawide_game_check import B, Pad, Probe, W, hardlink, hidden_window, k, sha, u

SPIRAL = "checkpoints/D1B7E3E2087FD9E5C6F4CC805FBC72CEC2F0C192DADEAEF499E9681FE906B12E.dat"
QUADRANGLE = "checkpoints/B63FB8A17760215966B2EE1FEB890D8B471E938A67900CF8DB1ADC11ED6E00D8.dat"
NIGHT10 = "fixtures/rin-night10/7C2E3EA74329A462160E88438D5FEE8829A4ACDEF3BD2480A165FD6598936FFF.dat"
SYSTEM = 0xc8000
LENGTH = 0x9810
# f_7000294090 announces flag 0x902, sets 0x938, and saves the system record.
# to_trial_one in gameSequence/E_gameSequence.pac sets 0x9f0 on first entry.
EARNED = (0, 4)
ANNOUNCED = (7, 1)
BABEL_INTRO = (0x1e, 1)


class Session:
    def __init__(self, proc, exe):
        self.proc = proc
        self.probe = Probe(proc.pid, exe.with_suffix(".map"))
        self.pad = None
        table = exe.with_suffix(".map").read_text(errors="replace")
        preferred = int(re.search(r"Preferred load address is\s+([\da-fA-F]+)", table)[1], 16)
        symbol = next(l for l in table.splitlines() if " catherine_piano_mouse.5 " in l)
        modules = (ctypes.c_void_p * 64)()
        size = W.DWORD()
        assert k.K32EnumProcessModules(self.probe.handle, modules, ctypes.sizeof(modules), ctypes.byref(size))
        self.page_address = modules[0] + int(symbol.split()[2], 16) - preferred

    def record(self):
        try:
            game = self.probe.q(self.probe.q(0x7000cc9f60))
            return self.probe.read(game + 8, LENGTH)
        except OSError:
            return bytes(LENGTH)

    def page(self):
        return int.from_bytes(self.probe.read(self.page_address, 4), "little")

    def key(self, key):
        if not self.pad:
            # Asset verification can outlast the input mapping startup timeout.
            # Let the outer wait poll until guest input exists.
            ready = k.OpenFileMappingW(2, False, f"Local\\CatherineBenchPad-{self.proc.pid}")
            if not ready:
                return
            k.CloseHandle(ready)
            self.pad = Pad(self.proc.pid)
        self.pad.key(key)

    def wait(self, label, predicate, action=None, timeout=140):
        end = time.monotonic() + timeout
        while time.monotonic() < end and self.proc.poll() is None:
            value = predicate()
            if value:
                print(label, flush=True)
                return value
            if action:
                action()
            time.sleep(.18)
        raise TimeoutError(f"{label}, process={self.proc.poll()}")

    def enter_babel(self):
        self.wait("Main piano ready", lambda: self.page() == 0xb0, lambda: self.key(32))
        time.sleep(.7)
        self.key(83)
        time.sleep(.4)
        self.key(32)
        self.wait("Babel piano ready", lambda: self.page() == 0xb4)
        time.sleep(.5)
        self.key(32)

    def playable(self):
        try:
            task = self.probe.q(self.probe.q(0x7000ccb640))
            return int.from_bytes(self.probe.read(task + 8, 4), "little") == 32
        except OSError:
            return False


@contextmanager
def launch(exe, phase):
    folder = exe.parent
    env = {k: v for k, v in os.environ.items()
           if not k.startswith(("NX_", "CATHERINE_")) and k != "RECOMPLAUNCHER_DATA"}
    env.update(NX_HEADLESS="1", NX_MUTE="1", CATHERINE_PERF_BACKGROUND="1", TEMP=str(folder), TMP=str(folder))
    with (folder / f"{phase}.log").open("wb") as log:
        # Concurrent native runs may contend for the installed asset pack's startup lock.
        errors = folder / "assets-errors.log"
        for attempt in range(5):
            previous = errors.stat().st_size if errors.exists() else 0
            game = subprocess.Popen([exe, "--assets-pak", B / "assets.pak"], cwd=folder, env=env,
                                    stdout=log, stderr=log, creationflags=subprocess.CREATE_NO_WINDOW)
            try:
                game.wait(2)
            except subprocess.TimeoutExpired:
                break
            diagnostic = errors.read_bytes()[previous:] if errors.exists() else b""
            if game.returncode != 2 or b"assets.pak.setup-lock" not in diagnostic or attempt == 4:
                raise RuntimeError(f"Asset startup exited {game.returncode}. See {folder / (phase + '.log')}")
            time.sleep(1 + attempt)
        s = None
        try:
            s = Session(game, exe)
            yield s
            u.SendMessageW(hidden_window(game.pid), 0x10, 0, 0)
            assert game.wait(20) == 0, "Ordinary window close failed"
        finally:
            if s:
                if s.pad:
                    s.pad.close()
                s.probe.close()
            if game.poll() is None:
                game.terminate()
                game.wait(15)


def flag(record, field):
    offset, mask = field
    return bool(record[offset] & mask)


def best(record):
    return struct.unpack_from("<IIff", record, 0x60)


def campaign_progress(record):
    # rap_init maps 0x94f to the cabinet's local Free Play display flag.
    # The pause menu f_700021a0e0 indexes six 13-byte rank tables for Skip.
    return dict(rapunzel_frontiers=struct.unpack_from("<II", record, 0x7b80),
                free_play=flag(record, (9, 0x80)), babel_stages=record[0] & 15,
                skip_ranks=list(record[0x7b87:0x7b87 + 6 * 13]),
                movie_flags=record[0x20:0x40].hex())


def run(exe, scenario):
    save = exe.parent / "save.dat"
    checkpoint = {"notice-save": SPIRAL, "night10-load": NIGHT10}.get(scenario, QUADRANGLE)
    with zipfile.ZipFile(B / "dev-checkpoints.pak") as archive:
        original = bytearray(archive.read(checkpoint))
    if scenario == "best-score":
        # The ordinary stage has been visited. Skip its one-time introduction
        # so keyboard confirmations operate only the character and stage menus.
        original[SYSTEM + BABEL_INTRO[0]] |= BABEL_INTRO[1]
    assert len(original) == SYSTEM + 0xa000
    save.write_bytes(original)
    start = original[SYSTEM:]
    report = dict(exe_sha256=sha(exe), scenario=scenario, checkpoint=checkpoint)

    def disk():
        return save.read_bytes()[SYSTEM:]

    with launch(exe, "earn") as s:
        report["pid_earn"] = s.proc.pid
        if scenario == "night10-load":
            earned = campaign_progress(start)
            assert earned["rapunzel_frontiers"] == (16, 16) and earned["free_play"]
            assert earned["babel_stages"] == 15 and earned["skip_ranks"][15] == 3
            assert flag(start, (0x20, 1)), "Earned opening movie is missing from fixture"
            s.wait("Night 10 profile loaded with all earned progress", lambda: campaign_progress(s.record()) == earned)
            report["restored_progress"] = earned
        elif scenario == "notice-save":
            assert flag(start, EARNED) and not flag(start, ANNOUNCED)
            s.wait("Earned stage announcement written by native title",
                   lambda: flag(s.record(), EARNED) and flag(s.record(), ANNOUNCED) and flag(disk(), ANNOUNCED),
                   lambda: s.key(32))
        elif scenario == "intro-close":
            assert not flag(start, BABEL_INTRO)
            s.enter_babel()
            s.wait("Babel introduction visited", lambda: flag(s.record(), BABEL_INTRO))
            time.sleep(.15)
            report["already_on_disk_before_close"] = flag(disk(), BABEL_INTRO)
        else:
            assert best(start) == (0, 0, 0, 0)
            s.enter_babel()
            s.wait("Altar playable", s.playable, lambda: s.key(32))
            time.sleep(1)
            ctypes.memmove(s.pad.data + 28, struct.pack("<I", 87), 4)
            time.sleep(4)
            ctypes.memset(s.pad.data, 0, 40)
            # Let the tower fall. The native loss screen awards the real local best.
            s.wait("Altar personal best written by native result screen",
                   lambda: best(s.record())[0] > 0 and best(s.record()) == best(disk()), timeout=160)
            report["personal_best"] = best(s.record())
    saved = save.read_bytes()
    assert saved[:SYSTEM] == original[:SYSTEM], "System update changed campaign slots"
    assert len(saved) == len(original)
    report["save_sha256"] = sha(save)
    report["intro_on_disk_after_close"] = flag(saved[SYSTEM:], BABEL_INTRO)
    (exe.parent / "result.json").write_text(json.dumps(report, indent=2))
    with launch(exe, "restart") as s:
        report["pid_restart"] = s.proc.pid
        # Stop when our distinctive earned checkpoint has loaded before title input.
        s.wait("Fresh launch restored the earned checkpoint", lambda: flag(s.record(), EARNED))
        actual = s.record()
        if scenario == "night10-load":
            assert campaign_progress(actual) == campaign_progress(saved[SYSTEM:]) == earned
        elif scenario == "best-score":
            assert best(actual) == tuple(report["personal_best"]), "Altar personal best reverted on restart"
        else:
            field = ANNOUNCED if scenario == "notice-save" else BABEL_INTRO
            assert flag(saved[SYSTEM:], field) and flag(actual, field), f"{scenario} lost on ordinary close/relaunch"
    assert (save.read_bytes()[:SYSTEM]) == original[:SYSTEM]
    report["passed"] = True
    (exe.parent / "result.json").write_text(json.dumps(report, indent=2))
    print(json.dumps(report), flush=True)


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--exe", default="Catherine.exe")
    p.add_argument("--tag", required=True)
    p.add_argument("--scenario", choices=("notice-save", "intro-close", "best-score", "night10-load"), default="notice-save")
    a = p.parse_args()
    if Path(a.tag).name != a.tag or a.tag in (".", ".."):
        p.error("--tag must be a new folder name")
    folder = B / "system-progress-restart" / a.tag
    folder.mkdir(parents=True, exist_ok=False)
    source = (B / a.exe).resolve()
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
    run(exe, a.scenario)


if __name__ == "__main__":
    main()
