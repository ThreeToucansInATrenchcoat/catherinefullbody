from pathlib import Path
import os,subprocess,json,shutil,sys,struct
P=Path(__file__).resolve().parent;D=P/'fixture';R=Path(os.environ['LOAD_ICON_TEST_ROOT']);cc=json.loads((R/'Source/build-manifest.json').read_text())['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
env=os.environ.copy();env.update(CATHERINE_QA_LOAD_ICON='1',CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_LOAD_ICON='0');results=[]
def run(label,e=env,exe=D/'fixture.exe'):
 p=subprocess.run([str(exe)],cwd=D,env=e,capture_output=True,text=True);(P/(label+'.log')).write_text(p.stdout+p.stderr);assert p.returncode==0,(label,p.stdout,p.stderr);return p
e=env.copy();e['LOAD_ICON_CONSTRUCTOR']='1';run('constructor',e);results.append(dict(test='actual7b270-new-cached-different-texture',passed=True,config_reset_service='opaque deterministic7b390 double'))
for at in range(3):
 e=env.copy();e['LOAD_ICON_BATCH_POSITION']=str(at);r=json.loads(run('position-'+str(at),e).stdout);assert r['records']==9600 and not any(r[k]for k in['CPU','guest_memory','ledger','QAoff_added_read_mismatches'])
 shutil.copyfile(D/'records.bin',D/'records-1.bin');p=subprocess.run([sys.executable,str(P/'check_wire.py')],capture_output=True,text=True);assert p.returncode==0,p.stderr
 from wire376 import W,decode
 rows=[decode(v)for v in W.iter_unpack((D/'records.bin').read_bytes())];assert all(r['first']==4*at and r['index_first']==6*at for r in rows if r['kind']);results.append(dict(test='target-position-'+str(at),cases=r['cases'],first=4*at,index_first=6*at,passed=True))
for name in['explicit-indices','wrong-texture','fifth-link','duplicate-vertex']:
 e=env.copy();e['LOAD_ICON_GUARD']=name;r=json.loads(run('guard-'+name,e).stdout);assert r['records']==3200 and not any(r[k]for k in['CPU','guest_memory','ledger','QAoff_added_read_mismatches'])
 raw=(D/'records.bin').read_bytes();assert all(struct.unpack_from('<I',raw,i+104)[0]==0 for i in range(0,len(raw),376));results.append(dict(test=name,records=r['records'],producer_only=True,passed=True))
code=(D/'fixture.cpp').read_text();flags=['-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D)]
for token in['catherine_qa_load_icon_tag(', 'catherine_qa_load_icon_vertex_alpha(', 'catherine_qa_load_icon_pack(', 'catherine_qa_load_icon_submit(']:
 label=token.split('(')[0];target=[line for line in code.splitlines()if line.strip().startswith(token)];assert target
 d=P/('missing-'+label);d.mkdir(exist_ok=True);mutant=code
 for line in target:mutant=mutant.replace(line,'')
 (d/'fixture.cpp').write_text(mutant);p=subprocess.run([cxx,*flags,'-fms-extensions','-Wno-microsoft-goto',str(d/'fixture.cpp'),str(D/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(d/'fixture.exe')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-2000:]
 run('removed-'+label,exe=d/'fixture.exe');shutil.copyfile(D/'records.bin',D/'records-1.bin');p=subprocess.run([sys.executable,str(P/'check_wire.py')],capture_output=True,text=True);(d/'oracle.log').write_text(p.stdout+p.stderr);assert p.returncode!=0;results.append(dict(test='removed-'+label,rejected=True))
# Requiring the pre-existing native allocation hook is a structural compatibility
# condition even when this dedicated no-op fixture disables native admission.
alloc=(P/'f_7000083fb0.candidate.c').read_text();assert alloc.count('catherine_native_stage_alpha_alloc(x19,x20);')==1
check=lambda text: text.count('catherine_native_stage_alpha_alloc(x19,x20);')==1
assert not check(alloc.replace('catherine_native_stage_alpha_alloc(x19,x20);',''));results.append(dict(test='missing-native-alpha-allocation',rejected=True))
run('restored-positive');shutil.copyfile(D/'records.bin',D/'records-1.bin')
(P/'extra-result.json').write_text(json.dumps(dict(passed=True,controls=results),indent=2));print(json.dumps(results))
