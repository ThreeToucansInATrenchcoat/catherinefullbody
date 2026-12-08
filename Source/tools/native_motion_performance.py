"""Private, map-free benchmark for release/Beta using identical runtime files.

Run variants sequentially. Idle or real-input horizontal movement uses the same
timeline for each image. Stack profiling follows the measured interval separately.
"""
from pathlib import Path
import argparse
import configparser
import ctypes as C
from ctypes import wintypes as W
import json
import math
import os
import re
import shutil
import struct
import subprocess
import time
import ultrawide_game_check as q
from native_motion_perf_records import HEADER, ENTRY, CAPACITY, header, summarize

ROOT = Path(__file__).resolve().parents[2]
k, u = q.k, q.u
k.QueryPerformanceCounter.argtypes = [C.POINTER(C.c_int64)]
k.GetProcessTimes.argtypes = [W.HANDLE] + [C.POINTER(C.c_uint64)] * 4
k.QueryProcessCycleTime.argtypes = [W.HANDLE, C.POINTER(C.c_uint64)]
u.GetForegroundWindow.restype = W.HWND
u.GetWindowLongW.argtypes = [W.HWND, C.c_int]
u.GetWindowLongW.restype = W.LONG
u.PostMessageW.argtypes = [W.HWND, W.UINT, W.WPARAM, W.LPARAM]


class GuiThreadInfo(C.Structure):
    _fields_ = [('size', W.DWORD), ('flags', W.DWORD),
                ('active', W.HWND), ('focus', W.HWND), ('capture', W.HWND),
                ('menu', W.HWND), ('move_size', W.HWND), ('caret', W.HWND),
                ('caret_rect', W.RECT)]


u.GetGUIThreadInfo.argtypes = [W.DWORD, C.POINTER(GuiThreadInfo)]


def qpc():
    value = C.c_int64()
    assert k.QueryPerformanceCounter(C.byref(value))
    return value.value


class Memory:
    def __init__(self, pid):
        self.handle = k.OpenProcess(0x410, False, pid)
        assert self.handle

    read = q.Probe.read
    q = q.Probe.q

    def counters(self):
        times = [C.c_uint64() for _ in range(4)]
        assert k.GetProcessTimes(self.handle, *(C.byref(v) for v in times))
        cycles = C.c_uint64()
        assert k.QueryProcessCycleTime(self.handle, C.byref(cycles))
        return (times[2].value + times[3].value) * 1e-7, cycles.value

    def player(self, level):
        registry = self.q(0x7000ccadf0)
        actor = self.q(registry) if registry else 0
        assert actor and self.q(actor) == 0x7000abff90
        assert self.q(0x7000abff90 + 0x60) == 0x70001bf390
        assert self.q(0x7000abff90 + 0x140) == 0x7000151fb0
        holder = self.q(0x7000cca5d8)
        manager = self.q(holder)
        stage = self.q(manager + 0x668)
        stage_floor = struct.unpack('<2I', self.read(stage + 0x18, 8))
        assert stage_floor == ((level - 10000) // 100, level % 100)
        model = self.q(actor + 0x20)
        xyz = struct.unpack('<3f', self.read(model + 0x5d0, 12))
        assert all(math.isfinite(v) for v in xyz)
        state = struct.unpack('<2I', self.read(actor + 0x18c, 8))
        task_holder = self.q(0x7000ccb640)
        task = self.q(task_holder)
        phase = struct.unpack('<I', self.read(task + 8, 4))[0]
        return dict(actor=hex(actor), model=hex(model), position=xyz,
                    state=state, stage_floor=stage_floor, puzzle_phase=phase)

    def close(self):
        k.CloseHandle(self.handle)


class Capture:
    def __init__(self, pid):
        self.pid = pid
        self.handle = k.OpenFileMappingW(4, False, f'Local\\CatherinePerfCapture-{pid}')
        assert self.handle, 'Public present-capture mapping missing'
        self.view = None
        try:
            self.view = k.MapViewOfFile(self.handle, 4, 0, 0, 64 + CAPACITY * ENTRY.size)
            assert self.view
            self.header()
        except Exception:
            if self.view:k.UnmapViewOfFile(self.view)
            k.CloseHandle(self.handle)
            raise

    def header(self):
        return header(C.string_at(self.view, HEADER.size), self.pid)

    def rows(self, first, end):
        assert 0 <= first < end < CAPACITY
        return C.string_at(self.view + HEADER.size + first * ENTRY.size, (end - first) * ENTRY.size)

    def close(self):
        k.UnmapViewOfFile(self.view)
        k.CloseHandle(self.handle)


def windows(pid):
    found = []

    @q.CALL
    def visit(hwnd, _):
        owner = W.DWORD()
        u.GetWindowThreadProcessId(hwnd, C.byref(owner))
        name = C.create_unicode_buffer(256)
        if owner.value == pid:
            u.GetClassNameW(hwnd, name, len(name))
            if name.value.endswith('Recomp'):
                found.append(hwnd)
        return True

    u.EnumWindows(visit, 0)
    return found


def passive(hwnd):
    info = GuiThreadInfo()
    info.size = C.sizeof(info)
    tid = u.GetWindowThreadProcessId(hwnd, None)
    assert u.GetWindowLongW(hwnd, -20) & 0x08000000, 'Owned window is not non-activating'
    assert u.GetGUIThreadInfo(tid, C.byref(info)) and not info.capture
    assert u.GetForegroundWindow() != hwnd, 'Owned window took foreground'


def prepare(a, out):
    # Copy runtime data: verification receipts or settings may be written there.
    # Exclude the template exe so replacing it cannot mutate a shared hard link.
    assert not out.resolve().is_relative_to(a.runtime_dir.resolve()), 'Runtime template must not contain the output directory'
    shutil.copytree(a.runtime_dir, out, dirs_exist_ok=True,
                    ignore=shutil.ignore_patterns('Catherine.exe', '*.map', '*.pdb'))
    exe = out/'Catherine.exe'
    try:
        os.link(a.exe, exe)
    except OSError:
        shutil.copyfile(a.exe, exe)
    shutil.copyfile(a.save, out/'save.dat')
    checkpoint = ROOT/'Build/dev-checkpoints.pak'
    if checkpoint.exists():
        q.hardlink(checkpoint, out/checkpoint.name)
    for receipt in a.assets_pak.parent.glob('assets-verification-*.json'):
        shutil.copyfile(receipt, out/receipt.name)
    for cache in (ROOT/'Build').glob('pipelines_*.bin'):
        shutil.copyfile(cache, out/cache.name)
    ini = configparser.ConfigParser(interpolation=None)
    ini.optionxform = str
    if a.settings_from:
        ini.read(a.settings_from, encoding='utf-8-sig')
    if not ini.has_section('Catherine'):
        ini.add_section('Catherine')
    fixed = dict(Version='7', devmenu='true', Fps='0', VSync='false',
                 TripleBuffering='false', Fullscreen='false', P1Device='qa:controller-1',
                 P2Device='none', SkipStartupLogos='true', MovieInterpolation='0')
    if not a.settings_from or a.low_resolution:
        fixed.update(WindowHeight='720', InternalUpscaling='0', AntiAliasing='0', Supersampling='0')
    # Remove any case variants before writing one authoritative entry.
    for name, value in fixed.items():
        for old in list(ini['Catherine']):
            if old.lower() == name.lower():
                del ini['Catherine'][old]
        ini['Catherine'][name] = value
    with (out/'catherine-settings.ini').open('w') as stream:
        ini.write(stream)
    return exe


def input_at(elapsed, motion, first_direction='left'):
    if motion == 'bounce' and elapsed % 1 < .18:
        left = int(elapsed) % 2 == (0 if first_direction == 'left' else 1)
        return (1 << (12 if left else 14), -32767 if left else 32767, 0, 0, 0)
    return (0, 0, 0, 0, 0)


def observe_interval(a, proc, memory, pad, hwnd, origin, checks=None):
    start = time.monotonic()
    deadline = start + a.seconds
    checks = [] if checks is None else checks
    previous = requested = (0, 0, 0, 0, 0)
    changed_at = start
    while time.monotonic() < deadline:
        now = time.monotonic()
        intended = input_at(now - start, a.motion, a.first_direction)
        if intended != requested:
            previous, requested, changed_at = requested, intended, now
            C.memmove(pad.data, struct.pack('<Q4i', *requested), 24)
        assert proc.poll() is None, 'Owned game exited during sample'
        passive(hwnd)
        consumed = struct.unpack('<Q4i', C.string_at(pad.data + 48, 24))
        # Input publication is asynchronous. Permit only the old/new private
        # command for its first 100 ms; no physical controller input is admitted.
        allowed = (requested, previous) if now - changed_at < .1 else (requested,)
        assert consumed in allowed, ('Unexpected private controller input', consumed, allowed)
        state = memory.player(a.level)
        checks.append(dict(elapsed_s=now-start, input=requested, consumed_input=consumed, **state))
        assert state['actor'] == origin['actor'] and state['model'] == origin['model']
        assert state['puzzle_phase'] == 32, ('Puzzle left its active phase', state['puzzle_phase'])
        distance = math.dist(state['position'], origin['position'])
        if a.motion == 'idle':
            assert distance < .01, 'Idle player moved'
        else:
            assert distance < 320 and abs(state['position'][1] - origin['position'][1]) < 5, 'Movement left the starting platform'
        time.sleep(.025 if a.motion == 'bounce' else .25)
    C.memmove(pad.data, struct.pack('<Q4i', 0, 0, 0, 0, 0), 24)
    if a.motion == 'bounce':
        assert max(math.dist(row['position'], origin['position']) for row in checks) > 50, 'Movement input did not produce a hop'
    return checks


def capture_frame(out, proc):
    # Requested only after timing or after an error, never inside a sample.
    from PIL import Image
    (out/'dump_frames').write_text('1 1\n')
    deadline=time.monotonic()+6
    while proc.poll() is None and time.monotonic()<deadline:
        for path in (out/'frames').glob('*.ppm'):
            try:
                with Image.open(path) as frame:
                    frame.load();frame.save(out/'frame.png')
                return str(out/'frame.png')
            except OSError:
                pass
        time.sleep(.05)
    raise TimeoutError('No complete diagnostic frame was produced')


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--exe', type=Path, required=True)
    p.add_argument('--runtime-dir', type=Path, required=True)
    p.add_argument('--assets-pak', type=Path, required=True)
    p.add_argument('--save', type=Path, default=ROOT/'Build/save.dat')
    p.add_argument('--settings-from', type=Path)
    p.add_argument('--low-resolution', action='store_true')
    p.add_argument('--level', type=int, choices=(10101, 10201, 10202), required=True)
    p.add_argument('--tag', required=True)
    p.add_argument('--seconds', type=float, default=15)
    p.add_argument('--settle', type=float, default=8)
    p.add_argument('--motion', choices=('idle', 'bounce'), default='idle', help='Bounce uses alternating 180 ms left/right inputs once per second')
    p.add_argument('--first-direction', choices=('left','right'), default='left')
    p.add_argument('--capture-frame', action='store_true', help='Capture a diagnostic frame after the measured interval')
    p.add_argument('--env',action='append',default=[],help='Explicit native/direct prototype flag, recorded in the result')
    p.add_argument('--profile-seconds',type=float,default=0,help='Sample owned stacks after the timed interval, separately')
    p.add_argument('--sampler',type=Path,default=ROOT/'Build/native-motion/native_motion_stacksampler.exe')
    a = p.parse_args()
    assert re.fullmatch('[A-Za-z0-9_-]+', a.tag)
    assert 2 <= a.seconds <= 30 and 0 <= a.settle <= 30
    assert 0 <= a.profile_seconds <= 30
    for name in ('exe', 'runtime_dir', 'assets_pak', 'save'):
        setattr(a, name, getattr(a, name).resolve(strict=True))
    out = ROOT/'Build/native-motion/performance/runs'/f'{a.tag}-{time.time_ns()}'
    out.mkdir(parents=True, exist_ok=False)
    protected = {path: q.sha(path) for path in (ROOT/'Build/save.dat', ROOT/'Build/catherine-settings.ini', a.save)}
    if a.settings_from:
        protected[a.settings_from.resolve()] = q.sha(a.settings_from)
    pack_identity = (a.assets_pak.stat().st_size, a.assets_pak.stat().st_mtime_ns)
    exe = prepare(a, out)
    exe_hash = q.sha(exe)
    env = {name: value for name, value in os.environ.items() if not name.startswith(('NX_', 'CATHERINE_'))}
    env.update(NX_MUTE='1', CATHERINE_PERF_CAPTURE='1', CATHERINE_PERF_BACKGROUND='1',
               CATHERINE_DEV_INFINITE_HEALTH='1', RECOMPLAUNCHER_DATA=str(out), TEMP=str(out), TMP=str(out))
    for item in a.env:
        name,value=item.split('=',1)
        assert name.startswith(('CATHERINE_NATIVE_','CATHERINE_DIRECT_')) and value in ('0','1')
        env[name]=value
    proc = memory = pad = capture = hwnd = None
    result = dict(passed=False, exe_sha256=exe_hash, level=a.level, runtime_dir=str(a.runtime_dir), native_environment=a.env,
                  assets_pak=str(a.assets_pak), asset_identity=pack_identity,
                  settings_sha256=q.sha(out/'catherine-settings.ini'),
                  motion=a.motion, first_direction=a.first_direction, background=True, typed_player_checks=[], scope='Matched private background presents/process CPU; foreground play, GPU timing and full-route gameplay remain separate.')
    log = (out/'game.log').open('wb')
    try:
        proc = subprocess.Popen([str(exe), '--assets-pak', str(a.assets_pak), '--dev-level', str(a.level)],
                                cwd=out, env=env, stdout=log, stderr=log,
                                creationflags=subprocess.CREATE_NO_WINDOW)
        memory = Memory(proc.pid)
        deadline = time.monotonic() + 90
        while time.monotonic() < deadline:
            assert proc.poll() is None, ('Owned game exited', proc.returncode)
            try:
                origin = memory.player(a.level)
                assert origin['puzzle_phase'] == 32
                found = windows(proc.pid)
                assert len(found) == 1
                hwnd = found[0]
                passive(hwnd)
                break
            except (AssertionError, OSError):
                time.sleep(.1)
        else:
            raise TimeoutError('Typed requested player/stage/window did not become ready')
        pad = q.Pad(proc.pid)
        C.memmove(pad.data, struct.pack('<QiiiiII', 0, 0, 0, 0, 0, 2, 0), 32)
        time.sleep(a.settle)
        origin = memory.player(a.level)
        client = W.RECT()
        previous_dpi = u.SetThreadDpiAwarenessContext(C.c_void_p(-4))
        try:
            assert u.GetClientRect(hwnd,C.byref(client))
        finally:
            if previous_dpi:
                u.SetThreadDpiAwarenessContext(previous_dpi)
        result['client_size'] = [client.right-client.left,client.bottom-client.top]
        render_root = memory.q(0x7000cc9498)
        result['published_render_size'] = struct.unpack('<2I',memory.read(render_root+0x6480,8))
        result['vector_job_easing_constant'] = struct.unpack('<f',memory.read(0x700071a198,4))[0]
        capture = Capture(proc.pid)
        first = capture.header()
        before_cpu, before_cycles = memory.counters()
        begin = qpc()
        checks = observe_interval(a, proc, memory, pad, hwnd, origin, result['typed_player_checks'])
        end = qpc()
        after_cpu, after_cycles = memory.counters()
        last = capture.header()
        blob = capture.rows(first['count'], last['count'])
        (out/'present-records.bin').write_bytes(blob)
        result.update(summarize(blob, first['count'], first['frequency'], begin, end))
        result.update(passed=True, cpu_seconds=after_cpu-before_cpu,
                      process_cpu_cores=(after_cpu-before_cpu)/result['duration_s'],
                      cpu_cycles_per_present=(after_cycles-before_cycles)/result['presents'],
                      typed_player_checks=checks, capture_first_index=first['count'],
                      capture_frequency=first['frequency'], begin_qpc=begin, end_qpc=end)
        if a.capture_frame:
            result['capture_image'] = capture_frame(out, proc)
        if a.profile_seconds:
            map_path=a.exe.with_suffix('.map')
            if map_path.exists():
                manifest=a.exe.with_suffix('.build.json')
                assert manifest.exists() and json.loads(manifest.read_text())['exe_sha256']==exe_hash,'Symbol source does not match the measured image'
                shutil.copyfile(map_path,out/'Catherine.map');result['symbol_map_sha256']=q.sha(map_path)
            with (out/'sampler.log').open('wb') as sampler_log:
                sampled = subprocess.Popen([str(a.sampler.resolve(strict=True)),str(proc.pid),str(a.profile_seconds),str(out/'stacks.csv'),'10','2',str(exe)],stdout=sampler_log,stderr=sampler_log,creationflags=subprocess.CREATE_NO_WINDOW)
                try:
                    profile_args = argparse.Namespace(**vars(a))
                    profile_args.seconds = a.profile_seconds
                    result['profile_player_checks'] = observe_interval(profile_args, proc, memory, pad, hwnd, origin)
                    sampled.wait(timeout=20)
                finally:
                    if sampled.poll() is None:
                        sampled.terminate();sampled.wait(timeout=5)
            result['profile_separate_from_timing']=True;result['profile_seconds']=a.profile_seconds
            assert sampled.returncode==0,('Owned stack sampler failed',sampled.returncode)
    except Exception as error:
        result['passed'] = False
        result['error'] = repr(error)
        raise
    finally:
        if pad:
            C.memset(pad.data, 0, 40)
            pad.close()
        if capture:
            capture.close()
        if memory:
            memory.close()
        if proc and proc.poll() is None:
            if hwnd:
                u.PostMessageW(hwnd, 0x10, 0, 0)
            try:
                proc.wait(timeout=8)
            except subprocess.TimeoutExpired:
                proc.terminate()
                proc.wait(timeout=5)
        log.close()
        result['user_data_unchanged'] = all(q.sha(path) == digest for path, digest in protected.items())
        result['exe_unchanged'] = q.sha(exe) == exe_hash
        result['assets_unchanged'] = pack_identity == (a.assets_pak.stat().st_size, a.assets_pak.stat().st_mtime_ns)
        result['passed'] = result['passed'] and all(result[key] for key in ('user_data_unchanged', 'exe_unchanged', 'assets_unchanged'))
        (out/'result.json').write_text(json.dumps(result, indent=2))
        assert result['user_data_unchanged'] and result['exe_unchanged'] and result['assets_unchanged']
        print(json.dumps(dict(output=str(out/'result.json'), **{key: result.get(key) for key in
                         ('passed', 'fps', 'median_ms', 'p95_ms', 'process_cpu_cores', 'cpu_cycles_per_present', 'error')})), flush=True)


if __name__ == '__main__':
    main()
