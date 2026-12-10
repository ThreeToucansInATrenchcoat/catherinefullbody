"""Asset-free actual boss discrete-grid callback regression; current C publisher.

Frozen original callbacks and fixture math are immutable. Default mode compiles
actual installed VFS callbacks. --preview is a Build-only reviewed-candidate mode.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,sys
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--preview',action='store_true');ap.add_argument('--source-overlay',type=Path);a=ap.parse_args()
R=a.root.resolve();D=(a.output_root or R/'Build/native-boss-grid-interval-test').resolve();D.mkdir(parents=True,exist_ok=True);FX=Path(__file__).parent/'fixtures/native_boss_grid_interval';M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((FX/'cases.json').read_text())
sha=lambda b:hashlib.sha256(b).hexdigest()
normalized=lambda s:sha(s.strip().encode())
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
def effective(u):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for ch in n.get('contents',[]):visit(ch)
 for i,arg in enumerate(u['command']):
  if arg=='-ivfsoverlay':
   for node in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(node)
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return local(s)
def function(text,n):
 m=re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',text,re.S);assert m,n;return m[0].strip()
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');inc=['-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include')];flags=['-O2','-march=x86-64-v3','-ffp-contract=off','-D_CRT_SECURE_NO_WARNINGS']
publisher=effective(next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')));publisher_body=publisher.read_text();results=[]
for level,meta in META.items():
 F=D/level;F.mkdir(exist_ok=True);X=FX/level
 for name,h in meta['files'].items():assert sha((X/name).read_bytes())==h,('Frozen fixture drift',level,name)
 selected_unit=effective(next(u for u in M['units']if u['id']==meta['unit']));unit=a.source_overlay.resolve()if a.source_overlay else selected_unit;text=unit.read_text();n=meta['function'];original=(X/'1a1d80.actual.c').read_text();assert normalized(original.replace('original_job','f_7000'+n))==meta['original_sha256'];actual=function(text,n)
 if a.preview:
  assert normalized(actual)in(meta['original_sha256'],meta['candidate_sha256']),('Unreviewed Source before preview',n)
  candidate=(X/'reviewed.c').read_text()
 else:
  assert normalized(actual)==meta['candidate_sha256'],('Reviewed discrete interval correction not installed or changed',n)
  candidate=actual
 assert normalized(candidate)==meta['candidate_sha256']
 calls=lambda t:re.findall(r'\bf_7000[a-f0-9]+\(c\)',t)
 assert calls(original)==calls(candidate)and original.count('__attribute__((musttail))')==candidate.count('__attribute__((musttail))'),('Source call/tail preservation',n)
 for name in('fixture.cpp','constants.bin','publisher.c','negative_controls.py'):shutil.copyfile(X/name,F/name)
 (F/'1a1d80.actual.c').write_text(original);(F/'1a1d80.candidate.c').write_text(candidate.replace('f_7000'+n,'candidate_job',1));(F/'timing-publisher.actual.c').write_text(publisher_body)
 if level=='10503':
  tail=function(text,'1a49f0');assert tail==(X/'1a49f0.actual.c').read_text().strip(),'Unreviewed actual common tail';(F/'1a49f0.actual.c').write_text(tail)
 (F/'portable-config.json').write_text(json.dumps({'root':str(R),'cxx':cxx}))
 def run(cmd,label):
  q=subprocess.run(cmd,cwd=F,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(F/(label+'.log')).write_text(q.stdout);assert q.returncode==0,(level,label,q.stdout[-4000:]);return q.stdout
 run([cc,'-x','c','-std=c11',*flags,*inc,'-c',str(F/'publisher.c'),'-o',str(F/'publisher.obj')],'publisher')
 run([cxx,'-std=c++20','-fno-strict-aliasing',*flags,*inc,str(F/'fixture.cpp'),str(F/'publisher.obj'),'-o',str(F/'fixture.exe')],'compile')
 schedule=run([str(F/'fixture.exe'),str(F/'constants.bin')],'run');negative=run([sys.executable,str(F/'negative_controls.py')],'negative')
 results.append({'level':level,'passed':True,'selected_vfs_unit':str(selected_unit),'actual_unit':str(unit),'actual_unit_sha256':sha(unit.read_bytes()),'callback_sha256':normalized(candidate),'schedules_and_fallback_output':schedule.strip().splitlines(),'negative':json.loads(negative)})
result={'passed':True,'preview':a.preview,'source_overlay':str(a.source_overlay)if a.source_overlay else None,'Source_writes':False,'asset_free':True,'publisher':str(publisher),'publisher_sha256':sha(publisher.read_bytes()),'profiles':results};(D/'result.json').write_text(json.dumps(result,indent=2));print(json.dumps({'passed':True,'preview':a.preview,'profiles':list(META),'output':str(D/'result.json')}))
