"""Find story world-transform producers that still need path-specific checks.

Distinct transforms are discovery, not timing acceptance. A moving owner must
be separated from other instances using the same asset and from shot teleports.
"""
from pathlib import Path
import argparse
import collections
import json
import math
from native_motion_model_validate import load, TITLE_RESOURCES


def owners(report):
    names = {r['serial']: r['path'] for r in report.get('resources', []) if r['kind'] == 3}
    grouped = collections.defaultdict(dict)
    assert report['coherent_missed'] == report.get('resource_missed', 0) == 0
    for row in report['samples']:
        ids = tuple(row['ids'])
        if ids[0] == 0xffffffff:
            path = names.get(row.get('resource_serial'))
            if not path or path.replace('\\', '/').lower() in TITLE_RESOURCES:
                continue
            ids = ('path', path)
        grouped[(row['model'], ids, row.get('resource_serial', 0))][row['frame']] = row
    result = []
    for (model, ids, serial), frames in grouped.items():
        rows = sorted(frames.values(), key=lambda x: x['frame'])
        positions = [tuple(round(v, 3) for v in x['position']) for x in rows]
        rotations = [tuple(round(v, 4) for v in x['rotation']) for x in rows]
        steps = [math.dist(a, b) for a, b in zip(positions, positions[1:])]
        moving = [s for s in steps if s > .001]
        result.append(dict(model=model, identity=ids, resource_serial=serial,
                           frames=len(rows), positions=len(set(positions)),
                           rotations=len(set(rotations)), moving_steps=len(moving),
                           maximum_step=max(moving, default=0),
                           path_distance=sum(moving), first=positions[0], last=positions[-1]))
    return result


def main():
    p = argparse.ArgumentParser()
    p.add_argument('--evidence-root', type=Path, required=True)
    p.add_argument('--output', type=Path, required=True)
    args = p.parse_args()
    sources = {}
    base = load(args.evidence_root/'story-all-events.json')
    for scene in base['results']:
        if scene['passed']:
            sources[scene['level']] = scene['captures']
    fresh = load(args.evidence_root/'story-filename-release-fixed.json')
    for level in {c['level'] for c in fresh['results']}:
        sources[level] = [c for c in fresh['results'] if c['level'] == level]
    results = []
    for level, captures in sorted(sources.items()):
        cases = {c['fps']: owners(load(Path(c['artifact']))) for c in captures}
        assert set(cases) == {30, 240}
        moving = [o for o in cases[30] if o['positions'] >= 8 or o['rotations'] >= 8]
        if moving:
            identities = {tuple(o['identity']) for o in moving}
            candidates = [o for o in cases[240] if tuple(o['identity']) in identities]
            results.append(dict(level=level, reference=moving, native=candidates,
                                captures=[dict(fps=c['fps'], artifact=c['artifact']) for c in captures]))
        print(json.dumps(dict(level=level, moving_reference_owners=len(moving))), flush=True)
    report = dict(observed_scenes=len(sources), scenes_with_moving_world_transforms=results,
                  scope='Discovery only. Compare matched owner paths and shot boundaries before accepting or changing a producer.')
    args.output.write_text(json.dumps(report, indent=2))


if __name__ == '__main__':
    main()
