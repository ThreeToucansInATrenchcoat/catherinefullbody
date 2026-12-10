"""Actual three producer/getter/dispatcher episodes, composed with shared camera policy.

The master scripted-camera driver supplies its freshly materialized real C core,
publisher, SDK sinks and actual one-reset 196010 parent. No asset or Build path
is used by this stage. Importing the module neither compiles nor runs a game.
"""
from pathlib import Path
import hashlib, importlib.util, json, os, re, shutil, subprocess

FIX = Path(__file__).parent / 'fixtures/native_boss_single_episode_camera'

def _body(text, name):
    m = re.search(r'void\s+' + re.escape(name) + r'\(Cpu\s*\*\s*\w*\)\s*\{', text)
    assert m, ('missing actual function', name)
    depth = 0
    for end in range(text.index('{', m.start()), len(text)):
        depth += (text[end] == '{') - (text[end] == '}')
        if not depth:
            return text[m.start():end+1]
    raise AssertionError(('unterminated actual function', name))

def run_stage(root, materialized_shared0, output_dir, fn, negatives=False):
    root, shared, out = (Path(p).resolve() for p in (root, materialized_shared0, output_dir))
    out.mkdir(parents=True, exist_ok=False)
    pins = json.loads((FIX/'source-pins.json').read_text())
    source_proof = {}
    for short, expected in pins.items():
        full = '7000'+short if len(short) == 6 else '70000'+short
        text = fn(full).strip().replace('\r\n', '\n')
        actual = hashlib.sha256(text.encode()).hexdigest()
        assert actual == expected, ('actual producer/getter/dispatcher drift', full, actual)
        (out/(short+'.source.c')).write_text(text+'\n')
        source_proof[full] = actual
    # This is the master's actual installed/explicit-preview parent, not a
    # test reconstruction with another reset inserted by this stage.
    parent = (shared/'196010.source.c').read_text().strip()
    authored = (shared/'196010.authored.c').read_text().strip()
    hook = '    catherine_scripted_boss_camera_reset(x19);\n'
    assert parent.count(hook) == 1 and parent.replace(hook, '') == authored
    compiled = _body((shared/'common.cpp').read_text(), 'common_trial')
    assert compiled.replace('common_trial', 'f_7000196010', 1).strip() == parent
    for name in ['cases.cpp','neutral_constants.h','single-constant-windows.json','dispatcher-constant-windows.json']:
        shutil.copy2(FIX/name, out/name)
    spec = importlib.util.spec_from_file_location('single_episode_materialize', FIX/'materialize.py')
    materializer = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(materializer)
    materializer.compose(out, shared, out)
    cfg = json.loads((out/'build-config.json').read_text())
    assert Path(cfg['root']).resolve() == root.resolve()
    cc = cfg['compiler'] if os.name == 'nt' else os.environ.get('CC','clang')
    cxx = cc if os.name == 'nt' else os.environ.get('CXX','clang++')
    inc = ['-I'+str(out)] + ['-I'+str(root/p) for p in [
        'Source/imports/base/dev-start/runtime-nofn',
        'Source/imports/base/guest-timing/include', 'Source/native-motion',
        'Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800']]
    env = os.environ.copy()
    env.update({k:'0' for k in ['CATHERINE_QA_NATIVE_ACTORS','CATHERINE_QA_NATIVE_BOSS_EVENTS','CATHERINE_NATIVE_ENVIRONMENT']})
    def run(command, label):
        r = subprocess.run(command, cwd=out, capture_output=True, text=True, env=env)
        (out/(label+'.log')).write_text(r.stdout+r.stderr)
        assert r.returncode == 0, (label, r.stderr[-2400:])
        return r.stdout
    run([cc,'-std=c11','-O2','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-Dcatherine_timing_tick=actual_timing_tick','-Dcatherine_announcement_frame_clock=actual_frame_clock','-c',str(out/'publisher.c'),'-o',str(out/'publisher.obj')], 'publisher')
    run([cc,'-std=c11','-O2',*inc,'-Dcatherine_scripted_boss_camera_finish=scripted_real_finish','-c',str(out/'storage.c'),'-o',str(out/'storage.obj')], 'storage')
    run([cc,'-std=c11','-O2','-D_POSIX_C_SOURCE=200809L',*inc,'-c',str(out/'sdk-storage.c'),'-o',str(out/'sdk-storage.obj')], 'sdk-storage')
    run([cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*inc,str(out/'family.cpp'),str(out/'publisher.obj'),str(out/'storage.obj'),str(out/'sdk-storage.obj'),'-o',str(out/'family.exe')], 'compile')
    result = run([str(out/'family.exe')], 'run')
    for required in ['PARENT retirement12 actualcommon mode0 rearm6', 'CLIPGETTER 10', 'SOURCEPARITY 27', 'SCOPES 45', 'TINY 4', 'FLOOR 1', 'TRANSITIONS 3', 'ALL7+FLAGS 1161', 'PAUSE 144', 'FRESH 9666']:
        assert required in result, ('missing stage proof', required)
    mutant_results = []
    if negatives:
        baseline = (out/'family.cpp').read_text()
        for label, name, old, new in [
            ('getter-rounding', 'f_7000089540', 'VSF32(0), 4, 0, 32, 0', 'VSF32(0), 3, 0, 32, 0'),
            ('actual-dispatch-mode', 'f_70001729a0', 'c->x[1] = (uint32_t)(0u | (uint32_t)c->x[2]);', 'c->x[1] = 0;')]:
            body = _body(baseline, name)
            assert old in body
            changed = baseline.replace(body, body.replace(old,new), 1)
            source = out/(label+'.cpp'); source.write_text(changed)
            exe = out/(label+'.exe')
            run([cxx,'-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing',*inc,str(source),str(out/'publisher.obj'),str(out/'storage.obj'),str(out/'sdk-storage.obj'),'-o',str(exe)], label+'-compile')
            r = subprocess.run([str(exe)],cwd=out,capture_output=True,text=True,env=env)
            (out/(label+'-run.log')).write_text(r.stdout+r.stderr)
            assert r.returncode != 0, ('surviving actual-function mutant',label)
            mutant_results.append({'name':label,'rejected':True,'returncode':r.returncode})
    receipt = {'passed':True, 'actual_source':source_proof,
               'actual_parent_sha256':hashlib.sha256(parent.encode()).hexdigest(),
               'actual_parent_reset_count':1, 'additional_leaf_hooks':0, 'mutants':mutant_results,
               'parent_timelines':6, 'authored_word_comparisons':1161,
               'pause_frames':144, 'fresh_sdk_matrices':9666,
               'limits':['bounded feedback/grid/animation-init delegates',
                         'Source-shaped clip slot and finite preset records',
                         'resource clip duration/slot lifetime not established',
                         'equal-input episode exactness; continuous preflow rounding separately reported',
                         'no live camera/GPU/whole attack claim']}
    (out/'result.json').write_text(json.dumps(receipt,indent=2)+'\n')
    return receipt
