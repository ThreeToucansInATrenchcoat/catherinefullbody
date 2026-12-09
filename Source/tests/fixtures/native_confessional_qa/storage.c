#include "cpu.h"
extern unsigned char* alpha_memory(uint64_t);
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#define LD8(p) (*(uint8_t*)alpha_memory(p))
#define LD16(p) (*(uint16_t*)alpha_memory(p))
#define LD32(p) (*(uint32_t*)alpha_memory(p))
#define LD64(p) (*(uint64_t*)alpha_memory(p))
#define LD128(p) (*(u128*)alpha_memory(p))
#define CATHERINE_STAGE_ALPHA_QA_IMPLEMENTATION 1
#include "qa_stage_alpha.h"

/* Real native-alpha implementation; this independent no-op regression disables
   its admission, while the dedicated native-alpha suite exercises admission. */
#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#define CATHERINE_NATIVE_STAGE_ALPHA_IMPLEMENTATION 1
#include "native_stage_alpha.h"
int harness_alpha_disabled(void){return 0;}

#define CATHERINE_NATIVE_STAGE_ALPHA_QA_IMPLEMENTATION 1
#include "qa_native_stage_alpha.h"

#define CATHERINE_LOAD_ICON_QA_IMPLEMENTATION 1
#include "qa_load_icon.h"
#define CATHERINE_CONFESSIONAL_QA_IMPLEMENTATION 1
#include "qa_confessional.h"

/* Real NativeIcon implementation, explicitly unadmitted in this independent
   suite. Source calls stay intact; enabled coverage lives in native_load_icon_test. */
#undef catherine_native_presentation_enabled
#define catherine_native_presentation_enabled harness_icon_disabled
int harness_icon_disabled(void){return 0;}
#define CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION 1
#include "native_load_icon.h"

/* The real Bar observer is linked for retained Source calls. In independent
   suites its environment is explicitly0; any guest or clock read is forbidden. */
#include <stdlib.h>
#pragma push_macro("LD8")
#pragma push_macro("LD16")
#pragma push_macro("LD32")
#pragma push_macro("LD64")
#pragma push_macro("LD128")
#pragma push_macro("catherine_announcement_frame_clock")
#pragma push_macro("catherine_timing_progress")
#pragma push_macro("catherine_timing_tick")
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef catherine_announcement_frame_clock
#undef catherine_timing_progress
#undef catherine_timing_tick
static uint64_t fixture_bar_forbidden_read(uint64_t p){(void)p;abort();}
static uint64_t fixture_bar_forbidden_clock(void){abort();}
static float fixture_bar_forbidden_progress(void){abort();}
static unsigned fixture_bar_forbidden_tick(void){abort();}
#define LD8(p) ((uint8_t)fixture_bar_forbidden_read(p))
#define LD16(p) ((uint16_t)fixture_bar_forbidden_read(p))
#define LD32(p) ((uint32_t)fixture_bar_forbidden_read(p))
#define LD64(p) fixture_bar_forbidden_read(p)
#define LD128(p) ((u128)fixture_bar_forbidden_read(p))
#define catherine_announcement_frame_clock fixture_bar_forbidden_clock
#define catherine_timing_progress fixture_bar_forbidden_progress
#define catherine_timing_tick fixture_bar_forbidden_tick
#define CATHERINE_BAR_MSGWINDOW_QA_IMPLEMENTATION 1
#include "qa_bar_msgwindow.h"
#undef CATHERINE_BAR_MSGWINDOW_QA_IMPLEMENTATION
#pragma pop_macro("catherine_timing_tick")
#pragma pop_macro("catherine_timing_progress")
#pragma pop_macro("catherine_announcement_frame_clock")
#pragma pop_macro("LD128")
#pragma pop_macro("LD64")
#pragma pop_macro("LD32")
#pragma pop_macro("LD16")
#pragma pop_macro("LD8")

#include "native_bar_mode0_disabled.c"

#include "native_confessional_model_a_disabled.c"
