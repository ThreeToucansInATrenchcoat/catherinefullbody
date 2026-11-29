"""Compare the complete active eight-corner projection, including aliasing."""
from pathlib import Path
import json, os, subprocess

root=Path(__file__).resolve().parents[2]
before=(root/'Build/experiments/native-night-20261127/main22-before-bounds.c').read_text(encoding='utf-8')
after=(root/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/c20-guest-root-units-1795328664114866100/main_0022_hook90/candidate/main_0022_hook90.c').read_text(encoding='utf-8')
def function(text):
    start=text.index('void f_70002d9fb0(Cpu *c) {')
    return text[start:text.index('\nvoid f_',start+5)]
original=function(before).replace('void f_70002d9fb0(', 'void original(')
candidate=function(after)
if 'static __attribute__((noinline)) void native_bounds_projection_body' in after:
    start=after.index('static __attribute__((noinline)) void native_bounds_projection_body')
    end=after.index('void f_70002d9fb0(Cpu *c) {',start)
    candidate=after[start:end]+candidate

test=r'''
#include "native_bounds_projection.h"
#include <immintrin.h>
volatile int g_fnprof=0;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t d){abort();}
void rt_udf(Cpu* c,uint64_t pc){abort();}
ORIGINAL
CANDIDATE
static uint64_t rng=0xc2134f7e9551893bull;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (uint32_t)rng;}
static uint8_t arena[4096],snapshot[4096],expected[4096];
static void check(unsigned n){
    Cpu initial;for(unsigned k=0;k<sizeof initial/4;++k)((uint32_t*)&initial)[k]=next();
    initial.x[1]=(uintptr_t)(arena+512);initial.x[2]=(uintptr_t)(arena+1024);
    initial.x[0]=(uintptr_t)(arena+2048);
    if(n%17==0)initial.x[0]=initial.x[1]-128+(next()%8)*4;
    if(n%19==0)initial.x[0]=initial.x[2]-128+(next()%8)*4;
    initial.fpcr=(n&1?FPCR_FZ:0)|(n&2?FPCR_DN:0);
    if(n%11==0)initial.fpcr|=(uint64_t)(1+n%3)<<22;
    for(unsigned k=0;k<sizeof arena;++k)arena[k]=(uint8_t)next();
    for(unsigned k=0;k<32;++k){uint32_t bits=(next()&0x807fffffu)|((111+next()%33)<<23);if(next()%5==0)bits&=0x80000000u;ST32(initial.x[1]+4*k,bits);}
    for(unsigned k=0;k<16;++k){uint32_t bits=(next()&0x807fffffu)|((111+next()%33)<<23);if(next()%3==0)bits&=0x80000000u;ST32(initial.x[2]+4*k,bits);}
    if(n%3==0){ST32(initial.x[2]+12,0);ST32(initial.x[2]+28,0);ST32(initial.x[2]+44,0);ST32(initial.x[2]+60,0x3f800000u);}
    if(n%7==0){
        static const uint32_t exceptional[]={1,0x80000001,0x7f800000,0xff800000,0x7fc01234,0x7f801234,0x00000000,0x80000000,0x7f7fffff,0x00800000};
        ST32((n%2?initial.x[1]:initial.x[2])+4*(next()%(n%2?32:16)),exceptional[(n/7)%10]);
    }
    if(n%31==0){
        static const uint32_t boundary[]={0x37800000,0x47800000,0x377fffff,0x47800001,0x80000000,0x18800000,0x51000000};
        for(unsigned k=0;k<16;++k)ST32(initial.x[2]+4*k,k%5==0?0x3f800000:0);
        for(unsigned k=0;k<32;++k)ST32(initial.x[1]+4*k,boundary[(n/31+k)%7]);
    }
    Cpu ref=initial,actual=initial;memcpy(snapshot,arena,sizeof arena);
    _mm_setcsr(0x1f80);rt_fpcr_sync(&ref);original(&ref);const unsigned csr=_mm_getcsr();memcpy(expected,arena,sizeof arena);
    memcpy(arena,snapshot,sizeof arena);_mm_setcsr(0x1f80);rt_fpcr_sync(&actual);f_70002d9fb0(&actual);
    if(_mm_getcsr()!=csr||memcmp(&ref,&actual,sizeof ref)||memcmp(arena,expected,sizeof arena)){
        fprintf(stderr,"Bounds differential mismatch case %u mode %d CSR %x/%x\n",n,native_bounds_mode(),csr,_mm_getcsr());
        for(unsigned k=0;k<32;++k)if(ref.v[k]!=actual.v[k])fprintf(stderr,"Vector %u differs\n",k);
        abort();
    }
}
int main(){for(unsigned n=0;n<30000;++n)check(n);printf("Bounds mode %d: 30000 complete projections (240000 corners), Cpu/memory/FP status, special values, directed rounding and overlapping buffers passed\n",native_bounds_mode());}
'''.replace('ORIGINAL',original).replace('CANDIDATE',candidate)
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==26)
includes=[x for x in recipe if x.startswith('-I')]
out=root/'Build/bounds-projection-check';out.mkdir(parents=True,exist_ok=True)
path=out/'check.c';path.write_text(test,encoding='utf-8');exe=out/'check.exe'
subprocess.run([recipe[0],'-O2','-D_CRT_SECURE_NO_WARNINGS','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-fms-runtime-lib=static','-I'+str(root/'Source/native-renderer'),*includes,str(path),'-o',str(exe)],cwd=root,check=True)
for mode in ('0','1','2','3','4'):
    subprocess.run([str(exe)],cwd=root,env={**os.environ,'CATHERINE_NATIVE_BOUNDS':mode},check=True,timeout=30)
