#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <immintrin.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "native_xyz_copy.h"
#include "native_xyz_match.h"
#include "native_byte_equal.h"
static unsigned cases;
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"FAIL line %d case %u\n",__LINE__,cases);std::abort();}}while(0)
struct Page {
    uint8_t* p=static_cast<uint8_t*>(VirtualAlloc(nullptr,65536+4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    Page(){CHECK(p);DWORD old;CHECK(VirtualProtect(p+65536,4096,PAGE_NOACCESS,&old));}
    ~Page(){CHECK(VirtualFree(p,0,MEM_RELEASE));}
    uint8_t* end(size_t bytes){CHECK(bytes<=65536);return p+65536-bytes;}
};
static uint32_t rng=0x86123467;
static uint8_t next(){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;return uint8_t(rng);}
int main(){
    Page source,output,other;const auto saved=_mm_getcsr();
    for(unsigned stride:{12,13,16,24,32,48,80})for(unsigned count=0;count<=256;++count)for(unsigned offset:{0,1,3,7,15}) {
        auto* input=source.end(size_t(count)*stride+offset);auto* dst=output.end(size_t(count)*12+offset);
        for(size_t n=0;n<size_t(count)*stride;++n)input[n]=next();
        std::vector<uint8_t> expected(size_t(count)*12);experimental_xyz::scalar(expected.data(),input,count,stride);
        std::memset(dst,0x77,size_t(count)*12+offset);
        _mm_setcsr(0x1f80|(rng&63)|((rng%4)<<13)|((rng&1)?0x8040:0));const auto csr=_mm_getcsr();
        experimental_xyz::native(dst,input,count,stride);
        CHECK(!std::memcmp(dst,expected.data(),expected.size()));CHECK(_mm_getcsr()==csr);
        for(unsigned n=0;n<offset;++n)CHECK(dst[count*12+n]==0x77);
        CHECK(experimental_xyz_match::native(dst,input,count,stride));
        if(count){input[(count-1)*stride+8]^=0x80;CHECK(!experimental_xyz_match::native(dst,input,count,stride));}
        CHECK(_mm_getcsr()==csr);++cases;
    }
    for(unsigned count=0;count<4096;++count) {
        auto* a=source.end(count);auto* b=other.end(count);
        for(unsigned n=0;n<count;++n)a[n]=b[n]=next();
        CHECK(experimental_bytes::native(a,b,count));
        if(count){b[count/2]^=1;CHECK(!experimental_bytes::native(a,b,count));}
        ++cases;
    }
    _mm_setcsr(saved);std::printf("PASS %u SSE copy/match/byte comparisons, arbitrary payloads, strides, tails, alignment, guard pages and MXCSR\n",cases);
}
