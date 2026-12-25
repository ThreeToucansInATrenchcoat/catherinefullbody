"""Exercise the actual Config UTF-8 literal decoder without starting the game."""
from pathlib import Path
import json,os,subprocess
root=Path(__file__).resolve().parents[2]
source=(root/'Source/imports/base/dev-start/generated/include/config_menu_pc.h').read_text()
helper=source[source.index('static inline void pc_literal_utf16'):source.index('static inline void pc_draw_text_encoded')]
out=root/'Build/config-utf8-literal-test';out.mkdir(exist_ok=True)
start=source.index('    char16_t text[192] = {0};',source.index('static inline void pc_draw_text_encoded'))
body=source[start:source.index('    Cpu draw = *c;',start)]
stubs=r'''
static char16_t choice[192];
static int catherine_regional_text_language(){return 1;}
static unsigned catherine_config_native_caption_language(){return 0;}
static int catherine_russian_assets(){return 0;}
static unsigned long long catherine_language_raw_text(unsigned long long){return 0;}
static unsigned catherine_pc_text_utf16(uint16_t* p,unsigned n,const char* s){pc_literal_utf16((char16_t*)p,n,s);return 0;}
static void decode_choice(const char* label,int localized) {
'''+body+'\nmemcpy(choice,text,sizeof text);\n}\n'
(out/'test.cpp').write_text('#include <cassert>\n#include <cstdint>\n#include <cstring>\n'+helper+stubs+r'''
int main(){
 char16_t text[32]={};
 decode_choice("Portugu\xc3\xaa" "s (BR)",2);assert(choice[7]==0xea&&choice[8]=='s');
 pc_literal_utf16(text,32,"Portugu\xc3\xaa" "s (BR)");
 assert(text[7]==0xea&&text[8]=='s'&&text[14]==0);
 pc_literal_utf16(text,32,"T\xc3\xbc" "rk\xc3\xa7" "e");
 assert(text[1]==0xfc&&text[4]==0xe7&&text[5]=='e'&&text[6]==0);
 pc_literal_utf16(text,32,"\xf0\x9f\x98\x80");
 assert(text[0]==0xd83d&&text[1]==0xde00&&text[2]==0);
 text[2]=0x5555;
 pc_literal_utf16(text,2,"\xf0\x9f\x98\x80");
 assert(text[0]==0&&text[2]==0x5555);
 pc_literal_utf16(text,3,"abcd");
 assert(text[0]=='a'&&text[1]=='b'&&text[2]==0);
}
''')
compiler=json.loads((root/'Source/build-manifest.json').read_text())['compiler'] if os.name=='nt' else os.environ.get('CXX','clang++')
exe=out/('test.exe' if os.name=='nt' else 'test')
subprocess.run([compiler,'-std=c++20','-O2',str(out/'test.cpp'),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
print('PASS UTF-8 language names, supplementary characters and bounded literal decoding')
