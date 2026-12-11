"""Old FastCutsceneSkip entries cannot enable a shortcut or a Config row."""
from pathlib import Path
import configparser,json,subprocess
root=Path(__file__).resolve().parents[2]
out=root/'Build/retired-fast-skip-test';out.mkdir(parents=True,exist_ok=True)
source=out/'settings.cpp'
source.write_text(r'''#include <cassert>
#include "graphics_menu_settings.h"
extern "C" uint64_t asset_pak_romfs_size(void){return 0;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return 0;}
extern "C" int asset_pak_peek_contains(const char*){return 0;}
extern "C" int asset_pak_peek_profile(void){return 0;}
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" const void* asset_pak_russian_font(void){return nullptr;}
int main(){
 assert(catherine::host_settings().fps==240);
 assert(catherine::host_settings().skip_startup_logos);
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO+1,1)==-1);
 catherine::begin_config_settings();assert(catherine::save_config_settings());catherine::end_config_settings();
 assert(catherine::host_settings().fps==240);
 assert(catherine::host_settings().skip_startup_logos);
}
''',encoding='utf-8')
manifest=json.loads((root/'Source/build-manifest.json').read_text())
unit=next(u for u in manifest['units']if u['source'].endswith('/catherine_refresh.cpp'))
command=[v.replace('C:/catherine/recomp/',root.as_posix()+'/') for v in unit['command']if v!='-DNDEBUG']
exe=out/'settings.exe'
subprocess.run(command[:command.index('-c')]+[str(source),'-luser32','-o',str(exe)],check=True)
for value in ('true','false','bad'):
 ini=out/'catherine-settings.ini';ini.write_text('[Catherine]\nFps=240\nSkipStartupLogos=true\nFastCutsceneSkip='+value+'\n',encoding='utf-8')
 subprocess.run([str(exe)],check=True)
 saved=configparser.ConfigParser();saved.read(ini,encoding='utf-8')
 assert not saved.has_option('Catherine','FastCutsceneSkip')
 assert saved['Catherine'].getint('Fps')==240 and saved['Catherine'].getboolean('SkipStartupLogos')
print('PASS: retired Fast Skip INI values ignored and removed on save; other settings preserved; no Config row.')
