"""Check cold-start medal recovery and legacy intro migration in a private game."""
import argparse
import json
from pathlib import Path
import shutil
import zipfile

from test_system_progress_restart import B, NIGHT10, SYSTEM, launch, sha
from ultrawide_game_check import hardlink

MEDALS = 0x7b87


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", default="catherine2.exe")
    parser.add_argument("--tag", required=True)
    args = parser.parse_args()
    if Path(args.tag).name != args.tag or args.tag in (".", ".."):
        parser.error("--tag must be a new folder name")
    folder = B / "persistent-unlocks" / args.tag
    folder.mkdir(exist_ok=False)
    source = (B / args.exe).resolve()
    exe = folder / "Catherine.exe"
    shutil.copyfile(source, exe)
    shutil.copyfile(source.with_suffix(".map"), exe.with_suffix(".map"))
    for name in ("assets-required.json", "assets-verification.json", "CatherineInterpolation.dll",
                 "open_svpflow.dll", "svpflow1_vs.dll", "svpflow2_vs.dll"):
        shutil.copyfile(B / name, folder / name)
    shutil.copytree(B / "CathAssets", folder / "CathAssets", copy_function=hardlink)
    ini = folder / "catherine-settings.ini"
    ini.write_text("[Catherine]\nVersion=7\nFps=60\nFullscreen=false\nWindowHeight=720\n"
                   "VSync=false\nMovieInterpolation=0\nP1Device=keyboard\nP2Device=none\n"
                   "[Progress]\nBabelIntroSeen=true\nColosseumIntroSeen=true\nJokerIntroSeen=true\n",
                   encoding="utf-8")
    with zipfile.ZipFile(B / "dev-checkpoints.pak") as z:
        original = bytearray(z.read(NIGHT10))
    # Controlled recovery case: three distinct Normal/Hard golds spread across
    # the first and last slots, with a stale shared medal/unlock table.
    original[19 * 0x8000:20 * 0x8000] = original[:0x8000]
    original[19 * 0x8000] = 19
    for slot in range(20):
        for row in range(6):
            for stage in range(10):
                original[slot * 0x8000 + 0x398 + row * 0x488 + stage * 0x74 + 6] = 0
    for slot, row, stage in ((0, 1, 0), (19, 0, 1), (19, 1, 2)):
        original[slot * 0x8000 + 0x398 + row * 0x488 + stage * 0x74 + 6] = 3
    original[SYSTEM] &= ~15
    original[SYSTEM + 9] &= ~128
    original[SYSTEM + 10:SYSTEM + 12] = bytes(2)
    original[SYSTEM + 0x1e] &= ~11
    original[SYSTEM + MEDALS:SYSTEM + MEDALS + 78] = bytes(78)
    save = folder / "save.dat"
    save.write_bytes(original)
    report = dict(exe_sha256=sha(exe), source_fixture=NIGHT10)

    def expected(record):
        return ((record[0] & 15) == 3 and (record[0x1e] & 11) == 11 and
                all(record[MEDALS + i] == 3 for i in (14, 2, 16)))

    for phase in ("recover", "restart"):
        with launch(exe, phase) as session:
            session.wait(f"{phase}: Menhir and migrated intros restored and saved",
                         lambda: expected(session.record()) and expected(save.read_bytes()[SYSTEM:]))
            assert not session.record()[9] & 128, "Medals falsely marked the story complete"
            report[phase] = dict(pid=session.proc.pid, native_flags=session.record()[:32].hex())
        actual = save.read_bytes()
        assert actual[:SYSTEM] == original[:SYSTEM], "Recovery changed a campaign slot"
        assert actual[SYSTEM + 0x9810:] == original[SYSTEM + 0x9810:], "Recovery changed padding"
        assert "[Progress]" not in ini.read_text(encoding="utf-8")
    report.update(passed=True, campaign_slots_unchanged=True, progress_only_in_save_dat=True,
                  save_sha256=sha(save))
    (folder / "result.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(json.dumps(report), flush=True)


if __name__ == "__main__":
    main()
