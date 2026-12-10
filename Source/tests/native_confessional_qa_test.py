from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from cf_post_test_support import strip_cf_post
from native_cf_test_support import cf_native_input,copy_cf_native_header
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,copy_bar_header
from native_icon_test_support import materialize_native_icon,alpha_reference_bridge
"""Asset-free current-VFS authored confessional observer regression preview.
No animation changes; main/optional admission and natural capture remain unproven.
"""
from pathlib import Path
import argparse,json,hashlib,subprocess,os,re
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path);ap.add_argument('--preview',type=Path);ap.add_argument('--native-icon-header',type=Path);args=ap.parse_args()
R=args.root.resolve();O=(args.output_root or R/'Build/native-confessional-qa-test').resolve();O.mkdir(parents=True,exist_ok=True);copy_bar_header(O);copy_cf_native_header(O);F=Path(__file__).resolve().parent/'fixtures'/'native_confessional_qa'
ICON_HEADER=(args.native_icon_header or R/'Source/native-motion/native_load_icon.h').resolve();os.environ['ICON_PREVIEW_HEADER']=str(args.native_icon_header or '')
M=json.loads((R/'Source/build-manifest.json').read_text());META=json.loads((F/'materialization.json').read_text())
def local(s):
 s=str(s).replace('\\','/');return R/'Source'/s.split('/Source/',1)[1]if'/Source/'in s else R/s
def effective(u):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for c in n.get('contents',[]):visit(c)
 for i,a in enumerate(u['command']):
  if a=='-ivfsoverlay':
   for n in json.loads(local(u['command'][i+1]).read_text())['roots']:visit(n)
 s=u['source'];seen=set()
 while s.replace('\\','/').lower()in aliases:
  k=s.replace('\\','/').lower();assert k not in seen;seen.add(k);s=aliases[k]
 return legacy_path(cf_native_input(native_bar_input(local(s))))
def function(text,n):
 a=text.index('void f_'+n+'(Cpu *c) {');b=text.index('\n}',a)+2;return text[a:b]
current={};pins={}
for n,m in META['functions'].items():
 p=effective(next(u for u in M['units']if u['id']==m['unit']));v=native_bar_expected(materialize_bar(materialize_native_icon(strip_cf_post(function(p.read_text(),n)))));digest=hashlib.sha256(v.encode()).hexdigest()
 if digest!=m['sha256']:
  edits=m.get('source_insertions',[]);assert edits,('Unreviewed effective Source callback',n,digest)
  shift=0;located=[]
  for offset,extra in edits:located.append((offset+shift,extra));shift+=len(extra)
  for offset,extra in reversed(located):
   assert v[offset:offset+len(extra)]==extra,(n,'unknown observer insertion');v=v[:offset]+v[offset+len(extra):]
  assert hashlib.sha256(v.encode()).hexdigest()==m['sha256'],('Unreviewed effective Source callback after exact observer strip',n)
 current[n]=v;pins[n]={'source':str(p.relative_to(R)),'sha256':digest}
text=(F/'portable-harness.cpp').read_text()
for slot in META['slots']:
 n=slot['source'];v=current[n]
 for offset,extra in reversed(slot['edits']):
  assert 0<=offset<=len(v);v=v[:offset]+extra+v[offset:]
 v=v.replace('void f_'+n+'(','void '+slot['name']+'(',1)
 if slot['callee_prefix']:
  for t in ['70000d1530','70000d08d0','700007b8c0']:v=v.replace('f_'+t+'(c)',slot['callee_prefix']+'_'+t+'(c)')
 assert text.count(slot['marker'])==1;text=text.replace(slot['marker'],v)
(O/'fixture.cpp').write_text(compile_bridge(text))
for name in ['qa_stage_alpha.h','native_stage_alpha.h','qa_native_stage_alpha.h','qa_load_icon.h']:(O/name).write_bytes((R/'Source/native-motion'/name).read_bytes())
header=args.preview or R/'Source/native-motion/qa_confessional.h';(O/'qa_confessional.h').write_bytes(header.read_bytes());(O/'storage.c').write_bytes((F/'storage.c').read_bytes());(O/'native_load_icon.h').write_bytes(ICON_HEADER.read_bytes())
clock=effective(next(u for u in M['units']if u['id']==3));(O/'publisher.c').write_bytes(clock.read_bytes())
cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O)]
logs=[]
def run(cmd,label,env=None):
 p=subprocess.run(list(map(str,cmd)),cwd=O,env=env,capture_output=True,text=True);(O/(label+'.log')).write_text(p.stdout+p.stderr);logs.append({'label':label,'command':list(map(str,cmd)),'returncode':p.returncode});assert p.returncode==0,(label,p.stderr[-2000:]);return p
run([cc,*flags,'-std=c11','-c',O/'storage.c','-o',O/'storage.obj'],'storage')
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',O/'publisher.c','-o',O/'publisher.obj'],'publisher')
run([cxx,*flags,'-std=c++20',O/'fixture.cpp',O/'storage.obj',O/'publisher.obj','-o',O/'fixture.exe'],'fixture')
for mode in [None,'0','1']:
 env=os.environ.copy()
 for k in list(env):
  if k.startswith('CATHERINE_QA_'):env.pop(k)
 if mode is not None:env['CATHERINE_QA_CONFESSIONAL']=mode
 run([O/'fixture.exe'],'mode-'+str(mode),env)
run([os.sys.executable,F/'test-reader.py',O],'reader')
run([os.sys.executable,F/'negative-controls.py','--root',R,'--output-root',O],'negative-controls')
(O/'result.json').write_text(json.dumps({'passed':True,'inputs':pins,'header_sha256':hashlib.sha256(header.read_bytes()).hexdigest(),'logs':logs,'scope':'Controlled actual-source observer only; no main/optional admission or natural/GPU claim.'},indent=2));print(json.dumps({'passed':True,'output':str(O)}))
