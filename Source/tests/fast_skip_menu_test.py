"""Verify Fast Skip defaults, Config save/discard and live application."""
from pathlib import Path
import configparser,json,subprocess
root=Path(__file__).resolve().parents[2]
build=root/'Build/fast-skip-menu-test';build.mkdir(parents=True,exist_ok=True)
source=build/'skip.cpp'
source.write_text(r'''#include <cassert>
#include <cstdlib>
#include <cstdint>
#include "graphics_menu_settings.h"
extern "C" int catherine_fast_cutscene_skip(void);
extern "C" uint64_t asset_pak_romfs_size(void){return 0;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return 0;}
extern "C" int asset_pak_peek_contains(const char*){return 0;}
int main(int argc,char**argv){
 assert(argc==3);const bool expected=atoi(argv[1]);
 assert(catherine::host_settings().fast_cutscene_skip==expected);
 assert(catherine_fast_cutscene_skip()==expected);
 if(atoi(argv[2])==0)return 0;
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_FAST_CUTSCENE_SKIP,0)==expected);
 assert(catherine::graphics_menu_setting(PC_FAST_CUTSCENE_SKIP,1));
 assert(catherine::host_settings().fast_cutscene_skip!=expected);
 assert(!catherine::graphics_settings_pending());
 catherine::end_config_settings();
 assert(catherine::host_settings().fast_cutscene_skip==expected);
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_FAST_CUTSCENE_SKIP,-1));
 assert(catherine::save_config_settings());catherine::end_config_settings();
 assert(catherine::host_settings().fast_cutscene_skip!=expected);
 // Saving applies this gameplay setting immediately.
 assert(catherine_fast_cutscene_skip()!=expected);
}
''',encoding='utf-8')
manifest=json.loads((root/'Source/build-manifest.json').read_text())
unit=next(u for u in manifest['units']if u['source'].endswith('/catherine_refresh.cpp'))
command=[v for v in unit['command']if v!='-DNDEBUG'];exe=build/'skip.exe'
subprocess.run(command[:command.index('-c')]+[str(source),'-luser32','-o',str(exe)],check=True)
for value,expected in [(None,True),('false',False),('bad',True),('true',True)]:
 ini=build/'catherine-settings.ini'
 ini.write_text('[Catherine]\n'+('FastCutsceneSkip='+value+'\n'if value else ''),encoding='utf-8')
 subprocess.run([str(exe),str(int(expected)),'1'],check=True)
 saved=configparser.ConfigParser();saved.read(ini,encoding='utf-8')
 assert saved['Catherine'].getboolean('FastCutsceneSkip')!=expected
 subprocess.run([str(exe),str(int(not expected)),'0'],check=True)
print('PASS Fast Skip: default On, malformed input, saved On/Off, discard and live reload')
