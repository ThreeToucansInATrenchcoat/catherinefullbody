from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,finalize_expected,copy_bar_header
from native_icon_test_support import materialize_native_icon,alpha_reference_bridge
"""Asset-free enabled native stage-opacity callback and sink regression.

Uses current manifest/VFS functions, the real publisher and canonical core.
The preview options permit review before Source integration without edits.
"""
from pathlib import Path
from native_load_icon_qa_support import strip_load_icon
import argparse, hashlib, importlib.util, json, os, re, subprocess

ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2])
ap.add_argument('--output-root',type=Path)
ap.add_argument('--header',type=Path)
ap.add_argument('--qa-header',type=Path)
ap.add_argument('--decision-qa-header',type=Path)
ap.add_argument('--candidate-functions-dir',type=Path)
ap.add_argument('--native-icon-header',type=Path);a=ap.parse_args(); ROOT=a.root.resolve(); FIX=Path(__file__).resolve().parent/'fixtures'
OUT=(a.output_root or ROOT/'Build/native-stage-alpha-test').resolve(); OUT.mkdir(parents=True,exist_ok=True)
assert not a.candidate_functions_dir or a.header
ICON_HEADER=(a.native_icon_header or ROOT/'Source/native-motion/native_load_icon.h').resolve();os.environ['ICON_PREVIEW_HEADER']=str(a.native_icon_header or '')
M=json.loads((ROOT/'Source/build-manifest.json').read_text()); inputs={}
def pin(p):
 p=p.resolve(); inputs[str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p)]=hashlib.sha256(p.read_bytes()).hexdigest()
def local(value):
 value=str(value).replace('\\','/')
 if '/Source/' in value:return ROOT/'Source'/value.split('/Source/',1)[1]
 if value.startswith('Source/'):return ROOT/value
 p=Path(value);return p if p.is_absolute() else ROOT/p
def effective(unit):
 aliases={}
 def visit(n):
  if n.get('external-contents'):aliases[n['name'].replace('\\','/').lower()]=n['external-contents']
  for child in n.get('contents',[]):visit(child)
 for i,arg in enumerate(unit['command']):
  if arg=='-ivfsoverlay':
   p=local(unit['command'][i+1]);pin(p)
   for n in json.loads(p.read_text())['roots']:visit(n)
 name=unit['source']; seen=set()
 while name.replace('\\','/').lower() in aliases:
  key=name.replace('\\','/').lower();assert key not in seen;seen.add(key);name=aliases[key]
 return native_bar_input(local(name))
def function(s,n):
 begin=s.index('void f_7000'+n+'(Cpu *c) {');depth=0
 for end in range(s.index('{',begin),len(s)):
  depth+=(s[end]=='{')-(s[end]=='}')
  if depth==0:return materialize_bar(alpha_reference_bridge(strip_load_icon(materialize_native_icon(s[begin:end+1]))))
 raise AssertionError('Incomplete callback '+n)
def normal(s):return re.sub(r'\s+',' ',s).strip()
texts={}
for kind in ['original','current','candidate']:
 p=FIX/('native_stage_alpha_'+kind+'.c');pin(p);texts[kind]=p.read_text()
units={5:['054750','054870'],6:['07bf50','083fb0','084450','084350','084650','084720'],26:['2de7e0','2de6b0','2fa4b0']}
old={};new={};sources={}
for uid,names in units.items():
 p=effective(next(u for u in M['units'] if u['id']==uid));pin(p);text=p.read_text();sources[uid]=text
 for n in names:
  actual=native_bar_expected(function(text,n));old[n]=function(texts['original'],n)
  if a.candidate_functions_dir:
   assert normal(actual)==normal(function(texts['current'],n)),('Preview Source changed',n)
   p=a.candidate_functions_dir/('f_7000'+n+'.candidate.c');pin(p);actual=function(p.read_text(),n)
  assert normal(actual)==normal(native_bar_expected(function(texts['candidate'],n))),('Unreviewed actual callback',n)
  new[n]=actual
if not a.candidate_functions_dir:
 macro=r'^\s*#\s*define\s+CATHERINE_NATIVE_STAGE_ALPHA_IMPLEMENTATION(?:\s+1)?\s*$'
 assert not re.findall(macro,sources[5],re.M)
 assert len(re.findall(macro,sources[6],re.M))==1
 deps=[u['id'] for u in M['units'] if any(str(d).replace('\\','/').endswith('/native-motion/native_stage_alpha.h') for d in u.get('dependencies',[]))]
 assert sorted(deps)==[5,6],deps
 qa_macro=r'^\s*#\s*define\s+CATHERINE_NATIVE_STAGE_ALPHA_QA_IMPLEMENTATION(?:\s+1)?\s*$'
 assert len(re.findall(qa_macro,sources[6],re.M))==1
 assert not re.findall(qa_macro,sources[5],re.M)
 qa_deps=[u['id'] for u in M['units'] if any(str(d).replace('\\','/').endswith('/native-motion/qa_native_stage_alpha.h') for d in u.get('dependencies',[]))]
 assert qa_deps==[6],qa_deps
header=(a.header or ROOT/'Source/native-motion/native_stage_alpha.h').resolve();pin(header)
qa=(a.qa_header or ROOT/'Source/native-motion/qa_stage_alpha.h').resolve();pin(qa)
decision_qa=(a.decision_qa_header or ROOT/'Source/native-motion/qa_native_stage_alpha.h').resolve();pin(decision_qa)
common='\n'.join(new[n] for n in ['084450','084350','2fa4b0','2de7e0','2de6b0'])
parts=[]
for suffix,body in [('old',old),('new',new)]:
 for n,name in [('054750','init_'+suffix),('083fb0','alloc_'+suffix),('07bf50','alpha_'+suffix),('054870','update_'+suffix),('084650','pack_'+suffix),('084720','draw_'+suffix)]:
  s=body[n].replace('void f_7000'+n+'(Cpu *c)','void '+name+'(Cpu *c)',1)
  for before,after in [('f_700007bf50(c)','alpha_'+suffix+'(c)'),('f_7000083fb0(c)','alloc_'+suffix+'(c)'),('f_7000084650(c)','pack_'+suffix+'(c)')]:s=s.replace(before,after)
  if suffix=='new':s=s.replace('catherine_native_stage_alpha_begin(', 'harness_native_begin(')
  parts.append(s)
prefix=FIX/'native_stage_alpha_prefix.cpp';tail=FIX/'native_stage_alpha_tail.cpp';storage=FIX/'native_stage_alpha_storage.c'
decision_storage=FIX/'native_stage_alpha_decision_storage.c'
for p in [prefix,tail,storage,decision_storage]:pin(p)
code=prefix.read_text().replace('/* ACTUAL_CALLBACKS */','void f_7000084560(Cpu*){abort();}\n'+common+'\n'+'\n'.join(parts))+'\n'+tail.read_text()
pub=effective(next(u for u in M['units'] if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')));pin(pub)
(OUT/'publisher.c').write_bytes(pub.read_bytes())
cc=os.environ.get('CC') or(M['compiler'] if os.name=='nt' else 'clang');cxx=os.environ.get('CXX') or(cc if os.name=='nt' else 'clang++')
flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing','-D_CRT_SECURE_NO_WARNINGS','-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(ROOT/'Source/imports/base/guest-timing/include')]
def run(command,d,log,env=None):
 p=subprocess.run(command,cwd=d,env=env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(d/log).write_text(p.stdout);return p
p=run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(OUT/'publisher.c'),'-o',str(OUT/'publisher.obj')],OUT,'publisher.log');assert p.returncode==0,p.stdout
def compile_case(name,text):
 d=OUT/name;d.mkdir(exist_ok=True);copy_bar_header(d)
 for name,content in [('native_load_icon.h',ICON_HEADER.read_text()),('fixture.cpp',compile_bridge(code)),('storage.c',storage.read_text()),('native_stage_alpha.h',text),('qa_stage_alpha.h',qa.read_text()),('qa_native_stage_alpha.h',decision_qa.read_text()),('decision.c',decision_storage.read_text())]:(d/name).write_text(content)
 p=run([cc,*flags,'-I'+str(d),'-std=c11','-c',str(d/'storage.c'),'-o',str(d/'storage.obj')],d,'storage.log');assert p.returncode==0,p.stdout
 p=run([cc,*flags,'-I'+str(d),'-std=c11','-c',str(d/'decision.c'),'-o',str(d/'decision.obj')],d,'decision.log');assert p.returncode==0,p.stdout
 p=run([cxx,*flags,'-I'+str(d),'-DEXPECT_ZERO_VALID=1','-std=c++20',str(d/'fixture.cpp'),str(d/'storage.obj'),str(d/'decision.obj'),str(OUT/'publisher.obj'),'-o',str(d/'fixture.exe')],d,'compile.log');assert p.returncode==0,p.stdout
 return d
oracle_file=FIX/'native_stage_alpha_oracle.py';pin(oracle_file)
spec=importlib.util.spec_from_file_location('stage_alpha_oracle',oracle_file);oracle=importlib.util.module_from_spec(spec);spec.loader.exec_module(oracle)
d=compile_case('enabled',header.read_text());results=[]
for qa_mode,decision_mode in [('0','0'),('0','1'),('1','0'),('1','1')]:
 env=os.environ.copy();env.pop('NATIVE_ALPHA_TRIPWIRE',None);env.pop('NATIVE_ALPHA_ARRAY_BOUNDARY',None)
 env['CATHERINE_QA_STAGE_ALPHA']=qa_mode;env['CATHERINE_QA_NATIVE_STAGE_ALPHA']=decision_mode
 p=run([str(d/'fixture.exe')],d,'run-'+qa_mode+'-'+decision_mode+'.log',env);assert p.returncode==0,p.stdout
 result=json.loads(p.stdout.splitlines()[-1]);assert result['cases']==3434 and result['zero_holds']==1 and result['zero_regressions']==0,result
 for key in ['CPU','guest_memory_except_alpha','ledger','RGB','descriptor_indices','helper_CPU','host_MXCSR','native_off_extra_reads','control_failures']:assert result[key]==0,(key,result)
 observed=oracle.evaluate(d/'native-cases.bin');assert observed['qualified']>0 and observed['p0']>0 and observed['positive_quantization_equal']>0
 raw=(d/'native-alpha-decisions.bin').read_bytes();wire=__import__('struct').Struct('<10Q14I');assert wire.size==136 and len(raw)%136==0
 rows=list(wire.iter_unpack(raw));enabled=qa_mode==decision_mode=='1'
 if enabled:
  assert len(rows)>4096 and all(r[0]==n+1 and r[1]==r[2] and r[9] and r[22]==1 and r[23]==0 for n,r in enumerate(rows))
  assert any(r[18] and not r[19] for r in rows), 'p0 qualified admission missing'
  assert any(r[19] and r[11]==r[12] for r in rows), 'quantization-equal applied missing'
  assert any(r[8] and r[8]!=r[9] for r in rows), 'independent serials not demonstrated'
 else:assert not rows,'Disabled provenance/decision tracer emitted records'
 results.append(dict(QA304=qa_mode,decisionQA=decision_mode,callback=result,oracle=observed,decision_records=len(rows),ring_wraps=len(rows)//4096))
assert all(r['callback']==results[0]['callback'] and r['oracle']==results[0]['oracle'] for r in results)
# The real local-array exception must stop exactly at both adjacent addresses.
array_boundaries=[]
for edge in ['before','after']:
 bad=env.copy();bad['NATIVE_ALPHA_ARRAY_BOUNDARY']=edge
 p=run([str(d/'fixture.exe')],d,'reject-owned-array-'+edge+'.log',bad)
 assert p.returncode!=0 and 'OWNED_QUAD_BOUNDARY 'in p.stdout,(edge,p.returncode,p.stdout[-1500:])
 array_boundaries.append(dict(edge=edge,rejected=True,explicit_diagnostic='OWNED_QUAD_BOUNDARY'))
# A late-discovered real clock policy failure remains discriminating in CI.
text=header.read_text();before='return(frame>>32)&&dt<=0x3dcccccdu;';assert text.count(before)==1
mutant=compile_case('reject-zero-policy',text.replace(before,'return(frame>>32)&&dt>0&&dt<=0x3dcccccdu;'))
p=run([str(mutant/'fixture.exe')],mutant,'run.log',env);assert p.returncode!=0,'Zero-time regression was not detected'
report=dict(passed=True,enabled_core=True,real_decision_QA=True,actual_source_callbacks=True,results=results,owned_array_boundaries=array_boundaries,zero_policy_mutant_rejected=True,inputs=inputs,
 limits=['Controlled sequential CPU callbacks; no scheduler/GPU or natural live acceptance.','Age0 remains authored fallback.','RNE native admission only; other rounding modes retain authored behavior.'])
(OUT/'result.json').write_text(json.dumps(report,indent=2)+'\n');print(json.dumps(dict(passed=True,enabled_core=True,real_decision_QA=True,output=str(OUT),cases=3434,oracle=results[0]['oracle'],zero_policy_mutant_rejected=True)))
