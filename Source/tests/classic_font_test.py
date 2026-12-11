"""Exercise real INI/menu transactions and executable-relative Classic font loading."""
from pathlib import Path
import json,shutil,subprocess,tempfile
r=Path(__file__).resolve().parents[2];d=r/'Build/classic-font-test';d.mkdir(parents=True,exist_ok=True)
source=d/'classic.cpp';source.write_text(r'''#include <cassert>
#include <cstdint>
#include <string>
#include "graphics_menu_settings.h"
extern "C" const void* catherine_classic_font_data(void);
static uint64_t region;
extern "C" uint64_t asset_pak_romfs_size(void){return region;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return region;}
extern "C" int asset_pak_peek_contains(const char*){return region==1;}
extern "C" int asset_pak_peek_profile(void){return region==12277427360ull?1:region==12973168572ull?2:0;}
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" const void* asset_pak_russian_font(void){return nullptr;}
int main(int argc,char**argv){
 assert(argc==5);region=std::stoull(argv[1]);bool expected=std::stoi(argv[2]),loaded=std::stoi(argv[3]),after=std::stoi(argv[4]);
 assert(catherine::host_settings().classic_font==expected);
 assert(bool(catherine_classic_font_data())==loaded);
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_CLASSIC_FONT,0)==int(expected));
 assert(catherine::graphics_menu_setting(PC_CLASSIC_FONT,1));
 assert(catherine::host_settings().classic_font!=expected);
 assert(!catherine::graphics_settings_pending());
 assert(bool(catherine_classic_font_data())==loaded); // Draft changes do not apply before Save.
 assert(catherine::save_config_settings());
 assert(bool(catherine_classic_font_data())==after);
 assert(catherine::end_config_settings());
 assert(catherine::host_settings().classic_font!=expected);
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_CLASSIC_FONT,1));
 catherine::end_config_settings();
 assert(catherine::host_settings().classic_font!=expected); // Discard restored draft.
}
''')
m=json.loads((r/'Source/build-manifest.json').read_text());u=next(u for u in m['units']if u['source'].endswith('/catherine_refresh.cpp'))
c=[v for v in u['command']if v!='-DNDEBUG'];exe=d/'classic.exe'
subprocess.run(c[:c.index('-c')]+[str(source),'-luser32','-o',str(exe)],check=True)
font=d/'CathAssets/Fonts/Chivo-Regular.ttf';font.parent.mkdir(parents=True,exist_ok=True);original=(r/'Source/CathAssets/Fonts/Chivo-Regular.ttf').read_bytes()
cases=[('',0,'en',False),('classicfont=false',0,'en',False),('classicfont=weird',0,'en',False)]
for lang in ['en','fr','de','it','es']:cases.append(('classicfont=true',0,lang,True))
cases += [('classicfont=true',1,'ru',True),('classicfont=true',12277427360,'ja',False),('classicfont=true',12973168572,'zh-TW',False),('classicfont=true',12973168572,'ko',False)]
with tempfile.TemporaryDirectory()as cwd:
 for option,region,lang,loaded in cases:
  (d/'catherine-settings.ini').write_text('[Catherine]\n'+option+'\nTextLanguage='+lang+'\n')
  font.write_bytes(original)
  subprocess.run([str(exe),str(region),str(option=='classicfont=true' and 1 or 0),str(int(loaded)),str(int(option!='classicfont=true' and region not in [12277427360,12973168572]))],cwd=cwd,check=True,timeout=10)
  assert 'classicfont='+('false'if option=='classicfont=true'else'true')in(d/'catherine-settings.ini').read_text()
 for data in [None,b'',original[:-1],original[:-1]+bytes([original[-1]^1]),b'x'*1000000]:
  (d/'catherine-settings.ini').write_text('[Catherine]\nclassicfont=true\nTextLanguage=en\n')
  if data is None:font.unlink(missing_ok=True)
  else:font.write_bytes(data)
  subprocess.run([str(exe),'0','1','0','0'],cwd=cwd,check=True,timeout=10)
print('PASS 17 Classic font cases: default/off, supported languages, CJK fallback, missing/corrupt font, menu save/discard and live Save semantics')
