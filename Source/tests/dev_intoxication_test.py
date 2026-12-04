"""Exercise the direct loader intoxication override and its rejection paths."""
from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];out=R/'Build/intoxication-tests';out.mkdir(exist_ok=True)
D=R/'Source/imports/base/dev-start/generated/include'
# Execute the actual direct-loader override statement, not a reimplementation.
s=(D/'dev_direct_guest.h').read_text(encoding='utf-8');start=s.index(' result=catherine_dev_intoxication_restore(config);');end=s.index(' result=-40;if(!catherine_dev_loader_difficulty',start);branch=s[start:end]
code=r'''
#include <stdint.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
static unsigned char memory[0x20000];
#define AT(a) (memory+((uint64_t)(a)&0x1ffff))
#define LD32(a) (*(uint32_t*)AT(a))
#define LD64(a) (*(uint64_t*)AT(a))
#define ST32(a,v) (LD32(a)=(v))
static int available=1,enabled=1,value=0;
int catherine_dev_loader_intoxication(int32_t*e,int32_t*v){if(!available)return 0;*e=enabled;*v=value;return 1;}
#include "intoxication-native.h"
static int direct(uint64_t config){int result;
BRANCH
return 1;
error:return result;
}
int main(){
 const uint64_t config=0x1000,holder=0x100;LD64(0x7000cc9f60ull)=holder;LD64(holder)=config;
 for(value=0;value<=36;++value){ST32(config+0xc4e8,17);assert(direct(config)==1);assert(LD32(config+0xc4e8)==(unsigned)value);}
 enabled=0;value=36;ST32(config+0xc4e8,19);assert(direct(config)==1);assert(LD32(config+0xc4e8)==19);
 enabled=1;
 for(value=-1;value<=37;value+=38){assert(direct(config)==-43);assert(LD32(config+0xc4e8)==19);}
 value=36;available=0;assert(direct(config)==-43);assert(LD32(config+0xc4e8)==19);available=1;
 enabled=2;assert(direct(config)==-43);enabled=1;
 assert(direct(0)==-43);assert(direct(config+8)==-43);assert(LD32(config+0xc4e8)==19);
 puts("Direct loader: all 37 intoxication values, Keep earned, invalid requests and config ownership passed.");
}
'''.replace('BRANCH',branch)
fixture=out/'intoxication.c';fixture.write_text(code,encoding='utf-8');compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler']
subprocess.run([compiler,'-O2','-I'+str(D),str(fixture),'-o',str(out/'intoxication.exe')],check=True);subprocess.run([str(out/'intoxication.exe')],check=True)
