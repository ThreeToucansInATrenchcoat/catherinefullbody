"""Actual current-VFS gauge callbacks, real C storage and final SDK operands.

Default requires installed reviewed hooks. --preview accepts the frozen runtime
proposal against its exact current preimages. No private Build input is used.
"""
from pathlib import Path
import argparse,hashlib,json,os,re,shutil,subprocess,sys,time
sys.dont_write_bytecode=True
p=argparse.ArgumentParser();p.add_argument('--root',type=Path);p.add_argument('--preview',type=Path);p.add_argument('--output-root',type=Path);p.add_argument('--skip-negatives',action='store_true');p.add_argument('--disabled',action='store_true');a=p.parse_args()
ROOT=(a.root or next(q for q in Path(__file__).resolve().parents if(q/'Source/build-manifest.json').is_file())).resolve()
FX=Path(__file__).parent/'fixtures/native_gauge';OUT=(a.output_root or ROOT/'Build'/('native-gauge-test-'+str(time.time_ns()))).resolve();OUT.mkdir(parents=True,exist_ok=True)
M=json.loads((FX/'metadata.json').read_text());sha=lambda b:hashlib.sha256(b).hexdigest();norm=lambda s:sha(s.replace('\r\n','\n').strip().encode())
for n,h in M['fixtures'].items():assert sha((FX/n).read_bytes())==h,('Frozen gauge fixture drift',n)
sys.path.insert(0,str(ROOT/'Source/tests/fixtures'));import native_rotation_extract as e
cat=e.catalog(True);source_inputs={}
def fn(n):
 path,t=cat[n];source_inputs[path]=sha(path.read_bytes());at=t.index('void f_'+n+'(Cpu *c) {');i=t.index('{',at);depth=0
 for j in range(i,len(t)):
  depth+=(t[j]=='{')-(t[j]=='}')
  if not depth:return t[at:j+1]
 raise AssertionError(n)
def inverse(s):
 s=re.sub(r'^    catherine_native_gauge_(?:reset|begin|curve|prepare|needle_begin|capture_normal|capture_impulse|needle_commit|D_prepare)\([^\n]*\);\n','',s,flags=re.M)
 return s.replace(' catherine_native_gauge_clip(c); return;',' return;').replace('catherine_native_gauge_bits(c,x0,c->v[0])','c->v[0]').replace('catherine_native_gauge_rotation_bits(c,x0,c->v[0])','c->v[0]')
sys.path.insert(0,str(FX));from materialize_actual import validate_current_source
actual={};candidates={}
for n,pins in M['runtime'].items():
 current=fn(n)
 authored,candidate=validate_current_source(n,current,pins,(a.preview/'runtime'/(n+'.candidate.c')).read_text().strip() if a.preview else None)
 calls=lambda s:re.findall(r'\bf_[0-9a-f]+\(c\)',s)
 assert calls(authored)==calls(candidate)and authored.count('musttail')==candidate.count('musttail'),('Original call/tail drift',n)
 actual[n]=authored;candidates[n]=candidate
for n,h in M['helpers'].items():
 current=fn(n);assert norm(current)==h,('Current actual helper drift',n);actual[n]=current
publisher=next(e.effective(u)for u in e.manifest['units']if e.effective(u).name=='timing-ticks.c');publisher_bytes=publisher.read_bytes();assert norm(publisher_bytes.decode('utf-8-sig'))==M['publisher_normalized_sha256'],'Current timing publisher drift'
for q in FX.rglob('*'):
 if q.is_file():
  dest=OUT/q.relative_to(FX);dest.parent.mkdir(parents=True,exist_ok=True);shutil.copy2(q,dest)
for n,h in M['headers'].items():
 path=(a.preview/n)if a.preview else ROOT/'Source/native-motion'/n
 data=path.read_bytes();assert sha(data)==h,('Unreviewed production gauge header',n)
 for suite in [OUT,OUT/'phase5']:(suite/n).write_bytes(data)
 assert b'catherine_native_walk_sample'not in data,'Impure resampling is forbidden'
# Materialize Source-controlled current methods into both independently exercised
# suites. The baseline is an exact inverse view; actual candidates retain every
# reviewed hook and link the identical real C storage in all enabled schedules.
for suite in [OUT,OUT/'phase5']:
 (suite/'runtime').mkdir(exist_ok=True)
 for n,text in candidates.items():(suite/'runtime'/(n+'.c')).write_text(text+'\n',encoding='utf-8')
 for n,s in actual.items():
  target=suite/(n+'.c')
  if target.is_file():target.write_text(s+'\n',encoding='utf-8')
 template=(FX/'guest-math.cpp').read_text();proto=template[:template.index('void f_'+M['math_names'][0]+'(Cpu *c) {')]
 (suite/'guest-math.cpp').write_text(proto+'\n\n'+'\n\n'.join(actual[n]for n in M['math_names'])+'\n',encoding='utf-8')
 (suite/'publisher.c').write_bytes(publisher_bytes)
cc=e.manifest['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
(OUT/'portable-config.json').write_text(json.dumps({'root':str(ROOT),'cc':cc,'cxx':cxx,'disabled':a.disabled}))
def run(script,label):
 r=subprocess.run([sys.executable,str(OUT/script)],cwd=OUT,capture_output=True,text=True);(OUT/(label+'.log')).write_text(r.stdout+r.stderr,encoding='utf-8');assert r.returncode==0,(label,r.returncode,r.stdout[-2000:],r.stderr[-4000:]);return r.stdout
results={'four_six':run('build_full.py','four-six'),'five_D':run('phase5/build_full.py','five-D')}
for suite in[OUT,OUT/'phase5']:
 proof=json.loads((suite/'materialized-candidates.json').read_text())['all_six_actual_candidates']
 assert set(proof)==set(M['runtime'])
 for n,row in proof.items():assert row['exact'] and row['actual_compiled_body_exact'] and row['candidate_sha256']==M['runtime'][n]['candidate'] and row['compiled_roundtrip_sha256']==M['runtime'][n]['candidate'],('Actual candidate not compiled exactly',n)
if not a.skip_negatives and not a.disabled:
 results['base_mutants']=run('negative_full.py','negative-base');results['clip_mutants']=run('negative_clip.py','negative-clip');results['five_mutants']=run('phase5/negative_five.py','negative-five')
assert all(sha(q.read_bytes())==h for q,h in source_inputs.items()),'Source changed during test';assert publisher.read_bytes()==publisher_bytes
report={'passed':True,'preview':bool(a.preview),'disabled_real_core':a.disabled,'Source_writes':False,'current_source_methods':len(actual),'actual_math_methods':len(M['math_names']),'headers':M['headers'],'original_calls_and_tails_exact':True,'Source30_full_state_exact':True,'actual_SDK_A0_B0':True,'source_parameter_history_only':True,'negative_mutants':0 if a.skip_negatives or a.disabled else 19,'source_inputs':{str(q.relative_to(ROOT)):h for q,h in source_inputs.items()},'results':results}
(OUT/'result.json').write_text(json.dumps(report,indent=2),encoding='utf-8');print(json.dumps({'passed':True,'Source_writes':False,'current_methods':len(actual),'mutants':report['negative_mutants'],'result':str(OUT/'result.json')}))
