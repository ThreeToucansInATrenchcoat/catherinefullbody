"""Compare actual Config caption/choice routing with the original game tables."""
from pathlib import Path
import json,subprocess,re
R=Path(__file__).resolve().parents[2];D=R/'Build/config-native-labels/caption-test';D.mkdir(parents=True,exist_ok=True)
s=(R/'Source/imports/base/dev-start/generated/include/config_menu_pc.h').read_text()
helper=s[s.index('static inline unsigned catherine_config_native_caption_language'):s.index('static int pc_config_text_language')]
a=s.index('    char16_t text[64] = {0};',s.index('static inline void pc_draw_text_encoded'))
b=s.index('    Cpu draw = *c;',a)
body=s[a:b]
code=r'''#include <cassert>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>
#include <fstream>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#endif
static int language,translated;
int catherine_text_language_index(){return language;}
unsigned catherine_pc_text_utf16(uint16_t* out,unsigned,const char*){++translated;out[0]='T';out[1]=0;return 1;}
'''+helper+r'''
static std::vector<char16_t> encode(const char* label,int localized){
'''+body+r'''
return {text,text+64};
}
int main(int argc,char**argv){assert(argc==2);
 const auto target=(void*)0x7000910000ull;
#ifdef _WIN32
 void* memory=VirtualAlloc(target,0x30000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
#else
 void* memory=mmap(target,0x30000,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);if(memory==MAP_FAILED)memory=nullptr;
#endif
 assert(memory==target);std::ifstream f(argv[1],std::ios::binary);f.seekg(0x910000);assert(f.read((char*)memory,0x30000));
 const unsigned stock[]={3,4,6,5,7,0,2,1};unsigned checks=0;
 for(language=0;language<8;++language){assert(catherine_config_native_caption_language()==stock[language]);++checks;
  const char* words[]={"On","Off","Normal"};
  for(unsigned i=0;i<3;++i){translated=0;auto out=encode(words[i],2);const auto* original=(const char16_t*)(0x700091f308ull+stock[language]*0x780ull+(9+i)*0x80ull);unsigned n=0;while(original[n])++n;assert(!memcmp(out.data(),original,(n+1)*2));assert(!translated);++checks;}
  translated=0;auto field=encode("Button Prompts",1);assert(field[0]=='T'&&translated==1);++checks;
  auto prompt=encode("Auto",0);assert(prompt[0]=='A'&&prompt[1]=='u'&&prompt[2]=='t'&&prompt[3]=='o');++checks;
 }
 language=6;
 for(const char* word:{"Auto","Windowed","None","Original","Top Right","Keyboard & Mouse"}){translated=0;auto out=encode(word,2);for(unsigned i=0;word[i];++i)assert(out[i]==(unsigned char)word[i]);assert(!translated);++checks;}
#ifdef _WIN32
 assert(VirtualFree(memory,0,MEM_RELEASE));
#else
 assert(!munmap(memory,0x30000));
#endif
 printf("%u actual-source stock-caption and consistent-choice cases passed across eight languages.\n",checks);
}
'''
(D/'test.cpp').write_text(code)
compiler=json.loads((R/'Source/build-manifest.json').read_text())['compiler'];exe=D/'test.exe'
subprocess.run([compiler,'-std=c++20','-O2','-D_CRT_SECURE_NO_WARNINGS',str(D/'test.cpp'),'-o',str(exe)],check=True)
subprocess.run([str(exe),str(R/'Build/japanese-compatibility/modules/west-main-unrelocated.bin')],check=True)
n=(R/'Source/imports/timing-audit/frame-advance-audit-2026-11-20/event-movie-fade-boundary-1795293775599735300/candidate/main1-gesture-stage-skip.c').read_text()
a=n.index('void f_7000030840(Cpu *c) {');b=n.index('\nvoid ',a+1);assert n[a:b].count('catherine_config_native_caption_language()')==15
assert 'if (config_tab == CATHERINE_CONFIG_GAME && c->x[23] < 2) c->x[1] = 0;'not in n
