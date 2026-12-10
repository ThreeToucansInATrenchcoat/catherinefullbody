from pathlib import Path
import hashlib, json, re

ROOT = next(p for p in Path(__file__).resolve().parents if (p/'Source/build-manifest.json').exists())
P = Path(__file__).resolve().parent
manifest = json.loads((ROOT/'Source/build-manifest.json').read_bytes())

def local(value):
    value = str(value).replace('\\', '/')
    return ROOT/'Source'/value.split('/Source/', 1)[1] if '/Source/' in value else ROOT/value

aliases = {}
def visit(node):
    if 'external-contents' in node:
        aliases[node['name'].replace('\\', '/').lower()] = node['external-contents']
    for child in node.get('contents', []):
        visit(child)

for unit in manifest['units']:
    for index, argument in enumerate(unit['command']):
        if argument == '-ivfsoverlay':
            for node in json.loads(local(unit['command'][index+1]).read_bytes())['roots']:
                visit(node)

def effective(unit):
    value = unit['source']
    seen = set()
    while value.replace('\\', '/').lower() in aliases:
        key = value.replace('\\', '/').lower()
        assert key not in seen
        seen.add(key)
        value = aliases[key]
    return local(value)

def extract(text, name):
    signature = 'void f_'+name+'(Cpu *c) {'
    start = text.index(signature)
    end = text.find('\nvoid ', start+len(signature))
    assert end > start
    return text[start:end]

def catalog(include_sdk=False):
    out = {}
    for unit in manifest['units']:
        path = effective(unit)
        if path.suffix != '.c' or (not include_sdk and '/generated/sdk/' in path.as_posix()):
            continue
        text = path.read_text(encoding='utf-8-sig')
        for match in re.finditer(r'^void f_([0-9a-f]+)\(Cpu \*c\) \{', text, re.M):
            if match.group(1) in out:
                old_path,old_text=out[match.group(1)]
                assert extract(old_text,match.group(1))==extract(text,match.group(1)), (match.group(1),old_path,path)
            out[match.group(1)] = (path, text)
    return out

