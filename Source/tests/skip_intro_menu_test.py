"""Verify Skip Intro defaults, Config save/discard and next-launch loading."""
from pathlib import Path
import configparser,json,subprocess
root=Path(__file__).resolve().parents[2]
build=root/'Build/skip-intro-menu-test';build.mkdir(parents=True,exist_ok=True)
source=build/'skip.cpp'
source.write_text(r'''#include <cassert>
#include <cstdlib>
#include <cstdint>
#include "graphics_menu_settings.h"
extern "C" int catherine_skip_startup_logos(void);
extern "C" uint64_t asset_pak_romfs_size(void){return 0;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return 0;}
extern "C" int asset_pak_peek_contains(const char*){return 0;}
extern "C" int asset_pak_peek_profile(void){return 0;}
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" const void* asset_pak_russian_font(void){return nullptr;}
int main(int argc,char**argv){
 assert(argc==3);const bool expected=atoi(argv[1]);
 assert(catherine::host_settings().skip_startup_logos==expected);
 assert(catherine_skip_startup_logos()==expected);
 if(atoi(argv[2])==0)return 0;
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,0)==expected);
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,1));
 assert(catherine::host_settings().skip_startup_logos!=expected);
 assert(!catherine::graphics_settings_pending());
 catherine::end_config_settings();
 assert(catherine::host_settings().skip_startup_logos==expected);
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,-1));
 assert(catherine::save_config_settings());catherine::end_config_settings();
 assert(catherine::host_settings().skip_startup_logos!=expected);
 // This launch's startup decision stays fixed; saved choice applies next time.
 assert(catherine_skip_startup_logos()==expected);
}
''',encoding='utf-8')
manifest=json.loads((root/'Source/build-manifest.json').read_text())
unit=next(u for u in manifest['units']if u['source'].endswith('/catherine_refresh.cpp'))
command=[v for v in unit['command']if v!='-DNDEBUG'];exe=build/'skip.exe'
subprocess.run(command[:command.index('-c')]+[str(source),'-luser32','-o',str(exe)],check=True)
for value,expected in [(None,False),('false',False),('bad',False),('true',True)]:
 ini=build/'catherine-settings.ini'
 ini.write_text('[Catherine]\n'+('SkipStartupLogos='+value+'\n'if value else ''),encoding='utf-8')
 subprocess.run([str(exe),str(int(expected)),'1'],check=True)
 saved=configparser.ConfigParser();saved.read(ini,encoding='utf-8')
 assert saved['Catherine'].getboolean('SkipStartupLogos')!=expected
 subprocess.run([str(exe),str(int(not expected)),'0'],check=True)
print('PASS Skip Intro: default Off, malformed input, saved On/Off, discard and next-launch reload')
