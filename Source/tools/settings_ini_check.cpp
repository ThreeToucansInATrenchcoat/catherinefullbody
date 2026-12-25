#include "catherine_settings_win.h"
#include "config_pc_host.h"
#include "graphics_menu_settings.h"
#include "catherine_shadow_quality.h"
#include "catherine_refresh_policy.h"
#include "catherine_refresh.h"
#include "pc_localization.h"
#include <array>
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

extern "C" unsigned catherine_legacy_intro_flags(void);
extern "C" const void* catherine_classic_font_data(void);
extern "C" int catherine_title_mouse_enabled();
extern "C" void catherine_menu_cursor_set(unsigned, int);
extern "C" int asset_pak_russian_available(void){return 0;}
extern "C" const void* asset_pak_russian_font(void){return nullptr;}
static uint64_t fixture_romfs_size;
static int fixture_profile;
extern "C" int asset_pak_peek_profile(void){return fixture_profile;}
extern "C" uint64_t asset_pak_romfs_size(void) { return fixture_romfs_size; }
extern "C" int asset_pak_contains(const char*) { return fixture_romfs_size==15118344896ull; }
extern "C" uint64_t asset_pak_peek_romfs_size(void){return fixture_romfs_size;}
extern "C" int asset_pak_peek_contains(const char* name){return asset_pak_contains(name);}
using namespace catherine;
using Game = std::array<unsigned char, 0x9b60>;

static Game native_fixture() {
    Game game{};
    game[0x9b58] = 1;
    game[0x2f7] = 1;
    game[0x2f8] = 1;
    game[0x2fb] = static_cast<unsigned char>(-40);
    return game;
}

static void check_persisted(const HostSettings& s) {
    assert(s.fps == 120 && s.fullscreen && s.window_height == 1440 && s.anti_aliasing == 4);
    assert(s.movie_interpolation == 240 && s.button_prompts == 3);
    assert(s.input_devices[0] == "keyboard" && s.input_devices[1] == "qa:Pad 2");
    assert(s.movement_preset == 1 && s.swap_sticks && s.keyboard[0] == 91);
    assert(s.player2.movement_preset == 2 && s.player2.swap_sticks && s.player2.keyboard[2] == 'T');
    assert(s.keyboard[16] == 0 && s.player2.keyboard[17] == 303);
    assert(s.bindings == 0xfedcba9876543021ull && s.player2.bindings == kIdentityBindings);
    assert(!catherine_dev_enabled());
}

int main(int argc, char** argv) {
    assert(argc == 2);
    const std::string mode = argv[1];
    if(mode.rfind("regional-community-",0)==0) {
        fixture_profile=mode.back()=='1'?1:2;
        auto initial=host_settings();
        const int overlay=catherine_display_language_index();
        assert(overlay>=9&&overlay<19&&initial.text_language==overlay);
        assert(catherine_text_language_index()==(fixture_profile==1?5:6));
        assert(catherine_text_language_count()==(fixture_profile==1?11:12));
        assert(catherine_classic_font_data()!=nullptr);
        assert(catherine_russian_language_restart());
        begin_config_settings();
        auto changed=initial;changed.text_language=fixture_profile==1?5:6;
        assert(store_host_settings(changed));
        assert(save_config_settings());
        assert(catherine_display_language_index()==overlay);
        assert(host_settings().text_language==changed.text_language);
        assert(end_config_settings());
        return 0;
    }
    if(mode=="ru-community" || mode=="ru-legacy"){
        assert(host_settings().text_language==(mode=="ru-community"?18:8));
        return 0;
    }
    if(mode=="camera-save"){
        auto start=host_settings();assert(start.camera_preset==0);
        begin_bindings_settings();auto draft=bindings_settings();draft.camera_preset=2;draft.player2.camera_preset=1;
        assert(store_bindings_draft(draft)&&bindings_settings_dirty());
        assert(host_settings().camera_preset==0);discard_bindings_settings();assert(!bindings_settings_dirty());
        begin_bindings_settings();assert(store_bindings_draft(draft));assert(save_bindings_settings());
        assert(host_settings().camera_preset==2&&host_settings().player2.camera_preset==0);
        discard_bindings_settings();begin_bindings_settings(1);draft=bindings_settings();draft.player2.camera_preset=1;
        assert(store_bindings_draft(draft)&&save_bindings_settings());return 0;
    }
    if(mode=="camera-load"){
        const auto loaded=host_settings();assert(loaded.camera_preset==2&&loaded.player2.camera_preset==1);return 0;
    }
    if(mode=="japanese-profile")fixture_profile=1;
    if(mode.rfind("asian-profile-",0)==0)fixture_profile=2;
    if(mode.rfind("russian-profile-",0)==0)fixture_romfs_size=15118344896ull;
    auto s = host_settings();
    if(mode.rfind("russian-profile-",0)==0){int expected=std::stoi(mode.substr(16));assert(catherine_text_language_index()==expected&&s.text_language==expected);if(expected==8)assert(std::string(catherine_pc_localize("Text Language"))=="\u042f\u0437\u044b\u043a \u0442\u0435\u043a\u0441\u0442\u0430");return 0;}
    if(mode=="japanese-profile" || mode.rfind("asian-profile-",0)==0) {
        // Old regional INIs used 0 to reach sound/. The runtime must now use
        // Japanese semantics, without touching the save's Catherine choice.
        unsigned char regional_game[0xd000]={};
        regional_game[0xc914]=9;
        catherine_load_native_config(regional_game,1);
        assert(regional_game[0x301]==1 && regional_game[0xc914]==9);
        assert(catherine_save_native_config(regional_game,1));
        regional_game[0x301]=0;
        catherine_load_native_config(regional_game,1);
        assert(regional_game[0x301]==1 && regional_game[0xc914]==9);
    }

    if(mode.rfind("skip-startup-",0)==0){
        const bool expected=mode.back()=='1';
        assert(bool(catherine_skip_startup_logos())==expected);
        auto edited=s;edited.fps=120;assert(store_host_settings(edited));
        assert(bool(catherine_skip_startup_logos())==expected);
        return 0;
    }
    if(mode=="fps-default"||mode=="fps-invalid"||mode=="fps-custom"){
        const bool custom=mode=="fps-custom";
        assert(s.fps_counter==(custom?4:0));
        assert(requested_fps_counter()==s.fps_counter);
        const auto style=fps_counter_style();
        assert(style.size==(custom?36:28)&&style.color==(custom?0x00ffffffu:0xffff00ffu));
        assert(style.font==(custom?"Consolas":"Fraps"));
        begin_config_settings();auto edited=s;edited.fps_counter=2;assert(store_host_settings(edited));
        assert(requested_fps_counter()==s.fps_counter);apply_graphics_settings();assert(requested_fps_counter()==2);
        assert(end_config_settings());assert(requested_fps_counter()==s.fps_counter);
        assert(store_host_settings(s));
        return 0;
    }
    auto game = native_fixture();
    if(mode=="graphics-live-draft") {
        const auto original=active_graphics_settings();const auto version=graphics_settings_version();
        const auto path=std::filesystem::current_path()/"catherine-settings.ini";
        const auto bytes=[](const auto& path){std::ifstream f(path);return std::string(std::istreambuf_iterator<char>(f),{});};
        { std::ofstream ini(path,std::ios::app);ini<<"\n[Updater]\nSkippedVersion=v2.0.1\n"; }
        const auto previous_file=bytes(path);
        begin_config_settings();
        for(auto [field,choice]:{std::pair{PC_VSYNC,1},std::pair{PC_INTERNAL_RESOLUTION,3},std::pair{PC_SHADOW_RESOLUTION,1},
                std::pair{PC_SHADOW_FILTERING,0},std::pair{PC_ANISOTROPIC_FILTERING,3},std::pair{PC_DOF_QUALITY,2},
                std::pair{PC_DISTORTION_FILTER,0},std::pair{PC_SUPERSAMPLING,1}})assert(graphics_menu_setting(field,100+choice));
        auto draft=host_settings();draft.anti_aliasing=3;draft.movie_interpolation=120;assert(store_host_settings(draft));
        assert(graphics_settings_pending()&&same_graphics_settings(active_graphics_settings(),original));
        assert(graphics_settings_version()==version&&bytes(path)==previous_file);
        assert(!save_config_settings()&&bytes(path)==previous_file);
        apply_graphics_settings();assert(!graphics_settings_pending()&&same_graphics_settings(active_graphics_settings(),draft));
        assert(graphics_settings_version()>version&&requested_post_anti_aliasing()==2);
        assert(catherine_requested_movie_interpolation()==120&&catherine_shadow_resolution_setting()==2048);
        assert(!requested_shadow_filtering()&&!requested_distortion_filter()&&requested_supersampling());
        assert(catherine_depth_of_field_scale()==50&&requested_anisotropic_filtering_level()==4);
        assert(requested_presentation_settings()&1);assert(bytes(path)==previous_file);
        restore_graphics_settings(original);assert(same_graphics_settings(host_settings(),original));
        assert(same_graphics_settings(active_graphics_settings(),original)&&bytes(path)==previous_file);
        assert(store_host_settings(draft));apply_graphics_settings();assert(save_config_settings());assert(end_config_settings());
        assert(bytes(path).find("SkippedVersion=v2.0.1")!=std::string::npos);
        assert(same_graphics_settings(active_graphics_settings(),draft));
        const auto saved_file=bytes(path);
        begin_config_settings();auto changed=draft;changed.supersampling=false;changed.distortion_filter=true;changed.shadow_filtering=true;
        assert(store_host_settings(changed));apply_graphics_settings();assert(end_config_settings());
        assert(same_graphics_settings(host_settings(),draft)&&same_graphics_settings(active_graphics_settings(),draft));
        assert(bytes(path)==saved_file);
        std::cout<<"PASS all graphics draft/apply/revert/save/discard and renderer getters"<<std::endl;return 0;
    }
    if(mode.rfind("asian-profile-",0)==0) {
        const bool korean=mode=="asian-profile-ko";
        const int original=korean?7:6;
        assert(catherine_text_language_index()==original);
        const auto label=std::string(catherine_pc_localize("Text Language"));
        assert(label!= "Text Language" && !label.empty());
        begin_config_settings();s.text_language=korean?6:7;assert(store_host_settings(s));
        assert(catherine_text_language_index()==original);
        assert(end_config_settings());assert(catherine_text_language_index()==original);
        begin_config_settings();s=host_settings();s.text_language=korean?6:7;assert(store_host_settings(s));
        assert(save_config_settings());assert(catherine_text_language_index()==(korean?6:7));
        assert(std::string(catherine_pc_localize("Text Language"))!=label);
        assert(end_config_settings());s.text_language=original;assert(store_host_settings(s));assert(catherine_text_language_index()==original);
        assert(std::string(catherine_text_language_code())=="en-US");
        return 0;
    }
    if(mode.rfind("distortion-filter-",0)==0) {
        const bool expected=mode.back()=='1';
        assert(s.distortion_filter==expected && requested_distortion_filter()==expected);
        begin_config_settings();s.distortion_filter=!expected;assert(store_host_settings(s));
        assert(requested_distortion_filter()==expected);
        assert(end_config_settings());assert(host_settings().distortion_filter==expected);
        assert(store_host_settings(host_settings()));return 0;
    } else if(mode.rfind("supersampling-",0)==0) {
        const bool expected=mode.back()=='1';
        assert(s.supersampling==expected && requested_supersampling()==expected);
        for(unsigned height:{720u,1080u,1440u,2160u})assert(supersampled_height(height,expected)==(expected?height*2:height));
        const auto startup_height=catherine_internal_render_height();
        begin_config_settings();s.supersampling=!expected;assert(store_host_settings(s));
        assert(requested_supersampling()==expected && catherine_internal_render_height()==startup_height);
        assert(end_config_settings());assert(host_settings().supersampling==expected);
        assert(store_host_settings(host_settings()));return 0;
    } else if(mode.rfind("effect-quality-",0)==0) {
        const auto first=mode.find('-',15);
        const int scale=std::stoi(mode.substr(15,first-15));
        const bool shadow=std::stoi(mode.substr(first+1));
        assert(s.depth_of_field_scale==scale && s.shadow_filtering==shadow);
        assert(catherine_depth_of_field_scale()==unsigned(scale) && requested_shadow_filtering()==shadow);
        begin_config_settings();s.depth_of_field_scale=25;s.shadow_filtering=!shadow;
        assert(store_host_settings(s));
        // INI-only choices stay fixed for this process, including Config drafts.
        assert(catherine_depth_of_field_scale()==unsigned(scale) && requested_shadow_filtering()==shadow);
        assert(end_config_settings());assert(host_settings().depth_of_field_scale==scale);
        s=host_settings();s.depth_of_field_scale=-1;assert(!store_host_settings(s));
        s.depth_of_field_scale=101;assert(!store_host_settings(s));
        assert(store_host_settings(host_settings()));return 0;
    } else if(mode.rfind("anisotropic-",0)==0) {
        const auto split=mode.find('-',12);
        const int expected_mode=std::stoi(mode.substr(12,split-12));
        const int expected_level=std::stoi(mode.substr(split+1));
        assert(s.anisotropic_filtering==expected_mode && s.anisotropic_filtering_level==expected_level);
        assert(requested_anisotropic_filtering()==expected_mode && requested_anisotropic_filtering_level()==expected_level);
        begin_config_settings();s.anisotropic_filtering=2;s.anisotropic_filtering_level=4;assert(store_host_settings(s));
        assert(requested_anisotropic_filtering()==expected_mode && requested_anisotropic_filtering_level()==expected_level);
        apply_graphics_settings();assert(requested_anisotropic_filtering()==2 && requested_anisotropic_filtering_level()==4);
        assert(end_config_settings());
        assert(requested_anisotropic_filtering()==expected_mode && requested_anisotropic_filtering_level()==expected_level);
        return 0;
    } else if(mode.rfind("quality-aa-",0)==0) {
        const int expected=std::stoi(mode.substr(11));assert(s.anti_aliasing==expected);
        assert(requested_anti_aliasing()==anti_aliasing_samples(expected));
        assert(requested_post_anti_aliasing()==(expected==1?1:(expected==3||expected==16)?2:0));
        begin_config_settings();s.anti_aliasing=16;assert(store_host_settings(s));
        assert(requested_anti_aliasing()==anti_aliasing_samples(expected));
        apply_graphics_settings();assert(requested_anti_aliasing()==8 && requested_post_anti_aliasing()==2);
        assert(end_config_settings());assert(host_settings().anti_aliasing==expected);
        s.anti_aliasing=7;assert(!store_host_settings(s));return 0;
    } else if(mode=="japanese-profile") {
        assert(catherine_text_language_index()==5 && std::string(catherine_text_language_code())=="ja");
        assert(std::string(catherine_pc_localize("Text Language"))=="\u8868\u793a\u8a00\u8a9e");
        const uint16_t* japanese=catherine_pc_localize_utf16("Leave the game.");
        assert(japanese[0]==0x30b2 && japanese[1]==0x30fc && japanese[9]==0x3002 && japanese[10]==0);
        uint16_t bounded[3]={1,1,0x5555};
        assert(catherine_pc_text_utf16(bounded,2,"Text Language")==1 && bounded[0]==0x8868 && bounded[1]==0 && bounded[2]==0x5555);
        fixture_romfs_size=14940507876ull;
        assert(catherine_text_language_index()==5);
        fixture_romfs_size=12277427361ull;
        assert(catherine_text_language_index()==5); // Package size cannot change its file-derived profile.
        fixture_profile=0;
        assert(catherine_text_language_index()==s.text_language);
        return 0;
    } else if (mode.rfind("text-language-",0)==0) {
        assert(std::string(catherine_text_language_code())==mode.substr(14));
        const int original=s.text_language;
        const char* labels[]={"Text Language","Langue du texte","Textsprache","Lingua del testo","Idioma del texto"};
        assert(std::string(catherine_pc_localize("Text Language"))==labels[original]);
        const uint16_t* accents=catherine_pc_localize_utf16("Français");
        assert(accents[4]==0xe7 && accents[7]=='s' && !accents[8]);
        uint16_t bounded[3]={1,1,0x5555};
        assert(catherine_pc_text_utf16(bounded,2,"Français")==1 && bounded[1]==0 && bounded[2]==0x5555);
        begin_config_settings();s.text_language=(original+1)%5;assert(store_host_settings(s));
        assert(host_settings().text_language==s.text_language);
        assert(catherine_text_language_index()==original);
        assert(std::string(catherine_pc_localize("Text Language"))==labels[original]);
        assert(end_config_settings());assert(host_settings().text_language==original);
        assert(catherine_text_language_index()==original);
        assert(std::string(catherine_pc_localize("Text Language"))==labels[original]);
        begin_config_settings();s=host_settings();s.text_language=(original+1)%5;
        assert(store_host_settings(s));assert(catherine_text_language_index()==original);
        assert(save_config_settings());const int applied=s.text_language;
        assert(catherine_text_language_index()==applied);
        assert(std::string(catherine_pc_localize("Text Language"))==labels[applied]);
        s.text_language=(applied+1)%5;assert(store_host_settings(s));
        assert(catherine_text_language_index()==applied);
        assert(end_config_settings());assert(host_settings().text_language==applied);
        assert(catherine_text_language_index()==applied);
        s=host_settings();s.text_language=original;assert(store_host_settings(s));
        s=host_settings();s.text_language=-1;assert(!store_host_settings(s));
        s.text_language=0x7fffffff;assert(!store_host_settings(s));
        s.text_language=original;s.fps=60;assert(store_host_settings(s));
        assert(std::string(catherine_text_language_code())==mode.substr(14));
        return 0;
    }
    if (mode.rfind("aspect-",0)==0) {
        const int expected=mode.back()-'0';
        assert(s.aspect_ratio==expected);
        const double ratios[]{0,16.0/9.0,21.0/9.0,32.0/9.0};
        assert(catherine_forced_aspect_ratio()==ratios[expected]);
        assert(bool(catherine_black_bar_ultrawide_enabled())==(expected==0));
        s.button_prompts=(s.button_prompts+1)%5;assert(store_host_settings(s));
        assert(host_settings().aspect_ratio==expected);
        return 0;
    }
    if (mode == "pause-hud") {
        catherine_ui_canvas_set(CATHERINE_UI_PUZZLE_HUD, 1);
        for (int cursor : {0, 1, 0}) {
            catherine_menu_cursor_set(1, cursor);
            assert(catherine_ui_canvas_puzzle_hud() && catherine_ui_canvas_preserve_hud());
            assert(bool(catherine_ui_canvas_centered()) == bool(cursor));
            assert(!catherine_menu_navigation_active());
        }
        catherine_menu_cursor_set(8,1);
        assert(catherine_menu_navigation_active());
        assert(catherine_ui_canvas_centered());
        assert(!catherine_ui_canvas_puzzle_hud() && !catherine_ui_canvas_preserve_hud());
        catherine_menu_cursor_set(8,0);
        assert(catherine_ui_canvas_puzzle_hud() && catherine_ui_canvas_preserve_hud());
        catherine_ui_canvas_set(CATHERINE_UI_PUZZLE_HUD, 0);
        assert(!catherine_ui_canvas_puzzle_hud() && !catherine_ui_canvas_preserve_hud());
        catherine_ui_canvas_set(CATHERINE_UI_ARCADE, 1);
        assert(catherine_ui_canvas_arcade() && catherine_ui_canvas_centered());
        assert(!catherine_ui_canvas_puzzle_hud() && !catherine_ui_canvas_preserve_hud());
        catherine_menu_cursor_set(32,1);
        assert(catherine_ui_canvas_arcade() && catherine_ui_canvas_centered());
        catherine_menu_cursor_set(32,0);
        assert(!catherine_menu_navigation_active());
        catherine_ui_canvas_set(CATHERINE_UI_SAVE,1);assert(catherine_menu_navigation_active());
        catherine_ui_canvas_set(CATHERINE_UI_SAVE,0);
        catherine_menu_cursor_set(1,1);assert(!catherine_menu_navigation_active());
        catherine_menu_navigation_set(1,1);assert(catherine_menu_navigation_active());
        catherine_menu_navigation_set(1,0);assert(!catherine_menu_navigation_active());
        catherine_menu_cursor_set(1,0);
        catherine_ui_canvas_set(CATHERINE_UI_ARCADE, 0);
        assert(!catherine_ui_canvas_arcade() && !catherine_ui_canvas_centered());
        return 0;
    }
    if (mode == "exclusive-fullscreen-0" || mode == "exclusive-fullscreen-1") {
        assert(HostSettings{}.fullscreen && !HostSettings{}.exclusive_fullscreen);
        const bool expected=mode.back()=='1';assert(s.fullscreen && s.exclusive_fullscreen==expected);
        assert(display_mode(s)==(expected?2u:1u));
        begin_config_settings();auto changed=s;changed.exclusive_fullscreen=!expected;
        assert(store_host_settings(changed));assert(end_config_settings());
        assert(host_settings().exclusive_fullscreen==expected);
        assert(store_host_settings(s));return 0;
    }
    if (mode == "fullscreen-0" || mode == "fullscreen-1") {
        assert(HostSettings{}.fullscreen);
        const bool expected=mode.back()=='1';
        assert(s.fullscreen==expected);
        s.fullscreen=!expected;assert(store_host_settings(s));
        assert(host_settings().fullscreen==!expected);
        s.fullscreen=expected;assert(store_host_settings(s));
        assert(host_settings().fullscreen==expected);
        return 0;
    }
    if (mode == "black-bars-0" || mode == "black-bars-1") {
        const bool expected=mode.back()=='1';
        assert(bool(catherine_black_bar_ultrawide_enabled())==expected);
        s.button_prompts=(s.button_prompts+1)%5;
        assert(store_host_settings(s));
        assert(bool(catherine_black_bar_ultrawide_enabled())==expected);
        begin_config_settings();s=host_settings();s.button_prompts=(s.button_prompts+1)%5;
        assert(store_host_settings(s));assert(save_config_settings());assert(end_config_settings());
        assert(bool(catherine_black_bar_ultrawide_enabled())==expected);
        return 0;
    }
    if (mode == "fps-40") {
        assert(s.fps == 40 && catherine_requested_refresh_rate() == 40);
        assert(step_fps_limit(30, 1) == 40 && step_fps_limit(40, 1) == 60);
        assert(step_fps_limit(60, -1) == 40 && step_fps_limit(40, -1) == 30);
        assert(step_fps_limit(240, -1) == 120 && step_fps_limit(kUnlimitedFps, -1) == 240);
        const auto pacing = catherine::refresh::policy(40, false);
        assert(pacing.period == 25'000'000 && pacing.high && !pacing.unpaced);
        assert(store_host_settings(s));
        std::cout << "40 FPS load/save, cycling and 25 ms pacing passed\n";
        return 0;
    } else if (mode.starts_with("shadow-resolution-")) {
        const int expected = std::stoi(mode.substr(18));
        assert(catherine_shadow_resolution_setting() == expected);
        s.button_prompts = (s.button_prompts + 1) % 5;
        assert(store_host_settings(s));
        assert(catherine_shadow_resolution_setting() == expected);
        assert(catherine_shadow_resolution_for_height(0, 720) == 4096);
        assert(catherine_shadow_resolution_for_height(0, 1080) == 8192);
        assert(catherine_shadow_resolution_for_height(0, 1440) == 8192);
        assert(catherine_shadow_resolution_for_height(0, 2160) == 16384);
        assert(catherine_shadow_resolution_for_height(0, 2880) == 16384);
        assert(catherine_shadow_resolution_for_height(0, 4320) == 16384);
        assert(catherine_shadow_resolution_for_height(2048, 2160) == 2048);
        assert(catherine_shadow_resolution_for_height(4096, 720) == 4096);
        assert(catherine_shadow_resolution_with_limit(8192, 4096) == 4096);
        assert(catherine_shadow_resolution_with_limit(8192, 2048) == 2048);
        assert(catherine_shadow_resolution_with_limit(4096, 8192) == 4096);
        return 0;
    }
    if (mode == "cpu-skinning-startup") return 0;
    if (mode == "cpu-skinning") {
        // Persisting settings must retire legacy GPU-skinning keys/comments.
        s.button_prompts=(s.button_prompts+1)%5;
        assert(store_host_settings(s));return 0;
    }
    if (mode == "upscale-policy") {
        for(int mode=0;mode<=4;++mode) {
            assert(internal_upscaling_height(mode,1280,720,true,0)==720);
            assert(internal_upscaling_height(mode,3840,2160,false,720)==720);
        }
        assert(internal_upscaling_height(0,3840,2160,true,0)==720);
        assert(internal_upscaling_height(1,1920,1080,true,0)==1080);
        assert(internal_upscaling_height(1,2560,1440,true,0)==1440);
        assert(internal_upscaling_height(1,3840,2160,true,0)==2160);
        assert(internal_upscaling_height(1,1366,768,true,0)==720);
        assert(internal_upscaling_height(1,3440,1440,true,0)==1440);
        assert(internal_upscaling_height(2,3840,2160,true,0)==1080);
        assert(internal_upscaling_height(4,1920,1080,true,0)==1080);
        assert(internal_upscaling_height(1,3840,2160,false,1080)==1080);
        return 0;
    }
    if (mode.rfind("upscale-",0)==0) {
        assert(s.internal_upscaling == mode.back()-'0');
        s.button_prompts=(s.button_prompts+1)%5;
        assert(store_host_settings(s));return 0;
    }
    if (mode == "storage-0" || mode == "storage-1") {
        assert(s.alt_build_mode == (mode == "storage-1"));
        s.button_prompts = (s.button_prompts + 1) % 5;
        assert(store_host_settings(s));
        return 0;
    }
    if (mode.rfind("presentation-", 0) == 0) {
        assert(mode.size() == 15);
        assert(s.vsync == (mode[13] == '1'));
        assert(s.triple_buffering == (mode[14] == '1'));
        // Saving an unrelated setting must retain both INI-only options.
        s.button_prompts = (s.button_prompts + 1) % 5;
        assert(store_host_settings(s));
        return 0;
    }
    if (mode == "cursor-policy") {
        for (const auto& p1 : {"auto", "keyboard", "qa:Pad 1", "disconnected-pad"}) {
            for (const auto& p2 : {"none", "keyboard", "qa:Pad 2"}) {
                s.input_devices = {p1, p2};
                assert(store_host_settings(s));
                const bool expected = std::string(p1) == "auto" || std::string(p1) == "keyboard" || std::string(p2) == "keyboard";
                assert(bool(catherine_title_mouse_enabled()) == expected);
            }
        }
        return 0;
    }
    if (mode == "dev-default-off" || mode == "dev-opt-in") {
        assert(bool(catherine_dev_enabled()) == (mode == "dev-opt-in"));
        assert(store_host_settings(s));
    } else if (mode == "intro-legacy" || mode == "intro-native") {
        assert(catherine_legacy_intro_flags() == (mode == "intro-legacy" ? 11u : 0u));
        begin_config_settings();
        s.fps = 30;
        assert(store_host_settings(s));
        assert(end_config_settings());
        assert(store_host_settings(host_settings()));
    } else if (mode == "check-migration") {
        check_persisted(s);
        catherine_load_native_config(game.data(), 1);
        assert(game[0x2fb] == static_cast<unsigned char>(-40));
        // Every native option except difficulty/type is inverted or moved.
        for (int offset : {0x300,0x2f4,0x2f5,0x2f6,0x2f9,0x2fa,0x2ff,0x2fe,0x301})
            game[offset] = 1;
        game[0x2fb] = 54;
        game[0x9b58] = 0;
        game[0x9b5c] = 1;
        begin_config_settings();
        assert(catherine_save_native_config(game.data(), 1));
        assert(end_config_settings());
    } else if (mode == "check-roundtrip") {
        check_persisted(s);
        catherine_load_native_config(game.data(), 1);
        for (int offset : {0x300,0x2f4,0x2f5,0x2f6,0x2f9,0x2fa,0x2ff,0x2fe,0x301})
            assert(game[offset] == 1);
        assert(game[0x2f7] == 0 && game[0x2f8] == 0);
        assert(game[0x2fb] == 54 && game[0x9b58] == 0 && game[0x9b5c] == 1);
        Game reloaded = native_fixture();
        reloaded[0x9b58] = 3;
        catherine_load_native_config(reloaded.data(), 0);
        assert(reloaded[0x9b58] == 3 && reloaded[0x9b5c] == 0 && reloaded[0x2fb] == 54);
        begin_config_settings();
        s.fps = 30;
        assert(store_host_settings(s));
        assert(end_config_settings() && host_settings().fps == 120);
        // A title-menu save retains the last chosen campaign defaults.
        game[0x9b58] = 2;
        game[0x9b5c] = 0;
        begin_config_settings();
        assert(catherine_save_native_config(game.data(), 0));
        assert(end_config_settings());
    } else if (mode == "check-invalid") {
        assert(s.fps == 60 && s.input_devices[0] == "auto" && s.input_devices[1] == "none");
        assert(!s.vsync && !s.triple_buffering && !s.alt_build_mode && s.internal_upscaling == 1);
        assert(s.keyboard == kDefaultKeyboard && s.bindings == kDefaultBindings);
        assert(!catherine_dev_enabled() && s.player2.keyboard[0] == 'B');
        catherine_load_native_config(game.data(), 1);
        assert(game[0x2fb] == static_cast<unsigned char>(-40) && game[0x301] == 1);
    } else if (mode == "check-pre6" || mode == "check-v6") {
        const auto expected = mode == "check-pre6" ? kDefaultBindings : kIdentityBindings;
        assert(s.bindings == expected && s.player2.bindings == expected && !catherine_dev_enabled());
        catherine_load_native_config(game.data(), 1);
    } else if (mode == "migrate-install-copy") {
        // The runner provides a private copy of the legacy native system record.
        std::ifstream record("legacy-system.bin", std::ios::binary);
        assert(record.read(reinterpret_cast<char*>(game.data()) + 8, 0x9810));
        catherine_load_native_config(game.data(), 1);
    } else {
        return 2;
    }
    std::cout << mode << " passed\n";
}
