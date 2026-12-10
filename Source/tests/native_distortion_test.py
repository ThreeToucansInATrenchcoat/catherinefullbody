"""Asset-free actual distortion callback and producer-clock regression.

The frozen callback is the authored logic/RNG reference. Current effective VFS
callback, timing publisher, and native header are compiled for each run. Checks
full command payloads, native UV values, unchanged logical/RNG state, pause and
lifetime edges, retired pose-history bits, and the optional QA ring.
"""
from pathlib import Path
import hashlib
import json
import os
import subprocess

ROOT = Path(os.environ.get('BF_PREVIEW_ROOT',Path(__file__).resolve().parents[2]))
FIXTURES = Path(__file__).resolve().parent / 'fixtures'
OUT = Path(os.environ.get('BF_PREVIEW_OUT',ROOT / 'Build' / 'native-distortion-test'))
OUT.mkdir(parents=True, exist_ok=True)
manifest = json.loads((ROOT / 'Source/build-manifest.json').read_text())


def local_path(value):
    """Relocate canonical recipe paths without assuming a checkout location."""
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
            for node in json.loads(local_path(command[index + 1]).read_text())['roots']:
                visit(node)
    name = unit['source']
    seen = set()
    while name.replace('\\', '/').lower() in aliases:
        key = name.replace('\\', '/').lower()
        assert key not in seen, 'VFS alias cycle'
        seen.add(key)
        name = aliases[key]
    return local_path(name)


units = [u for u in manifest['units'] if any(
    str(p).replace('\\', '/').endswith('/native-motion/native_distortion_uv.h')
    for p in u.get('dependencies', []))]
assert len(units) == 1, 'Expected one native distortion callback owner'
source = effective_source(units[0])
text = source.read_text(encoding='utf-8')
start = text.index('void f_700008c0a0(Cpu *c) {')
callback = text[start:text.index('\nvoid ', start + 30)]
if os.environ.get('BF_CONSUMER_PREVIEW'):
    callback=Path(os.environ['BF_CONSUMER_PREVIEW']).read_text()
clock_units = [u for u in manifest['units'] if
               str(u['source']).replace('\\', '/').endswith('/timing-ticks.c')]
assert len(clock_units) == 1, 'Expected one actual timing publisher'
clock = effective_source(clock_units[0])
header = ROOT / 'Source/native-motion/native_distortion_uv.h'
original = (FIXTURES / 'native_distortion_original.c').read_text(encoding='utf-8')
harness = (FIXTURES / 'native_distortion_harness.cpp').read_text(encoding='utf-8')
assert harness.count('/* ACTUAL_CALLBACKS */') == 1
code = harness.replace('/* ACTUAL_CALLBACKS */', original + '\n' + callback)
(OUT / 'fixture.cpp').write_text(code, encoding='utf-8')
(OUT / 'native_distortion_uv.h').write_bytes(header.read_bytes())
undo_filter = ROOT / 'Source/native-motion/native_undo_filter.h'
(OUT / 'native_undo_filter.h').write_bytes(undo_filter.read_bytes())
task_filter = ROOT / 'Source/native-motion/native_task_filter.h'
(OUT / 'native_task_filter.h').write_bytes(task_filter.read_bytes())
task_filter_qa = ROOT / 'Source/native-motion/native_task_filter_qa.h'
(OUT / 'native_task_filter_qa.h').write_bytes(task_filter_qa.read_bytes())
(OUT / 'publisher.c').write_bytes(clock.read_bytes())
boss_header=Path(os.environ.get('BF_CORE_PREVIEW',ROOT/'Source/native-motion/native_boss_feedback_split.h'))
(OUT/'native_boss_feedback_split.h').write_bytes(boss_header.read_bytes())
for name,envname in [('native_boss_block_color.h','BF_COLOR_PREVIEW'),('qa_native_boss_feedback.h','BF_QA_PREVIEW')]:
    path=Path(os.environ.get(envname,ROOT/'Source/native-motion'/name));(OUT/name).write_bytes(path.read_bytes())
(OUT/'boss_disabled.c').write_bytes((FIXTURES/'native_boss_feedback_disabled.c').read_bytes())
compiler = manifest['compiler'] if os.name == 'nt' else os.environ.get('CC', 'clang')
cxx = compiler if os.name == 'nt' else os.environ.get('CXX', 'clang++')


def run(command, log, env=None):
    result = subprocess.run(command, capture_output=True, text=True, env=env)
    (OUT / log).write_text(result.stdout + result.stderr, encoding='utf-8')
    if result.returncode:
        raise RuntimeError(f'{log}: exit {result.returncode}\n{result.stderr[-4000:]}')
    return result


run([compiler, '-std=c11', '-O2',
     '-Dcatherine_high_refresh_active=harness_high',
     '-Dcatherine_native_walk_sample=harness_native', '-c',
     str(OUT / 'publisher.c'), '-o', str(OUT / 'publisher.obj')], 'publisher-compile.log')
run([compiler,'-std=c11','-O2','-ffp-contract=off','-march=x86-64-v3','-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-c',str(OUT/'boss_disabled.c'),'-o',str(OUT/'boss_disabled.obj')], 'boss-disabled-compile.log')
command = [cxx, '-std=c++20', '-O2', '-ffp-contract=off', '-march=x86-64-v3',
           '-fno-strict-aliasing',
           '-I' + str(ROOT / 'Source/imports/base/dev-start/runtime-nofn'),
           '-I' + str(ROOT / 'Source/imports/base/guest-timing/include'),
           str(OUT / 'fixture.cpp'), str(OUT / 'publisher.obj'),str(OUT/'boss_disabled.obj'),
           '-o', str(OUT / 'fixture.exe')]
run(command, 'compile.log')
runs = []
for qa in (False, True):
    env = os.environ.copy()
    env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK'] = '0'
    env['CATHERINE_QA_NATIVE_UNDO_FILTER'] = '0'
    env['CATHERINE_QA_NATIVE_TASK_FILTER'] = '0'
    env['CATHERINE_QA_NATIVE_DISTORTION'] = '1' if qa else '0'
    env['CATHERINE_NATIVE_DISTORTION'] = '1'
    result = run([str(OUT / 'fixture.exe'), str(OUT / f'trace-qa-{int(qa)}.jsonl')],
                 f'run-qa-{int(qa)}.log', env)
    runs.append(dict(qa=qa, **json.loads(result.stdout)))

# Removing native values must fail the payload oracle while leaving RNG intact.
rejected = header.read_text(encoding='utf-8').replace(
    'static int mode=-1;', 'return 0; static int mode=-1;', 1)
assert rejected != header.read_text(encoding='utf-8')
(OUT / 'native_distortion_rejected.h').write_text(rejected, encoding='utf-8')
(OUT / 'fixture-rejected.cpp').write_text(code.replace(
    '#include "native_distortion_uv.h"', '#include "native_distortion_rejected.h"'), encoding='utf-8')
rejected_command = [str(OUT / 'fixture-rejected.cpp') if x == str(OUT / 'fixture.cpp')
                    else str(OUT / 'fixture-rejected.exe') if x == str(OUT / 'fixture.exe')
                    else x for x in command]
run(rejected_command, 'compile-rejected.log')
env = os.environ.copy()
env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK'] = '0'
env['CATHERINE_QA_NATIVE_UNDO_FILTER'] = '0'
env['CATHERINE_QA_NATIVE_TASK_FILTER'] = '0'
env['CATHERINE_QA_NATIVE_DISTORTION'] = '0'
env['CATHERINE_NATIVE_DISTORTION'] = '1'
control = subprocess.run([str(OUT / 'fixture-rejected.exe'), str(OUT / 'trace-rejected.jsonl')],
                         capture_output=True, text=True, env=env)
(OUT / 'run-rejected.log').write_text(control.stdout + control.stderr, encoding='utf-8')
negative = json.loads(control.stdout)
assert control.returncode == 2 and negative['payload_mismatches'] > 0
assert negative['logical_rng_mismatches'] == 0
# Removing only the post-authored sine substitution must independently fail.
sine_line = 'c->v[0]=catherine_distortion_bits(native_distortion_values[0]);'
assert code.count(sine_line) == 1, 'Expected exactly one native sine substitution'
sine_control = code.replace(sine_line, '(void)0; /* missing-sine negative control */')
(OUT / 'fixture-no-sine.cpp').write_text(sine_control, encoding='utf-8')
sine_command = [str(OUT / 'fixture-no-sine.cpp') if x == str(OUT / 'fixture.cpp')
                else str(OUT / 'fixture-no-sine.exe') if x == str(OUT / 'fixture.exe')
                else x for x in command]
run(sine_command, 'compile-no-sine.log')
control = subprocess.run([str(OUT / 'fixture-no-sine.exe'), str(OUT / 'trace-no-sine.jsonl')],
                         capture_output=True, text=True, env=env)
(OUT / 'run-no-sine.log').write_text(control.stdout + control.stderr, encoding='utf-8')
missing_sine = json.loads(control.stdout)
assert control.returncode == 2 and missing_sine['payload_mismatches'] > 0
assert missing_sine['logical_rng_mismatches'] == 0
assert all(row['cases'] == 41690 and row['payload_mismatches'] == 0
           and row['logical_rng_mismatches'] == 0 for row in runs)
report = dict(passed=True, runs=runs, rejected_no_native_values=negative,
              rejected_missing_sine=missing_sine,
              inputs={str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest()
                      for p in (source, clock, header, undo_filter, task_filter, task_filter_qa)},
              scope='Sequential CPU producer and command-input regression; no game assets, GPU or concurrency claim.')
(OUT / 'result.json').write_text(json.dumps(report, indent=2), encoding='utf-8')
print(json.dumps(report))
