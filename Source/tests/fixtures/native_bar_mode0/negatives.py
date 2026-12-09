"""Actual callback/core discriminators; all output folders are Build-only."""
from pathlib import Path
import json,subprocess,os,re,hashlib
import sys
P=Path(sys.argv[1]).resolve();R=Path(sys.argv[2]).resolve();F=P/'fixture';M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');header=(F/'native_bar_mode0.h').read_text();storage=(F/'storage.c').read_text();fixture=(F/'fixture.cpp').read_text()
flags=['-O2','-ffp-contract=off','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(F)]
mutations={
'bypass-native':('return catherine_native_bar_math(c,t,ordinal,raw,original);','return original;'),
'wrong-batch-fence':('batch!=catherine_native_bar.last_batch||',''),
'missing-native-alloc':(' catherine_native_bar.last_batch=batch;catherine_native_bar.last_quad=quad;',' return; catherine_native_bar.last_batch=batch;catherine_native_bar.last_quad=quad;'),
'factor-fence':('||factor!=0x3f800000u',''),
'handle-type-fence':('||LD64(handle)!=LD64(0x7000cc9058ull)+16',''),
'job-type-fence':('||LD64(job)!=LD64(0x7000cc9fe8ull)+16',''),
'root-type-fence':('||LD64(root)!=LD64(0x7000cc9058ull)+16',''),
'source-word-tag-fence':('if(memcmp(words,expected[role],16))return;',''),
'wrong-role':('unsigned role=catherine_native_bar.called-1;', 'unsigned role=(catherine_native_bar.called-1)^1u;'),
'wrong-rate':('0x41700000u:0xc0a00000u','0x41600000u:0xc0a00000u'),
'fixed-corner-zero':('if(!variable||!t->c.progress)','if(!t->c.progress)'),
'retire-noop':('void catherine_native_bar_retire(void){catherine_native_bar_clear();}','void catherine_native_bar_retire(void){}'),
'enable-rearm':('old->enable==enable&&',''),
'gap-rearm':('catherine_native_bar.interval.armed=0;\n  catherine_native_bar.frame=frame',';\n  catherine_native_bar.frame=frame'),
'clamp':('else if((uint32_t)VS32(0)>0x43190000u)c->v[0]=0x43190000u;',''),
'full-source-alpha-fence':('if(LD32(t->vertices[k]+0x34)!=expected){_mm_setcsr(host);return catherine_native_bar_reject(t,original);}','(void)expected;'),
'reuse-invalidation':('for(unsigned i=0;i<32;i++)if(catherine_native_bar.tags[i].quad==quad){memset(&catherine_native_bar.tags[i],0,sizeof catherine_native_bar.tags[i]);--catherine_native_bar.count;}',''),
}
def execute(name,h,body=fixture):
 d=P/'mutants'/name;d.mkdir(parents=True,exist_ok=True);(d/'native_bar_mode0.h').write_text(h);(d/'storage.c').write_text(storage);(d/'fixture.cpp').write_text(body)
 def cmd(args,log):
  r=subprocess.run(args,cwd=d,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(d/log).write_text(r.stdout);assert r.returncode==0,(name,log,r.stdout[-2000:])
 cmd([cc,*flags,'-std=c11','-c',str(d/'storage.c'),'-o',str(d/'storage.obj')],'storage.log')
 cmd([cxx,*flags,'-std=c++20',str(d/'fixture.cpp'),str(d/'storage.obj'),str(F/'publisher.obj'),'-o',str(d/'fixture.exe')],'compile.log')
 r=subprocess.run([str(d/'fixture.exe')],cwd=d,env=os.environ|{'CATHERINE_QA_BAR_MSGWINDOW':'0','CATHERINE_QA_STAGE_ALPHA':'0','CATHERINE_QA_NATIVE_STAGE_ALPHA':'0','CATHERINE_QA_LOAD_ICON':'0'},text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT);(d/'run.log').write_text(r.stdout)
 assert r.returncode!=0,(name,'mutant unexpectedly passed')
 return dict(name=name,rejected=True,returncode=r.returncode,diagnostic=r.stdout[-500:],header_sha256=hashlib.sha256(h.encode()).hexdigest())
results=[]
for name,(a,b)in mutations.items():
 assert header.count(a)==1,(name,header.count(a));results.append(execute(name,header.replace(a,b)))
a='LD32(batch+0xb0)!=UINT32_MAX||';assert header.count(a)==2;results.append(execute('unproven-consumer-widened',header.replace(a,'')))
# A prohibited logical counter edit in the actual new Source callback must fail
# the entire-memory/CPU test, even though a guard may then refuse native output.
needle='void bar_06c460_new(Cpu *c) {';at=fixture.index(needle);end=fixture.index('\nvoid ',at+len(needle));body=fixture[at:end];old='ST32(ea, (uint32_t)x19)';assert body.count(old)==1
bad=fixture[:at]+body.replace(old,'ST32(ea, (uint32_t)x19+1u)')+fixture[end:];results.append(execute('source-counter-mutated',header,bad))
# All old allocation hooks must remain present, independently of current native
# eligibility. The real disabled nativeAlpha/NativeIcon cores remain linked.
calls=lambda s:re.findall(r'(?:f_7000[0-9a-f]+|catherine_[A-Za-z0-9_]+)\(',s)
old=(P/'083fb0.original.c').read_text();new=(P/'083fb0.candidate.c').read_text()
for name in('catherine_native_stage_alpha_alloc','catherine_native_load_icon_alloc','catherine_qa_load_icon_alloc','catherine_qa_bar_alloc'):
 bad='\n'.join(line for line in new.splitlines()if name+'('not in line)
 assert calls(old)!=[x for x in calls(bad)if not x.startswith('catherine_native_bar_')];results.append(dict(name='removed-original-'+name,rejected=True,method='exact original-call subsequence'))
result=dict(passed=True,controls=len(results),results=results,Source_writes=False,game_launches=0);(P/'negative-result.json').write_text(json.dumps(result,indent=2)+'\n');print(json.dumps(result,indent=2))
