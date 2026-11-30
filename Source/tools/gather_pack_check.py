"""Check the actual preserved-W gather implementations at protected page ends."""
from pathlib import Path
import argparse,json, subprocess
parser=argparse.ArgumentParser();parser.add_argument('--compatible',action='store_true');args=parser.parse_args()

root=Path(__file__).resolve().parents[2]
source=(root/'Source/native-renderer/native_skin_integration.inc').read_text(encoding='utf-8')
start=source.index('__attribute__((target("avx2"))) void native_preserved_words_avx')
end=source.index('// Cached sources already',start)
functions=source[start:end]
test=r'''
#include <immintrin.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <vector>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>
#endif
FUNCTIONS
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Gather check failed line %d: %s\n",__LINE__,#x);std::abort();}}while(0)
static uint64_t rng=0x2211fafecab39283ull;
static uint32_t next(){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return uint32_t(rng);}
int main(){
    uint64_t vertices=0,cases=0;
    const unsigned csr=_mm_getcsr();
    for(bool tangent:{false,true})for(unsigned trial=0;trial<256;++trial)for(unsigned unaligned:{0,1,3,7}){
        const uint32_t count=trial<34?trial:trial<40?128+(trial-34)*32:next()%4097;
        const size_t bytes=size_t(count)*(tangent?48:32);
        const size_t committed=((bytes+unaligned+4095)/4096+1)*4096,total=committed+4096;
#ifdef _WIN32
        auto* memory=static_cast<uint8_t*>(VirtualAlloc(nullptr,total,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));CHECK(memory);
        DWORD old;CHECK(VirtualProtect(memory+committed,4096,PAGE_NOACCESS,&old));
#else
        auto* memory=static_cast<uint8_t*>(mmap(nullptr,total,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0));CHECK(memory!=MAP_FAILED);
        CHECK(mprotect(memory+committed,4096,PROT_NONE)==0);
#endif
        uint8_t* input=memory+committed-unaligned-bytes;
        for(size_t n=0;n<bytes;++n)input[n]=uint8_t(next());
        const size_t words=size_t(count)*(tangent?2:1);
        std::vector<uint32_t> expected(words+32,0x91aa77cc),actual=expected;
        native_preserved_words_scalar(input,expected.data()+8,count,tangent,false);
        for(unsigned mode=0;mode<4;++mode){
            std::fill(actual.begin(),actual.end(),0x91aa77cc);
#ifdef CATHERINE_COMPAT_CPU
            native_preserved_words_sse(input,actual.data()+8,count,tangent,bool(mode&1));
#else
            if(mode<2)native_preserved_words_avx(input,actual.data()+8,count,tangent,mode==1);
            else native_preserved_words_packed(input,actual.data()+8,count,tangent,mode==3);
#endif
            CHECK(expected==actual);CHECK(_mm_getcsr()==csr);++cases;vertices+=count;
        }
#ifdef _WIN32
        CHECK(VirtualFree(memory,0,MEM_RELEASE));
#else
        CHECK(munmap(memory,total)==0);
#endif
    }
    std::printf("Preserved W packing: %llu guarded/unaligned cases, %llu vertices; arbitrary payloads, both strides, tails, prefetch, exact output bounds and MXCSR passed\n",(unsigned long long)cases,(unsigned long long)vertices);
}
'''.replace('FUNCTIONS',functions)
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==210)
includes=[x for x in recipe if x.startswith('-I')]
out=root/'Build/gather-pack-check';out.mkdir(parents=True,exist_ok=True)
path=out/'check.cpp';path.write_text(test,encoding='utf-8');exe=out/'check.exe'
cpu=['-march=x86-64-v2','-mavx','-mno-avx2','-mno-fma','-DCATHERINE_COMPAT_CPU=1']if args.compatible else ['-march=x86-64-v3']
subprocess.run([manifest['linker'],'-std=c++20','-O3','-D_CRT_SECURE_NO_WARNINGS',*cpu,'-fno-strict-aliasing','-fms-runtime-lib=static',*includes,str(path),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
