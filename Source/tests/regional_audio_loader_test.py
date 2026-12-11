"""Exercise CRI's actual bank-load queue, including paths that bypass resources."""
from pathlib import Path
import json,re,subprocess
r=Path(__file__).resolve().parents[2]
m=json.loads((r/'Source/build-manifest.json').read_text())
p=r/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/vmnative60-candidate-1795225696329143100/main17-vmnative60.c'
s=p.read_text();s=s[s.index('void f_700027db40(Cpu *c) {'):];s=s[:s.index('\nvoid f_',1)]
calls=sorted(set(re.findall(r'\b(f_7000[0-9a-f]+)\(c\)',s)))
header=r'''#include "cpu.h"
#include <windows.h>
#include <assert.h>
#include <stdio.h>
static int language,kind,with_awb,calls;
static unsigned char slots[16*0x238],players[0x400];
int catherine_text_language_index(void){return language;}
int catherine_russian_assets(void){return 0;}
int asset_pak_russian_available(void){return 0;}
int asset_pak_russian_inner_path(const char*){return 0;}
int asset_pak_peek_profile(void){return 0;}
#include "regional_asset_paths.h"
unsigned astra_defer_auto_voice_completion(void){return 0;}
static void loaded(Cpu* c,int k){
 assert(k==kind);++calls;
 const char* bank=language>=5?"sound/voice.acb":"sound_JP/voice.acb";
 const char* awb=language>=5?"sound/voice.awb":"sound_JP/voice.awb";
 if(k==0)assert(!strcmp((const char*)(uintptr_t)c->x[1],bank));
 const char* stream=(const char*)(uintptr_t)c->x[k==2?1:3];
 if(with_awb)assert(stream&&!strcmp(stream,awb));
 else assert(!stream || !*stream);
 c->x[0]=0x1234;
}
'''
header+='\n'.join('void '+f+'(Cpu *c);' for f in calls)+'\n'
stubs='\n'.join('void '+f+'(Cpu *c){'+('loaded(c,0);' if f=='f_700038e0b0' else 'loaded(c,1);' if f=='f_700038e1b0' else 'loaded(c,2);' if f=='f_700035ff80' else 'c->x[0]=0;')+'}' for f in calls)
test=r'''
void rt_udf(Cpu*c,uint64_t pc){abort();}
int main(void){
 assert(VirtualAlloc((void*)0x7000ccb000ull,0x1000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
 ST64(0x7000ccb9e8ull,(uintptr_t)slots);ST64(0x7000ccb9d0ull,(uintptr_t)players);
 unsigned char stack[4096];
 for(language=0;language<8;++language)for(kind=0;kind<3;++kind)for(with_awb=0;with_awb<2;++with_awb){
  // A standalone stream requires a path; both bank-load forms allow none.
  if(kind==2&&!with_awb)continue;
  memset(slots,0,sizeof slots);calls=0;slots[0]=1;ST32((uintptr_t)slots+4,1);ST32((uintptr_t)slots+8,kind);
  strcpy((char*)slots+12,"sound_JP/voice.acb");
  if(with_awb)strcpy((char*)slots+0x10c,"sound_JP/voice.awb");
  Cpu c={0};c.sp=(uintptr_t)(stack+sizeof stack);f_700027db40(&c);
  assert(calls==1);assert(LD32((uintptr_t)slots+4)==3);
  assert(!strcmp((char*)slots+12,"sound_JP/voice.acb"));
 }
 puts("PASS actual CRI queue: disk banks, memory banks and standalone streams route correctly in all 8 languages");
}
'''
d=r/'Build/regional-audio-loader-test';d.mkdir(parents=True,exist_ok=True)
out=d/'queue.c';out.write_text(header+s+stubs+test)
exe=out.with_suffix('.exe')
subprocess.run([m['compiler'],'-std=c11','-D_CRT_SECURE_NO_WARNINGS','-O1','-UNDEBUG','-I'+str(r/'Source/imports/base/dev-start/runtime-nofn'),'-I'+str(r/'Source/imports/base/guest-timing/include'),str(out),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
