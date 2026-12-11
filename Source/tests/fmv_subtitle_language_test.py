"""Exercise the actual lifted FMV selector against the prepared native tables."""
from pathlib import Path
import json, subprocess
R=Path(__file__).resolve().parents[2]
D=R/'Build/fmv-subtitle-1.2.1';D.mkdir(exist_ok=True)
j=json.loads((R/'Source/build-manifest.json').read_text())
s=next(Path(u['source']).read_text() for u in j['units'] if Path(u['source']).name=='main5-candidate.c')
a=s.index('static inline unsigned catherine_movie_subtitle_language(void) {');b=s.index('\nvoid ',s.index('void f_70000f9700(Cpu *c) {')+1)
code=r'''#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"
static int selected;
int catherine_text_language_index(void){return selected;}
void catherine_prepare_movie_subtitles(void){}
uint64_t catherine_movie_subtitle_table(uint64_t a){return a;}
volatile int g_fnprof;
void fnprof_hit(uint64_t a,uint64_t b,uint64_t c){abort();}
void rt_dispatch(Cpu*c){abort();}
void rt_udf(Cpu*c,uint64_t pc){abort();}
'''+s[a:b]+r'''
int main(int argc,char**argv){
 assert(argc==2);
 void*image=VirtualAlloc((void*)0x7000000000ull,0x4000000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);assert(image==(void*)0x7000000000ull);
 FILE*f=fopen(argv[1],"rb");assert(f);assert(fread(image,1,63758336,f)==63758336);fclose(f);
 // Keep the canonical module in English, as the regional adapters do.
 ST64(0x7000cc9068ull,0x7003f00000ull);ST32(0x7003f00000ull,3);
 const uint64_t tables[]={LD64(0x7000cca658ull),LD64(0x7000cca660ull),LD64(0x7000cca670ull),LD64(0x7000cca668ull),LD64(0x7000cca678ull),0,0x7000a8a718ull,0x7000a72e38ull,LD64(0x7000cca658ull)};
 unsigned checks=0;
 for(selected=0;selected<9;++selected){
  unsigned nonempty=0;
  for(unsigned movie=0;movie<600;++movie){
   uint64_t expected=0;
   if(tables[selected])for(unsigned i=0;i<60;++i){uint64_t row=tables[selected]+0x648ull*i;if(LD32(row)==movie){uint64_t q=row+8;if(!(LD32(q)==0xffffffffu&&LD32(q+4)==0xffffffffu&&!LD64(q+8)))expected=q;break;}}
   Cpu c={0};c.x[0]=movie;f_70000f9700(&c);assert(LD64(0x7000d087f0ull)==expected);++checks;
   if(expected&&LD64(expected+8))++nonempty;
  }
  if(selected!=5)assert(nonempty>40);
  Cpu c={0};c.x[0]=2;f_70000f9700(&c);uint64_t q=LD64(0x7000d087f0ull);
  printf("language %d: %u movies with subtitles; movie 2: %s\n",selected,nonempty,q?(const char*)(uintptr_t)LD64(q+8):"embedded Japanese USM subtitles");
 }
 printf("PASS: %u native movie/language selections, canonical module held in English.\n",checks);
 VirtualFree(image,0,MEM_RELEASE);
}
'''
(D/'selector.c').write_text(code)
subprocess.run([j['compiler'],'-O2','-D_CRT_SECURE_NO_WARNINGS','-I'+str(R/'Source/imports/reference/runtime'),str(D/'selector.c'),'-o',str(D/'selector.exe')],check=True)
subprocess.run([str(D/'selector.exe'),str(R/'Build/japanese-compatibility/modules/main.image')],check=True)

# Also exercise the production Russian-pak fallback, including in-place text edits.
h=(R/'Source/imports/base/guest-timing/include/pc_live_language_assets.h').read_text()
a=h.index('extern "C" uint64_t catherine_movie_subtitle_table(');b=h.index('\nextern "C"',a+1)
fallback=r'''#include <array>
#include <vector>
#include <mutex>
#include <cstring>
#include <cstdio>
#include <cassert>
#include <cstdint>
static int language;
int catherine_text_language_index(){return language;}
int asset_pak_russian_available(){return 0;}
namespace catherine::russian_language {
struct Main {void* data;size_t size;};
static Main image;
bool available(){return true;}
Main& original(){return image;}
uint64_t russian_address(unsigned){return 0;}
}
'''+h[a:b]+r'''
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 std::vector<uint8_t> bytes(63758336);assert(fread(bytes.data(),1,bytes.size(),f)==bytes.size());fclose(f);
 catherine::russian_language::image={bytes.data(),bytes.size()};unsigned checks=0;
 for(int column=0;column<5;++column){language=column;
  uint64_t table;memcpy(&table,bytes.data()+0xcca658+8*language,8);
  auto* copy=(const uint8_t*)(uintptr_t)catherine_movie_subtitle_table(table);
  assert((uintptr_t)copy!=table);assert(copy==(const uint8_t*)(uintptr_t)catherine_movie_subtitle_table(table));
  for(unsigned movie=0;movie<60;++movie)for(unsigned cue=0;cue<100;++cue){
   size_t off=movie*0x648+8+16*cue;
   assert(!memcmp(copy+off,bytes.data()+table-0x7000000000ull+off,8));
   uint64_t original,text;memcpy(&original,bytes.data()+table-0x7000000000ull+off+8,8);memcpy(&text,copy+off+8,8);
   if(original>=0x7000000000ull&&original-0x7000000000ull<bytes.size()){
    assert(text==(uintptr_t)(bytes.data()+original-0x7000000000ull));
    assert(!strcmp((const char*)(uintptr_t)text,(const char*)bytes.data()+original-0x7000000000ull));
   }else assert(text==original);
   ++checks;
  }
  language=8;assert(catherine_movie_subtitle_table(table)==table);language=column;
 }
 assert(catherine_movie_subtitle_table(0)==0);
 printf("PASS: %u Western cue slots preserved separately from the Russian module.\n",checks);
}
'''
(D/'fallback.cpp').write_text(fallback)
subprocess.run([j['compiler'],'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',str(D/'fallback.cpp'),'-o',str(D/'fallback.exe')],check=True)
subprocess.run([str(D/'fallback.exe'),str(R/'Build/japanese-compatibility/modules/main.image')],check=True)
