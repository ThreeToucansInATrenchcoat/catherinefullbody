"""Compare authored palette math with the actual active translated matrix block."""
from pathlib import Path
import json,subprocess

root=Path(__file__).resolve().parents[2]
source=(root/'Source/native-renderer/main23_native_producer.c').read_text(encoding='utf-8')
start=source.index('    SV_FOP_S(FOP_MUL, 1, 5,',source.index('L_7000329274:;'))
end=source.index('    if(native_bone_pending)',start)
original=source[start:end]
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
recipe=next(u['command'] for u in manifest['units'] if u['id']==28)
includes=[a for a in recipe if a.startswith('-I')]
out=root/'Build/bone-palette-check';out.mkdir(parents=True,exist_ok=True)
test=r'''
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "native_bone_palette.h"
static void original(Cpu* c,u128 output[4]) {
    uint64_t x0=(uintptr_t)output;
ORIGINAL_BLOCK
}
static uint64_t rng=0x3998218f24a5ee1full;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (uint32_t)rng;}
int main(void) {
    static const unsigned slots[]={0,1,20,21,2,3,6,7};
    unsigned accepted=0,rejected=0;
    for(unsigned n=0;n<100000;++n) {
        Cpu c;for(unsigned k=0;k<sizeof(c)/4;++k)((uint32_t*)&c)[k]=next();
        c.fpcr=(n&1?1ull<<24:0)|(n&2?1ull<<25:0);rt_fpcr_sync(&c);
        for(unsigned k=0;k<8;++k)for(unsigned lane=0;lane<4;++lane) {
            uint32_t v=next();const unsigned exponent=n%3?120+v%15:88+v%99;
            v=(v&0x807fffffu)|(exponent<<23);
            if(next()%5==0)v&=0x80000000u;
            ((uint32_t*)&c.v[slots[k]])[lane]=v;
        }
        const Cpu before=c;u128 actual[4],expected[4];
        if(!native_bone_palette(&c,actual))abort();
        if(memcmp(&c,&before,sizeof(c)))abort();
        original(&c,expected);
        if(memcmp(actual,expected,sizeof(actual))) {
            fprintf(stderr,"Palette differential mismatch case %u\n",n);return 1;
        }
        ++accepted;
    }
    static const uint32_t rejected_bits[]={1,0x80000001,0x2bffffff,0x5d800001,0x7f800000,0xff800000,0x7fc01234,0x7f801234};
    for(unsigned k=0;k<8;++k)for(unsigned lane=0;lane<4;++lane)for(unsigned i=0;i<sizeof(rejected_bits)/4;++i) {
        Cpu c={0};u128 out[4]={0};((uint32_t*)&c.v[slots[k]])[lane]=rejected_bits[i];
        if(native_bone_palette(&c,out))abort();++rejected;
    }
    for(unsigned rm=1;rm<4;++rm){Cpu c={0};u128 out[4];c.fpcr=(uint64_t)rm<<22;if(native_bone_palette(&c,out))abort();++rejected;}
    printf("Native bone palette: %u exact matrices (%u words), %u fallback cases passed\n",accepted,accepted*16,rejected);
}
'''.replace('ORIGINAL_BLOCK',original)
path=out/'check.c';path.write_text(test,encoding='utf-8')
exe=out/'check.exe'
subprocess.run([recipe[0],'-O3','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-fms-runtime-lib=static',
                '-I'+str(root/'Source/native-renderer'),*includes,str(path),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
