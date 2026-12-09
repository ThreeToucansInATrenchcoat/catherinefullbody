from pathlib import Path
import subprocess,json,hashlib
import argparse,os
ap=argparse.ArgumentParser();ap.add_argument('--root',type=Path,required=True);a=ap.parse_args();O=Path(__file__).parent;R=a.root.resolve();M=json.loads((R/'Source/build-manifest.json').read_text());cc=M['compiler']if os.name=='nt'else os.environ.get('CC','clang');cxx=cc if os.name=='nt'else os.environ.get('CXX','clang++');F=O/'actual-source'
flags=['-O2','-ffp-contract=off','-fno-strict-aliasing','-march=x86-64-v3','-I'+str(R/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(R/'Source/imports/base/guest-timing/include'),'-I'+str(O),'-I'+str(F)]
h=(O/'qa_confessional_post.h').read_text();st=(O/'post-storage.c').read_text();out=O/'negative-runs';out.mkdir(exist_ok=True)
changes={
 'off_guest_read':('if(!qa_cf_post_enabled())return 0;','if(!qa_cf_post_enabled()){(void)LD32(0x7000cc9f98ull);return 0;}'),
 'off_clock_query':('if(!qa_cf_post_enabled())return 0;','if(!qa_cf_post_enabled()){(void)catherine_announcement_frame_clock();return 0;}'),
 'false_post_alpha':('out.post_alpha[k]=LD32(r->vertex[k]+0x34);','out.post_alpha[k]=r->alpha[k];'),
 'source_generation_removed':('r->generation!=qa_cf.generation||',''),
 'app_fence_removed':('out.app&&av&&out.app_vtable==av+0x10','out.app&&av'),
 'batch_fence_removed':('bv&&LD64(batch)==bv+0x10','bv'),
 'false_wire_frame':('out.frame=frame;','out.frame=frame^1;'),
}
results=[]
for name,(a,b) in changes.items():
 assert h.count(a)==1,(name,h.count(a));d=out/name;d.mkdir(exist_ok=True);mh=d/'qa_confessional_post.h';mh.write_text(h.replace(a,b));ms=d/'storage.c';ms.write_text(st.replace('#include "qa_confessional_post.h"','#include "'+mh.as_posix()+'"'))
 for i,cmd in enumerate([[cc,*flags,'-std=c11','-c',str(ms),'-o',str(d/'storage.obj')],[cxx,*flags,'-std=c++20',str(O/'post-fixture.cpp'),str(d/'storage.obj'),str(O/'publisher.obj'),'-o',str(d/'test.exe')]]):
  p=subprocess.run(cmd,capture_output=True,text=True);(d/f'compile-{i}.log').write_text(p.stdout+p.stderr);assert p.returncode==0,p.stderr[-1000:]
 p=subprocess.run([str(d/'test.exe'),'1'],cwd=d,capture_output=True,text=True);(d/'run.log').write_text(p.stdout+p.stderr);assert p.returncode!=0,name
 results.append({'mutation':name,'rejected':True,'returncode':p.returncode,'diagnostic':(p.stderr+p.stdout)[-350:]})
(O/'negative-result.json').write_text(json.dumps({'passed':True,'controls':results},indent=2));print(json.dumps({'passed':True,'controls':len(results)}))
