"""Execute the complete tracker before/after its exact same-frame front index."""
from pathlib import Path
import json, subprocess

root=Path(__file__).resolve().parents[2]
before=(root/'Build/experiments/native-night-20261127/model-tracker-before-front.h').read_text(encoding='utf-8')
after=(root/'Source/native-renderer/model_tracker81.h').read_text(encoding='utf-8')
includes=before[:before.index('struct ModelKey81')]
parts=[]
for name,body,mode in (('reference',before,0),('candidate',after,1),('oracle',after,2)):
    start=body.index('inline int native_tracker_front_mode') if mode else body.index('struct ModelKey81')
    body=body[start:]
    if mode:
        body=body.replace('return e?std::atoi(e):0;',f'return {mode};',1)
    body=body.replace('class FlatExact131 {','class FlatExact131 {\npublic:',1)
    body=body.replace('class ModelInstanceTracker81 {','class ModelInstanceTracker81 {\npublic:',1)
    parts.append('namespace '+name+' {\n'+body+'\n}')
test=includes+'\n'+ '\n'.join(parts)+r'''
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Tracker front check failed line %d: %s\n",__LINE__,#x);std::abort();}}while(0)
template<class A,class B> void compare_exact(const A& a,const B& b){
    CHECK(a.gen==b.gen&&a.spilled==b.spilled&&a.entries.size()==b.entries.size()&&a.slots.size()==b.slots.size()&&a.spill.size()==b.spill.size());
    for(size_t n=0;n<a.entries.size();++n){const auto& x=a.entries[n];const auto& y=b.entries[n];CHECK(x.id==y.id&&x.key.mesh==y.key.mesh&&x.key.m==y.key.m);}
    for(size_t n=0;n<a.slots.size();++n){const auto& x=a.slots[n];const auto& y=b.slots[n];CHECK(x.gen==y.gen&&x.index==y.index&&x.hash==y.hash);}
}
template<class A,class B>void compare(const A& a,const B& b){
    CHECK(a.next_id==b.next_id&&a.last_pruned==b.last_pruned&&a.previous_frame==b.previous_frame&&a.exact_frame==b.exact_frame&&a.exact_complete==b.exact_complete&&a.previous_index_built==b.previous_index_built);
    CHECK(a.index_hits==b.index_hits&&a.scans==b.scans&&a.basis_hits==b.basis_hits&&a.basis_compared==b.basis_compared&&a.shared_basis_meshes==b.shared_basis_meshes&&a.meshes.size()==b.meshes.size());
    compare_exact(a.exact,b.exact);compare_exact(a.previous_exact,b.previous_exact);
    for(const auto& [mesh,history]:a.meshes){const auto found=b.meshes.find(mesh);CHECK(found!=b.meshes.end());const auto& other=found->second;
        CHECK(history.values.size()==other.values.size()&&history.cursor==other.cursor&&history.cursor_frame==other.cursor_frame&&history.basis_cached==other.basis_cached&&history.cached_columns==other.cached_columns);
        for(size_t n=0;n<history.values.size();++n){const auto& x=history.values[n];const auto& y=other.values[n];CHECK(x.id==y.id&&x.frame==y.frame&&x.key_hash==y.key_hash&&!std::memcmp(x.matrix.data(),y.matrix.data(),64));
            CHECK(x.basis.valid==y.basis.valid&&x.basis.mirrored==y.basis.mirrored&&x.basis.mxcsr_after==y.basis.mxcsr_after&&!std::memcmp(x.basis.unit.data(),y.basis.unit.data(),sizeof(x.basis.unit))&&!std::memcmp(x.basis.scale.data(),y.basis.scale.data(),sizeof(x.basis.scale)));}
    }
}
int main(){
    reference::ModelInstanceTracker81 a;candidate::ModelInstanceTracker81 b;oracle::ModelInstanceTracker81 c;
    uint64_t calls=0;
    auto resolve=[&](uint64_t mesh,const float* matrix,uint64_t frame){
        const unsigned csr=0x1f80|(frame%2?0x8040:0);_mm_setcsr(csr);
        const auto x=a.resolve(mesh,matrix,frame);const auto expected_csr=_mm_getcsr();_mm_setcsr(csr);
        const auto y=b.resolve(mesh,matrix,frame);CHECK(_mm_getcsr()==expected_csr);_mm_setcsr(csr);
        const auto z=c.resolve(mesh,matrix,frame);CHECK(_mm_getcsr()==expected_csr);CHECK(x==y&&x==z);++calls;
    };
    for(uint64_t frame=1;frame<130;++frame){
        for(unsigned pass=0;pass<4;++pass)for(unsigned instance=0;instance<360;++instance){
            const float scale=instance%3==0?1.1f:1.f;
            const float mirror=instance%7?-1.f:1.f;
            float matrix[16]={scale,0,0,float(instance%40)*100+float(frame%9)*.1f,0,1,0,float(instance/40)*100,0,0,mirror,float(instance%11)*10,0,0,0,1};
            if(frame%13==0)matrix[3]+=8000;
            if(instance%53==0)matrix[5]=.7f;
            resolve(1+instance%19,matrix,frame);
        }
        compare(a,b);compare(a,c);
        if(frame==51||frame==99){a.clear();b.clear();c.clear();}
    }
    // Clear at the production 4096-instance bound, then reuse exact keys.
    for(unsigned n=0;n<4400;++n){float m[16]={1,0,0,float(n)*100,0,1,0,0,0,0,1,0,0,0,0,1};resolve(700,m,200);}
    compare(a,b);compare(a,c);
    CHECK(b.front_hits>100000&&c.front_compared==c.front_hits);
    // Force gen32 wrap and old front collisions without an impractical 2^32 loop.
    candidate::FlatExact131 flat;candidate::ModelKey81 key{9,{}};
    CHECK(!flat.find_front(key));flat.emplace(key,77,0);CHECK(flat.find_front(key)&&*flat.find_front(key)==77);
    flat.gen=UINT32_MAX;flat.clear();CHECK(!flat.find_front(key));flat.emplace(key,88,0);CHECK(flat.find_front(key)&&*flat.find_front(key)==88);
    std::printf("Native tracker front: %llu exact IDs + full retained histories/FP status, %llu fast hits, %llu original-index oracle hits; pruning, clear, capacity and generation wrap passed\n",(unsigned long long)calls,(unsigned long long)b.front_hits,(unsigned long long)c.front_compared);
}
'''
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==198)
inc=[x for x in recipe if x.startswith('-I')]
out=root/'Build/tracker-front-check';out.mkdir(parents=True,exist_ok=True)
path=out/'check.cpp';path.write_text(test,encoding='utf-8');exe=out/'check.exe'
subprocess.run([manifest['linker'],'-std=c++20','-O2','-march=x86-64-v3','-D_CRT_SECURE_NO_WARNINGS','-ffp-contract=off','-fms-runtime-lib=static',*inc,str(path),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
