"""Resumable, serial comparisons of authored story destinations.

Encoded FMVs use the decoder and are excluded. Each scene needs its own
observed native scope and matching advancing clips; loading alone never passes.
"""
from pathlib import Path
from types import SimpleNamespace
import argparse
import hashlib
import json
import time
import native_motion_model_probe as probe
from native_motion_model_validate import compare_cases, load

ROOT = Path(__file__).resolve().parents[2]


def run(a):
    catalog = json.loads((ROOT/'Build/native-motion/inventory.json').read_text())['destinations']
    targets = [r for r in catalog if r['kind'] == 9 and r['id'] >= 100000000]
    if a.levels != 'all':
        wanted = set(map(int, a.levels.split(',')))
        targets = [r for r in targets if r['id'] in wanted]
        assert {r['id'] for r in targets} == wanted, 'Unknown authored destination'
    unavailable = [dict(level=r['id'], label=r['label'], caps=r['caps']) for r in targets if not r['caps'] & 1]
    targets = [r for r in targets if r['caps'] & 1]
    digest = hashlib.sha256(a.exe.read_bytes()).hexdigest()
    result = dict(exe_sha256=digest, seconds=a.seconds, results=[], unavailable=unavailable,
                  coverage='Observed scene scopes and advancing clips only; cameras, root motion and later phases remain separate.')
    if a.resume and a.output.exists():
        result = json.loads(a.output.read_text())
        assert result['exe_sha256'] == digest, 'Resume requires the same executable'
        assert result['seconds'] == a.seconds, 'Resume requires the same observation duration'
    result['unavailable'] = unavailable
    supported = {r['id'] for r in targets}
    a.output.parent.mkdir(parents=True, exist_ok=True)
    for target in targets:
        if any(r['level'] == target['id'] for r in result['results']):
            continue
        row = dict(level=target['id'], label=target['label'], passed=False, captures=[])
        args = SimpleNamespace(exe=a.exe, assets_pak=a.assets_pak, seconds=a.seconds,
                               legacy_story=False, require_native_scene=True)
        for fps in (30, 240):
            try:
                capture = probe.run(args, target['id'], fps)
                row['captures'].append(capture)
            except Exception as error:
                tag = probe.ui.a.prefix
                artifact = ROOT/'Build/native-motion'/(tag+'.json.gz')
                row['error'] = repr(error)
                row['failed_capture'] = dict(fps=fps, qa=str(ROOT/'Build/ultrawide'/(tag+'-en')),
                                            artifact=str(artifact) if artifact.exists() else None)
                break
        if len(row['captures']) == 2:
            try:
                acceptance = compare_cases([load(Path(r['artifact'])) for r in row['captures']], {target['id']})
                row.update(passed=acceptance['passed'], acceptance=acceptance)
            except Exception as error:
                row['error'] = repr(error)
        result['results'].append(row)
        completed = [r for r in result['results'] if r['level'] in supported]
        result['progress'] = dict(completed=len(completed), planned=len(targets),
                                  passed=sum(r['passed'] for r in completed), updated=time.time())
        a.output.write_text(json.dumps(result, indent=2))
        print(json.dumps({k: row[k] for k in ('level', 'label', 'passed')} | {'error': row.get('error')}), flush=True)
    return result


if __name__ == '__main__':
    p = argparse.ArgumentParser()
    p.add_argument('--assets-pak', type=Path, required=True)
    p.add_argument('--exe', type=Path, default=ROOT/'Build/Catherine1.exe')
    p.add_argument('--levels', default='all')
    p.add_argument('--seconds', type=float, default=12)
    p.add_argument('--resume', action='store_true')
    p.add_argument('--output', type=Path, required=True)
    run(p.parse_args())
