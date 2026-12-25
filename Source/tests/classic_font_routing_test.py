"""Classic glyph routing keeps proportional Latin/Cyrillic and native symbol fallback."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2];d=r/'Build/classic-font-routing-test';d.mkdir(parents=True,exist_ok=True)
s=d/'routing.c';s.write_text(r'''#include <assert.h>
#include <stdlib.h>
#include <stdint.h>
typedef struct { uint64_t x[32]; } Cpu;
#define LD64(address) (*(const uint64_t*)(uintptr_t)(address))
#define ST64(address,value) (*(uint64_t*)(uintptr_t)(address)=(value))
#include "asian_font_guest.h"
static int enabled;
int asset_pak_russian_available(void){return 0;}
int catherine_community_font(void){return enabled>=9;}
unsigned catherine_font_face_variant(void){return enabled;}
const void* catherine_classic_font_data(void){return enabled?(void*)1:0;}
int catherine_text_language_index(void){return 8;}
int main(int argc,char**argv){
 assert(argc==2);enabled=atoi(argv[1]);
 const uint64_t owner=0x100000;
 catherine_asian_font_register(owner);
 for(unsigned code=0x20;code<0x7f;++code){
  assert(catherine_classic_font_supports(code));
  assert(catherine_asian_font_context(owner+0x1f8,code)==owner+(enabled?0x110:0x1f8));
 }
 for(unsigned code=0x410;code<=0x44f;++code){
  assert(catherine_classic_font_supports(code));
  assert(catherine_asian_font_context(owner+0x1f8,code)==owner+(enabled?0x110:0x1f8));
 }
 assert(catherine_classic_font_supports(0x401)&&catherine_classic_font_supports(0x451));
 for(unsigned code=0x4e00;code<0x4f00;++code){
  assert(!catherine_classic_font_supports(code));
  assert(catherine_asian_font_context(owner+0x1f8,code)==owner+0x1f8);
 }
 assert(catherine_asian_font_context(0x987654,0x410)==0x987654);
 unsigned faces[]={11,12,14,15,17},ends[]={0x37cf,0x3609,0x37e8,0x36d2,0x34f0};
 for(unsigned i=0;i<5;++i) {
  enabled=faces[i];
  assert(catherine_classic_font_supports(0x3400));
  assert(catherine_classic_font_supports(ends[i]));
  assert(!catherine_classic_font_supports(ends[i]+1));
  assert(!catherine_classic_font_supports(0x4e00));
  assert(!catherine_classic_font_supports(0x30ab));
 }
}
''')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['source'].endswith('/catherine_refresh.cpp'));c=u['command'];clang=c[0].replace('clang++','clang');exe=d/'routing.exe'
subprocess.run([clang,'-O2','-I'+str(r/'Source/imports/base/guest-timing/include'),'-I'+str(r/'Source/imports/timing-audit/astra-dialogue-generated/runtime-nofn'),str(s),'-o',str(exe)],check=True)
for enabled in ['0','1']:subprocess.run([str(exe),enabled],check=True)
print('PASS Classic Latin/Cyrillic proportional face routing, default/native fallback, CJK and unrecognized font contexts')
