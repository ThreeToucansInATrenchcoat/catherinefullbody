"""Serial matched performance comparisons; no concurrent games or profiling.

The old installed prototype is optional and is only read, never overwritten.
Each private run retains its input timeline, executable/settings hashes and raw
present records. A failure stops the matrix while preserving earlier results.
"""
import argparse
import json
from pathlib import Path
import statistics
import subprocess
import sys
import time

ROOT = Path(__file__).resolve().parents[2]


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--assets-pak', type=Path, required=True)
    p.add_argument('--beta', type=Path, default=ROOT/'Build/Catherine2.exe')
    p.add_argument('--runtime-dir', type=Path, default=ROOT/'Build/native-motion/baseline-1.2.2/release')
    p.add_argument('--settings-from', type=Path, default=ROOT/'Build/native-motion/reported-prototype-settings.ini')
    p.add_argument('--installed', type=Path)
    p.add_argument('--levels', default='10201')
    p.add_argument('--motions', default='idle,bounce')
    p.add_argument('--graphics', default='low,reported')
    p.add_argument('--seconds', type=float, default=15)
    p.add_argument('--output', type=Path, required=True)
    a = p.parse_args()
    levels = list(map(int, a.levels.split(',')))
    motions = a.motions.split(',')
    graphics = a.graphics.split(',')
    assert set(levels) <= {10101,10201,10202}
    assert set(motions) <= {'idle','bounce'} and set(graphics) <= {'low','reported'}
    assert not a.output.exists(), 'Preserve previous matrix results'
    variants = dict(release=a.runtime_dir/'Catherine.exe', beta=a.beta)
    order = ['release','beta','beta','release']
    if a.installed:
        variants['installed'] = a.installed
        order = ['release','installed','beta','beta','installed','release']
    flags = ['CATHERINE_DIRECT_PLAYER','CATHERINE_NATIVE_WALK','CATHERINE_NATIVE_CAMERA','CATHERINE_NATIVE_BLOCKS','CATHERINE_DIRECT_CHARACTERS']
    result = dict(passed=False, order=order, results=[], comparisons=[], scope='Controlled starting-platform idle/hops; not all gameplay, GPU timing or full-game performance acceptance.')
    tag = f'matrix-{time.time_ns()}'
    try:
        for level in levels:
            for motion in motions:
                for graphics_case in graphics:
                    rows = []
                    for index, variant in enumerate(order):
                        command = [sys.executable,str(ROOT/'Source/tools/native_motion_performance.py'),
                                   '--exe',str(variants[variant]),'--runtime-dir',str(a.runtime_dir),
                                   '--assets-pak',str(a.assets_pak),'--settings-from',str(a.settings_from),
                                   '--level',str(level),'--motion',motion,'--seconds',str(a.seconds),
                                   # 1-1 starts on the left edge of its two-tile
                                   # platform. Start toward the available tile.
                                   '--first-direction','right' if level==10101 else 'left',
                                   '--tag',f'{tag}-{level}-{motion}-{graphics_case}-{index}-{variant}']
                        if graphics_case == 'low':command.append('--low-resolution')
                        for flag in flags:command += ['--env',flag+'=1']
                        run = subprocess.run(command,capture_output=True,text=True,cwd=ROOT)
                        summaries = [json.loads(line) for line in run.stdout.splitlines() if line.startswith('{"output":')]
                        assert len(summaries)==1, (run.returncode,run.stdout[-2000:],run.stderr[-2000:])
                        report = json.loads(Path(summaries[0]['output']).read_text())
                        row = dict(variant=variant,level=level,motion=motion,graphics=graphics_case,report=summaries[0]['output'],
                                   **{key:report.get(key) for key in ('passed','fps','median_ms','p95_ms','p99_ms','settings_sha256','exe_sha256','client_size','published_render_size','cpu_cycles_per_present','process_cpu_cores','error')})
                        result['results'].append(row);rows.append(row)
                        a.output.write_text(json.dumps(result,indent=2))
                        print(json.dumps(row),flush=True)
                        assert run.returncode==0 and report['passed'],(variant,report.get('error'))
                    assert len({row['settings_sha256'] for row in rows})==1
                    assert len({tuple(row['client_size']) for row in rows})==1
                    assert len({tuple(row['published_render_size']) for row in rows})==1
                    medians = {variant:statistics.median(row['fps'] for row in rows if row['variant']==variant) for variant in variants}
                    result['comparisons'].append(dict(level=level,motion=motion,graphics=graphics_case,median_fps=medians,
                        beta_vs_release_percent=100*(medians['beta']/medians['release']-1)))
        result['passed'] = True
    finally:
        a.output.write_text(json.dumps(result,indent=2))


if __name__ == '__main__':
    main()
