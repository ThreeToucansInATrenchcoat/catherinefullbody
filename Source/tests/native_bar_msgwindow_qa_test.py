from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
"""Actual mode0 MsgWindow producer, both creators, Source solid pack/indexed CPU submit.

Preview uses a reviewed header and exact additive insertions; installed mode reads
actual current VFS callbacks. Resource/pool/configuration/driver services remain
explicit doubles. No native-opacity, live lifecycle, or GPU proof.
"""
from pathlib import Path
import json,subprocess,os,hashlib,re,sys,argparse,shutil
from native_bar_msgwindow_qa_support import META,materialize,strip_bar,sha
A=argparse.ArgumentParser();A.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);A.add_argument('--output-root',type=Path);A.add_argument('--header',type=Path);a=A.parse_args()
R=a.root.resolve();D=(a.output_root or R/'Build/native-bar-msgwindow-qa-test').resolve();D.mkdir(parents=True,exist_ok=True);F=D/'fixture';F.mkdir(exist_ok=True);FX=Path(__file__).parent/'fixtures';M=json.loads((R/'Source/build-manifest.json').read_text())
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
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return native_bar_input(local(s))
units={i:effective(next(u for u in M['units']if u['id']==i))for i in set(META['locations'].values())};texts={i:p.read_text()for i,p in units.items()}
def function(t,n):
 m=re.search(r'void f_7000'+n+r'\(Cpu \*c\) \{.*?(?=\nvoid |\Z)',t,re.S);assert m,n;return m[0].strip()
frozen=(FX/'native_bar_msgwindow_original.c').read_text();old={};new={}
for n,u in META['locations'].items():
 old[n]=function(frozen,n);assert sha(old[n])==META['original'][n];actual=native_bar_expected(function(texts[u],n));new[n]=materialize(actual,n,bool(a.header));assert sha(strip_bar(new[n]+'\n'))==META['original'][n]; (D/(n+'.original.c')).write_text(old[n]); (D/(n+'.candidate.c')).write_text(new[n])
# Explicit no-marker fast return and unknown-observer refusal; unrelated callers
# never become an implicit materialized/synthetic Source callback.
unrelated='void f_7000abcdef(Cpu *c) { return; }';assert strip_bar(unrelated)==unrelated
try:strip_bar(unrelated+'\n catherine_qa_bar_unknown();\n')
except AssertionError:pass
else:raise AssertionError('Unknown observer callback accepted')
prefix=(FX/'native_bar_msgwindow_prefix.cpp').read_text();protos='void f_70000844d0(Cpu*);void f_7000084450(Cpu*);void f_7000084350(Cpu*);void f_70002de4c0(Cpu*){abort();}void f_70002de360(Cpu*){abort();}\n'
names=['083fb0','07b4b0','07b490','07c070','06c460','06c670','084650','084720','06c810'];protos+='\n'.join('void bar_'+n+'_'+s+'(Cpu*);'for s in ['old','new']for n in names)
common=old['5c8010']+'\n'+'\n'.join(old[n]for n in ['07b270','084490','084350','084450','0844d0','2fa4b0','2de7e0','2de6b0'])+'\nvoid f_7000084560(Cpu*){abort();}\n'
parts=[]
for suffix,source in [('old',old),('new',new)]:
 for n in names:
  text=source[n]
  for x in names:text=text.replace('f_7000'+x,'bar_'+x+'_'+suffix)
  parts.append(text)
code=prefix+'\n'+protos+'\n'+common+'\n'+'\n'.join(parts)+'\n'+(FX/'native_bar_msgwindow_reset.cpp').read_text()+'\n'+(FX/'native_bar_msgwindow_harness.cpp').read_text();(F/'fixture.cpp').write_text(compile_bridge(code))
header=a.header or R/'Source/native-motion/qa_bar_msgwindow.h'
from native_bar_test_support import copy_native_bar_header
copy_native_bar_header(F)
for name in ['native_stage_alpha.h','qa_native_stage_alpha.h','qa_stage_alpha.h','qa_load_icon.h','native_load_icon.h']:shutil.copyfile(R/'Source/native-motion'/name,F/name)
shutil.copyfile(R/'Source/native-motion/qa_load_icon.h',F/'qa_load_icon.candidate.h');shutil.copyfile(header,F/'qa_bar_msgwindow.h')
storage=(FX/'native_bar_msgwindow_storage.c').read_text()+'\n#define CATHERINE_LOAD_ICON_QA_IMPLEMENTATION 1\n#include "qa_load_icon.candidate.h"\n#define CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION 1\n#include "native_load_icon.h"\n#define CATHERINE_BAR_MSGWINDOW_QA_IMPLEMENTATION 1\n#include "qa_bar_msgwindow.h"\n';(F/'storage.c').write_text(storage)
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(F)]
def run(cmd,log,env=None):
 p=subprocess.run(cmd,cwd=F,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(F/log).write_text(p.stdout);assert p.returncode==0,(log,p.stdout[-4000:]);return p
pub=effective(next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')))
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(pub),'-o',str(F/'publisher.obj')],'publisher.log');run([cc,*flags,'-std=c11','-c',str(F/'storage.c'),'-o',str(F/'storage.obj')],'storage.log');run([cxx,*flags,'-std=c++20',str(F/'fixture.cpp'),str(F/'storage.obj'),str(F/'publisher.obj'),'-o',str(F/'fixture.exe')],'compile.log')
env=os.environ.copy();env.update(CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',CATHERINE_QA_LOAD_ICON='0');env.pop('CATHERINE_QA_BAR_MSGWINDOW',None);results=[]
for mode in ['default','0','1']:
 e=env.copy()
 if mode!='default':e['CATHERINE_QA_BAR_MSGWINDOW']=mode
 p=run([str(F/'fixture.exe')],'run-'+mode+'.log',e);results.append({'mode':mode,'result':json.loads(p.stdout)});shutil.copyfile(F/'bar296.bin',D/('bar296-'+mode+'.bin'))
import importlib.util
spec=importlib.util.spec_from_file_location('bar296_reader',FX/'native_bar_msgwindow_reader.py');reader=importlib.util.module_from_spec(spec);spec.loader.exec_module(reader);sys.modules['bar296_reader']=reader
wire=reader.analyze((D/'bar296-1.bin').read_bytes());(D/'wire-arithmetic-result.json').write_text(json.dumps(wire,indent=2));(D/'actual-callback-result.json').write_text(json.dumps({'passed':True,'preview':bool(a.header),'wire':296,'results':results,'source_pins':{str(k):{'path':str(v),'sha256':hashlib.sha256(v.read_bytes()).hexdigest()}for k,v in units.items()},'header_sha256':hashlib.sha256(header.read_bytes()).hexdigest()},indent=2));print(json.dumps(results));print(wire)
# Preserve all existing NativeIcon/LQA/nativeAlpha calls in every affected body.
calls=lambda s:re.findall(r'(?:f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\(',s)
for n in META['insertions']:
 assert calls(old[n])==[x for x in calls(new[n])if not x.startswith('catherine_qa_bar_')];assert old[n].count('__attribute__((musttail))')==new[n].count('__attribute__((musttail))')
for name in ['catherine_native_stage_alpha_alloc','catherine_native_load_icon_alloc','catherine_qa_load_icon_alloc']:
 bad='\n'.join(l for l in new['083fb0'].splitlines()if name+'('not in l);assert calls(old['083fb0'])!=[x for x in calls(bad)if not x.startswith('catherine_qa_bar_')]
(D/'portable-preservation.json').write_text(json.dumps({'passed':True,'callbacks':len(old),'all_original_calls_preserved':True,'musttails_preserved':True,'removed_original_allocations_rejected':3,'unknown_observer_rejected':True,'asset_free':True,'no_private_Build_input':True,'scope':'Current actual VFS callbacks+real publisher/disabled NativeIcon and nativeAlpha cores. Opaque resource/pool-reset/allocator/driver services. No game/GPU claim.'},indent=2))


# Every controlled lifetime refusal retains its producer orphan; it is not
# reclassified as a legitimate zero-creator draw.
edges=[];base=env|{'CATHERINE_QA_BAR_MSGWINDOW':'1','BAR_SMALL':'1'}
for variable,items in [('BAR_TINY',['handle','job','root']),('BAR_CORE',['nested','overflow','retire-ABA']),('BAR_LIFETIME',['retire','reuse','root-unpublish','job-type','mode-change']),('BAR_EXTRA',['before','after']),('BAR_CLOCK',['00000000','3e4ccccd','7fc00000','7f800000','ba83126f','3d99999a'])]:
 for item in items:
  p=run([str(F/'fixture.exe')],variable+'-'+item+'.log',base|{variable:item});entry={'control':variable+':'+item,'passed':True}
  if variable in ['BAR_EXTRA','BAR_CLOCK']:entry['wire']=reader.analyze((F/'bar296.bin').read_bytes())
  edges.append(entry)
(D/'edge-controls.json').write_text(json.dumps({'passed':True,'controls':edges},indent=2))
sys.path.insert(0,str(FX))
for name in ['native_bar_msgwindow_reader_checks','native_bar_msgwindow_negatives']:
 spec=importlib.util.spec_from_file_location(name,FX/(name+'.py'));module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
 if name.endswith('negatives'):module.check(R,D)
 else:module.check(D)
