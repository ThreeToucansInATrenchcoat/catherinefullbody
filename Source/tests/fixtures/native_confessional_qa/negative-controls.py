"""Compile refusal mutants against the same actual-source portable fixture."""
from pathlib import Path
import argparse,json,subprocess,os
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);ap.add_argument('--output-root',type=Path,required=True);a=ap.parse_args();R=a.root.resolve();O=a.output_root.resolve();N=O/'negatives';N.mkdir(exist_ok=True)
M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++')
flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O)]
def compile(cmd):
 p=subprocess.run(list(map(str,cmd)),capture_output=True,text=True);assert p.returncode==0,p.stderr[-1500:]
compile([cxx,*flags,'-std=c++20','-c',O/'fixture.cpp','-o',N/'fixture.obj'])
header=(O/'qa_confessional.h').read_text();storage=(O/'storage.c').read_text();results=[]
cases=[('C-fence',' if(LD64(c)!=LD64(0x7000cca310ull)+16)return 0;','','CONF_TINY_TRIPWIRE'),('P-fence',' if(LD64(p)!=LD64(0x7000cca308ull)+16)return 0;','','CONF_TINY_TRIPWIRE'),('retire','void qa_cf_retire(uint64_t p){if(!qa_cf_enabled())return;','void qa_cf_retire(uint64_t p){return;if(!qa_cf_enabled())return;','qa_confessional_sequence==seq'),('alpha','r.alpha[i]=LD32(r.vertex[i]+0x34);','r.alpha[i]=LD32(r.vertex[i]+0x34)^1u;','expected_alpha'),('RNG','s->rng=rng;','s->rng=rng^1u;','r.rng==rng_outputs'),('QAoff-extra-read','void qa_cf_scope(uint64_t p,uint64_t c){if(!qa_cf_enabled())return;','void qa_cf_scope(uint64_t p,uint64_t c){(void)LD64(0x7000cca310ull);if(!qa_cf_enabled())return;','accesses-begin==reads'),('unknown-constant','void qa_cf_scope(uint64_t p,uint64_t c){if(!qa_cf_enabled())return;','void qa_cf_scope(uint64_t p,uint64_t c){(void)LD64(0x7000710004ull);if(!qa_cf_enabled())return;','unmapped 7000710004')]
for name,before,after,receipt in cases:
 assert header.count(before)==1;D=N/name;D.mkdir(exist_ok=True);(D/'qa_confessional.h').write_text(header.replace(before,after));(D/'storage.c').write_text(storage)
 compile([cc,*flags,'-std=c11','-c',D/'storage.c','-o',D/'storage.obj']);compile([cxx,*flags,N/'fixture.obj',D/'storage.obj',O/'publisher.obj','-o',D/'negative.exe'])
 env=os.environ.copy()
 for k in list(env):
  if k.startswith('CATHERINE_QA_'):env.pop(k)
 env['CATHERINE_QA_CONFESSIONAL']='0'if name.startswith('QAoff')else'1'
 p=subprocess.run([str(D/'negative.exe')],cwd=D,env=env,capture_output=True,text=True);(D/'result.log').write_text(p.stdout+p.stderr);assert p.returncode!=0 and receipt in p.stdout+p.stderr,(name,p.stdout,p.stderr);results.append({'name':name,'rejected':True,'receipt':receipt,'returncode':p.returncode})
(N/'result.json').write_text(json.dumps({'passed':True,'controls':results},indent=2));print(json.dumps({'passed':True,'compiled_controls':len(results)}))
