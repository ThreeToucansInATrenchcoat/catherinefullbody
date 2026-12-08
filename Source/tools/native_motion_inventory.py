"""Inventory active presentation paths and every developer destination for Beta QA."""
from pathlib import Path
import argparse
import collections
import json
import re
import subprocess
import ast
from build_workspace import configure_workspace, relocate_text

ROOT = Path(__file__).resolve().parents[2]

def inventory():
    manifest = configure_workspace(ROOT, json.loads((ROOT/'Source/build-manifest.json').read_text()))
    paths = set()
    overlays = {}
    def key(name):return Path(name).resolve().as_posix().lower()
    for unit in manifest['units']:
        aliases={}
        for i, arg in enumerate(unit['command']):
            if arg != '-ivfsoverlay': continue
            overlay=unit['command'][i+1]
            if 'source-aliases.json' in overlay:continue
            if overlay not in overlays:
                mapping={}
                def visit(node):
                    if node.get('external-contents'):mapping[key(node['name'])]=node['external-contents']
                    for child in node.get('contents', []):visit(child)
                for node in json.loads(Path(overlay).read_text())['roots']:visit(node)
                overlays[overlay]=mapping
            aliases.update(overlays[overlay])
        # Count the file actually selected by VFS, not each superseded historical
        # version of a logical source/header name in the dependency record.
        for source in [unit['source'],*unit['dependencies']]:
            seen=set()
            while key(source) in aliases and key(source) not in seen:
                seen.add(key(source));source=aliases[key(source)]
            paths.add(Path(source).resolve())
    markers = re.compile(r'interpolat|presentation|render_clock|history\.render|\.sample\(', re.I)
    sites = []
    timing_gates=[]
    for path in sorted(paths):
        if path.suffix not in ('.c', '.cpp', '.h', '.inc') or not path.is_file(): continue
        relative = path.relative_to(ROOT).as_posix() if path.is_relative_to(ROOT) else str(path)
        if '/tests/' in relative or '/tools/' in relative: continue
        matches = []
        lines=path.read_text(encoding='utf-8', errors='replace').splitlines()
        function=None
        for number, line in enumerate(lines, 1):
            declaration=re.match(r'void (f_[0-9a-f]+)\(Cpu \*c\) \{',line)
            if declaration:function=declaration[1]
            if function and 'catherine_timing_tick()'in line and not line.lstrip().startswith(('//','/*','*')):
                timing_gates.append(dict(path=relative,function=function,line=number,
                    context='\n'.join(lines[max(0,number-4):number+4]),
                    status='pending review: distinguish authored logic from spatial/visual evaluation'))
            if markers.search(line) and not line.lstrip().startswith(('//', '/*', '*')):
                matches.append({'line': number, 'code': line.strip()[:240]})
        if matches: sites.append({'path': relative, 'sites': matches, 'status': 'pending review'})
    # Expand the actual catalog macros/includes. Reading only the parent
    # file silently omitted optional modes, authored events and movies.
    catalog_path=ROOT/'Source/imports/base/dev-start/runtime/dev_loader_catalog.inc'
    compiler=json.loads((ROOT/'Source/build-manifest.json').read_text())['compiler']
    catalog=subprocess.check_output([compiler,'-E','-P','-x','c',str(catalog_path),
        '-DCATHERINE_DEV_CAN_LOAD=1','-DCATHERINE_DEV_BABEL=6',
        '-DCATHERINE_DEV_COLOSSEUM=7','-DCATHERINE_DEV_RAPUNZEL=8'],text=True)
    numeric=r'(-?\d+(?:\s*\+\s*\d+)*)'
    label=r'((?:"(?:[^"\\]|\\.)*"\s*)+)'
    pattern=re.compile(r'\{\{\s*1\s*,\s*'+r'\s*,\s*'.join([numeric]*9)+r'\s*,\s*'+label)
    def integer(expression):
        node=ast.parse(expression,mode='eval').body
        def value(n):
            if isinstance(n,ast.Constant)and type(n.value)is int:return n.value
            if isinstance(n,ast.UnaryOp)and isinstance(n.op,ast.USub):return -value(n.operand)
            if isinstance(n,ast.BinOp)and isinstance(n.op,ast.Add):return value(n.left)+value(n.right)
            raise ValueError(expression)
        return value(node)
    destinations=[]
    for match in pattern.finditer(catalog):
        values=[integer(v)for v in match.groups()[:-1]]
        row=dict(zip(('id','kind','caps','slot','day','stage','floor','difficulty','route'),values))
        title=''.join(json.loads(v)for v in re.findall(r'"(?:[^"\\]|\\.)*"',match.groups()[-1]))
        row.update(label=title,status='pending',comparisons={});destinations.append(row)
    assert len({d['id']for d in destinations})==len(destinations),'duplicate catalog targets'
    return {'baseline': '30 FPS, render interpolation disabled',
            'targets': [60,120,240,'uncapped'], 'active_files_with_presentation_paths': sites,
            'destinations': destinations,'authored_tick_gates':timing_gates,
            'summary': {'files': len(sites), 'sites': sum(len(s['sites']) for s in sites),
                        'destinations': len(destinations),'authored_tick_gates':len(timing_gates),
                        'destination_kinds': dict(collections.Counter(d['kind'] for d in destinations))}}

if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--output', type=Path, default=ROOT/'Build/native-motion/inventory.json')
    args = parser.parse_args()
    result = inventory()
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2, ensure_ascii=False), encoding='utf-8')
    print(json.dumps(result['summary']))
