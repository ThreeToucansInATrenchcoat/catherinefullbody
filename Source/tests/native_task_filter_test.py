"""Asset-free actual task-filter callbacks, shared consumer and Undo regression.

Current effective VFS callbacks/headers/C timing publisher are tested against
frozen source-owned logical references. No assets, saves, live process or renderer
submission is needed. Optional --root/--output-root support preview/relocation.
"""
from pathlib import Path
from native_load_icon_qa_support import strip_load_icon
import argparse
import collections
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[2])
parser.add_argument('--output-root', type=Path)
parser.add_argument('--native-alpha-header', type=Path)
parser.add_argument('--native-alpha-qa-header', type=Path)
parser.add_argument('--alpha-provenance-header', type=Path)
parser.add_argument('--candidate-functions-dir', type=Path)
args = parser.parse_args()
ROOT = args.root.resolve()
OUT = (args.output_root or ROOT / 'Build/native-task-filter-test').resolve()
OUT.mkdir(parents=True, exist_ok=True)
FIXTURES = Path(__file__).resolve().parent / 'fixtures'
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text(encoding='utf-8'))
inputs = {}


def local_path(value):
    value = str(value).replace('\\', '/')
    if '/Source/' in value:
        return ROOT / 'Source' / value.split('/Source/', 1)[1]
    if value.startswith('Source/'):
        return ROOT / value
    path = Path(value)
    return path if path.is_absolute() else ROOT / path


def effective_source(unit):
    aliases = {}
    def visit(node):
        if node.get('external-contents'):
            aliases[node['name'].replace('\\', '/').lower()] = node['external-contents']
        for child in node.get('contents', []):
            visit(child)
    command = unit['command']
    for index, arg in enumerate(command):
        if arg == '-ivfsoverlay':
            overlay = local_path(command[index + 1])
            inputs[str(overlay.relative_to(ROOT))] = hashlib.sha256(overlay.read_bytes()).hexdigest()
            for node in json.loads(overlay.read_text(encoding='utf-8'))['roots']:
                visit(node)
    name = unit['source']
    seen = set()
    while name.replace('\\', '/').lower() in aliases:
        key = name.replace('\\', '/').lower()
        assert key not in seen, 'VFS alias cycle'
        seen.add(key)
        name = aliases[key]
    return local_path(name)


def source(unit_id):
    path = effective_source(next(u for u in manifest['units'] if u['id'] == unit_id))
    inputs[str(path.relative_to(ROOT))] = hashlib.sha256(path.read_bytes()).hexdigest()
    return path.read_text(encoding='utf-8')


def function(text, name):
    start = text.index('void ' + name + '(Cpu *c) {')
    opening = text.index('{', start)
    depth = 0
    for end in range(opening, len(text)):
        depth += (text[end] == '{') - (text[end] == '}')
        if depth == 0:
            return strip_load_icon(text[start:end + 1])
    raise AssertionError('Incomplete actual callback ' + name)


def rename(text, old, new):
    return text.replace('void ' + old + '(', 'void ' + new + '(', 1)


unit5, unit7, unit19, unit26 = (source(i) for i in (5, 7, 19, 26))
init = function(unit5, 'f_7000054750')
update = function(unit5, 'f_7000054870')
if args.candidate_functions_dir:
    for n,actual in [('054750',init),('054870',update)]:
        current=(args.candidate_functions_dir/('f_7000'+n+'.current.c')).read_text()
        assert re.sub(r'\s+',' ',actual).strip()==re.sub(r'\s+',' ',current).strip(), 'Preview Source changed '+n
    init=(args.candidate_functions_dir/'f_7000054750.candidate.c').read_text()
    update=(args.candidate_functions_dir/'f_7000054870.candidate.c').read_text()
draw = function(unit7, 'f_700008c0a0')
if os.environ.get('BF_CONSUMER_PREVIEW'):
    draw=Path(os.environ['BF_CONSUMER_PREVIEW']).read_text()
undo = function(unit19, 'f_70002340e0')
renderer = function(unit26, 'f_7000302990')
assert init.count('catherine_native_task_filter_reset();') == 1
assert update.count('catherine_native_task_filter_note(') == 1
shader_call = 'catherine_native_task_filter_shader_bits_qa(c,x19,VS32(0))'
assert draw.count(shader_call) == 1, 'Expected the actual final packet+8 hook'
assert undo.count('catherine_native_undo_filter_note(') == 1
adapted_draw = draw.replace(shader_call, 'harness_shader_bits(c,x19,VS32(0))')
reference = (FIXTURES / 'native_task_filter_reference.c').read_text(encoding='utf-8')
harness = (FIXTURES / 'native_task_filter_harness.cpp').read_text(encoding='utf-8')
assert harness.count('/* ACTUAL_CALLBACKS */') == 1
fade_code = harness.replace('/* ACTUAL_CALLBACKS */', '\n'.join((
    reference, rename(init, 'f_7000054750', 'f_init_candidate'),
    rename(update, 'f_7000054870', 'f_update_candidate'),
    rename(adapted_draw, 'f_700008c0a0', 'f_draw_candidate'))))
undo_code = (FIXTURES / 'native_task_filter_undo_harness.cpp').read_text(encoding='utf-8')
assert undo_code.count('/* CURRENT_UNDO_CALLBACK */') == 1
assert undo_code.count('/* CURRENT_UNDO_DRAW */') == 1
undo_code = undo_code.replace('/* CURRENT_UNDO_CALLBACK */', rename(undo, 'f_70002340e0', 'f_candidate'))
undo_code = undo_code.replace('/* CURRENT_UNDO_DRAW */', rename(adapted_draw, 'f_700008c0a0', 'f_draw_candidate'))
renderer_code = (FIXTURES / 'native_task_filter_renderer.cpp').read_text(encoding='utf-8')
assert renderer_code.count('/* CURRENT_RENDERER */') == 1
renderer_code = renderer_code.replace('/* CURRENT_RENDERER */', renderer)
headers = {}
boss_header=Path(os.environ.get('BF_CORE_PREVIEW',ROOT/'Source/native-motion/native_boss_feedback_split.h'))
headers['native_boss_feedback_split.h']=boss_header.read_bytes()
for name,envname in [('native_boss_block_color.h','BF_COLOR_PREVIEW'),('qa_native_boss_feedback.h','BF_QA_PREVIEW')]:
    path=Path(os.environ.get(envname,ROOT/'Source/native-motion'/name));headers[name]=path.read_bytes();inputs[str(path)]=hashlib.sha256(path.read_bytes()).hexdigest()
inputs[str(boss_header)]=hashlib.sha256(boss_header.read_bytes()).hexdigest()
for name in ('native_undo_filter.h', 'native_task_filter.h',
             'native_task_filter_qa.h', 'native_distortion_uv.h', 'qa_stage_alpha.h'):
    path = ROOT / 'Source/native-motion' / name
    headers[name] = path.read_bytes()
    inputs[str(path.relative_to(ROOT))] = hashlib.sha256(path.read_bytes()).hexdigest()
native_header=(args.native_alpha_header or ROOT/'Source/native-motion/native_stage_alpha.h').resolve()
headers['native_stage_alpha.h']=native_header.read_bytes()
inputs[str(native_header)]=hashlib.sha256(native_header.read_bytes()).hexdigest()
native_qa_header=(args.native_alpha_qa_header or ROOT/'Source/native-motion/qa_native_stage_alpha.h').resolve()
headers['qa_native_stage_alpha.h']=native_qa_header.read_bytes()
inputs[str(native_qa_header)]=hashlib.sha256(native_qa_header.read_bytes()).hexdigest()
if args.alpha_provenance_header:
    headers['qa_stage_alpha.h']=args.alpha_provenance_header.read_bytes()
    inputs[str(args.alpha_provenance_header)]=hashlib.sha256(headers['qa_stage_alpha.h']).hexdigest()
clock_units = [u for u in manifest['units'] if str(u['source']).replace('\\', '/').endswith('/timing-ticks.c')]
assert len(clock_units) == 1
clock = effective_source(clock_units[0])
inputs[str(clock.relative_to(ROOT))] = hashlib.sha256(clock.read_bytes()).hexdigest()
(OUT / 'publisher.c').write_bytes(clock.read_bytes())
cc = os.environ.get('CC') or (manifest['compiler'] if os.name == 'nt' else 'clang')
cxx = os.environ.get('CXX') or (cc if os.name == 'nt' else 'clang++')
includes = ['-I' + str(ROOT / 'Source/imports/base/dev-start/runtime-nofn'),
            '-I' + str(ROOT / 'Source/imports/base/guest-timing/include')]
cflags = ['-std=c11', '-O2', '-ffp-contract=off', '-D_CRT_SECURE_NO_WARNINGS', *includes]
cxxflags = ['-std=c++20', '-O2', '-ffp-contract=off', '-march=x86-64-v3',
            '-fno-strict-aliasing', '-D_CRT_SECURE_NO_WARNINGS', *includes]
env = os.environ.copy()
env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK']='0'
env['CATHERINE_QA_NATIVE_STAGE_ALPHA']='0'
env.update(CATHERINE_QA_NATIVE_DISTORTION='0', CATHERINE_QA_NATIVE_UNDO_FILTER='0',
           CATHERINE_QA_NATIVE_TASK_FILTER='0', CATHERINE_NATIVE_DISTORTION='1', CATHERINE_QA_STAGE_ALPHA='0')


def run(command, directory, log, expected=0, environment=None):
    result = subprocess.run(command, cwd=directory, capture_output=True, text=True,
                            env=environment or env)
    (directory / log).write_text(result.stdout + result.stderr, encoding='utf-8')
    assert result.returncode == expected, f'{log}: exit {result.returncode}\n{result.stderr[-3000:]}'
    return result


run([cc, *cflags, '-Dcatherine_high_refresh_active=harness_high',
     '-Dcatherine_native_walk_sample=harness_native', '-c', str(OUT / 'publisher.c'),
     '-o', str(OUT / 'publisher.obj')], OUT, 'publisher-compile.log')


def compile_fixture(label, code, task=None, undo_header=None):
    directory = OUT / label
    directory.mkdir(exist_ok=True)
    for name, data in headers.items():
        (directory / name).write_bytes(data)
    if task is not None:
        (directory / 'native_task_filter.h').write_text(task, encoding='utf-8')
    if undo_header is not None:
        (directory / 'native_undo_filter.h').write_text(undo_header, encoding='utf-8')
    for stem in ('consumer', 'storage'):
        target = directory / (stem + '.c')
        target.write_bytes((FIXTURES / ('native_task_filter_' + stem + '.c')).read_bytes())
        run([cc, *cflags, '-c', str(target), '-o', str(directory / (stem + '.obj'))],
            directory, stem + '-compile.log')
    (directory/'boss_disabled.c').write_bytes((FIXTURES/'native_boss_feedback_disabled.c').read_bytes())
    run([cc,*cflags,'-march=x86-64-v3','-c',str(directory/'boss_disabled.c'),'-o',str(directory/'boss_disabled.obj')],directory,'boss-disabled-compile.log')
    (directory / 'fixture.cpp').write_text(code, encoding='utf-8')
    run([cxx, *cxxflags, str(directory / 'fixture.cpp'), str(OUT / 'publisher.obj'),
         str(directory / 'storage.obj'), str(directory / 'consumer.obj'),str(directory/'boss_disabled.obj'),
         '-o', str(directory / 'fixture.exe')], directory, 'compile.log')
    return directory


WIRE = struct.Struct('<8Q12If3I')


def positive(label, code, is_fade):
    directory = compile_fixture(label, code)
    runs = []
    for qa in (0, 1):
        environment = env.copy()
        trace = directory / ('qa-' + str(qa) + '.bin')
        environment.update(CATHERINE_QA_NATIVE_TASK_FILTER=str(qa), TASK_FILTER_TRACE=str(trace))
        packet = directory / 'packets.bin'
        result = run([str(directory / 'fixture.exe'), str(packet)], directory,
                     'run-qa-' + str(qa) + '.log', environment=environment)
        runs.append(json.loads(result.stdout))
        shutil.copyfile(packet, directory / ('packets-qa-' + str(qa) + '.bin'))
    assert runs[0] == runs[1]
    assert (directory / 'packets-qa-0.bin').read_bytes() == (directory / 'packets-qa-1.bin').read_bytes()
    raw = (directory / 'qa-1.bin').read_bytes()
    assert len(raw) % WIRE.size == 0
    rows = list(WIRE.iter_unpack(raw))
    assert rows and all(r[0] == i + 1 and r[-1] == 2 for i, r in enumerate(rows))
    assert all(r[8] == r[21] for r in rows)
    kinds = dict(collections.Counter(r[16] for r in rows))
    if is_fade:
        assert runs[0]['cases'] == 16742 and runs[0]['edge_cases'] == 992
        assert all(runs[0][k] == 0 for k in ('CPU', 'memory', 'ledger', 'visual', 'edge_mismatches'))
        zero = [r for r in rows if r[16] == 2 and r[20] == 0]
        assert zero and all(r[8] == r[9] for r in zero), 'Qualified p0 is not a changed-bits test'
    else:
        assert runs[0]['cases'] == 14770 and runs[0]['parameter_edge_cases'] == 561
        assert all(runs[0][k] == 0 for k in ('fullCPU_mismatches', 'logical_memory_mismatches',
                   'cue_ledger_mismatches', 'fog_oracle_mismatches',
                   'native_history_retirement_mismatches', 'parameter_edge_mismatches'))
        assert kinds.get(1, 0) and not kinds.get(2, 0), 'Undo context must not be tagged fade'
    return dict(callbacks=runs[0], QAoff_on_identical=True, QA128_records=len(rows),
                kind_counts=kinds, packet_sha256=hashlib.sha256(packet.read_bytes()).hexdigest()), directory


fade_result, fade_directory = positive('fade-positive', fade_code, True)
undo_result, _ = positive('undo-positive', undo_code, False)
(OUT / 'renderer.cpp').write_text(renderer_code, encoding='utf-8')
run([cxx, *cxxflags, str(OUT / 'renderer.cpp'), '-o', str(OUT / 'renderer.exe')], OUT, 'renderer-compile.log')
render_run = run([str(OUT / 'renderer.exe'), str(fade_directory / 'packets.bin')], OUT, 'renderer-run.log')
renderer_result = json.loads(render_run.stdout)
assert all(renderer_result[k] == 0 for k in ('uniform_mismatches', 'padding_controls_mismatches', 'padding_bytes_read'))
assert renderer_result['byte24_discriminating_controls'] == 1


def fade_control(label):
    text = headers['native_task_filter.h'].decode('utf-8').replace('\r\n', '\n')
    old = text
    if label == 'bypass-fade':
        text = text.replace('if(!s->valid||!catherine_high_refresh_active()',
                            'return fallback;\n if(!s->valid||!catherine_high_refresh_active()', 1)
    elif label == 'missing-caller': text = text.replace('caller!=0x70002219c4ull||', '', 1)
    elif label == 'missing-phase': text = text.replace('LD32(task+8)!=10||', '')
    elif label == 'missing-Undo0': text = text.replace('LD32(stage+0x494)!=0||', '')
    elif label == 'missing-field': text = text.replace('original_bits!=s->authored_bits||\n LD32(effect+0x40)!=s->authored_bits', '0')
    elif label == 'missing-reset': text = text.replace('++s->serial;s->valid=0;s->progress_valid=0;', '++s->serial;')
    elif label == 'erases-SameAge': text = text.replace('if(!s->valid||s->world!=world', 'if(1||!s->valid||s->world!=world', 1)
    elif label == 'missing-ordinary-duration': text = text.replace('!ordinary_duration||', '', 1)
    elif label == 'missing-producer-activity': text = text.replace('||epoch!=s->note_epoch', '', 1)
    elif label == 'copied-gameplay-clock':
        text = text.replace(' const uint64_t frame=catherine_announcement_frame_clock();',
             ' const uint64_t ah=LD64(0x7000cc9f98ull),app=ah?LD64(ah):0;\n if(!app)return fallback;\n const float step=catherine_undo_filter_float(LD32(app+((LD8(app+0x10)&1u)?0x70:0x68)));\n const uint64_t frame=catherine_announcement_frame_clock();', 1)
        text = text.replace('||epoch!=s->note_epoch', '||!isfinite(step)||step<=0||(LD8(app+0x11)&4u)', 1)
    assert text != old, 'Negative mutation did not apply: ' + label
    directory = compile_fixture('fade-rejected-' + label, fade_code, task=text)
    result = json.loads(run([str(directory / 'fixture.exe')], directory, 'run.log', 2).stdout)
    assert result['visual'] or result['edge_mismatches']
    assert all(result[k] == 0 for k in ('CPU', 'memory', 'ledger'))
    return dict(label=label, result=result)


fade_controls = [fade_control(label) for label in ('bypass-fade', 'missing-caller',
    'missing-phase', 'missing-Undo0', 'missing-field', 'missing-reset', 'erases-SameAge',
    'missing-ordinary-duration', 'copied-gameplay-clock', 'missing-producer-activity')]
undo_controls = []
for label in ('bypass-shader', 'missing-fresh', 'missing-lastwriter-guard',
              'erases-same-age-note', 'missing-current-mode-guard'):
    header = headers['native_undo_filter.h'].decode('utf-8').replace('\r\n', '\n')
    code = undo_code
    if label == 'missing-fresh':
        code, count = re.subn(r'native_undo_fog_fresh\s*=\s*1;', 'native_undo_fog_fresh=0;', code)
        assert count == 1
    elif label == 'erases-same-age-note': header = header.replace('if(fresh_event||', 'if(1||fresh_event||', 1)
    else:
        at = header.index('static uint32_t catherine_native_undo_filter_shader_bits')
        prefix, part = header[:at], header[at:]
        if label == 'bypass-shader': part = part.replace('CatherineUndoFilterDerived *s=&catherine_native_undo_filter_state;', 'return original_bits; CatherineUndoFilterDerived *s=&catherine_native_undo_filter_state;', 1)
        elif label == 'missing-lastwriter-guard': part = part.replace('original_bits!=s->authored_bits||LD32(effect+0x40)!=s->authored_bits', '0', 1)
        else: part = part.replace('LD32(current_stage+0x494)!=2||', '', 1)
        header = prefix + part
    assert code != undo_code or header != headers['native_undo_filter.h'].decode('utf-8').replace('\r\n', '\n')
    directory = compile_fixture('undo-rejected-' + label, code, undo_header=header)
    result = json.loads(run([str(directory / 'fixture.exe'), str(directory / 'packets.bin')], directory, 'run.log', 2).stdout)
    assert result['fog_oracle_mismatches'] or result['parameter_edge_mismatches']
    assert all(result[k] == 0 for k in ('fullCPU_mismatches', 'logical_memory_mismatches',
                'cue_ledger_mismatches', 'native_history_retirement_mismatches'))
    undo_controls.append(dict(label=label, result=result))

report = dict(passed=True, fade=fade_result, accepted_Undo=undo_result,
              actual_renderer=renderer_result, rejected_fade_controls=fade_controls,
              rejected_Undo_controls=undo_controls, inputs=inputs,
              scope='Asset-free sequential CPU callback/parameter/final-shader-operand and bounded actual302990 uniform regression. No game, saves, full scheduler, queue/GPU or concurrency claim.')
(OUT / 'result.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
print(json.dumps(report))
