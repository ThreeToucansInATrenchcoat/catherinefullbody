"""Resolve the renderer code selected by the native build."""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[2]
units = json.loads((root / 'Source/build-manifest.json').read_text())['units']

def local(path):
    return root / path.split('C:/catherine/recomp/')[1]

def unit(i):
    u = next(x for x in units if x['id'] == i)
    path = u['source']
    assert path in u['command']
    for j in reversed(range(len(u['command']))):
        if u['command'][j] == '-ivfsoverlay':
            overlay = json.loads(local(u['command'][j+1]).read_text())
            match = next((r for r in overlay['roots'] if r['name'].lower() == path.lower()), None)
            if match:
                path = match['external-contents']
                break
    assert path in u['dependencies'], path
    return local(path).read_text()

def part(source, start, end):
    i = source.index(start)
    return source[i:source.index(end, i)]
