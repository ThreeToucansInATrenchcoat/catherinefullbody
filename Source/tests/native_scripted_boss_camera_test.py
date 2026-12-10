"""Asset-free actual scripted-camera/publisher/SDK-sink regression."""
from pathlib import Path
from native_gauge_test_support import materialize_native_gauge,disabled_include
import argparse,hashlib,json,os,re,shutil,subprocess,sys,time
p=argparse.ArgumentParser();p.add_argument('--root',type=Path);p.add_argument('--preview',type=Path);p.add_argument('--negatives',action='store_true');p.add_argument('--output-root',type=Path);a=p.parse_args()
ROOT=a.root or next(p for p in Path(__file__).resolve().parents if(p/'Source/build-manifest.json').exists())
FIX=Path(__file__).parent/'fixtures/native_scripted_camera';OUT=a.output_root or ROOT/'Build'/('native-scripted-camera-test-'+str(time.time_ns()));OUT.mkdir(parents=True)
sys.path.insert(0,str(ROOT/'Source/tests/fixtures'));import native_rotation_extract as e
cat=e.catalog();norm=lambda s:re.sub(r'\s+','',s)
assert norm((FIX/'original_helper.c').read_text())in norm(cat['7000196850'][1]),'actual filter helper drift'
def fn(n):
 path,text=cat[n];signature='void f_'+n+'(Cpu *c) {';start=text.index(signature);i=text.index('{',start);depth=0
 for j in range(i,len(text)):
  depth+=(text[j]=='{')-(text[j]=='}')
  if not depth:return materialize_native_gauge(text[start:j+1])
 raise AssertionError(n)
def materialize_parent(destination):
 authored=(FIX/'common/196010.original.c').read_text().strip();current=fn('7000196010').strip();hook='    catherine_scripted_boss_camera_reset(x19);\n'
 if a.preview:
  candidate=(a.preview/'196010.candidate.c').read_text().strip()
  assert current==authored or current==candidate,'unreviewed preview196010'
 else:candidate=current
 assert candidate.count(hook)==1,'missing/duplicate ACTUAL candidate196010 reset'
 assert candidate.replace(hook,'')==authored,'unreviewed ACTUAL parent delta'
 destination.mkdir(parents=True,exist_ok=True)
 (destination/'196010.authored.c').write_text(authored+'\n')
 (destination/'196010.source.c').write_text(candidate+'\n')
 (destination/'196010.common-reset.c').write_text(candidate+'\n')
 return {'actual_candidate_sha256':hashlib.sha256(candidate.encode()).hexdigest(),'authored_sha256':hashlib.sha256(authored.encode()).hexdigest(),'reset_count':1,'inverse_exact':True}

for f in FIX.iterdir():
 if f.is_file():shutil.copy2(f,OUT/f.name)
for name,old,new in [('7000196850','original.c','candidate.c'),('7000192dd0','action8-original.c','action8-candidate.c')]:
 current=fn(name)
 if a.preview:
  expected='camera-installed.c' if name=='7000196850' else 'action8-installed.c'
  assert norm(current)==norm((FIX/expected).read_text()),('preview current callback differs',name)
  assert norm(current)==norm((a.preview/new).read_text()),('unrelated camera callback change',name)
 else:assert 'catherine_scripted_boss_camera_'in current,('missing installed native hooks',name)
 (OUT/new).write_text(current)
for short in ['188fa0','18a880','18bd10','18d1d0']:
 current=fn('7000'+short);baseline=(FIX/(short+'.original.c')).read_text();hook='    catherine_scripted_boss_camera_reset(x19);\n'
 if a.preview:
  assert current.count(hook)==1 and norm(current.replace(hook,''))==norm(baseline),('unreviewed installed97 action',short)
  candidate=(a.preview/(short+'.candidate.c')).read_text()
 else:candidate=current
 hook='    catherine_scripted_boss_camera_reset(x19);\n'
 assert candidate.count(hook)==1,('missing/duplicate mode0 reset',short)
 assert norm(candidate.replace(hook,''))==norm(baseline),('unreviewed action delta',short)
 (OUT/(short+'.candidate.c')).write_text(candidate)
# Real disabled direct_speed APIs must remain exact, rather than becoming fixture stubs.
direct=(ROOT/'Source/native-motion/direct_speed.cpp').read_text()
for signature,digest in json.loads((FIX/'real-disabled-hooks-pins.json').read_text()).items():
 start=direct.index(signature);opening=direct.index('{',start);depth=0
 for end in range(opening,len(direct)):
  depth+=(direct[end]=='{')-(direct[end]=='}')
  if not depth:break
 assert hashlib.sha256(direct[start:end+1].encode()).hexdigest()==digest,('real disabled hook drift',signature)
header=(a.preview/'native_scripted_boss_camera.h')if a.preview else ROOT/'Source/native-motion/native_scripted_boss_camera.h'
(OUT/'gauge-disabled-include.cpp').write_text(disabled_include(ROOT));shutil.copy2(header,OUT/header.name);shutil.copy2(ROOT/'Source/native-motion/native_camera_neutral.h',OUT/'native_camera_neutral.h')
for n in ['70002e8ad0','70002e8b30','700008ace0','700008b1b0','700007fb60','70002d6370','70002f3a50','700007fb80','700007ff50','700007fa00']:(OUT/(n+'.sink.c')).write_text(fn(n))
# 1965b0 is executed, not replaced by a new test implementation.
for n in ['70001965b0','700019beb0','700019be70']:
 assert norm(fn(n))in norm((OUT/'action-services.cpp').read_text()),('actual action service drift',n)
u=next(u for u in e.manifest['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c'));shutil.copy2(e.effective(u),OUT/'publisher.c')
compiler=e.manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang')
(OUT/'build-config.json').write_text(json.dumps({'root':str(ROOT),'compiler':compiler}))
results=[]
for command in ['build.py','oracle.py']+(['negative.py']if a.negatives else[]):
 r=subprocess.run([sys.executable,str(OUT/command)],cwd=OUT,capture_output=True,text=True);(OUT/(command+'.driver.log')).write_text(r.stdout+r.stderr);assert r.returncode==0,(command,r.stderr[-2000:]);results.append(command)
COMMON=OUT/'common';shutil.copytree(FIX/'common',COMMON)
for n in ['native_scripted_boss_camera.h','native_camera_neutral.h','neutral_constants.h','four_cases.cpp','edge_oracle.cpp','storage.c','publisher.c','build-config.json']:
 shutil.copyfile(OUT/n,COMMON/n)
shutil.copyfile(OUT/'actual.cpp',COMMON/'base.cpp');shutil.copyfile(ROOT/'Source/native-motion/qa_sdk10604.h',COMMON/'qa_sdk10604.h')
for short,digest in json.loads((COMMON/'expected-sources.json').read_text()).items():
 if short=='196010':
  authored=(FIX/'common/196010.original.c').read_text().strip();assert hashlib.sha256(authored.encode()).hexdigest()==digest
  parent_receipt=materialize_parent(COMMON);continue
 current=fn('7000'+short.zfill(6))
 assert hashlib.sha256(current.strip().encode()).hexdigest()==digest,('unreviewed common source callback',short)
 (COMMON/(short+'.source.c')).write_text(current+'\n')
# Parent above is ACTUAL one-reset candidate, never a second blind insertion.
for name in ['build_common.py','analyze_moving.py']+(['negative_follow.py']if a.negatives else[]):
 command=[sys.executable,str(COMMON/name)]+(['--expect-fixed']if name=='analyze_moving.py'else[])
 r=subprocess.run(command,cwd=COMMON,capture_output=True,text=True);(COMMON/(name+'.driver.log')).write_text(r.stdout+r.stderr);assert r.returncode==0,(name,r.stderr[-2500:]);results.append('common/'+name)

# Action4 extension uses CURRENT generated actual.cpp and real separate C storage.
A4=OUT/'action4';shutil.copytree(FIX/'action4',A4)
for n in ['native_scripted_boss_camera.h','native_camera_neutral.h','four_cases.cpp','edge_oracle.cpp','storage.c','publisher.c','build-config.json']:
 shutil.copyfile(OUT/n,A4/n)
shutil.copyfile(OUT/'actual.cpp',A4/'base.cpp');shutil.copyfile(ROOT/'Source/native-motion/qa_sdk10604.h',A4/'qa_sdk10604.h')
for short,digest in json.loads((A4/'expected-extra-sources.json').read_text()).items():
 current=fn('7000'+short)
 if short in ['189880','18c190']:
  baseline=(A4/(short+'.source.c')).read_text();hook='    catherine_scripted_boss_camera_reset(x19);\n'
  assert hashlib.sha256(baseline.strip().encode()).hexdigest()==digest
  if a.preview:
   assert norm(current)==norm(baseline),('action4 preview original drift',short)
   candidate=(a.preview/(short+'.candidate.c')).read_text()
  else:candidate=current
  assert candidate.count(hook)==1 and norm(candidate.replace(hook,''))==norm(baseline),('unreviewed action4 delta',short)
  (A4/(short+'.candidate.c')).write_text(candidate)
 else:
  assert hashlib.sha256(current.strip().encode()).hexdigest()==digest,('unreviewed action4 method',short)
  (A4/(short+'.source.c')).write_text(current+'\n')
for short,digest in json.loads((COMMON/'expected-sources.json').read_text()).items():
 shutil.copyfile(COMMON/(short+'.source.c'),A4/(short+'.source.c'))
shutil.copyfile(COMMON/'196010.common-reset.c',A4/'196010.common-reset.c')
shutil.copyfile(COMMON/'196010.authored.c',A4/'196010.authored.c')
for name in ['common_cases.cpp','sdk-storage.c']:shutil.copyfile(COMMON/name,A4/name)
for command in ['build_common.py']+(['negative_action4.py']if a.negatives else[]):
 r=subprocess.run([sys.executable,str(A4/command)],cwd=A4,capture_output=True,text=True);(A4/(command+'.driver.log')).write_text(r.stdout+r.stderr);assert r.returncode==0,(command,r.stderr[-2500:]);results.append('action4/'+command)

# Shared0 supplement: fresh actual callback bodies, SAME real C core/publisher/SDK sinks.
SHARED=OUT/'shared0';shutil.copytree(A4,SHARED,ignore=shutil.ignore_patterns('*.exe','*.obj','*.log','*.bin','*.csv','negative-*'))
for source in (FIX/'shared0').iterdir():
 if source.is_file():shutil.copyfile(source,SHARED/source.name)
for short,digest in json.loads((SHARED/'expected-extra-sources.json').read_text()).items():
 current=fn('7000'+short);assert hashlib.sha256(current.strip().encode()).hexdigest()==digest,('unreviewed shared producer/getter',short);(SHARED/(short+'.source.c')).write_text(current+'\n')
# Again copy production parent from the actual materializer, never frozen authored code.
materialize_parent(SHARED)
for command in ['preservation_shared.py','build_common.py']+(['negative_shared.py','negative_reset.py','build_common.py']if a.negatives else[]):
 result=subprocess.run([sys.executable,str(SHARED/command)],cwd=SHARED,capture_output=True,text=True);(SHARED/(command+'.driver.log')).write_text(result.stdout+result.stderr);assert result.returncode==0,(command,result.stderr[-3000:]);results.append('shared0/'+command)
from native_boss_single_episode_camera_test import run_stage
single=run_stage(ROOT,SHARED,OUT/'single-family',fn,negatives=a.negatives)
results.append('single-family/current-source-stage')
from native_boss_nonzero_camera_test import run_stage as run_nonzero_stage
nonzero=run_nonzero_stage(ROOT,SHARED,OUT/'nonzero',fn,negatives=a.negatives)
results.append('nonzero/current-source-stage')
(OUT/'result.json').write_text(json.dumps({'passed':True,'commands':results,'preview':bool(a.preview),'header_sha256':hashlib.sha256(header.read_bytes()).hexdigest(),'actual_parent':parent_receipt,'single_family':single,'nonzero':nonzero,'limits':['Class13/existing/action4 plus shared0 eleven default sites and phase5, actual candidate parent/core/publisher/SDK sinks; no live/GPU.','Dedicated17nonzero-store-site/12callback current-source stage with carry, Source30/held SDK/pause/fallback controls.','Bounded backend clip/cue/job leaves and actual sink chain.']},indent=2));print(OUT/'result.json')
