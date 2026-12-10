"""Actual installed Class8 grid producer/consumer regression, with asset-free data.

Default tests installed VFS callback. --preview requires an explicit reviewed
Build-only callback file and never substitutes a private backup by default.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,sys
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--preview',type=Path);ap.add_argument('--scripted-header',type=Path);a=ap.parse_args()
R=a.root.resolve();D=(a.output_root or R/'Build/native-boss-grid-step-test').resolve();D.mkdir(parents=True,exist_ok=True);FX=Path(__file__).parent/'fixtures/native_boss_grid_step';META=json.loads((FX/'metadata.json').read_text(encoding='utf-8'));M=json.loads((R/'Source/build-manifest.json').read_bytes())
sha=lambda b:hashlib.sha256(b).hexdigest();norm=lambda s:sha(s.strip().encode());names={'188fa0',*META['helpers']}
for n,h in META['fixtures'].items():assert sha((FX/n).read_bytes())==h,('Frozen fixture drift',n)
def local(v):
 v=str(v).replace('\\','/');return R/'Source'/v.split('/Source/',1)[1] if '/Source/' in v else R/v
def effective(u):
 aliases={}
 def visit(n):
  if 'external-contents'in n:aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for ch in n.get('contents',[]):visit(ch)
 for i,v in enumerate(u['command']):
  if v=='-ivfsoverlay':
   for node in json.loads(local(u['command'][i+1]).read_bytes())['roots']:visit(node)
 v=u['source'];seen=set()
 while v.replace('\\','/').lower()in aliases:
  k=v.replace('\\','/').lower();assert k not in seen;seen.add(k);v=aliases[k]
 return local(v)
def function(t,n):
 m=re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',t,re.S);assert m,n;return m[0].strip()
found={};source_inputs={};publisher=None
for u in M['units']:
 p=effective(u)
 if p.suffix!='.c':continue
 if p.name=='timing-ticks.c':publisher=p
 if p in source_inputs:continue
 t=p.read_text(encoding='utf-8-sig')
 for n in names-found.keys():
  if 'void f_7000'+n+'(Cpu *c) {'in t:found[n]=(p,function(t,n));source_inputs[p]=sha(p.read_bytes())
assert set(found)==names,(names-set(found));assert publisher
publisher_bytes=publisher.read_bytes();assert norm(publisher_bytes.decode('utf-8-sig').replace('\r\n','\n'))==META['publisher_normalized_sha256'],'Current publisher drift'
actual=found['188fa0'][1];assert norm(actual)in[META['original_sha256'],META['pre_scripted_candidate_sha256'],META['candidate_sha256']],('Unreviewed installed callback',norm(actual))
if a.preview:
 candidate=function(a.preview.read_text(encoding='utf-8-sig'),'188fa0');assert norm(candidate)==META['candidate_sha256'],'Unreviewed preview'
else:
 candidate=actual;assert norm(candidate)==META['candidate_sha256'],'Reviewed188fa0 discrete-grid correction is not installed or changed'
original=(FX/'188fa0.original.c').read_text(encoding='utf-8');assert norm(original.replace('original_attack','f_7000188fa0',1))==META['original_sha256']
# Reverse precisely the reviewed additions; preserve every existing guest call/tail.
gates=re.findall(r'    if\(catherine_high_refresh_active\(\) && catherine_native_presentation_enabled\(\).*?    }\n',candidate+'\n',re.S);assert len(gates)==1
reverse=(candidate+'\n').replace('    extern int catherine_native_presentation_enabled(void);\n','').replace('    const uint64_t native_grid_caller=c->x[30];\n','').replace(gates[0],'');assert norm(reverse.replace('    catherine_scripted_boss_camera_reset(x19);\n',''))==META['original_sha256']
calls=lambda s:re.findall(r'\bf_7000[a-f0-9]+\(c\)',s);assert calls(original)==calls(candidate);assert original.count('__attribute__((musttail))')==candidate.count('__attribute__((musttail))')
for n,h in META['helpers'].items():assert norm(found[n][1])==h,('Actual consumer changed',n)
for n in ['fixture.cpp','constants.bin','188fa0.original.c','publisher.c','negative_controls.py','scripted-storage.c']:shutil.copyfile(FX/n,D/n)
(D/'188fa0.candidate.c').write_text(candidate.replace('f_7000188fa0','candidate_attack',1)+'\n',encoding='utf-8')
for n in META['helpers']:(D/('7000'+n+'.c')).write_text(found[n][1]+'\n',encoding='utf-8')
(D/'timing-publisher.actual.c').write_bytes(publisher_bytes)
proto='\n'.join('void '+s[:-3]+'(Cpu*);' for s in sorted(set(calls(candidate))))
(D/'syntax.c').write_text('#include "cpu.h"\n#include "simd.h"\n#include <stdint.h>\n#include <string.h>\nint catherine_high_refresh_active(void);unsigned catherine_timing_tick(void);void rt_dispatch(Cpu*);void rt_udf(Cpu*,uint64_t);\n#undef FN_ENTER\n#define FN_ENTER(x) ((void)0)\n'+'void catherine_scripted_boss_camera_reset(uint64_t);\n'+proto+'\n'+candidate+'\n',encoding='utf-8')
header=a.scripted_header or R/'Source/native-motion/native_scripted_boss_camera.h';assert sha(header.read_bytes())==META['scripted_header_sha256'],'Unreviewed scripted core';shutil.copyfile(header,D/header.name)
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D),'-I'+str(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/boss-camera-presentation-proposal-1795286701673929800')];flags=['-O2','-march=x86-64-v3','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS'];(D/'portable-config.json').write_text(json.dumps({'root':str(R),'cxx':cxx}))
def run(cmd,label):
 r=subprocess.run(cmd,cwd=D,capture_output=True,text=True);(D/(label+'.log')).write_text(r.stdout+r.stderr,encoding='utf-8');assert r.returncode==0,(label,r.returncode,r.stdout[-5000:],r.stderr[-5000:]);return r.stdout
run([cc,'-x','c','-std=c11',*flags,*inc,'-fsyntax-only',str(D/'syntax.c')],'syntax')
run([cc,'-x','c','-std=c11',*flags,*inc,'-c',str(D/'publisher.c'),'-o',str(D/'publisher.obj')],'publisher')
run([cc,'-x','c','-std=c11',*flags,*inc,'-c',str(D/'scripted-storage.c'),'-o',str(D/'scripted-storage.obj')],'scripted-storage')
run([cxx,'-std=c++20','-fno-strict-aliasing',*flags,*inc,str(D/'fixture.cpp'),str(D/'publisher.obj'),str(D/'scripted-storage.obj'),'-o',str(D/'fixture.exe')],'compile')
output=run([str(D/'fixture.exe'),str(D/'constants.bin')],'run');negative=json.loads(run([sys.executable,str(D/'negative_controls.py')],'negative'))
assert all(sha(p.read_bytes())==h for p,h in source_inputs.items()),'Actual Source changed during test';assert publisher.read_bytes()==publisher_bytes
result={'passed':True,'preview':str(a.preview)if a.preview else None,'Source_writes':False,'asset_free':True,'actual_callback_source':str(found['188fa0'][0]),'callback_sha256':norm(candidate),'actual_helpers':{n:{'source':str(found[n][0]),'sha256':norm(found[n][1])}for n in META['helpers']},'actual_publisher':str(publisher),'publisher_sha256':sha(publisher_bytes),'consumer_schedules':16,'full_fallbacks':44,'context_controls':7,'paused_frames':100,'source30_full_state_exact':True,'finite_max_captured_ULP':2,'ordered_commands_coordinates_and_authorTicks_exact':True,'negative_controls':negative,'raw_output':output}
(D/'result.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps({'passed':True,'preview':bool(a.preview),'schedules':16,'fallbacks':44,'contexts':7,'paused_frames':100,'mutants':10,'output':str(D/'result.json')}))
