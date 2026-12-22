"""Real font helpers switch the shared atlas and cached text without a restart."""
from pathlib import Path
import json,subprocess
r=Path(__file__).resolve().parents[2];d=r/'Build/classic-font-live-cache-test';d.mkdir(parents=True,exist_ok=True)
(d/'cpu.h').write_text(r'''#pragma once
#include <stdint.h>
#include <string.h>
typedef struct {uint64_t x[32];} Cpu;
static uint64_t test_font_read(uint64_t);
#define LD64(a) test_font_read((uint64_t)(a))
#define ST64(a,v) (*(uint64_t*)(uintptr_t)(a)=(uint64_t)(v))
''')
s=d/'live.c';s.write_text(r'''#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "live_language_font_guest.h"
static unsigned enabled,language,providers,builds,releases;
static uint64_t context[16],holder=(uint64_t)(uintptr_t)context;
static unsigned char original[0x2e0],alternate[0x2e0];
static uint64_t next_font=0x10000;
static const unsigned char original_font[16]={0,1,0,0};
static const uint16_t* expected_raw;
static uint64_t test_font_read(uint64_t address){
 if(address==0x7000cc9f98ull)return (uint64_t)(uintptr_t)&holder;
 return *(const uint64_t*)(uintptr_t)address;
}
const void* catherine_classic_font_data(void){return enabled?(void*)1:0;}
unsigned catherine_font_face_variant(void){return enabled;}
int asset_pak_russian_available(void){return 0;}
int catherine_text_language_index(void){return language>=9?0:language;}
int catherine_display_language_index(void){return language;}
int catherine_text_language_count(void){return 5;}
int catherine_russian_language_restart(void){return 0;}
int catherine_community_font(void){return enabled>2;}
uint64_t catherine_language_raw_text(uint64_t raw){return 0;}
void f_70000642c0(Cpu* c){
 assert(++providers==1);assert(c->x[0]==1234);
 *(uint64_t*)(alternate+0x10)=1234;c->x[0]=(uint64_t)(uintptr_t)alternate;
 catherine_classic_font_register(c->x[0]);
}
void f_70000686b0(Cpu* c){c->x[0]=77;}
void f_7000068870(Cpu* c){}
void f_700006e190(Cpu* c){++releases;}
void f_700006b160(Cpu* c){assert(c->x[1]==77);++builds;c->x[0]=next_font++;}
void f_700006b3b0(Cpu* c){f_700006b160(c);}
void f_700006ca80(Cpu* c){
 assert(expected_raw);assert(c->x[6]==0);
 const uint16_t* raw=(const uint16_t*)(uintptr_t)c->x[3];
 for(unsigned i=0;expected_raw[i];++i)assert(raw[i]==expected_raw[i]);
 ++builds;c->x[0]=next_font++;
}
int main(void){
 Cpu c={0};*(uint64_t*)(original+0x10)=1234;
 context[8]=(uint64_t)(uintptr_t)original;
 catherine_classic_font_register(context[8]);
 *(uint64_t*)(original+0x1e0)=(uint64_t)(uintptr_t)original_font;
 *(uint64_t*)(original+0x2c8)=(uint64_t)(uintptr_t)original_font;
 assert(catherine_classic_font_source(0,0)==original_font);
  assert(catherine_classic_font_source(0,1)==original_font);
 uint64_t args[8]={42,3,4,5,6,7,0,0};
 catherine_live_font_register(100,args,0,55,0);
 assert(catherine_live_font_for(&c,100)==100&&builds==0);
 enabled=1;uint64_t classic=catherine_live_font_for(&c,100);
 assert(classic!=100&&builds==1&&providers==1);
 assert(context[8]==(uint64_t)(uintptr_t)alternate);
 for(unsigned i=0;i<20;++i){
  enabled=0;assert(catherine_live_font_for(&c,100)==100);
  assert(context[8]==(uint64_t)(uintptr_t)original);
  assert(catherine_classic_font_source(0,0)==original_font);
  assert(catherine_classic_font_source(0,1)==original_font);
  enabled=1;assert(catherine_live_font_for(&c,100)==classic);
  assert(context[8]==(uint64_t)(uintptr_t)alternate);
 }
 assert(providers==1&&builds==1);
 uint16_t raw[]={'T','e','s','t',0},expected[]={'T','e','s','t',0};expected_raw=expected;
 args[3]=(uint64_t)(uintptr_t)raw;args[6]=123;
 enabled=0;catherine_live_font_register(200,args,0,0,2);
 raw[0]='X';enabled=1;assert(catherine_live_font_for(&c,200)!=200&&builds==2);
 language=1;assert(catherine_live_font_for(&c,100)!=classic&&builds==3);
 language=0;assert(catherine_live_font_for(&c,100)==classic&&builds==3);
 catherine_live_font_release(&c,200);assert(releases==1);
 catherine_live_font_release(&c,100);assert(releases==3);
 assert(catherine_live_font_for(&c,100)==100);
 // Overlay names share native English (zero), but every text handle must
 // have a different variant even if both languages use the same typeface.
 language=0;enabled=0;
 catherine_live_font_register(300,args,0,55,0);
 uint64_t choices[CATHERINE_LANGUAGE_OVERLAYS];
 for(unsigned pass=0;pass<2;++pass)for(unsigned i=0;i<CATHERINE_LANGUAGE_OVERLAYS;++i){
  language=9+i;
  uint64_t v=catherine_live_font_for(&c,300);
  if(!pass){assert(v!=300);choices[i]=v;for(unsigned j=0;j<i;++j)assert(v!=choices[j]);}
  else assert(v==choices[i]);
  enabled=language;
  assert(catherine_live_font_variant()<CATHERINE_FONT_VARIANTS);
  enabled=0;
 }
 catherine_live_font_release(&c,300);assert(releases==3+CATHERINE_LANGUAGE_OVERLAYS);
}
''')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['source'].endswith('/catherine_refresh.cpp'));clang=u['command'][0].replace('clang++','clang');exe=d/'live.exe'
subprocess.run([clang,'-O2','-I'+str(d),'-I'+str(r/'Source/imports/base/guest-timing/include'),str(s),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
print('PASS live font atlas selection, 20 round trips with one reusable provider, language variants, owned raw text and variant release')
