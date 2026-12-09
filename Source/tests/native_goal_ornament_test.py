"""Asset-free actual Goal producer/buffer/consumer regression.
Frozen authored callbacks are the logical/RNG reference; current effective callbacks,
current native header, and the real C timing publisher are extracted for each run.
"""
from pathlib import Path
import argparse, hashlib, json, os, subprocess
ap = argparse.ArgumentParser()
ap.add_argument('--root', type=Path)
args = ap.parse_args()
ROOT = (args.root or Path(__file__).resolve().parents[2]).resolve()
FIX = Path(__file__).resolve().parent / 'fixtures'
OUT = ROOT / 'Build/native-goal-ornament-test'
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
        assert key not in seen, 'VFS alias cycle'
        seen.add(key)
        name = aliases[key]
    return local(name)

def function(text, name):
    st = text.index('void f_7000' + name + '(Cpu *c) {')
    en = text.find('\nvoid ', st + 30)
    return text[st:len(text) if en < 0 else en].strip()
def logical_shared(body, name):
    # Compare authored logic exactly while executing the actual instrumented body.
    # Only these count-qualified, separately tested observer hooks are projected.
    hooks = []
    if name == '1f0410':
        hooks = [('    const uint64_t native_qa_entry_o=c->x[0];\n', ''),
                 (' catherine_native_qa_actual_note(c,native_qa_entry_o,caller);', '')]
    elif name == '1efd10':
        hooks = [('    catherine_native_qa_geometry(c,0);\n', '')]
        hooks += [(' catherine_native_qa_corner(%d,ea,(uint32_t)c->v[%d]);' % (k, k+2), '') for k in range(4)]
        hooks += [(' catherine_native_qa_quad(c);', '')]
    counts = [body.count(a) for a, _ in hooks]
    assert not any(counts) or all(n == 1 for n in counts), 'Unknown/partial observer hooks: ' + name
    for a, b in hooks:
        body = body.replace(a, b)
    return body


def check_shared(current, original, name):
    assert logical_shared(function(current, name), name) == function(original, name), 'Logical shared callback changed: ' + name

units = [u for u in manifest['units'] if any((str(d).replace('\\', '/').endswith('/native-motion/native_goal_ornament.h') for d in u.get('dependencies', [])))]
assert len(units) == 1, 'Expected one installed Goal callback owner'
source = effective(units[0])
current = source.read_text(encoding='utf-8')
original = (FIX / 'native_goal_ornament_original.c').read_text(encoding='utf-8')
for name in ('1f17d0', '1f0410', '1ef0e0', '1efd10', '1f03f0'):
    check_shared(current, original, name)
# Relocation cannot change the callback guard; logical/hook mutations still fail.
projection_controls = []
for label, prefix in [('Windows', 'D:/a/catherinefullbody/catherinefullbody/Source'), ('POSIX', '/tmp/checkout/Source')]:
    relocated = current.replace('C:/catherine/recomp/Source', prefix).replace('C:/catherine/recomp-beta/Source', prefix)
    for name in ('1f17d0', '1f0410', '1ef0e0', '1efd10', '1f03f0'):
        check_shared(relocated, original, name)
    projection_controls.append(label + '-relocation')
for name in ('1f0410', '1efd10'):
    body = function(current, name)
    mutations = [body.replace('x0 = (uint32_t)(0u | 0x1ull);', 'x0 = (uint32_t)(0u | 0x2ull);', 1)] if name == '1f0410' else [body.replace('fp_op_s(c, FOP_MUL,', 'fp_op_s(c, FOP_ADD,', 1)]
    hook = ' catherine_native_qa_actual_note(c,native_qa_entry_o,caller);' if name == '1f0410' else ' catherine_native_qa_quad(c);'
    mutations += [body.replace(hook, '', 1), body.replace(hook, hook.replace('(c,', '(c+1,'), 1) if name == '1f0410' else body.replace(hook, ' catherine_native_qa_quad(c+1);', 1)]
    for changed in mutations:
        assert changed != body
        try:
            assert logical_shared(changed, name) == function(original, name)
        except AssertionError:
            projection_controls.append(name + '-mutation-refused')
        else:
            raise AssertionError('Logical/observer mutation accepted: ' + name)
shared = '\n\n'.join((function(current, n) for n in ('1f17d0', '1f0410', '1ef0e0', '1efd10')))
shared += '\n' + function(original, '1faa80').replace('void f_70001faa80(', 'void original_faa80(', 1) + '\n'
header = ROOT / 'Source/native-motion/native_goal_ornament.h'
(OUT / header.name).write_bytes(header.read_bytes())
qa_headers = [ROOT / 'Source/native-motion' / n for n in ('native_qa_ornament.h', 'qa_completed.h')]
for qa_header in qa_headers:
    (OUT / qa_header.name).write_bytes(qa_header.read_bytes())
current_updater = function(current, '1faa80').replace('void f_70001faa80(', 'void marker_native_preview(', 1)
assert current_updater.count('catherine_native_goal_buffer_write') == 5, 'Missing actual buffer integration'
current_init = function(current, '1fd010').replace('void f_70001fd010(', 'void marker_fresh_candidate(', 1)
assert current_init.count('catherine_native_goal_enter') == 1, 'Missing actual activation integration'
init = function(current, '1f03f0') + '\n' + function(original, '1fd010').replace('void f_70001fd010(', 'void original_fd010(', 1) + '\n' + current_init
harness = (FIX / 'native_goal_ornament_harness.cpp').read_text(encoding='utf-8')
for marker in ('/* SHARED_AND_ORIGINAL_CALLBACKS */', '/* CURRENT_FAA80 */', '/* ORIGINAL_AND_CURRENT_INIT */'):
    assert harness.count(marker) == 1
code = harness.replace('/* SHARED_AND_ORIGINAL_CALLBACKS */', shared).replace('/* CURRENT_FAA80 */', '#include "native_goal_ornament.h"\n' + current_updater).replace('/* ORIGINAL_AND_CURRENT_INIT */', init)
(OUT / 'fixture.cpp').write_text(code, encoding='utf-8')
(OUT / 'native_goal_ornament_constants.h').write_bytes((FIX / 'native_goal_ornament_constants.h').read_bytes())
clock_units = [u for u in manifest['units'] if str(u['source']).replace('\\', '/').endswith('/timing-ticks.c')]
assert len(clock_units) == 1
clock = effective(clock_units[0])
(OUT / 'publisher.c').write_bytes(clock.read_bytes())
cc = manifest['compiler'] if os.name == 'nt' else os.environ.get('CC', 'clang')
cxx = cc if os.name == 'nt' else os.environ.get('CXX', 'clang++')

def run(command, log, success=True):
    p = subprocess.run(command, capture_output=True, text=True)
    (OUT / log).write_text(p.stdout + p.stderr, encoding='utf-8')
    if success:
        assert p.returncode == 0, (log, p.returncode, p.stderr[-3000:])
    else:
        assert p.returncode != 0, (log, 'negative unexpectedly passed')
    return p
run([cc, '-std=c11', '-O2', '-Dcatherine_high_refresh_active=harness_high', '-Dcatherine_native_walk_sample=harness_native', '-Dcatherine_timing_tick=actual_timing_tick', '-Dcatherine_announcement_frame_clock=actual_frame_clock', '-c', str(OUT / 'publisher.c'), '-o', str(OUT / 'publisher.obj')], 'publisher-compile.log')
run([cc, '-std=c11', '-O2', '-ffp-contract=off', '-I' + str(ROOT / 'Source/imports/base/dev-start/runtime-nofn'), '-I' + str(OUT), '-c', str(FIX / 'native_goal_ornament_qa_storage.c'), '-o', str(OUT / 'native-qa.obj')], 'native-qa-compile.log')
common = [cxx, '-std=c++20', '-O2', '-ffp-contract=off', '-march=x86-64-v3', '-fno-strict-aliasing', '-I' + str(ROOT / 'Source/imports/base/dev-start/runtime-nofn'), '-I' + str(ROOT / 'Source/imports/base/guest-timing/include')]

def compile_run(name, text, negative=False):
    p = OUT / (name + '.cpp')
    p.write_text(text, encoding='utf-8')
    exe = OUT / (name + ('.exe' if os.name == 'nt' else ''))
    run(common + [str(p), str(OUT / 'publisher.obj'), str(OUT / 'native-qa.obj'), '-o', str(exe)], name + '-compile.log')
    return run([str(exe)], name + '-run.log', not negative)
p = compile_run('accepted', code)
accepted = json.loads(p.stdout)
assert accepted['actual_producer_and_texture_consumer_frames'] == 8700 and accepted['cpu_x_diff_mask'] == 0 and (accepted['cpu_v_diff_mask'] == 0)
assert accepted['native_buffer_changed_frames'] > 0 and accepted['independent_actual_f0410_oracle_checks'] > 0
h = header.read_text(encoding='utf-8')
variants = {}
needle = 'static uint32_t catherine_native_goal_ornament_bits(const Cpu*c,uint64_t a,uint64_t o,uint32_t original) {'
variants['missing_stage_id_fingerprint'] = (h.replace('||s->night!=night||s->floor!=floor',''), code)
variants['missing_floor_cap'] = (h.replace('||floor>max_floor[night]',''), code)
variants['wrong_stage_mode_width'] = (h.replace('LD8(stage+0x28)!=0u', 'LD32(stage+0x28)!=0u'), code)
variants['missing_native'] = (h.replace(needle, needle + 'return original;', 1), code)
variants['missing_fresh_hook'] = (h, code.replace('catherine_native_goal_enter(x0);', '(void)0;'))
variants['missing_resource_fingerprint'] = (h.replace('||s->resource!=resource', ''), code)
variants['wrong_selected_step_pause'] = (h.replace('if(!app)return original;', 'if(!app)return original;if(LD32(app+((LD8(app+0x10)&1u)?0x70:0x68))==0)return original;'), code)
variants['missing_clock_gap_arm'] = (h.replace('s->slots[j].valid=0;s->armed=1;', 's->slots[j].valid=0;s->armed=0;'), code)
variants['missing_rounding_guard'] = (h.replace('||(c->fpcr&0xc00000u)', ''), code)
variants['missing_world_type_fence'] = (h.replace('if(!manager||LD64(manager)!=LD64(0x7000ccb650ull)+0x10ull)return original;', ''), code)
variants['unsafe_original_stack'] = (h.replace('temp.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);', '/* unsafe negative: retained original guest sp */'), code)
negative = []
for name, (changed, c) in variants.items():
    assert changed != h or c != code, 'Negative no longer changes integration: ' + name
    hp = OUT / (name + '.h')
    hp.write_text(changed, encoding='utf-8')
    c = c.replace('#include "native_goal_ornament.h"', '#include "' + name + '.h"')
    bad = compile_run(name, c, True)
    negative.append(dict(name=name, rejected=True, exit_code=bad.returncode))
report = dict(passed=True, real_disabled_native_qa=True, shared_projection_controls=projection_controls, accepted=accepted, edgecases=int(p.stderr.split('edgecases:')[1].split()[0]), private_stack_write_ledger=int(p.stderr.split('private_stack_write_ledger:')[1].split()[0]), negative_controls=negative, inputs={str(x.relative_to(ROOT)) if x.is_relative_to(ROOT) else x.name: hashlib.sha256(x.read_bytes()).hexdigest() for x in (source, header, clock, FIX / 'native_goal_ornament_original.c', FIX / 'native_goal_ornament_harness.cpp', FIX / 'native_goal_ornament_constants.h', FIX / 'native_goal_ornament_qa_storage.c', *qa_headers)}, scope='Actual current callbacks+actual C publisher against frozen authored logic. Synthetic source-shaped scalar seed/minimal constants; fullCpu/gueststack/logical/RNG/store-ledger exact; only40Bpresentationbuffer and packedvertex lowbytes maydiffer. No game assets, GPU or live admission claim.')
assert report['edgecases'] == 122
(OUT / 'result.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
print(json.dumps(report, indent=2))
