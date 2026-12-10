from native_bar_alternate_test_support import compile_bridge,legacy_path,copy_bridge
from native_bar_test_support import native_bar_expected,native_bar_input
from bar_test_support import materialize_bar,finalize_expected,copy_bar_header
from native_icon_test_support import materialize_native_icon,alpha_reference_bridge
"""Asset-free actual stage-alpha QA no-op/ownership/submission regression.

Normal use extracts current manifest/VFS callbacks and canonical QA header.
Explicit --candidate-functions-dir and --header permit a reviewed Build preview
before Source integration; they never modify Source or workspace overlays.
"""
from pathlib import Path
from native_load_icon_qa_support import strip_load_icon
import argparse,hashlib,importlib.util,json,os,re,struct,subprocess
ap=argparse.ArgumentParser(description=__doc__)
ap.add_argument('--root',type=Path,default=Path(__file__).resolve().parents[2])
ap.add_argument('--output-root',type=Path)
ap.add_argument('--header',type=Path)
ap.add_argument('--native-alpha-header',type=Path)
ap.add_argument('--native-alpha-qa-header',type=Path)
ap.add_argument('--candidate-functions-dir',type=Path)
ap.add_argument('--native-icon-header',type=Path);a=ap.parse_args();ROOT=a.root.resolve();FIX=Path(__file__).resolve().parent/'fixtures'
OUT=(a.output_root or ROOT/'Build/native-stage-alpha-qa-test').resolve();OUT.mkdir(parents=True,exist_ok=True)
assert not a.candidate_functions_dir or a.header,'Preview functions require an explicit reviewed header'
ICON_HEADER=(a.native_icon_header or ROOT/'Source/native-motion/native_load_icon.h').resolve();os.environ['ICON_PREVIEW_HEADER']=str(a.native_icon_header or '')
manifest=json.loads((ROOT/'Source/build-manifest.json').read_text(encoding='utf-8'));inputs={}
def pin(p):
 p=p.resolve();key=str(p.relative_to(ROOT)) if p.is_relative_to(ROOT) else str(p)
 inputs[key]=hashlib.sha256(p.read_bytes()).hexdigest()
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
   for n in json.loads(p.read_text(encoding='utf-8'))['roots']:visit(n)
 name=unit['source'];seen=set()
 while name.replace('\\','/').lower() in aliases:
  key=name.replace('\\','/').lower();assert key not in seen,'VFS alias cycle';seen.add(key);name=aliases[key]
 return native_bar_input(local(name))
def function(s,n):
 begin=s.index('void f_7000'+n+'(Cpu *c) {');depth=0
 for end in range(s.index('{',begin),len(s)):
  depth+=(s[end]=='{')-(s[end]=='}')
  if depth==0:return materialize_bar(alpha_reference_bridge(strip_load_icon(materialize_native_icon(s[begin:end+1]))))
 raise AssertionError('Incomplete actual callback '+n)
def normal(s):return re.sub(r'\s+',' ',s).strip()
reference_path=FIX/'native_stage_alpha_qa_reference.c';pin(reference_path);reference=reference_path.read_text(encoding='utf-8')
unit_names={5:['054870'],6:['07bf50','083fb0','084450','084350','084650','084720'],26:['2de7e0','2de6b0','2fa4b0']}
original={n:function(reference,n) for names in unit_names.values() for n in names}
expected=dict(original)
def change(n,old,new):
 assert expected[n].count(old)==1,(n,old);expected[n]=expected[n].replace(old,new)
line=next(x for x in original['054870'].splitlines() if 'x30 = 0x700005490cull;' in x)
change('054870',line,'    catherine_qa_stage_alpha_begin(native_task_filter_caller,c->x[19],(uint32_t)x0,native_task_filter_ordinary);\n'+line+'\n    catherine_qa_stage_alpha_end();')
change('07bf50','    FN_ENTER(0x700007bf50ull);','    FN_ENTER(0x700007bf50ull);\n    const uint64_t qa_stage_alpha_caller=c->x[30];')
line=next(x for x in original['07bf50'].splitlines() if 'f_7000083fb0(c)' in x)
change('07bf50',line,line+'\n    catherine_qa_stage_alpha_tag(c->x[20],x0,qa_stage_alpha_caller);')
change('083fb0','    x0 = (uint64_t)(0ull | x20);','    catherine_qa_stage_alpha_alloc(x19,x20);\n    x0 = (uint64_t)(0ull | x20);')
change('084650','    FN_ENTER(0x7000084650ull);','    FN_ENTER(0x7000084650ull);\n    const uint32_t qa_stage_alpha_start=catherine_qa_stage_alpha_first(c->x[3]);')
line=next(x for x in original['084650'].splitlines() if 'ea = x11 + 48;' in x)
change('084650',line,line+'\n    catherine_qa_stage_alpha_vertex_alpha(c,c->x[0],c->x[2],(uint32_t)x8-1,x11,VS32(4));')
change('084650','L_7000084710:;','L_7000084710:;\n    catherine_qa_stage_alpha_pack(c,c->x[0],c->x[2],c->x[1],qa_stage_alpha_start);')
for target in ['2de7e0','2de6b0']:
 line=next(x for x in original['084720'].splitlines() if 'f_7000'+target+'(c)' in x)
 change('084720',line,'    catherine_qa_stage_alpha_submit(c,c->x[22],x2,(uint32_t)c->x[20],0x7000'+target+'ull);\n'+line)
# Native hooks preserve all original AlphaQA trace calls. Tag after geometry.
change('054870','    catherine_qa_stage_alpha_begin(', '    catherine_qa_stage_alpha_begin(') if False else None
expected['054870']=expected['054870'].replace('    catherine_qa_stage_alpha_begin(', '    catherine_native_stage_alpha_begin(c,native_task_filter_caller,c->x[19],(uint32_t)x0,native_task_filter_ordinary);\n    catherine_qa_stage_alpha_begin(',1).replace('    catherine_qa_stage_alpha_end();','    catherine_qa_stage_alpha_end();\n    catherine_native_stage_alpha_end();',1)
expected['07bf50']=expected['07bf50'].replace('    FN_ENTER(0x700007bf50ull);','    FN_ENTER(0x700007bf50ull);\n    const uint64_t native_stage_alpha_caller=c->x[30];',1)
line=next(x for x in expected['07bf50'].splitlines() if 'f_7000084350(c)' in x)
expected['07bf50']=expected['07bf50'].replace(line,line+'\n    catherine_native_stage_alpha_tag(c->x[20],c->x[21],native_stage_alpha_caller);')
expected['083fb0']=expected['083fb0'].replace('    catherine_qa_stage_alpha_alloc(x19,x20);','    catherine_qa_stage_alpha_alloc(x19,x20);\n    catherine_native_stage_alpha_alloc(x19,x20);')
expected['084650']=expected['084650'].replace('    FN_ENTER(0x7000084650ull);','    FN_ENTER(0x7000084650ull);\n    uint64_t native_stage_alpha_vertex=0;',1)
line=next(x for x in expected['084650'].splitlines() if 'ea = x11 + 48;' in x)
expected['084650']=expected['084650'].replace(line,line+'\n    native_stage_alpha_vertex=x11;')
expected['084650']=expected['084650'].replace('ea = x11 + 0xcull; ST32(ea, (uint32_t)x9);','ea = x11 + 0xcull; ST32(ea, catherine_native_stage_alpha_bits(c,c->x[0],c->x[2],(uint32_t)x8-1,native_stage_alpha_vertex,(uint32_t)x9,VS32(4),VS32(5),0));')

expected['084650']=expected['084650'].replace('catherine_native_stage_alpha_bits(', 'catherine_native_stage_alpha_bits_qa(')
expected['083fb0']=expected['083fb0'].replace('    catherine_native_stage_alpha_alloc(x19,x20);','    catherine_native_load_icon_alloc(x19,x20);\n    catherine_native_stage_alpha_alloc(x19,x20);')
expected={n:native_bar_expected(finalize_expected(v))for n,v in expected.items()}
current={};callback_checks=[];selected_text={}
for uid,names in unit_names.items():
 p=effective(next(u for u in manifest['units'] if u['id']==uid));pin(p);s=p.read_text(encoding='utf-8');selected_text[uid]=s
 for n in names:
  actual=native_bar_expected(function(s,n))
  if a.candidate_functions_dir and n in ['054870','07bf50','083fb0','084650','084720']:
   assert normal(actual)==normal(function((a.candidate_functions_dir/('f_7000'+n+'.current.c')).read_text(),n)), 'Preview Source changed: '+n
   q=a.candidate_functions_dir/('f_7000'+n+'.candidate.c');pin(q);actual=function(q.read_text(encoding='utf-8'),n)
  assert normal(actual)==normal(expected[n]),'Actual QA hook/logical callback differs from reviewed source: '+n
  current[n]=actual;callback_checks.append(dict(function=n,unit=uid,actual_source=str(p.relative_to(ROOT)),sha256=hashlib.sha256(actual.encode()).hexdigest()))
native_header=(a.native_alpha_header or ROOT/'Source/native-motion/native_stage_alpha.h').resolve();pin(native_header)
native_bytes=native_header.read_bytes()
native_qa_header=(a.native_alpha_qa_header or ROOT/'Source/native-motion/qa_native_stage_alpha.h').resolve();pin(native_qa_header);native_qa_bytes=native_qa_header.read_bytes()
storage_verified=False
if not a.candidate_functions_dir:
 macro=r'^\s*#\s*define\s+CATHERINE_STAGE_ALPHA_QA_IMPLEMENTATION(?:\s+1)?\s*$'
 assert not re.findall(macro,selected_text[5],re.M),'Unit5 must only declare shared QA state'
 assert len(re.findall(macro,selected_text[6],re.M))==1,'Expected one unit6 C QA state implementation'
 assert all('qa_stage_alpha.h' in selected_text[u] for u in (5,6))
 deps=[u['id'] for u in manifest['units'] if any(str(d).replace('\\','/').endswith('/native-motion/qa_stage_alpha.h') for d in u.get('dependencies',[]))]
 assert sorted(deps)==[5,6],('Canonical AlphaQA dependencies must be units5/6 only',deps)
 native_macro=r'^\s*#\s*define\s+CATHERINE_NATIVE_STAGE_ALPHA_IMPLEMENTATION(?:\s+1)?\s*$'
 assert not re.findall(native_macro,selected_text[5],re.M)
 assert len(re.findall(native_macro,selected_text[6],re.M))==1, 'Expected one unit6 native alpha state'
 native_deps=[u['id'] for u in manifest['units'] if any(str(d).replace('\\','/').endswith('/native-motion/native_stage_alpha.h') for d in u.get('dependencies',[]))]
 assert sorted(native_deps)==[5,6],native_deps
 storage_verified=True
header=(a.header or ROOT/'Source/native-motion/qa_stage_alpha.h').resolve();pin(header);header_bytes=header.read_bytes();header_text=header_bytes.decode('utf-8-sig')
assert 'sizeof(CatherineStageAlphaSample)==304' in header_text and 'r.version=2;' in header_text
WIRE=struct.Struct('<13Q12IfI64sQII12sI4Q4I');assert WIRE.size==304
common='\n'.join(current[n] for n in ['084450','084350','2fa4b0','2de7e0','2de6b0']);parts=[]
for suffix,source in [('old',original),('new',current)]:
 for n,name in [('083fb0','alloc_'+suffix),('07bf50','alpha_'+suffix),('054870','update_'+suffix),('084650','pack_'+suffix),('084720','draw_'+suffix)]:
  s=source[n].replace('void f_7000'+n+'(Cpu *c)','void '+name+'(Cpu *c)',1)
  if n=='054870':s=s.replace('f_700007bf50(c)','alpha_'+suffix+'(c)')
  if n=='07bf50':s=s.replace('f_7000083fb0(c)','alloc_'+suffix+'(c)')
  if n=='084720':s=s.replace('f_7000084650(c)','pack_'+suffix+'(c)')
  parts.append(s)
harness_path=FIX/'native_stage_alpha_qa_harness.cpp';pin(harness_path);harness=harness_path.read_text(encoding='utf-8');assert harness.count('/* ACTUAL_CALLBACKS */')==1
code=harness.replace('/* ACTUAL_CALLBACKS */','void f_7000084560(Cpu*){abort();}\n'+common+'\n'+'\n'.join(parts))
storage=FIX/'native_stage_alpha_qa_storage.c';pin(storage)
clock_units=[u for u in manifest['units'] if str(u['source']).replace('\\','/').endswith('/timing-ticks.c')];assert len(clock_units)==1
clock=effective(clock_units[0]);pin(clock);(OUT/'publisher.c').write_bytes(clock.read_bytes())
cc=os.environ.get('CC') or (manifest['compiler'] if os.name=='nt' else 'clang');cxx=os.environ.get('CXX') or (cc if os.name=='nt' else 'clang++')
flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-fno-strict-aliasing','-D_CRT_SECURE_NO_WARNINGS','-I'+str(ROOT/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(ROOT/'Source/imports/base/guest-timing/include')]
env=os.environ.copy();env['CATHERINE_QA_NATIVE_STAGE_ALPHA']='0';env.pop('ALPHA_TRIPWIRE',None)
def run(cmd,D,log,environment=None,success=True):
 p=subprocess.run(cmd,cwd=D,env=environment or env,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(D/log).write_text(p.stdout,encoding='utf-8')
 assert (p.returncode==0)==success,(log,p.returncode,p.stdout[-3000:]);return p
run([cc,*flags,'-std=c11','-Dcatherine_high_refresh_active=harness_high','-Dcatherine_native_walk_sample=harness_native','-c',str(OUT/'publisher.c'),'-o',str(OUT/'publisher.obj')],OUT,'publisher.log')
def compile_case(name,text):
 D=OUT/name;D.mkdir(exist_ok=True);copy_bar_header(D);(D/'native_load_icon.h').write_bytes(ICON_HEADER.read_bytes());(D/'qa_native_stage_alpha.h').write_bytes(native_qa_bytes);(D/'native_stage_alpha.h').write_bytes(native_bytes);(D/'qa_stage_alpha.h').write_text(text,encoding='utf-8');(D/'storage.c').write_bytes(storage.read_bytes());(D/'fixture.cpp').write_text(compile_bridge(code),encoding='utf-8')
 run([cc,*flags,'-I'+str(D),'-std=c11','-c',str(D/'storage.c'),'-o',str(D/'storage.obj')],D,'storage.log')
 run([cxx,*flags,'-I'+str(D),'-std=c++20',str(D/'fixture.cpp'),str(D/'storage.obj'),str(OUT/'publisher.obj'),'-o',str(D/'fixture.exe')],D,'compile.log');return D
D=compile_case('positive',header_text);results=[]
for option in ['default','0','1']:
 e=env.copy();e.pop('CATHERINE_QA_STAGE_ALPHA',None)
 if option!='default':e['CATHERINE_QA_STAGE_ALPHA']=option
 results.append(json.loads(run([str(D/'fixture.exe')],D,'run-'+option+'.log',e).stdout))
assert results[0]==results[1]
for r in results:
 assert r['cases']==2182 and all(r[k]==0 for k in ['CPU','memory','ledger','packet64','descriptor88','index12','submitted64','QAoff_extra_read_mismatches'])
assert results[2]['trace_pairs']==2048 and results[2]['guard_controls']==21 and results[2]['tiny8_safe_checks']==18 and results[2]['source_alpha_edit_cases']==2
oracle=FIX/'native_stage_alpha_qa_oracle.py';pin(oracle);spec=importlib.util.spec_from_file_location('alpha_oracle',oracle);module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module);oracle_result=module.evaluate((D/'alpha-source-cases.bin').read_bytes())
mutations={
 'missing-producer-caller':('caller!=0x70002219c4ull||',''),
 'wrong-stage-mode-width':('LD8(stage+0x28)==0','LD32(stage+0x28)==0'),
 'missing-quad-caller':('caller!=0x700005490cull||',''),
 'missing-submitted-byte-check':('const unsigned mismatch=memcmp(bytes,t->bytes,64)!=0;','const unsigned mismatch=0;'),
 'QAoff-extra-read':('if(!catherine_stage_alpha_enabled())return UINT32_MAX;return LD32(cursor);','return LD32(cursor);'),
 'missing-linked-vertex-check':('LD64(link+0x18)!=t->source_vertices[k]','0'),
 'missing-raw-alpha-capture':('t->source_alpha_bits[ordinal]=alpha_bits;','t->source_alpha_bits[ordinal]=0;')}
negatives=[]
for name,(old,new) in mutations.items():
 assert header_text.count(old)==1,name;N=compile_case('rejected-'+name,header_text.replace(old,new));e=env.copy();e['CATHERINE_QA_STAGE_ALPHA']='0' if name=='QAoff-extra-read' else '1'
 p=run([str(N/'fixture.exe')],N,'run.log',e,False);r=dict(name=name,rejected=True,returncode=p.returncode)
 if name=='QAoff-extra-read':
  extra=json.loads(p.stdout);assert extra['QAoff_extra_read_mismatches'] and all(extra[k]==0 for k in ['CPU','memory','ledger','packet64','descriptor88','index12','submitted64']);r['result']=extra
 negatives.append(r)
fences=[]
for owner,old,offset in [('world','if(LD64(world)!=world_type)return 0; /* WORLD_TYPE_FENCE before+668 */',0x668),('stage','if(LD64(stage)!=world_type)return 0; /* STAGE_TYPE_FENCE before fields */',0x18),('task','if(LD64(task)!=LD64(0x7000ccb638ull)+0x10)return 0; /* TASK_TYPE_FENCE before+8 */',8)]:
 assert header_text.count(old)==1;N=compile_case('rejected-'+owner+'-type-fence',header_text.replace(old,'/* removed fence */'))
 for phase in ['begin','pack','submit']:
  e=env.copy();e.update(CATHERINE_QA_STAGE_ALPHA='1',ALPHA_TRIPWIRE='aba-'+owner+'-'+phase);p=run([str(N/'fixture.exe')],N,phase+'.log',e,False)
  diagnostic='TRIPWIRE '+owner+' +0x'+format(offset,'x')+' exceeds8-byte allocation';assert diagnostic in p.stdout
  fences.append(dict(owner=owner,phase=phase,rejected=True,actual_bounds_attempt=diagnostic))
report=dict(passed=True,preview=bool(a.candidate_functions_dir),installed_single_C_storage_verified=storage_verified,wire_size=WIRE.size,wire_version=2,default=results[0],QAoff=results[1],QAon=results[2],oracle=oracle_result,negative_controls=negatives,removed_fence_tripwires=fences,actual_callbacks=callback_checks,inputs=inputs,scope='Asset-free sequential actual CPU callbacks/Cpublisher/C QA storage/queue descriptor and submitted bytes. No game, saves, full scheduler, GPU, concurrency or native alpha correction.')
(OUT/'result.json').write_text(json.dumps(report,indent=2),encoding='utf-8');print(json.dumps(report))
