from pathlib import Path
import json,subprocess
R=Path(__file__).resolve().parents[2];D=R/'Build/config-followups';D.mkdir(exist_ok=True)
s=(R/'Source/imports/base/dev-start/generated/include/config_menu_pc.h').read_text(encoding='utf-8');s=s[s.index('static uint64_t pc_voice_reload_menu;'):s.index('unsigned catherine_pc_display_dialog;')]
code=r'''#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <assert.h>
struct Cpu {uint64_t x[32];};
#define LD32(a) (*(uint32_t*)(uintptr_t)(a))
#define ST8(a,v) (*(uint8_t*)(uintptr_t)(a)=(v))
static unsigned calls;
void f_700027b9a0(Cpu* c){const unsigned char* r=(const unsigned char*)(uintptr_t)c->x[0];unsigned id=LD32(r+4);assert(id<16);uint64_t bank=0x7003198dc0ull+id*0x228ull;memcpy((void*)(uintptr_t)(bank+8),r,0x220);LD32(bank)=1;++calls;}
'''+s+r'''
int main(){assert(VirtualAlloc((void*)0x7003190000ull,0x10000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
 const char* names[]={"bgm","system","pzl_char_01","pzl_boss_7","pzl_voice","evv_acb/evv_01_11","lounge_voice","bar","env","pzl_se","rapunzel_voice","trial","odoriba"};
 const bool speech[]={false,false,true,true,true,true,true,false,false,false,true,true,true};
 Cpu c{};unsigned char menu[0x200]={};unsigned checks=0;
 for(unsigned japanese=0;japanese<2;++japanese){
  for(unsigned slot=0;slot<13;++slot){uint64_t b=0x7003198dc0ull+slot*0x228ull;memset((void*)(uintptr_t)b,0,0x228);LD32(b)=3;LD32(b+12)=slot;
   sprintf((char*)(uintptr_t)(b+16),"%s%s.acb",japanese?"sound/":"sound_JP/",names[slot]);sprintf((char*)(uintptr_t)(b+272),"%s%s.awb",japanese?"sound/":"sound_JP/",names[slot]);}
  calls=0;pc_config_live_voice_begin(&c,(uintptr_t)menu,japanese);assert(calls==8);assert(pc_config_live_voice_wait((uintptr_t)menu));
  for(unsigned slot=0;slot<13;++slot){uint64_t b=0x7003198dc0ull+slot*0x228ull;char expected[256];
   sprintf(expected,"%s%s.acb",(speech[slot]?japanese:!japanese)?"sound_JP/":"sound/",names[slot]);assert(!strcmp(expected,(char*)(uintptr_t)(b+16)));
   sprintf(expected,"%s%s.awb",(speech[slot]?japanese:!japanese)?"sound_JP/":"sound/",names[slot]);assert(!strcmp(expected,(char*)(uintptr_t)(b+272)));
   assert(LD32(b)==(speech[slot]?1u:3u));assert(LD32(b+12)==slot);LD32(b)=3;++checks;}
  assert(!pc_config_live_voice_wait((uintptr_t)menu));assert(menu[0x17c]==japanese);
  calls=0;pc_config_live_voice_begin(&c,(uintptr_t)menu,japanese);assert(calls==0);assert(!pc_config_live_voice_wait((uintptr_t)menu));
 }
 puts("PASS: actual live voice reload switches character, boss, landing, trial and dialogue banks both ways; preserves music/effects and bank IDs.");
}
'''
p=D/'live_voice_reload.cpp';p.write_text(code,encoding='utf-8');m=json.loads((R/'Source/build-manifest.json').read_text());exe=p.with_suffix('.exe');subprocess.run([m['linker'],'-std=c++20','-O2',str(p),'-o',str(exe)],check=True);subprocess.run([str(exe)],check=True)
