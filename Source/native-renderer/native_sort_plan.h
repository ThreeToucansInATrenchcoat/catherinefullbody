#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "C:/catherine/recomp/Source/platform/guest_host.h"
#include "cpu.h"
#include "C:/catherine/recomp/Source/platform/host_memory.h"

#define NATIVE_SORT_CAP 8192u
typedef struct NativeSortFrame {uint32_t lo,hi;int enabled,root;} NativeSortFrame;
typedef struct NativeSortContext {
    uint64_t nodes[NATIVE_SORT_CAP],owner_sp,low_sp,region_begin,region_end;
    uint32_t lo,hi,count;
    int active;
} NativeSortContext;
static _Thread_local NativeSortContext native_sort_context;
static _Thread_local uint64_t native_sort_plans,native_sort_nodes,native_sort_midpoints,native_sort_verified,native_sort_queries;
static inline int native_sort_mode(void) {
    static _Thread_local int mode=-1;
    if(mode<0){const char* e=getenv("CATHERINE_NATIVE_SORT");mode=e?atoi(e):0;}
    return mode;
}
static inline int native_sort_readable(NativeSortContext* p,uint64_t address) {
    if(address>=p->region_begin&&address+8<=p->region_end)return 1;
    MEMORY_BASIC_INFORMATION info;
    const int old_errno=errno;const unsigned old_csr=_mm_getcsr();
#ifdef _WIN32
    const DWORD old_error=GetLastError();
#endif
    ++native_sort_queries;
    const size_t n=VirtualQuery((const void*)(uintptr_t)address,&info,sizeof info);
#ifdef _WIN32
    SetLastError(old_error);
#endif
    _mm_setcsr(old_csr);errno=old_errno;
    if(!n||info.State!=MEM_COMMIT||(info.Protect&(PAGE_GUARD|PAGE_NOACCESS)))return 0;
    const DWORD protection=info.Protect&0xffu;
    if(protection!=PAGE_READWRITE&&protection!=PAGE_WRITECOPY&&protection!=PAGE_EXECUTE_READWRITE&&protection!=PAGE_EXECUTE_WRITECOPY)return 0;
    p->region_begin=(uintptr_t)info.BaseAddress;
    if(info.RegionSize>UINT64_MAX-p->region_begin)return 0;
    p->region_end=p->region_begin+info.RegionSize;
    return address>=p->region_begin&&address+8<=p->region_end;
}
// Win64 SEH uses exception tables: valid reads need no memory-query syscall.
// An inaccessible link falls back before any guest stack/list write. The
// original recursive function then retains its original faulting behavior.
static __attribute__((noinline)) int native_sort_read_link(uint64_t address,uint64_t* value) {
#ifdef _WIN32
    __try { *value=*(const volatile uint64_t*)(uintptr_t)address;return 1; }
    __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {return 0;}
#else
    const int old_errno=errno;const unsigned old_csr=_mm_getcsr();
    const int ok=catherine_host_read((const void*)(uintptr_t)address,value,8);
    _mm_setcsr(old_csr);errno=old_errno;return ok;
#endif
}
static inline NativeSortFrame native_sort_enter(uint64_t head,uint64_t sp,int mode) {
    NativeSortFrame out={0};if(!mode||!head)return out;
    NativeSortContext* p=&native_sort_context;
    if(p->owner_sp){
        if(!p->active)return out;
        if(p->lo>=p->hi||head!=p->nodes[p->lo]||sp<p->low_sp||sp>p->owner_sp){p->active=0;return out;}
        out.lo=p->lo;out.hi=p->hi;out.enabled=1;return out;
    }
    p->region_begin=p->region_end=0;p->count=0;
    uint64_t node=head;
    while(node&&p->count<NATIVE_SORT_CAP){
        // The guest owns this acyclic list for the original mutating sort.
        // Aligned distinct nodes have disjoint eight-byte link fields. A
        // terminated traversal proves uniqueness; cycles exceed the bound.
        if((node&7u)||node<0x8000000ull||node>=(1ull<<39)-56)return out;
        uint64_t next;
        if(mode>=3){if(!native_sort_read_link(node+48,&next))return out;}
        else {if(!native_sort_readable(p,node+48))return out;next=LD64(node+48);}
        p->nodes[p->count++]=node;node=next;
    }
    if(node||p->count<32)return out;
    unsigned levels=1;for(unsigned n=1;n<p->count;n<<=1)++levels;
    const uint64_t reserve=96ull*levels;if(sp<reserve)return out;p->low_sp=sp-reserve;
    for(unsigned n=0;n<p->count;++n){const uint64_t link=p->nodes[n]+48;if(link<sp&&link+8>p->low_sp)return out;}
    p->owner_sp=sp;p->lo=0;p->hi=p->count;p->active=1;
    out.lo=0;out.hi=p->count;out.enabled=out.root=1;++native_sort_plans;native_sort_nodes+=p->count;
    return out;
}
static inline int native_sort_midpoint(const NativeSortFrame* f,uint64_t* a,uint64_t* b,uint64_t* d,int mode) {
    NativeSortContext* p=&native_sort_context;
    if(!f->enabled||!p->active||f->hi-f->lo<2)return 0;
    const unsigned mid=f->lo+(f->hi-f->lo+1)/2;
    const uint64_t expected_a=p->nodes[mid-1]+48,expected_b=p->nodes[mid];
    if(mode==2||mode==4){
        uint64_t x8=*a,x20=*b,x9=LD64(x20+48);
        if(x9)for(;;){
            x9=LD64(x9+48);x8=x20;
            if(!x9){x8+=48;x20=LD64(x8);break;}
            x9=LD64(x9+48);x20=LD64(x8+48);
            if(!x9){x8+=48;break;}
        }
        if(x8!=expected_a||x20!=expected_b||x9){fprintf(stderr,"Native sort midpoint differs from original walk\n");abort();}
        ++native_sort_verified;
    }
    *a=expected_a;*b=expected_b;*d=0;++native_sort_midpoints;
    if(native_sort_midpoints==1||(native_sort_midpoints&65535u)==0)
        fprintf(stderr,"Native sort: plans %llu nodes %llu midpoints %llu verified %llu queries %llu\n",(unsigned long long)native_sort_plans,(unsigned long long)native_sort_nodes,(unsigned long long)native_sort_midpoints,(unsigned long long)native_sort_verified,(unsigned long long)native_sort_queries);
    return 1;
}
static inline void native_sort_child(const NativeSortFrame* f,int right) {
    NativeSortContext* p=&native_sort_context;if(!f->enabled||!p->active)return;
    const unsigned mid=f->lo+(f->hi-f->lo+1)/2;p->lo=right?mid:f->lo;p->hi=right?f->hi:mid;
}
static inline void native_sort_leave(const NativeSortFrame* f) {
    if(f->root){native_sort_context.owner_sp=0;native_sort_context.active=0;}
}
