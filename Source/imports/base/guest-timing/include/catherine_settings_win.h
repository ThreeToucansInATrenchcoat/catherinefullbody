#pragma once

#include <array>
#include <cstdint>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif
#include "catherine_keyboard.h"

namespace catherine {

#ifdef _WIN32
using HostDisplay = HMONITOR;
#else
struct HostDisplay {
    int width = 1280;
    int height = 720;
    int hz = 60;
};
#endif

inline constexpr int kAutoFps = -1;
inline constexpr int kUnlimitedFps = 0;
inline constexpr uint64_t kIdentityBindings = 0xfedcba9876543210ull;
// Swap the east/south face-button actions on every gamepad, for both players.
inline constexpr uint64_t kDefaultBindings = 0xfedcba9876543201ull;

struct InputProfile {
    uint64_t bindings = kDefaultBindings;
    std::array<uint16_t,kKeyboardBindings> keyboard = kDefaultKeyboard;
    int movement_preset = 0;
    int camera_preset = 0; // Mouse / Arrow keys / Numpad 4,8,6,2.
    bool swap_sticks = false;
    bool operator==(const InputProfile&) const = default;
};

inline void reset_keyboard_controls(InputProfile& profile) {
    profile.camera_preset = 0;
    profile.keyboard = default_keyboard(profile.movement_preset);
}

// Inherit P1's legacy fields so existing graphics/settings clients retain their ABI.
struct HostSettings : InputProfile {
    int fps = 60;
    bool fullscreen = true;
    bool exclusive_fullscreen = false; // Fullscreen=true is borderless unless explicitly enabled.
    int window_height = 0;
    int anti_aliasing = 0;
    int movie_interpolation = 0;
    InputProfile player2;
    // "auto"/"keyboard"/backend identity; P2 uses "none" instead of "auto".
    std::array<std::string,2> input_devices{"auto","none"};
    int button_prompts = 0; // Auto / Xbox / Switch / PS4 / PS5; gamepads only.
    bool vsync = false;
    bool triple_buffering = false;
    bool alt_build_mode = false;
    int internal_upscaling = 1; // Off / Auto / 1080p / 1440p / 2160p
    int aspect_ratio = 0; // INI-only: Auto / 16:9 / 21:9 / 32:9; restart required.
    int text_language = 0; // English / French / German / Italian / Spanish; applied live.
    int anisotropic_filtering = 1; // Off / Auto / manual level.
    int anisotropic_filtering_level = 16;
    int depth_of_field_scale = 0; // Auto: half below 1440p, full at 1440p+; or explicit percent.
    bool distortion_filter = true; // Nightmare edge distortion; applied through the graphics preview.
    bool shadow_filtering = true; // Wider comparison filter; apply in Config.
    bool fast_cutscene_skip = true; // Skip button works without opening pause; applies on Save.
    bool skip_startup_logos = false; // Skip logos/opening movies on the next launch.
    bool classic_font = false; // Main font replacement; applied when settings are saved.
    bool supersampling = false; // Double both internal dimensions; apply in Config.
    int shadow_resolution = 0; // Auto or an explicit shadow-map edge size.
    int fps_counter = 0; // Off / top left / top right / bottom left / bottom right.
};
inline void copy_graphics_settings(HostSettings& to,const HostSettings& from) {
    to.anti_aliasing=from.anti_aliasing;to.movie_interpolation=from.movie_interpolation;
    to.internal_upscaling=from.internal_upscaling;to.shadow_resolution=from.shadow_resolution;
    to.shadow_filtering=from.shadow_filtering;to.anisotropic_filtering=from.anisotropic_filtering;
    to.anisotropic_filtering_level=from.anisotropic_filtering_level;to.depth_of_field_scale=from.depth_of_field_scale;
    to.distortion_filter=from.distortion_filter;to.supersampling=from.supersampling;
    to.vsync=from.vsync;to.triple_buffering=from.triple_buffering;to.fps_counter=from.fps_counter;
}
inline bool same_graphics_settings(const HostSettings& a,const HostSettings& b) {
    return a.anti_aliasing==b.anti_aliasing&&a.movie_interpolation==b.movie_interpolation&&
        a.internal_upscaling==b.internal_upscaling&&a.shadow_resolution==b.shadow_resolution&&
        a.shadow_filtering==b.shadow_filtering&&a.anisotropic_filtering==b.anisotropic_filtering&&
        a.anisotropic_filtering_level==b.anisotropic_filtering_level&&a.depth_of_field_scale==b.depth_of_field_scale&&
        a.distortion_filter==b.distortion_filter&&a.supersampling==b.supersampling&&a.vsync==b.vsync&&a.triple_buffering==b.triple_buffering&&a.fps_counter==b.fps_counter;
}
struct FpsCounterStyle { int size=28; uint32_t color=0xffff00ffu; std::string font="Fraps"; };
const FpsCounterStyle& fps_counter_style();
int requested_fps_counter();
HostSettings active_graphics_settings();
bool graphics_settings_pending();
void apply_graphics_settings();
void restore_graphics_settings(const HostSettings& value);
uint64_t graphics_settings_version();
unsigned requested_presentation_settings(); // bit0 VSync, bit1 triple buffering.
inline unsigned display_mode(const HostSettings& value){return value.fullscreen?(value.exclusive_fullscreen?2u:1u):0u;}
inline void set_display_mode(HostSettings& value,unsigned mode){value.fullscreen=mode!=0;value.exclusive_fullscreen=mode==2;}
inline unsigned display_draft(const HostSettings& value){return 4u|display_mode(value)|(unsigned(value.window_height)<<3);}
inline void apply_display_draft(HostSettings& value,unsigned draft){set_display_mode(value,draft&3u);value.window_height=int(draft>>3);}
inline InputProfile& input_profile(HostSettings& settings,unsigned player) {
    return player ? settings.player2 : static_cast<InputProfile&>(settings);
}
inline const InputProfile& input_profile(const HostSettings& settings,unsigned player) {
    return player ? settings.player2 : static_cast<const InputProfile&>(settings);
}

HostSettings host_settings();
HostSettings bindings_settings();
void begin_bindings_settings(unsigned player=0);
bool store_bindings_draft(const HostSettings& value);
bool bindings_settings_dirty();
bool bindings_settings_active();
bool save_bindings_settings();
void discard_bindings_settings();
bool controller_swap_sticks();
void begin_config_settings();
bool save_config_settings();
bool end_config_settings();
inline constexpr int kAntiAliasingModes[]{0,1,3,2,4,8,16};
inline int anti_aliasing_samples(int mode) { return mode==16?8:mode==3?0:mode; }
inline unsigned supersampled_height(unsigned base,bool enabled) { return enabled?base*2:base; }
int requested_anti_aliasing();
int requested_post_anti_aliasing();
int requested_anisotropic_filtering();
int requested_anisotropic_filtering_level();
bool requested_shadow_filtering();
bool requested_distortion_filter();
bool requested_supersampling();
int button_prompt_style();
bool store_host_settings(const HostSettings& value, bool explicit_fps = false);
inline unsigned internal_upscaling_height(int mode, int width, int height, bool fullscreen, int window_height) {
    int available = 720;
    for (int candidate : {1080, 1440, 2160})
        if (height >= candidate && width >= candidate * 16 / 9 &&
            (fullscreen || !window_height || window_height >= candidate)) available = candidate;
    const int requested = mode == 1 ? available : mode == 2 ? 1080 : mode == 3 ? 1440 : mode == 4 ? 2160 : 720;
    return unsigned(requested < available ? requested : available);
}
unsigned display_render_height(HostDisplay monitor, bool fullscreen, int window_height);
void update_display_mode(HostDisplay monitor);
#ifndef _WIN32
void initialize_display_mode(HostDisplay monitor, bool fullscreen, int window_height);
#endif
int step_fps_limit(int effective, int direction);
uint64_t remap_pad_buttons(uint64_t buttons);
uint64_t pad_binding_map();
unsigned keyboard_binding(unsigned index,unsigned player=0);
uint64_t keyboard_binding_version(unsigned player=0);

}  // namespace catherine
