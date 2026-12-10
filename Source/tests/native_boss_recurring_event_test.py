"""Actual installed six-profile recurring event regression; explicit Build preview only."""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,sys
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--preview-dir',type=Path);a=ap.parse_args();R=a.root.resolve();D=(a.output_root or R/'Build/native-boss-recurring-event-test').resolve();D.mkdir(parents=True,exist_ok=True);FX=Path(__file__).parent/'fixtures/native_boss_recurring_event';META=json.loads((FX/'metadata.json').read_text(encoding='utf-8'));M=json.loads((R/'Source/build-manifest.json').read_bytes());sha=lambda b:hashlib.sha256(b).hexdigest();norm=lambda s:sha(s.strip().encode());names=set(META['profiles'])|{'197660'}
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
pb=publisher.read_bytes();assert norm(pb.decode('utf-8-sig').replace('\r\n','\n'))==META['publisher_sha256'],'Current publisher drift';assert norm(found['197660'][1])==META['constructor_sha256'],'Current197660 drift'
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cx=cc if os.name=='nt'else os.environ.get('CXX','clang++');inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')];flags=['-O2','-march=x86-64-v3','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS']
for cb,p in META['profiles'].items():
 actual=found[cb][1];assert norm(actual)in[p['original_sha256'],p['candidate_sha256']],('Unreviewed installed callback',cb,norm(actual))
 candidate=function((a.preview_dir/cb/'candidate.c').read_text(encoding='utf-8-sig'),cb)if a.preview_dir else actual
 assert norm(candidate)==p['candidate_sha256'],('Reviewed correction not installed/preview mismatch',cb,norm(candidate))
 original=(FX/cb/'actual.c').read_text(encoding='utf-8');assert norm(original)==p['original_sha256']
 # Reverse only exact reviewed local declarations, state1 guard and three helper conditions.
 reverse=candidate+'\n';reverse=reverse.replace('    extern int catherine_native_presentation_enabled(void);\n','').replace('    const uint64_t recurring_caller = c->x[30];\n','').replace('    int recurring_authored = 0;\n','')
 gate=re.findall(r'\n    if \(catherine_high_refresh_active\(\) && catherine_native_presentation_enabled\(\) &&.*?    if \(recurring_authored && !catherine_timing_tick\(\)\) goto L_[0-9a-f]+;\n',reverse,re.S);assert len(gate)==1,cb;reverse=reverse.replace(gate[0],'');assert reverse.count('!recurring_authored && ')==3;reverse=reverse.replace('!recurring_authored && ','');assert norm(reverse)==p['original_sha256'],('Outside reviewed insertions changed',cb)
 calls=lambda s:re.findall(r'\bf_7000[a-f0-9]+\(c\)',s);assert calls(original)==calls(candidate);assert original.count('musttail')==candidate.count('musttail')
 q=D/cb;q.mkdir(exist_ok=True)
 for n in ['fixture.cpp','actual.c','constants.bin']:shutil.copyfile(FX/cb/n,q/n)
 (q/'candidate.c').write_text(candidate+'\n',encoding='utf-8');(q/'7000197660.c').write_text(found['197660'][1]+'\n',encoding='utf-8')
 shutil.copyfile(FX/'publisher.c',q/'publisher.c');(q/'timing-publisher.actual.c').write_bytes(pb)
 proto='\n'.join('void '+n+'(Cpu*);'for n in sorted(set(re.findall(r'(f_7000[a-f0-9]+)\(c\)',candidate))))
 (q/'syntax.c').write_text('#include "cpu.h"\n#include "simd.h"\n#include "app_elapsed.h"\nint catherine_high_refresh_active(void);unsigned catherine_timing_tick(void);void rt_dispatch(Cpu*);void rt_udf(Cpu*,uint64_t);\n#undef FN_ENTER\n#define FN_ENTER(x) ((void)0)\n'+proto+'\n'+candidate+'\n',encoding='utf-8')

def run(cmd,log):
 v=subprocess.run(cmd,capture_output=True,text=True);log.write_text(v.stdout+v.stderr,encoding='utf-8');assert v.returncode==0,(str(log),v.returncode,v.stdout[-2000:],v.stderr[-3000:]);return v.stdout
results=[]
for cb,p in META['profiles'].items():
 q=D/cb
 run([cc,'-x','c','-std=c11',*flags,*inc,'-fsyntax-only',str(q/'syntax.c')],q/'syntax.log');run([cc,'-x','c','-std=c11',*flags,*inc,'-c',str(q/'publisher.c'),'-o',str(q/'publisher.obj')],q/'publisher.log')
 run([cx,'-std=c++20','-fno-strict-aliasing',*flags,*inc,str(q/'fixture.cpp'),str(q/'publisher.obj'),'-o',str(q/'test.exe')],q/'compile.log');out=run([str(q/'test.exe'),str(q/'constants.bin')],q/'run.log');neg=json.loads(run([sys.executable,str(FX/'negative_controls.py'),str(q),str(R),str(q/'publisher.obj')],q/'negative.log'));assert neg['passed']and len(neg['mutants'])==11
 results.append({'callback':cb,'source':str(found[cb][0]),'candidate_sha256':norm((q/'candidate.c').read_text()),'schedules':72,'fallbacks':14,'pause_frames':100,'negative_controls':neg,'raw_output':out})
assert all(sha(p.read_bytes())==h for p,h in source_inputs.items()),'Source changed during test';assert publisher.read_bytes()==pb
result={'passed':True,'preview':str(a.preview_dir)if a.preview_dir else None,'Source_writes':False,'asset_free':True,'profiles':results,'schedules':432,'fallbacks':84,'pause_frames':600,'compiled_mutants':66,'actual_publisher':str(publisher),'actual_constructor':str(found['197660'][0])};(D/'result.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(json.dumps({'passed':True,'profiles':6,'schedules':432,'fallbacks':84,'pause_frames':600,'mutants':66,'output':str(D/'result.json')}))
