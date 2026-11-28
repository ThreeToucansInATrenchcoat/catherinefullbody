"""Compare the actual attachment routine with eager and deferred map lookup."""
from pathlib import Path
import json, subprocess

root=Path(__file__).resolve().parents[2]
header=root/'Source/imports/graphics/src/nvn/character_pose_coherence.h'
source=header.read_text(encoding='utf-8')
start=source.index('class CharacterPoseCoherence {')
end=source.index('\n};',start)+3
body=source[start:end]
classes=[]
for name,value in (('ReferenceHead','false'),('CandidateHead','true')):
    variant=body.replace('class CharacterPoseCoherence {',f'class {name} {{\npublic:',1)
    variant=variant.replace("return value && value[0] == '1';",'return '+value+';')
    classes.append(variant)
test=r'''
#include "character_pose_coherence.h"
#include <cstdlib>
#include <cstdio>
namespace catherine::visual {
CLASSES
}
using namespace catherine::visual;
static void identity(float* m,float x=0,float y=0,float z=0){for(unsigned k=0;k<16;++k)m[k]=0;m[0]=m[5]=m[10]=m[15]=1;m[3]=x;m[7]=y;m[11]=z;}
template<class C> void seed(C& c,unsigned scene){
    c.active=true;
    for(unsigned n=0;n<8;++n){
        auto actor=std::make_unique<typename C::Actor>();
        actor->id=n+1;actor->frame=100+(n+scene)%3;actor->head_valid=(scene+n)%7!=0;actor->ambiguous=(scene+n)%13==0;
        const float x=float(n*73)-190,y=float(n%3*50),z=float(n%2*90);
        for(unsigned k=0;k<103;++k){identity(actor->raw.data()+k*16,x,y,z);identity(actor->rendered.data()+k*16,x+.2f,y+.1f,z);}
        identity(actor->head_inverse.data(),-x,-y,-z);identity(actor->head_delta.data(),.2f,.1f,0);
        c.actors.push_back(std::move(actor));
    }
    for(unsigned n=1;n<17;++n){auto& a=c.attachments[n];identity(a.local.data(),float(n%3)*.1f);a.frame=scene%2?90:1;a.stable=n%2;a.samples=n%5;}
}
template<class A,class B> void compare(const A& a,const B& b){
    if(a.head_models!=b.head_models||a.ambiguous_head_models!=b.ambiguous_head_models||a.near_head_stale!=b.near_head_stale||a.last_attachment_pruned!=b.last_attachment_pruned||a.scratch_frame!=b.scratch_frame||a.scratch_used!=b.scratch_used||a.scratch.size()!=b.scratch.size()||a.attachments.size()!=b.attachments.size())abort();
    for(size_t k=0;k<a.scratch_used;++k)if(memcmp(a.scratch[k].data(),b.scratch[k].data(),64))abort();
    for(const auto& [key,value]:a.attachments){const auto it=b.attachments.find(key);if(it==b.attachments.end())abort();const auto& other=it->second;if(value.frame!=other.frame||value.samples!=other.samples||value.stable!=other.stable||memcmp(value.local.data(),other.local.data(),64))abort();}
}
int main(){
    unsigned calls=0;
    for(unsigned scene=0;scene<400;++scene){ReferenceHead a;CandidateHead b;seed(a,scene);seed(b,scene);
        for(unsigned q=0;q<400;++q){
            float m[16];const unsigned actor=q%8;const float distance=q%4?float(int(q%65)-32):500.f;
            identity(m,float(actor*73)-190+distance,float(actor%3*50),float(actor%2*90));
            if(q%43==0){uint32_t nan=0x7fc01234;memcpy(m+4,&nan,4);}
            const uint64_t frame=100+q%3,clock=q%31?0x80004000:0,mesh=q%19;
            const auto* input=reinterpret_cast<const uint8_t*>(m);
            const unsigned initial=_mm_getcsr();_mm_setcsr(0x1f80);
            const auto* x=a.head_model(input,frame,clock,mesh);const unsigned expected_csr=_mm_getcsr();_mm_setcsr(0x1f80);
            const auto* y=b.head_model(input,frame,clock,mesh);
            if(_mm_getcsr()!=expected_csr||bool(x)!=bool(y)||(x&&memcmp(x,y,64))||(x==input)!=(y==input))abort();
            _mm_setcsr(initial);compare(a,b);++calls;
        }
    }
    printf("Head attachment lookup: %u exact results, internal-state and FP-status comparisons passed\n",calls);
}
'''.replace('CLASSES','\n'.join(classes))
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==198)
includes=[x for x in recipe if x.startswith('-I')]
out=root/'Build/head-lookup-check';out.mkdir(parents=True,exist_ok=True)
path=out/'check.cpp';path.write_text(test,encoding='utf-8');exe=out/'check.exe'
subprocess.run([manifest['linker'],'-std=c++20','-O2','-march=x86-64-v3','-ffp-contract=off','-fms-runtime-lib=static',*includes,str(path),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
