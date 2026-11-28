"""Differentially execute the actual translated blend factory and its indexed path."""
from pathlib import Path
import json, os, subprocess

root=Path(__file__).resolve().parents[2]
source=(root/'Source/native-renderer/main23_native_producer.c').read_text(encoding='utf-8')
parts=[]
for kind,addr,endaddr in ((0,'312d00','312e60'),(1,'312e60','312f70'),(2,'312f70','3130c0')):
    start=source.index(f'void f_7000{addr}(Cpu *c) {{')
    end=source.index(f'void f_7000{endaddr}(Cpu *c) {{',start)
    candidate=source[start:end]
    reference='\n'.join(line for line in candidate.splitlines() if not any(x in line for x in ('NativeStateIndex native_key','uint64_t native_prediction','native_key=native_','native_prediction=native_','if(native_prediction','native_state_index_observe')))
    reference=reference.replace(f'void f_7000{addr}(',f'void original{kind}(')
    parts.append(reference+'\n'+candidate)
functions='\n'.join(parts)
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==28)
includes=[x for x in recipe if x.startswith('-I')]
test=r'''
#include "native_state_index.h"
#include "simd.h"
#include <string.h>
volatile int g_fnprof=0;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t d){abort();}
void rt_udf(Cpu* c,uint64_t pc){abort();}
// Force arbitrary hash collisions while leaving the real factory untouched.
void f_7000311f40(Cpu* c){c->x[0]=LD32(c->x[0]+32);}
void f_7000311a10(Cpu* c){f_7000311f40(c);}
void f_7000311cb0(Cpu* c){f_7000311f40(c);}
void f_70002f26d0(Cpu* c){fprintf(stderr,"Unexpected allocation\n");abort();}
void f_7000311dc0(Cpu* c){abort();}
void f_70003118a0(Cpu* c){abort();}
void f_7000311ba0(Cpu* c){abort();}
FUNCTIONS
static uint64_t rng=0x27e1d98a4421133full;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (uint32_t)rng;}
static uint8_t arena[16384],before[16384],expected[16384];
static unsigned kind;
static void check(unsigned n){
    Cpu initial;for(unsigned k=0;k<sizeof(initial)/4;++k)((uint32_t*)&initial)[k]=next();
    initial.x[0]=(uintptr_t)arena;initial.x[1]=(uintptr_t)(arena+64);initial.sp=(uintptr_t)(arena+sizeof(arena)-128);
    Cpu ref=initial,actual=initial;
    memcpy(before,arena,sizeof arena);_mm_setcsr(0x1f80);rt_fpcr_sync(&ref);
    if(kind==0)original0(&ref);else if(kind==1)original1(&ref);else original2(&ref);
    const unsigned expected_csr=_mm_getcsr();memcpy(expected,arena,sizeof arena);
    memcpy(arena,before,sizeof arena);_mm_setcsr(0x1f80);rt_fpcr_sync(&actual);
    if(kind==0)f_7000312d00(&actual);else if(kind==1)f_7000312e60(&actual);else f_7000312f70(&actual);
    if(_mm_getcsr()!=expected_csr||memcmp(&ref,&actual,sizeof ref)||memcmp(arena,expected,sizeof arena)){
        fprintf(stderr,"Blend differential mismatch %u, mode %d\n",n,native_state_index_mode());abort();
    }
}
static void copy_key(uintptr_t input,uintptr_t node){
    if(kind==0)memcpy((void*)input,(void*)(node+0x68),24);
    else if(kind==1)memcpy((void*)input,(void*)(node+0x50),16);
    else memcpy((void*)input,(void*)(node+0x48),12);
    ST32(input+32,LD32(native_state_hash_address(kind,node)));
}
int main(void){
    const uintptr_t owner=(uintptr_t)arena,input=owner+64,first=owner+128;
    unsigned calls=0;
    for(kind=0;kind<3;++kind)for(unsigned scene=0;scene<600;++scene){
        native_state_index_invalidate();
        for(unsigned k=0;k<sizeof arena;++k)arena[k]=(uint8_t)next();
        const unsigned count=8+next()%72;ST64(owner+8,first);ST32(owner+24,count);
        for(unsigned n=0;n<count;++n){
            const uintptr_t p=first+n*160;ST64(p+8,n+1<count?p+160:0);
            ST32(native_state_hash_address(kind,p),n%5);
            if(kind==0){ST32(p+0x70,0x3f800000+(n%7)*0x100000);ST32(p+0x74,0x3f000000+(n%3)*0x100000);}
            if(kind==1)for(unsigned k=0;k<3;++k)ST32(p+0x54+4*k,0x3f000000+(n%5)*0x100000);
            if(kind==2)ST8(p+0x4e,1);
        }
        // Duplicate exact keys under the same hash, preserving first-match order.
        if(scene%2==0){
            const uintptr_t last=first+(count-1)*160;
            if(kind==0)memcpy((void*)(last+0x68),(void*)(first+0x68),24);
            else if(kind==1)memcpy((void*)(last+0x50),(void*)(first+0x50),16);
            else memcpy((void*)(last+0x48),(void*)(first+0x48),12);
            ST32(native_state_hash_address(kind,last),LD32(native_state_hash_address(kind,first)));
        }
        for(unsigned repeat=0;repeat<128;++repeat){
            const unsigned at=repeat<64?(scene*7)%count:next()%count;const uintptr_t p=first+at*160;
            copy_key(input,p);check(calls++);
            if(repeat==80){
                // Recycle the same manager/head/count addresses after destruction.
                native_state_index_invalidate();
                for(unsigned n=0;n<count;++n)ST32(native_state_hash_address(kind,first+n*160),next()%5);
            }
        }
        if(kind==2){
            for(unsigned n=0;n<count;++n)ST8(first+n*160+0x4e,0);
            native_state_index_invalidate();copy_key(input,first);
            for(unsigned repeat=0;repeat<32;++repeat){for(unsigned k=0;k<6;++k)ST8(input+k,next());check(calls++);}
        }else{
            // Earlier same-hash NaN/subnormal key comparisons must still run,
            // including their CPU and host floating-point status effects.
            const uintptr_t last=first+(count-1)*160;
            ST32(native_state_hash_address(kind,last),91);
            for(unsigned n=0;n<count-1;++n){
                const uintptr_t p=first+n*160;
                ST32(native_state_hash_address(kind,p),n%2?91:17);
                if(kind==0){memcpy((void*)(p+0x68),(void*)(last+0x68),24);ST32(p+0x70,n%3?0x7f801234:1);}
                else{memcpy((void*)(p+0x50),(void*)(last+0x50),16);ST32(p+0x54,n%3?0x7f801234:1);}
            }
            native_state_index_invalidate();copy_key(input,last);
            for(unsigned repeat=0;repeat<32;++repeat)check(calls++);
        }
    }
    if(native_state_index_mode()&&native_state_hits<10000)abort();
    kind=2;native_state_generation=UINT64_MAX;check(calls++);
    printf("State index mode %d: %u complete Cpu/guest-memory/FP-status comparisons, %llu cache hits passed\n",native_state_index_mode(),calls,(unsigned long long)native_state_hits);
}
'''.replace('FUNCTIONS',functions)
out=root/'Build/state-index-check';out.mkdir(parents=True,exist_ok=True)
path=out/'check.c';path.write_text(test,encoding='utf-8')
exe=out/'check.exe'
command=[recipe[0],'-O2','-D_CRT_SECURE_NO_WARNINGS','-march=x86-64-v3','-fno-strict-aliasing','-fms-runtime-lib=static','-I'+str(root/'Source/native-renderer'),*includes,str(path),'-o',str(exe)]
subprocess.run(command,cwd=root,check=True)
for mode in ('0','1','2'):
    subprocess.run([str(exe)],cwd=root,env={**os.environ,'CATHERINE_NATIVE_STATE_INDEX':mode},check=True,timeout=30)
