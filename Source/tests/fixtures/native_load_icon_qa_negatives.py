from pathlib import Path
import subprocess,os,json,shutil
P=Path(__file__).resolve().parent;D=P/'fixture';R=Path(os.environ['LOAD_ICON_TEST_ROOT']);M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');H=(P/'qa_load_icon.candidate.h').read_text()
flags=['-std=c11','-O2','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(D)]
env=os.environ.copy();env.update(CATHERINE_QA_LOAD_ICON='1',CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_LOAD_ICON='0');results=[]
def run(exe,label,environment=env):
 p=subprocess.run([str(exe)],cwd=D,env=environment,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(D/(label+'.log')).write_text(p.stdout);return p
for who in['handle','job','payload']:
 e=env.copy();e['LOAD_ICON_TINY']=who;p=run(D/'fixture.exe','tiny-'+who,e);assert p.returncode==0;pins=['world','stage','task'];results.append(dict(name='tiny8-'+who,safe=True))
mutants={
 'raw-alpha':('t->source_alpha_bits[ordinal]=alpha_bits;','t->source_alpha_bits[ordinal]=0;'),
 'source-fromint':('s.fromint_bits=fromint_bits;','s.fromint_bits=fromint_bits^1;'),
 'source-theta':('else catherine_load_icon_context.theta_bits=bits;','else catherine_load_icon_context.theta_bits=bits^1;'),
 'solid-lr-on-textured-path':('0x700008488cull','0x70000849d4ull'),
 'UV-not-copied':('memcpy(t->bytes+24*k+8*j,&v,8);','if(j!=2)memcpy(t->bytes+24*k+8*j,&v,8);'),
 'missing-producer-record':('catherine_load_icon_record(c,&t,0,0,0,0,0,0);',''),
}
for name,(old,new)in mutants.items():
 assert H.count(old)>=1;d=P/('rejected-'+name);d.mkdir(exist_ok=True);(D/'qa_load_icon.candidate.h').write_text(H.replace(old,new));cmd=[cc,*flags,'-c',str(D/'storage.c'),'-o',str(d/'storage.obj')];c=subprocess.run(cmd,capture_output=True,text=True);assert c.returncode==0,c.stderr
 c=subprocess.run([cxx,'-fms-extensions','-Wno-microsoft-goto','-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D),str(D/'fixture.cpp'),str(d/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(d/'fixture.exe')],capture_output=True,text=True);assert c.returncode==0,c.stderr[-2000:]
 p=run(d/'fixture.exe','mutant-'+name);assert p.returncode==0,p.stdout
 shutil.copyfile(D/'records.bin',D/'records-1.bin');check=subprocess.run([__import__('sys').executable,str(P/'check_wire.py')],capture_output=True,text=True);(d/'oracle.log').write_text(check.stdout+check.stderr);assert check.returncode!=0,'mutant accepted '+name;results.append(dict(name=name,rejected_by_actual_source_metadata_oracle=True))
fences=[('handle','if(LD64(handle)!=LD64(0x7000cc9058ull)+0x10)return; /* HANDLE_TYPE */','', 'world +0x8'),('job','if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+0x10)return; /* JOB_TYPE */','if(!job)return;', 'stage +0x150'),('payload','if(LD64(payload)!=0x70009f53c0ull)return; /* PAYLOAD_TYPE */','', 'task +0x8')]
for who,old,new,diagnostic in fences:
 assert H.count(old)>=1;d=P/('rejected-fence-'+who);d.mkdir(exist_ok=True);(D/'qa_load_icon.candidate.h').write_text(H.replace(old,new));c=subprocess.run([cc,*flags,'-c',str(D/'storage.c'),'-o',str(d/'storage.obj')],capture_output=True,text=True);assert c.returncode==0,c.stderr
 c=subprocess.run([cxx,'-fms-extensions','-Wno-microsoft-goto','-std=c++20','-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D),str(D/'fixture.cpp'),str(d/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(d/'fixture.exe')],capture_output=True,text=True);assert c.returncode==0,c.stderr[-2000:]
 e=env.copy();e['LOAD_ICON_TINY']=who;p=run(d/'fixture.exe','fence-'+who,e);assert p.returncode!=0 and 'TRIPWIRE '+diagnostic in p.stdout,(who,p.stdout);results.append(dict(name='removed-'+who+'-fence',rejected=True,actual_bounds_attempt=diagnostic))
(D/'qa_load_icon.candidate.h').write_text(H)
# Restore positive artifact after destructive negative data generation.
p=run(D/'fixture.exe','restored-positive');assert p.returncode==0;shutil.copyfile(D/'records.bin',D/'records-1.bin')
check=subprocess.run([__import__('sys').executable,str(P/'check_wire.py')],capture_output=True,text=True);assert check.returncode==0,check.stderr
(P/'negative-result.json').write_text(json.dumps(dict(passed=True,controls=results),indent=2));print(json.dumps(results))
