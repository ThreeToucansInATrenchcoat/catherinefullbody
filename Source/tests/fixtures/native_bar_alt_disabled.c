/* Real core, forced ineligible. New runtime calls remain in actual callbacks.
   Any accidental guest/time access from this disabled bridge aborts. */
#include "cpu.h"
#include <stdlib.h>
#pragma push_macro("LD8")
#pragma push_macro("LD16")
#pragma push_macro("LD32")
#pragma push_macro("LD64")
#pragma push_macro("catherine_high_refresh_active")
#pragma push_macro("catherine_native_presentation_enabled")
#pragma push_macro("catherine_announcement_frame_clock")
#pragma push_macro("catherine_timing_progress")
#pragma push_macro("catherine_timing_tick")
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#undef catherine_announcement_frame_clock
#undef catherine_timing_progress
#undef catherine_timing_tick
static uint64_t fixture_native_bar_alt_forbidden_read(uint64_t p){(void)p;abort();}
static uint64_t fixture_native_bar_alt_forbidden_clock(void){abort();}
static float fixture_native_bar_alt_forbidden_progress(void){abort();}
static unsigned fixture_native_bar_alt_forbidden_tick(void){abort();}
static int fixture_native_bar_alt_disabled(void){return 0;}
#define LD8(p) ((uint8_t)fixture_native_bar_alt_forbidden_read(p))
#define LD16(p) ((uint16_t)fixture_native_bar_alt_forbidden_read(p))
#define LD32(p) ((uint32_t)fixture_native_bar_alt_forbidden_read(p))
#define LD64(p) fixture_native_bar_alt_forbidden_read(p)
#define catherine_high_refresh_active fixture_native_bar_alt_disabled
#define catherine_native_presentation_enabled fixture_native_bar_alt_disabled
#define catherine_announcement_frame_clock fixture_native_bar_alt_forbidden_clock
#define catherine_timing_progress fixture_native_bar_alt_forbidden_progress
#define catherine_timing_tick fixture_native_bar_alt_forbidden_tick
#define CATHERINE_NATIVE_BAR_ALT_IMPLEMENTATION 1
#include "native_bar_alt.h"
#undef CATHERINE_NATIVE_BAR_ALT_IMPLEMENTATION
#pragma pop_macro("catherine_timing_tick")
#pragma pop_macro("catherine_timing_progress")
#pragma pop_macro("catherine_announcement_frame_clock")
#pragma pop_macro("catherine_native_presentation_enabled")
#pragma pop_macro("catherine_high_refresh_active")
#pragma pop_macro("LD64")
#pragma pop_macro("LD32")
#pragma pop_macro("LD16")
#pragma pop_macro("LD8")
