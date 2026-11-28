"""Differential local TRS check against the actual translated node calculation."""
from pathlib import Path
import json,subprocess

root=Path(__file__).resolve().parents[2]
manifest=json.loads((root/'Source/build-manifest.json').read_text(encoding='utf-8'))
unit=next(u for u in manifest['units'] if u['id']==26)
active=next(Path(n) for n in unit['dependencies'] if n.endswith('/main_0022_hook90.c'))
source=active.read_text(encoding='utf-8')
start=source.index('    SV_FOP_S(FOP_ADD, 1, 4,',source.index('void f_70002e9200(Cpu *c) {'))
end=source.index('    if(native_node_expected)',start)
original=source[start:end]
out=root/'Build/node-local-check';out.mkdir(parents=True,exist_ok=True)
test=r'''
#include "native_node_local.h"
static uint64_t original(Cpu* c,uint64_t x0) {
    uint64_t x8;
ORIGINAL_BLOCK
    return x8;
}
static uint64_t rng=0x725ee4f4a4bcf981ull;
static uint32_t next(void){rng^=rng<<13;rng^=rng>>7;rng^=rng<<17;return (uint32_t)rng;}
static uint32_t bounded(void) {
    uint32_t v=next(),exp=110+v%49;
    return next()%5==0?(v&0x80000000u):((v&0x807fffffu)|(exp<<23));
}
int main(void) {
    unsigned accepted=0,scale_fallback=0;
    static const uint32_t special[]={1,0x80000001,0x7f800000,0xff800000,0x7f801234,0xffc00001,0x7f7fffff};
    for(unsigned n=0;n<100000;++n) {
        Cpu c;for(unsigned k=0;k<sizeof(c)/4;++k)((uint32_t*)&c)[k]=next();
        c.fpcr=(n&1?1ull<<24:0)|(n&2?1ull<<25:0);rt_fpcr_sync(&c);
        uint32_t node[64];for(unsigned k=0;k<64;++k)node[k]=next();
        for(unsigned lane=0;lane<4;++lane) {
            ((uint32_t*)&c.v[3])[lane]=bounded();node[48+lane]=bounded();
        }
        if(n%7==0){node[48+n%4]=special[(n/7)%(sizeof(special)/4)];++scale_fallback;}
        if(!native_node_local_admitted(&c))abort();
        Cpu expected=c;
        const uint64_t parent=native_node_local(&c,(uintptr_t)node);
        const uint64_t reference_parent=original(&expected,(uintptr_t)node);
        if(parent!=reference_parent||memcmp(&c,&expected,sizeof(Cpu))) {
            for(unsigned k=0;k<sizeof(Cpu);++k)if(((uint8_t*)&c)[k]!=((uint8_t*)&expected)[k]) {
                fprintf(stderr,"Local transform mismatch case %u byte %u\n",n,k);break;
            }
            return 1;
        }
        ++accepted;
    }
    unsigned rejected=0;
    for(unsigned lane=0;lane<4;++lane)for(unsigned i=0;i<sizeof(special)/4;++i) {
        Cpu c={0};((uint32_t*)&c.v[3])[lane]=special[i];if(native_node_local_admitted(&c))abort();++rejected;
    }
    for(unsigned rm=1;rm<4;++rm){Cpu c={0};c.fpcr=(uint64_t)rm<<22;if(native_node_local_admitted(&c))abort();++rejected;}
    printf("Native local transforms: %u exact full-register cases, %u exceptional scale fallbacks, %u rejected cases passed\n",accepted,scale_fallback,rejected);
}
'''.replace('ORIGINAL_BLOCK',original)
path=out/'check.c';path.write_text(test,encoding='utf-8');exe=out/'check.exe'
includes=[a for a in unit['command'] if a.startswith('-I')]
subprocess.run([unit['command'][0],'-O3','-march=x86-64-v3','-ffp-contract=off','-fno-strict-aliasing','-fms-runtime-lib=static',
                '-I'+str(root/'Source/native-renderer'),*includes,str(path),'-o',str(exe)],cwd=root,check=True)
subprocess.run([str(exe)],cwd=root,check=True,timeout=30)
