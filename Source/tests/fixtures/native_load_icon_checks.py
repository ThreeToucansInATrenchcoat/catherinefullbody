from pathlib import Path
import json,subprocess,os,shutil,sys
P=Path(__file__).resolve().parent;D=P/'fixture';R=Path(os.environ['ICON_TEST_ROOT']);cc=json.loads((R/'Source/build-manifest.json').read_text())['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');H=(P/'native_load_icon.candidate.h').read_text();results=[]
env=os.environ.copy();env.update(CATHERINE_QA_LOAD_ICON='0',CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0',ICON_NATIVE='1',CATHERINE_QA_NATIVE_LOAD_ICON='0')
def run(exe,label,e):
 p=subprocess.run([str(exe)],cwd=D,env=e,capture_output=True,text=True);(P/(label+'.log')).write_text(p.stdout+p.stderr);return p
e=env.copy();e['ICON_CONTROLS']='1';p=run(D/'fixture.exe','controls',e);assert p.returncode==0,(p.stdout,p.stderr);controls=json.loads(p.stdout);results.append(controls)
for who in['handle','job','payload']:
 e=env.copy();e['ICON_TINY']=who;p=run(D/'fixture.exe','tiny-'+who,e);assert p.returncode==0;results.append(dict(test='tiny8-'+who,passed=True))
e=env.copy();e['ICON_FOURTH_EDIT']='1';p=run(D/'fixture.exe','fourth-source-alpha-edit',e);assert p.returncode==0,(p.stdout,p.stderr)
import struct
rows=list(struct.iter_unpack('<14I',(D/'icon-trace.bin').read_bytes()));assert len(rows)==70400 and all(not r[8]and not r[9]and r[6]==r[7]for r in rows);results.append(dict(test='fourth-corner-edit',wholequad_fallback=True,actual_callback_rows=len(rows)))
for qa in['0','1']:
 e=env.copy();e.update(ICON_NATIVE='0',CATHERINE_QA_LOAD_ICON=qa);p=run(D/'fixture.exe','nativeoff-qa'+qa,e);assert p.returncode==0,(p.stdout,p.stderr);r=json.loads(p.stdout);assert r['cases']==70400 and not any(r[k]for k in['CPU','guest_memory','ledger','QAoff_added_read_mismatches']);results.append(dict(native=False,QA=qa,result=r))
flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D)]
def mutant(name,old,new,control=True,tiny=None,diagnostic=None,oracle=False):
 assert H.count(old)==1,(name,H.count(old));d=P/('rejected-'+name);d.mkdir(exist_ok=True);(D/'native_load_icon.h').write_text(H.replace(old,new));p=subprocess.run([cc,*flags,'-std=c11','-c',str(D/'storage.c'),'-o',str(d/'storage.obj')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-2000:]
 p=subprocess.run([cxx,*flags,'-fms-extensions','-Wno-microsoft-goto','-std=c++20',str(D/'fixture.cpp'),str(d/'storage.obj'),str(D/'decision.obj'),str(D/'publisher.obj'),'-o',str(d/'fixture.exe')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-1500:]
 e=env.copy()
 if control:e['ICON_CONTROLS']='1'
 if tiny:e['ICON_TINY']=tiny
 p=run(d/'fixture.exe','mutant-'+name,e)
 if oracle and p.returncode==0:
  shutil.copyfile(D/'icon-trace.bin',d/'icon-trace.bin');p=subprocess.run([sys.executable,str(P/'native_load_icon_oracle.py'),'--trace',str(d/'icon-trace.bin')],capture_output=True,text=True);(d/'oracle.log').write_text(p.stdout+p.stderr)
 assert p.returncode!=0,(name,p.stdout,p.stderr)
 if diagnostic:assert diagnostic in p.stderr,(name,p.stderr)
 results.append(dict(test=name,rejected=True,diagnostic=diagnostic))
mutant('raw-alpha-fence','if(LD32(t->vertices[k]+0x34)!=raw){if(d)d->reason=14;return original;}','')
line=next(x for x in H.splitlines()if'ORIGINAL_PACKED_ALPHA_FENCE'in x);mutant('packed-alpha-fence',line,'')
mutant('positive-only-zero-dt','(frame>>32)&&dt<=0x3dcccccdu','(frame>>32)&&dt&&dt<=0x3dcccccdu')
mutant('age0-widening','||!catherine_native_load_icon.c.stored||','||')
mutant('Cpu-leak','const unsigned host=_mm_getcsr();Cpu scratch=*cpu;','const unsigned host=_mm_getcsr();((Cpu*)cpu)->fpsr^=1;Cpu scratch=*cpu;')
# Each exit must restore host flags; target the common successful exit specifically.
mutant('MXCSR-leak','d->applied=1;d->reason=0;}_mm_setcsr(host);return result;','d->applied=1;d->reason=0;}return result;')
mutant('Source-vertex-write','return catherine_native_load_icon_math(c,&t->c','ST32(vertex+0x34,0);return catherine_native_load_icon_math(c,&t->c',False)
mutant('wrong-native-phase','catherine_native_load_icon_curve(c,s->used,progress)','catherine_native_load_icon_curve(c,s->used+1u,progress)',False,oracle=True)
for who,old,new,diag in[
 ('handle','if(!handle||!payload||LD64(handle)!=LD64(0x7000cc9058ull)+0x10)return; /* HANDLE_TYPE */','if(!handle||!payload)return;','world +0x8'),
 ('job','if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+0x10)return; /* JOB_TYPE */','if(!job)return;','stage +0x150'),
 ('payload','if(LD64(payload)!=0x70009f53c0ull)return; /* PAYLOAD_TYPE */','','task +0x8')]:mutant('removed-'+who+'-fence',old,new,False,who,'TRIPWIRE '+diag)
(D/'native_load_icon.h').write_text(H)
(P/'checks-result.json').write_text(json.dumps(dict(passed=True,controls=results,flags='Actual implementation enabled/disabled × actual LQAoff/on; nativeoff0extraGuestReads'),indent=2));print(json.dumps(dict(passed=True,controls=len(results))))
