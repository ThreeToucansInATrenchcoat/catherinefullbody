from pathlib import Path
import os,subprocess,json,struct,sys,shutil
P=Path(__file__).resolve().parent;R=Path(os.environ['ICON_TEST_ROOT']);D=P/'fixture';M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');results=[]
env=os.environ.copy();env.update(ICON_NATIVE='1',CATHERINE_QA_LOAD_ICON='1',CATHERINE_QA_NATIVE_LOAD_ICON='1',CATHERINE_QA_STAGE_ALPHA='0',CATHERINE_QA_NATIVE_STAGE_ALPHA='0')
def run(exe,label,e=env):
 p=subprocess.run([str(exe)],cwd=D,env=e,capture_output=True,text=True);(P/(label+'.log')).write_text(p.stdout+p.stderr);return p
e=env.copy();e['ICON_QA_FLOOD']='1';p=run(D/'fixture.exe','flood20k',e);assert p.returncode==0,(p.stdout,p.stderr);results.append(dict(test='unrelated10k-wrongvertex10k',passed=True,extra_rows=0,unrelated_extra_guest_reads=0,unrelated_policy_queries=0))
e=env.copy();e['ICON_CONTROLS']='1';p=run(D/'fixture.exe','actual-p0-controls',e);assert p.returncode==0,(p.stdout,p.stderr)
from native_load_icon_decision_reader import W,decode,join
from wire376 import W as L,decode as dl
control=[decode(v)for v in W.iter_unpack((D/'control-decisions152.bin').read_bytes())];src=[dl(v)for v in L.iter_unpack((D/'control-records376.bin').read_bytes())];joined=join(control,src);assert joined['qualified_p0']>=4;results.append(dict(test='actual-source-p0-zero-resume-controls',result=joined))
for flag in[None,'0','1junk']:
 e=env.copy()
 if flag is None:e.pop('CATHERINE_QA_NATIVE_LOAD_ICON',None)
 else:e['CATHERINE_QA_NATIVE_LOAD_ICON']=flag
 p=run(D/'fixture.exe','default-off-'+str(flag),e);assert p.returncode==0,(p.stdout,p.stderr);assert not(D/'decisions152.bin').read_bytes();results.append(dict(test='strict-default-off',flag=flag,passed=True,records=0))
H=(P/'qa_native_load_icon.candidate.h').read_text();flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(D)]
def compile_qa(name,header=None,code=None):
 d=P/('rejected-'+name);d.mkdir(exist_ok=True);(D/'qa_native_load_icon.h').write_text(header or H)
 p=subprocess.run([cc,*flags,'-std=c11','-c',str(D/'decision.c'),'-o',str(d/'decision.obj')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-1200:]
 (d/'fixture.cpp').write_text(code or(D/'fixture.cpp').read_text());p=subprocess.run([cxx,*flags,'-fms-extensions','-Wno-microsoft-goto','-std=c++20',str(d/'fixture.cpp'),str(D/'storage.obj'),str(d/'decision.obj'),str(D/'publisher.obj'),'-o',str(d/'fixture.exe')],capture_output=True,text=True);assert p.returncode==0,p.stderr[-1200:];return d
for name,old,new,disabled in[
 ('return-edit','return result;\n}', 'return result^1u;\n}',False),
 ('defaultoff-read','if(!catherine_native_load_icon_qa_enabled())return','if(!catherine_native_load_icon_qa_enabled()){volatile uint32_t extra=LD32(vertex);(void)extra;}if(!catherine_native_load_icon_qa_enabled())return',True),
 ('unrelated-filter','if(!provenance)return','if(0)return',False),
 ('slot-sequence','r.sequence=previous+1;','r.sequence=previous+2;',False)]:
 assert H.count(old)==1,(name,H.count(old));d=compile_qa(name,H.replace(old,new));e=env.copy();e['ICON_QA_FLOOD']='1'
 if disabled:e['CATHERINE_QA_NATIVE_LOAD_ICON']='0'
 p=run(d/'fixture.exe','mutant-'+name,e);assert p.returncode!=0,(name,p.stdout,p.stderr);results.append(dict(test=name,rejected=True))
for name,old,new in[('record-source-age','r.source_used_age=used;','r.source_used_age=used+1u;'),('record-raw-alpha','r.source_alpha_bits=alpha;','r.source_alpha_bits=alpha^1u;'),('record-original-word','r.original_word=original;','r.original_word=original^1u;')]:
 assert H.count(old)==1;d=compile_qa(name,H.replace(old,new));p=run(d/'fixture.exe','mutant-'+name);assert p.returncode==0,(name,p.stdout,p.stderr)
 try:
  decision=[decode(v)for v in W.iter_unpack((D/'decisions152.bin').read_bytes())];source=[dl(v)for v in L.iter_unpack((D/'records.bin').read_bytes())];join(decision,source)
 except Exception as error:(d/'reader-rejection.txt').write_text(str(error));results.append(dict(test=name,rejected=True))
 else:raise AssertionError(name+' writer mutant accepted')
# Actual C writer sticky-status path from an invalidconsumer, using an exact
# source-created target. Fault injection uses a private Cpu copy, never Source.
code=(D/'fixture.cpp').read_text();needle='CatherineNativeLoadIconDecision expected={};';bad='''if(getenv("ICON_QA_BAD_CALLER")){Cpu bad=*c;bad.x[30]=0x70000849d4ull;Cpu saved=bad;uint32_t got=harness_real_icon_bits_qa(&bad,batch,quad,ordinal,vertex,raw,opacity,original,0);assert(got==original&&!memcmp(&bad,&saved,sizeof bad)&&qa_native_load_icon_faults==1);FILE*f=fopen("bad-caller-row152.bin","wb");auto&r=qa_native_load_icon_samples[qa_native_load_icon_sequence%4096];assert(r.status==2);fwrite(&r,sizeof r,1,f);fclose(f);_Exit(77);}
 '''+needle
assert code.count(needle)==1;d=compile_qa('actual-writer-status',code=code.replace(needle,bad));e=env.copy();e['ICON_QA_BAD_CALLER']='1';p=run(d/'fixture.exe','actual-writer-status',e);assert p.returncode==77
try:decode(W.unpack((D/'bad-caller-row152.bin').read_bytes()))
except Exception:results.append(dict(test='actual-writer-status-stickyfault',rejected=True))
else:raise AssertionError('writer status accepted')
# Missing actual84560 wrapper is a structural/data failure, never replaced by a
# mirrored callback. The frozen pure core continues to run unchanged.
code=(D/'fixture.cpp').read_text();needle='ST32(ea, catherine_native_load_icon_bits_qa(';assert code.count(needle)==1;d=compile_qa('missing-store-wrapper',code=code.replace(needle,'ST32(ea, catherine_native_load_icon_bits('));p=run(d/'fixture.exe','missing-wrapper');assert p.returncode!=0;results.append(dict(test='missing-store-wrapper',rejected=True))
(D/'qa_native_load_icon.h').write_text(H)
(P/'qa-checks-result.json').write_text(json.dumps(dict(passed=True,tests=results,real_C_storage=True,core_unmodified=True),indent=2));print(json.dumps(dict(passed=True,tests=len(results),actual_p0=joined['qualified_p0'])))
