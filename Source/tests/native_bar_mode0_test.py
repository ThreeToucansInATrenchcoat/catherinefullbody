from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
"""Asset-free actual current-VFS mode0 native bar regression.

Original callbacks are frozen Source references. Current callbacks/core and the
real C timing publisher are extracted at runtime; no pak or private Build files.
Opaque renderer/resource/pool services are explicit fixture boundaries.
"""
from pathlib import Path
import argparse,json,re,hashlib,subprocess,os,shutil
A=argparse.ArgumentParser();A.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);A.add_argument('--output-root',type=Path);A.add_argument('--header',type=Path);a=A.parse_args()
R=a.root.resolve();D=(a.output_root or R/'Build/native-bar-mode0-test').resolve();D.mkdir(parents=True,exist_ok=True);F=D/'fixture';F.mkdir(exist_ok=True);FX=Path(__file__).parent/'fixtures/native_bar_mode0';M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((FX/'callbacks.json').read_text())
sha=lambda s:hashlib.sha256(s.strip().encode()).hexdigest()
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
def effective(u):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,s in enumerate(u['command']):
  if s=='-ivfsoverlay':
   for n in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(n)
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  key=s.replace('\\','/').lower();assert key not in seen;seen.add(key);s=aliases[key]
 return legacy_path(local(s))
def function(text,n):
 m=re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',text,re.S);assert m,n;return m[0].strip()
units={i:effective(next(u for u in M['units']if u['id']==i))for i in set(META['locations'].values())};texts={i:p.read_text()for i,p in units.items()};reference=(FX/'reference.c').read_text();old={};new={}
for n,u in META['locations'].items():
 old[n]=function(reference,n);assert sha(old[n])==META['original'][n];v=function(texts[u],n)
 if sha(v)==META['original'][n]and META['operations'][n]:
  assert a.header,('Native bar not installed',n)
  lines=(v+'\n').splitlines(True)
  for op in reversed(META['operations'][n]):lines[op['start']:op['end']]=[op['text']]
  v=''.join(lines).strip()
 assert sha(v)==META['candidate'][n],('Unreviewed actual callback',n)
 new[n]=v;(D/(n+'.original.c')).write_text(old[n]);(D/(n+'.candidate.c')).write_text(v)
calls=lambda s:re.findall(r'(?:f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\(',s)
for n in old:
 assert calls(old[n])==[x for x in calls(new[n])if not x.startswith('catherine_native_bar_')],n
 assert old[n].count('__attribute__((musttail))')==new[n].count('__attribute__((musttail))'),n
names=['083fb0','07b4b0','07b490','07c070','06c460','06c670','084650','084720','06c810'];protos='void f_70000844d0(Cpu*);void f_7000084450(Cpu*);void f_7000084350(Cpu*);void f_70002de4c0(Cpu*){abort();}void f_70002de360(Cpu*){abort();}\nvoid fixture_native_bar_tag(uint64_t,uint64_t,uint64_t,const uint32_t*);\n'
protos+='\n'.join('void bar_'+n+'_'+s+'(Cpu*);'for s in('old','new')for n in names)
common=old['5c8010']+'\n'+'\n'.join(old[n]for n in('07b270','084490','084350','084450','0844d0','2fa4b0','2de7e0','2de6b0'))+'\nvoid f_7000084560(Cpu*){abort();}\n';parts=[]
for suffix,source in(('old',old),('new',new)):
 for n in names:
  text=source[n]
  for x in names:text=text.replace('f_7000'+x,'bar_'+x+'_'+suffix)
  # Default delegates immediately to the real core. Only named negative/edge
  # controls inject deliberately wrong allocation/word arguments at this seam.
  if suffix=='new'and n=='07c070':text=text.replace('catherine_native_bar_tag(','fixture_native_bar_tag(')
  parts.append(text)
(F/'fixture.cpp').write_text(compile_bridge((FX/'prefix.cpp').read_text()+'\n'+protos+'\n'+common+'\n'+'\n'.join(parts)+'\n'+(FX/'reset.cpp').read_text()+'\n'+(FX/'setup.cpp').read_text()+'\n'+(FX/'harness.cpp').read_text()));copy_bridge(F,R);(F/'storage.c').write_bytes((FX/'storage.c').read_bytes())
for name in('native_stage_alpha.h','qa_native_stage_alpha.h','qa_stage_alpha.h','qa_load_icon.h','native_load_icon.h','qa_bar_msgwindow.h'):shutil.copyfile(R/'Source/native-motion'/name,F/name)
shutil.copyfile(R/'Source/native-motion/qa_load_icon.h',F/'qa_load_icon.candidate.h');header=a.header or R/'Source/native-motion/native_bar_mode0.h';shutil.copyfile(header,F/'native_bar_mode0.h')
publisher=effective(next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')));body=publisher.read_text();assert 'static _Thread_local uint32_t announcement_frame_epoch;'in body
(F/'publisher.c').write_text(body+'\nvoid harness_set_epoch(unsigned e){announcement_frame_epoch=e;}\n')
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(F)]
def run(cmd,label,env=None):
 p=subprocess.run(cmd,cwd=F,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT,env=env);(F/(label+'.log')).write_text(p.stdout);assert p.returncode==0,(label,p.stdout[-3000:]);return p
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(F/'publisher.c'),'-o',str(F/'publisher.obj')],'publisher')
run([cc,*flags,'-std=c11','-c',str(F/'storage.c'),'-o',str(F/'storage.obj')],'storage')
run([cxx,*flags,'-std=c++20',str(F/'fixture.cpp'),str(F/'storage.obj'),str(F/'publisher.obj'),'-o',str(F/'fixture.exe')],'compile')
results=[]
for qa in('0','1'):
 env=os.environ|{'CATHERINE_QA_BAR_MSGWINDOW':qa,'CATHERINE_QA_STAGE_ALPHA':'0','CATHERINE_QA_NATIVE_STAGE_ALPHA':'0','CATHERINE_QA_LOAD_ICON':'0'};p=run([str(F/'fixture.exe')],'run-'+qa,env);results.append(dict(qa=qa,result=json.loads(p.stdout)));shutil.copyfile(F/'math.bin',D/('math-'+qa+'.bin'))
assert(D/'math-0.bin').read_bytes()==(D/'math-1.bin').read_bytes()
run([os.sys.executable,str(FX/'rational.py'),str(D)],'rational')
run([os.sys.executable,str(FX/'negatives.py'),str(D),str(R)],'negatives')
result=dict(passed=True,preview=bool(a.header),runs=results,header_sha256=hashlib.sha256(header.read_bytes()).hexdigest(),sources={str(k):{'path':str(v),'sha256':hashlib.sha256(v.read_bytes()).hexdigest()}for k,v in units.items()},publisher_sha256=hashlib.sha256(publisher.read_bytes()).hexdigest(),all_original_calls_and_musttails_preserved=True,Source_writes=False,asset_free=True,scope='Controlled actual callbacks/real C core+publisher; no Source-state or geometry/index/CPU changes except final packed lowalpha and original driver-copy destinations; no live/GPU claim')
(D/'result.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result['runs']));print('native mode0 bar PASS')
