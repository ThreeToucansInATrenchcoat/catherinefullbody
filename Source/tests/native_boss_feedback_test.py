"""Asset-free actual boss-feedback callback, authored-clock and shader-sink regression.
Preview options permit a Build-only review before runtime Source integration.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,subprocess,sys
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2]);ap.add_argument('--output-root',type=Path)
ap.add_argument('--headers-dir',type=Path);ap.add_argument('--candidate-functions-dir',type=Path);ap.add_argument('--negative-controls',action='store_true')
a=ap.parse_args();ROOT=a.root.resolve();OUT=(a.output_root or ROOT/'Build/native-boss-feedback-test').resolve();OUT.mkdir(parents=True,exist_ok=True)
FIX=Path(__file__).resolve().parent/'fixtures/native_boss_feedback';spec=json.loads((FIX/'spec.json').read_text());M=json.loads((ROOT/'Source/build-manifest.json').read_text());inputs={}
def pin(p):
 p=p.resolve();inputs[str(p.relative_to(ROOT))if p.is_relative_to(ROOT)else str(p)]=hashlib.sha256(p.read_bytes()).hexdigest()
def local(v):
 v=str(v).replace('\\','/');return ROOT/'Source'/v.split('/Source/',1)[1]if '/Source/'in v else ROOT/v
aliases={}
def visit(n):
 if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
 for c in n.get('contents',[]):visit(c)
for u in M['units']:
 for i,k in enumerate(u['command']):
  if k=='-ivfsoverlay':
   p=local(u['command'][i+1]);pin(p)
   for n in json.loads(p.read_text())['roots']:visit(n)
def effective(uid):
 u=next(u for u in M['units']if u['id']==uid);v=u['source'];seen=set()
 while v.replace('\\','/').lower()in aliases:
  k=v.replace('\\','/').lower();assert k not in seen;seen.add(k);v=aliases[k]
 p=local(v);pin(p);return p
def function(s,n):
 begin=s.index('void f_'+n+'(Cpu *c) {');depth=0
 for end in range(s.index('{',begin),len(s)):
  depth+=(s[end]=='{')-(s[end]=='}')
  if not depth:return s[begin:end+1]
 raise AssertionError(n)
def normal(s):return re.sub(r'\s+',' ',s).strip()

for p in FIX.iterdir():
 if p.is_file():pin(p)
original=(FIX/'original_callbacks.c').read_text();expected=(FIX/'expected_callbacks.c').read_text();sources={};actual={};source_states={}
for n,uid in spec['units'].items():
 if uid not in sources:sources[uid]=effective(uid).read_text(encoding='utf8')
 found=function(sources[uid],n);old=function(original,n)
 if n in spec['changed']:
  wanted=function(expected,n)
  if a.candidate_functions_dir:
   assert normal(found)in(normal(old),normal(wanted)),('Preview Source drift',n)
   p=a.candidate_functions_dir/(n+'.integration.c');pin(p);candidate=function(p.read_text(),n);assert normal(candidate)==normal(wanted),('Unreviewed candidate',n)
   source_states[n]='original'if normal(found)==normal(old)else'integrated';found=candidate
  else:assert normal(found)==normal(wanted),('Actual Source hook drift',n)
 else:assert normal(found)==normal(old),('Actual Source helper drift',n)
 actual[n]=found
if not a.candidate_functions_dir:
 for macro in ('CATHERINE_BOSS_FEEDBACK_IMPLEMENTATION','CATHERINE_BOSS_FEEDBACK_QA_IMPLEMENTATION'):
  pattern=r'^\s*#\s*define\s+'+macro+r'(?:\s+1)?\s*$'
  assert len(re.findall(pattern,sources[16],re.M))==1 and not re.findall(pattern,sources[7],re.M),('shared C storage',macro)
 for name,expected_units in [('native_boss_feedback_split.h',[7,16]),('qa_native_boss_feedback.h',[7,16]),('native_boss_block_color.h',[16])]:
  deps=[u['id']for u in M['units']if any(str(d).replace('\\','/').endswith('/native-motion/'+name)for d in u.get('dependencies',[]))];assert sorted(deps)==expected_units,('manifest dependencies',name,deps)
for name,sha in spec['headers'].items():
 p=(a.headers_dir/name if a.headers_dir else ROOT/'Source/native-motion'/name).resolve();pin(p);assert hashlib.sha256(p.read_bytes()).hexdigest()==sha,('Header drift',name)
 target={'native_boss_feedback_split.h':'native_boss_feedback_split.candidate.h','native_boss_block_color.h':'native_boss_block_color.candidate.h','qa_native_boss_feedback.h':'native_boss_feedback_qa.candidate.h'}[name];(OUT/target).write_bytes(p.read_bytes())
for p in FIX.iterdir():
 if p.is_file()and p.name not in('original_callbacks.c','expected_callbacks.c','spec.json','build_template.py'):(OUT/p.name).write_bytes(p.read_bytes())
# Baseline is deliberately frozen authored Source; candidates are extracted current Source.
(OUT/'actual.inc').write_bytes((FIX/'actual.inc').read_bytes())
for n in spec['changed']:
 s=actual[n].replace('void f_'+n+'(Cpu *c)','void new_f_'+n+'(Cpu *c)',1)
 for old,new in [('catherine_native_boss_feedback_current_bits','fixture_bf_current'),('catherine_native_boss_feedback_note','fixture_bf_note'),('qa_boss_feedback_note','fixture_qa_bf_note'),('qa_boss_feedback_shader_operand','fixture_bf_consumer_bits'),('qa_boss_feedback_packet','fixture_qa_bf_packet'),('qa_boss_color_gain','fixture_bf_color_gain'),('qa_boss_color_sink','fixture_qa_color_sink')]:s=s.replace(old,new)
 (OUT/(n+'.candidate.c')).write_text(s)
(OUT/'700008c0a0.original.c').write_text(function(original,'700008c0a0').replace('void f_700008c0a0','void old_f_700008c0a0',1))
(OUT/'7000302990.actual.c').write_text(actual['7000302990'])
pub=next(u for u in M['units']if str(u['source']).replace('\\','/').endswith('/timing-ticks.c'));p=effective(pub['id']);(OUT/'timing-publisher.actual.c').write_bytes(p.read_bytes())
b=(FIX/'build_template.py').read_text().replace("R=next(p for p in D.parents if(p/'Source/build-manifest.json').exists())",'R=Path('+repr(str(ROOT))+')').replace('import json,subprocess','import json,subprocess,os')
b=b.replace("c=json.loads((R/'Source/build-manifest.json').read_text())['compiler']","c=os.environ.get('CC')or(json.loads((R/'Source/build-manifest.json').read_text())['compiler']if os.name=='nt'else'clang');cxx=os.environ.get('CXX')or(c if os.name=='nt'else'clang++')").replace("cmd=[c,'-std=c++20'","cmd=[cxx,'-std=c++20'").replace("rc=[c,'-std=c++20'","rc=[cxx,'-std=c++20'")
(OUT/'build.py').write_text(b)
commands=['build.py','test_qa.py','test_reader192.py','test_ring192.py','test_color_reader.py']
if a.negative_controls:commands+=['negative_controls.py','negative_color.py','negative_qa.py']
env=os.environ.copy();env['CATHERINE_QA_NATIVE_BOSS_FEEDBACK']='0'
for script in commands:
 p=subprocess.run([sys.executable,str(OUT/script)],cwd=OUT,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(OUT/(script+'.driver.log')).write_text(p.stdout);assert p.returncode==0,(script,p.stdout[-6000:])
report={'passed':True,'actual_Source_callbacks':True,'real_C_core_and_QA_storage':True,'Source_changed':False,'preview':bool(a.candidate_functions_dir),'Source_states':source_states,'inputs':inputs,'result':(OUT/'run.log').read_text().splitlines()[-1],'renderer':json.loads((OUT/'renderer-run.log').read_text()),'QA':json.loads((OUT/'qa-result.json').read_text()),'limits':spec['limits']}
(OUT/'result.json').write_text(json.dumps(report,indent=2));print(json.dumps({'passed':True,'output':str(OUT),'result':report['result']}))
