"""Asset-free Colosseum test: real producer, curve, byte writer and timing clock.
The authored producer is frozen independently of the current integration.
"""
from pathlib import Path
import argparse, hashlib, json, os, subprocess

ap = argparse.ArgumentParser()
ap.add_argument('--root', type=Path)
args = ap.parse_args()
ROOT = (args.root or Path(__file__).resolve().parents[2]).resolve()
FIX = Path(__file__).resolve().parent / 'fixtures'
OUT = ROOT / 'Build/native-colosseum-test'
OUT.mkdir(parents=True, exist_ok=True)
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text(encoding='utf-8'))

def local(value):
    value = str(value).replace('\\', '/')
    if '/Source/' in value:
        return ROOT / 'Source' / value.split('/Source/', 1)[1]
    if value.startswith('Source/'):
        return ROOT / value
    p = Path(value)
    return p if p.is_absolute() else ROOT / p

def effective(unit):
    aliases = {}
    def visit(node):
        if node.get('external-contents'):
            aliases[node['name'].replace('\\', '/').lower()] = node['external-contents']
        for child in node.get('contents', []):
            visit(child)
    command = unit['command']
    for i, arg in enumerate(command):
        if arg == '-ivfsoverlay':
            for node in json.loads(local(command[i + 1]).read_text(encoding='utf-8'))['roots']:
                visit(node)
    name = unit['source']
    seen = set()
    while name.replace('\\', '/').lower() in aliases:
        key = name.replace('\\', '/').lower()
        assert key not in seen
        seen.add(key)
        name = aliases[key]
    return local(name)

def function(text, name):
    st = text.index('void f_7000' + name + '(Cpu *c) {')
    en = text.find('\nvoid ', st + 30)
    return text[st:len(text) if en < 0 else en].strip()

units = [u for u in manifest['units'] if any(str(d).replace('\\', '/').endswith('/native-motion/native_colosseum_ornament.h') for d in u.get('dependencies', []))]
assert len(units) == 1, 'Header must be a tracked dependency of its actual translation unit'
source = effective(units[0])
current = source.read_text(encoding='utf-8')
original = (FIX / 'native_colosseum_original.c').read_text(encoding='utf-8')
base = (FIX / 'native_goal_ornament_original.c').read_text(encoding='utf-8')
names=('203e00','204000','204140','20a150','20a230','20a310','20a3f0','20a4d0')
inits=('201c40','202020','2023a0','205920','205b30','205dc0','205ea0','206130')
import re
candidates=[]
for name in names:
    body=function(current,name)
    projected,n=re.subn(r' catherine_native_colosseum_buffer\([^;]+;', '', body)
    assert n==(8 if name=='203e00' else 4), (name,n)
    assert projected==function(original,name),'Authored producer changed: '+name
    candidates.append(body.replace('void f_7000'+name+'(', 'void col_current_'+name+'(',1))
fresh='    catherine_native_colosseum_fresh(c->x[0]);\n'
for name in inits:
    body=function(current,name)
    assert body.count(fresh)==1
    assert body.replace(fresh,'')==function(original,name),'Authored initializer changed: '+name
shared=[]
for name in ('1f17d0','1f0410','1ef0e0'):
    body=function(current,name)
    projected=body.replace('    const uint64_t native_qa_entry_o=c->x[0];\n','').replace(' catherine_native_qa_actual_note(c,native_qa_entry_o,caller);','')
    assert projected==function(base,name),'Shared logical/RNG callback changed: '+name
    shared.append(body)
for name in names:shared.append(function(original,name).replace('void f_7000'+name+'(', 'void col_original_'+name+'(',1))
header = ROOT / 'Source/native-motion/native_colosseum_ornament.h'
for path in [header, ROOT / 'Source/native-motion/native_qa_ornament.h', ROOT / 'Source/native-motion/qa_completed.h', FIX / 'native_goal_ornament_constants.h']:
    (OUT / path.name).write_bytes(path.read_bytes())
harness = (FIX / 'native_colosseum_harness.cpp').read_text(encoding='utf-8')
code = harness.replace('/* SHARED_AND_ORIGINAL_CALLBACKS */', '\n\n'.join(shared)).replace('/* CURRENT_PRODUCER */', '\n\n'.join(candidates))
clock_units = [u for u in manifest['units'] if str(u['source']).replace('\\', '/').endswith('/timing-ticks.c')]
assert len(clock_units) == 1
clock = effective(clock_units[0])
(OUT / 'publisher.c').write_bytes(clock.read_bytes())
cc = manifest['compiler'] if os.name == 'nt' else os.environ.get('CC', 'clang')
cxx = cc if os.name == 'nt' else os.environ.get('CXX', 'clang++')

def run(command, log, success=True):
    p = subprocess.run(command, capture_output=True, text=True)
    (OUT / log).write_text(p.stdout + p.stderr, encoding='utf-8')
    assert (p.returncode == 0) == success, (log, p.returncode, p.stderr[-3500:])
    return p

run([cc, '-std=c11', '-O2', '-Dcatherine_high_refresh_active=harness_high', '-Dcatherine_native_walk_sample=harness_native', '-Dcatherine_timing_tick=actual_timing_tick', '-Dcatherine_announcement_frame_clock=actual_frame_clock', '-c', str(OUT / 'publisher.c'), '-o', str(OUT / 'publisher.obj')], 'publisher-compile.log')
common = [cxx, '-std=c++20', '-O2', '-ffp-contract=off', '-march=x86-64-v3', '-fno-strict-aliasing', '-I' + str(ROOT / 'Source/imports/base/dev-start/runtime-nofn'), '-I' + str(ROOT / 'Source/imports/base/guest-timing/include')]
def compile_run(name, body, negative=False):
    path = OUT / (name + '.cpp')
    path.write_text(body, encoding='utf-8')
    exe = OUT / (name + ('.exe' if os.name == 'nt' else ''))
    run(common + [str(path), str(OUT / 'publisher.obj'), '-o', str(exe)], name + '-compile.log')
    return run([str(exe)], name + '-run.log', not negative)

accepted = json.loads(compile_run('accepted', code).stdout)
assert accepted['passed'] and accepted['cpu_gueststack_logical_rng_store_ledger_equal']
h = header.read_text(encoding='utf-8')
variants = {
    'missing_native': h.replace('static uint32_t catherine_native_colosseum_curve(const Cpu*c,unsigned role,uint64_t descriptor,uint64_t o,unsigned row,unsigned channel,uint32_t original){', 'static uint32_t catherine_native_colosseum_curve(const Cpu*c,unsigned role,uint64_t descriptor,uint64_t o,unsigned row,unsigned channel,uint32_t original){return original;',1),
    'missing_shared_start_role': h.replace('if(fraction==0)return original;', 'if(role==1||fraction==0)return original;'),
    'missing_second_player_role': h.replace('if(fraction==0)return original;', 'if(role==9||fraction==0)return original;'),
    'missing_fourth_channel': h.replace('if(role>=9||channel>=4', 'if(channel==3||role>=9||channel>=4'),
    'unrelated_app_store': h.replace('if(fraction==0)return original;', 'ST64(app+0x88,LD64(app+0x88)+1);if(fraction==0)return original;'),
    'write_beyond_panel': h.replace('Cpu p=*c;p.x[0]=descriptor;', 'ST8(buffer+width*4,1);Cpu p=*c;p.x[0]=descriptor;'),
    'missing_floor_fingerprint': h.replace('||s->floor!=floor',''),
    'missing_resource_fingerprint': h.replace('||s->resource!=resource',''),
    'missing_rounding_guard': h.replace('||(c->fpcr&0xc00000u)',''),
    'missing_world_type_fence': h.replace('if(!manager||LD64(manager)!=LD64(0x7000ccb650ull)+16)return original;',''),
    'unsafe_guest_stack': h.replace('p.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);',''),
    'missing_clock_gap_arm': h.replace('s->parameters[i].valid=0;s->armed=1;','s->parameters[i].valid=0;s->armed=0;'),
}
negative = []
for name, body in variants.items():
    assert body != h
    (OUT / (name + '.h')).write_text(body, encoding='utf-8')
    result = compile_run(name, code.replace('#include "native_colosseum_ornament.h"', '#include "' + name + '.h"'), True)
    negative.append(dict(name=name, rejected=True, exit_code=result.returncode))
for name, body in [('missing_fresh_hook', code.replace('catherine_native_colosseum_fresh(widget(selected));fallback();assert(catherine_colosseum_ornaments[selected].armed);', 'fallback();assert(catherine_colosseum_ornaments[selected].armed);')), ('logical_mutation', code.replace('x19 = (uint64_t)(x19 + 0x1ull);', 'x19 = (uint64_t)(x19 + 0x2ull);', 1))]:
    assert body != code
    result = compile_run(name, body, True)
    negative.append(dict(name=name, rejected=True, exit_code=result.returncode))
report = dict(passed=True, accepted=accepted, negative_controls=negative, inputs={str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in (source, header, clock, FIX / 'native_colosseum_original.c', FIX / 'native_colosseum_harness.cpp', FIX / 'native_goal_ornament_original.c', FIX / 'native_goal_ornament_constants.h')}, scope='All eight actual Colosseum producers and ten buffer roles, real shared f0410/curve/byte writer and actual C timing publisher. Synthetic source-shaped parameters and minimal constants. Full Cpu, guest stack, logical records, RNG and logical store ledger remain exact. Only 544 presentation bytes may differ. No GPU, assets or live admission claim.')
(OUT / 'result.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
print(json.dumps(report, indent=2))
