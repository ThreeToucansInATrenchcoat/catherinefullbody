#pragma once
#include <stdint.h>

// Runtime presentation target and startup-only internal rendering height.
#ifdef __cplusplus
extern "C" {
#endif
int catherine_requested_refresh_rate(void);
int catherine_skip_startup_logos(void);
int catherine_fast_cutscene_skip(void);
unsigned catherine_internal_render_height(void);
unsigned catherine_depth_of_field_scale(void);
// Supplied by Catherine's timing hooks when rendering can exceed 30 FPS.
int catherine_fullscreen_movie_active(void);
int catherine_ui_canvas_centered(void);
int catherine_ui_canvas_authored_menu(void);
int catherine_ui_canvas_preserve_hud(void);
int catherine_ui_canvas_field_hud(void);
int catherine_ui_canvas_bar_hud(void);
int catherine_ui_canvas_stage_world_hud(void);
int catherine_ui_canvas_puzzle_hud(void);
int catherine_ui_canvas_arcade(void);
int catherine_ui_canvas_piano(void);
int catherine_requested_movie_interpolation(void);
// Startup renderer choice; false uses the CPU skinning fallback.
// INI-only startup choice: render 16:9 and fit it inside the host window.
int catherine_black_bar_ultrawide_enabled(void);
// INI-only picture aspect; zero follows the window/display.
double catherine_forced_aspect_ratio(void);
// Startup text locale for the guest settings/applet services.
const char* catherine_text_language_code(void);
int catherine_guest_precise_sleep(int64_t ns);
#ifdef __cplusplus
}
#endif
