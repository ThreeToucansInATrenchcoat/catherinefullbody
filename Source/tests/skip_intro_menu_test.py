"""Verify Skip Intro defaults, Config save/discard and next-launch loading."""
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'tools'))
from settings_ini_check import compile_settings_test
import configparser,subprocess
root=Path(__file__).resolve().parents[2]
build=root/'Build/skip-intro-menu-test';build.mkdir(parents=True,exist_ok=True)
source=build/'skip.cpp'
source.write_text(r'''#include <cassert>
#include <cstdlib>
#include <cstdint>
#include "graphics_menu_settings.h"
extern "C" int catherine_skip_startup_logos(void);
extern "C" int catherine_disable_cutscene_watermark(void);
extern "C" int catherine_cutscene_subtitles(void);
extern "C" int catherine_fmv_subtitles(void);
extern "C" unsigned catherine_audio_levels(void);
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
 const bool saved=atoi(argv[2])==0;
 assert(catherine_disable_cutscene_watermark()==saved);
 assert(catherine_cutscene_subtitles()!=saved);
 assert(catherine_fmv_subtitles()!=saved);
 assert(catherine_audio_levels()==(saved?(35|(15<<8)):0x6464));
 if(saved)return 0;
 catherine::begin_config_settings();
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,0)==expected);
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,1));
 assert(catherine::host_settings().skip_startup_logos!=expected);
 assert(catherine::graphics_menu_setting(PC_CUTSCENE_SUBTITLES,1));
 assert(!catherine::host_settings().cutscene_subtitles && catherine::host_settings().fmv_subtitles);
 assert(catherine_cutscene_subtitles());
 assert(catherine::graphics_menu_setting(PC_VOICE_VOLUME,1));
 assert(catherine::graphics_menu_setting(PC_MUSIC_VOLUME,-1));
 assert(catherine_audio_levels()==(95|(100<<8)));
 assert(catherine::graphics_menu_setting(PC_VOICE_VOLUME,100));
 assert(catherine::graphics_menu_setting(PC_VOICE_VOLUME,-1));
 assert(catherine_audio_levels()==95);
 assert(!catherine::graphics_settings_pending());
 catherine::end_config_settings();
 assert(catherine::host_settings().skip_startup_logos==expected);
 catherine::begin_config_settings();
 assert(catherine_audio_levels()==0x6464);
 assert(catherine::graphics_menu_setting(PC_MUSIC_VOLUME,135));
 assert(catherine::graphics_menu_setting(PC_VOICE_VOLUME,115));
 assert(catherine::host_settings().cutscene_subtitles);
 assert(catherine::graphics_menu_setting(PC_DISABLE_CUTSCENE_WATERMARK,1));
 assert(catherine::graphics_menu_setting(PC_FMV_SUBTITLES,100));
 assert(catherine::host_settings().cutscene_subtitles && !catherine::host_settings().fmv_subtitles);
 assert(catherine::graphics_menu_setting(PC_CUTSCENE_SUBTITLES,100));
 assert(catherine::graphics_menu_setting(PC_SKIP_INTRO,-1));
 assert(catherine::save_config_settings());catherine::end_config_settings();
 assert(catherine::host_settings().skip_startup_logos!=expected);
 assert(catherine_disable_cutscene_watermark());
 assert(!catherine_cutscene_subtitles() && !catherine_fmv_subtitles());
 // This launch's startup decision stays fixed; saved choice applies next time.
 assert(catherine_skip_startup_logos()==expected);
}
''',encoding='utf-8')
exe=build/'skip.exe'
compile_settings_test(source, exe)
for value,expected in [(None,False),('false',False),('bad',False),('true',True)]:
 ini=build/'catherine-settings.ini'
 ini.write_text('[Catherine]\n'+('SkipStartupLogos='+value+'\n'if value else ''),encoding='utf-8')
 subprocess.run([str(exe),str(int(expected)),'1'],check=True)
 saved=configparser.ConfigParser();saved.read(ini,encoding='utf-8')
 assert saved['Catherine'].getboolean('SkipStartupLogos')!=expected
 subprocess.run([str(exe),str(int(not expected)),'0'],check=True)
print('PASS Skip Intro: default Off, malformed input, saved On/Off, discard and next-launch reload')
