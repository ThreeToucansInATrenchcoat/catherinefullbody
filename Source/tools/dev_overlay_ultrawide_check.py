"""Check the native F8 picker over startup, gameplay and FMV in a private fixture."""
from pathlib import Path
import argparse, ctypes as C, json, os, shutil, struct, subprocess, time
from PIL import Image
import ultrawide_game_check as q


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--tag', required=True)
    ap.add_argument('--aspect', required=True)
    ap.add_argument('--present', required=True, help='Upright client size, e.g. 2560x720')
    ap.add_argument('--exe', default='catherine2.exe')
    a = ap.parse_args()
    width, height = map(int, a.present.split('x'))
    out = q.B / 'ultrawide' / a.tag
    out.mkdir(exist_ok=False)
    protected = {n: q.sha(q.B / n) for n in ('save.dat', 'catherine-settings.ini')}
    for name in ('assets-required.json', 'assets-verification.json', 'dev-checkpoints.pak',
                 'CatherineInterpolation.dll', 'open_svpflow.dll', 'svpflow1_vs.dll', 'svpflow2_vs.dll'):
        if (q.B / name).is_file():
            q.hardlink(q.B / name, out / name)
    shutil.copytree(q.B / 'CathAssets', out / 'CathAssets', copy_function=q.hardlink)
    exe = out / 'Catherine.exe'
    shutil.copyfile(q.B / a.exe, exe)
    shutil.copyfile((q.B / a.exe).with_suffix('.map'), exe.with_suffix('.map'))
    shutil.copyfile(q.B / 'save.dat', out / 'save.dat')
    (out / 'catherine-settings.ini').write_text(
        '[Catherine]\nVersion=7\ndevmenu=true\nFps=30\nWindowHeight=720\n'
        'VSync=false\nFullscreen=false\nInternalUpscaling=0\nAntiAliasing=0\n'
        'BlackBarUltrawide=false\nMovieInterpolation=0\nP1Device=keyboard\nP2Device=none\n'
        '[Game]\nPuzzleDifficulty=2\nPuzzleType=0\n')
    env = {k: v for k, v in os.environ.items() if not k.startswith(('NX_', 'CATHERINE_'))}
    env.update(NX_HEADLESS='1', NX_MUTE='1', CATHERINE_PERF_BACKGROUND='1', CATHERINE_SKIP_UPDATE_CHECK='1',
               CATHERINE_RENDER_ASPECT=a.aspect, NX_PRESENT_TEST=a.present, TEMP=str(out), TMP=str(out))
    result = dict(passed=False, exe_sha256=q.sha(exe), aspect=a.aspect,
                  present=[width, height], captures=[])
    proc = pad = probe = None
    log = (out / 'game.log').open('wb')
    try:
        proc = subprocess.Popen([str(exe), '--assets-pak', str(q.B / 'assets.pak'), '--dev-menu'],
                                cwd=out, env=env, stdout=log, stderr=log,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        probe = q.Probe(proc.pid, exe.with_suffix('.map'))
        pad = q.Pad(proc.pid)
        hwnd = q.hidden_window(proc.pid)
        serial = clicks = 0

        def key(value):
            q.u.SendMessageW(hwnd, 0x100, value, 1)
            q.u.SendMessageW(hwnd, 0x101, value, 1)
            time.sleep(.3)

        def pointer(x, y, click=False):
            nonlocal serial, clicks
            serial += 1
            clicks += int(click)
            C.memmove(pad.data + 80, struct.pack('<iiIII', x, y, serial, clicks, 1), 20)
            time.sleep(.3)

        def query(value):
            pointer(500, 200, True)
            for unused in range(80):
                q.u.SendMessageW(hwnd, 0x102, 8, 1)
            for ch in str(value):
                q.u.SendMessageW(hwnd, 0x102, ord(ch), 1)
            time.sleep(.3)

        def capture(label):
            folder = out / 'frames'
            folder.mkdir(exist_ok=True)
            previous = {p: p.stat().st_mtime_ns for p in folder.glob('*.ppm')}
            (out / 'dump_frames').write_text('1 1\n')
            end = time.monotonic() + 20
            while time.monotonic() < end:
                assert proc.poll() is None, 'Owned game exited'
                for p in folder.glob('*.ppm'):
                    if previous.get(p) == p.stat().st_mtime_ns:
                        continue
                    try:
                        im = Image.open(p)
                        im.load()
                    except OSError:
                        continue
                    assert im.size == (width, height), (label, im.size, a.present)
                    im.save(out / (label + '.png'))
                    p.replace(out / (label + '.ppm'))
                    result['captures'].append(dict(label=label, image=str(out / (label + '.png'))))
                    print('Captured', a.tag, label, flush=True)
                    return im
                time.sleep(.1)
            raise TimeoutError(label)

        def ready(target):
            end = time.monotonic() + 90
            while time.monotonic() < end:
                assert proc.poll() is None
                status = probe.status()
                assert status['phase'] != 7, status
                if status['target'] == target and status['phase'] == 6 and not status['busy']:
                    return
                time.sleep(.1)
            raise TimeoutError((target, status))

        time.sleep(3)
        capture('startup-picker')
        pointer(1100, 200, True)
        capture('area-dropdown')
        pointer(1100, 330, True)  # Story puzzles enables the stage filter.
        pointer(1400, 200, True)
        capture('stage-dropdown')
        key(27)
        pointer(1100, 200, True)
        pointer(1100, 265, True)  # All areas.
        pointer(900, 825, True)
        capture('difficulty-dropdown')
        pointer(900, 754, True)  # Safety.
        pointer(500, 825, True)
        capture('karma-dropdown')
        pointer(500, 589, True)  # Karma 96.
        pointer(500, 435, True)
        request = probe.status()['request']
        pointer(500, 325)
        q.u.SendMessageW(hwnd, 0x20a, ((-120) & 0xffff) << 16, 0)
        time.sleep(.3)
        assert probe.status()['request'] == request, 'Hover/scroll started a load'
        query(10101)
        pointer(1100, 825, True)
        capture('puzzle-type-dropdown')
        pointer(1100, 757, True)  # Remix.
        capture('searched-level')
        pointer(500, 325, True)
        assert probe.status()['request'] == request, 'List click started a load'
        pointer(1450, 955, True)
        ready(10101)
        config = probe.q(probe.q(0x7000cc9f60))
        difficulty, puzzle_type = struct.unpack('<II', probe.read(config + 0x9b58, 8))
        karma = struct.unpack('<I', probe.read(config + 0x9958, 4))[0]
        assert (difficulty, puzzle_type, karma) == (3, 1, 96), (difficulty, puzzle_type, karma)
        key(119)
        capture('gameplay-picker')
        pointer(1230, 955, True)  # Close button.
        key(119)
        pointer(620, 106, True)
        capture('cutscenes-tab')
        pointer(1360, 198, True)
        capture('cutscene-day-dropdown')
        key(27)
        query(30014)
        capture('searched-movie')
        key(13)
        ready(30014)
        time.sleep(2)
        key(119)
        capture('movie-picker')
        result.update(passed=True, search=True, tabs=True, dropdowns=True, hover_and_scroll=True,
                      list_click_only_selects=True, explicit_load_button=True, keyboard_enter_load=True,
                      difficulty='Safety', puzzle_type='Remix', karma=96, loaded_level=10101, loaded_movie=30014,
                      F8=True, close_button=True)
    finally:
        if pad:
            pad.close()
        if probe:
            probe.close()
        if proc and proc.poll() is None:
            proc.terminate()
            proc.wait(15)
        log.close()
        result['user_data_unchanged'] = all(q.sha(q.B / n) == digest for n, digest in protected.items())
        assert result['user_data_unchanged']
        (out / 'validation.json').write_text(json.dumps(result, indent=2))
    print('PASS', out / 'validation.json', flush=True)


if __name__ == '__main__':
    main()
