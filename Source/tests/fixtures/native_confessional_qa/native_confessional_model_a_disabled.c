/* Real CF core. Private pure policy predicates are false; guest/time/sine access
   is forbidden on this independent observer regression's disabled path. */
#include "cpu.h"
#include <stdlib.h>
#pragma push_macro("LD8")
#pragma push_macro("LD32")
#pragma push_macro("LD64")
#pragma push_macro("ST32")
#pragma push_macro("catherine_high_refresh_active")
#pragma push_macro("catherine_native_presentation_enabled")
#pragma push_macro("catherine_announcement_frame_clock")
#pragma push_macro("f_70005c8010")
#undef LD8
#undef LD32
#undef LD64
#undef ST32
#undef catherine_high_refresh_active
#undef catherine_native_presentation_enabled
#undef catherine_announcement_frame_clock
#undef f_70005c8010
static uint64_t fixture_cf_forbidden_read(uint64_t p){(void)p;abort();}
static void fixture_cf_forbidden_write(uint64_t p,uint32_t v){(void)p;(void)v;abort();}
static uint64_t fixture_cf_forbidden_clock(void){abort();}
static void fixture_cf_forbidden_sine(Cpu*c){(void)c;abort();}
static int fixture_cf_disabled(void){return 0;}
#define LD8(p) ((uint8_t)fixture_cf_forbidden_read(p))
#define LD32(p) ((uint32_t)fixture_cf_forbidden_read(p))
#define LD64(p) fixture_cf_forbidden_read(p)
#define ST32(p,v) fixture_cf_forbidden_write(p,v)
#define catherine_high_refresh_active fixture_cf_disabled
#define catherine_native_presentation_enabled fixture_cf_disabled
#define catherine_announcement_frame_clock fixture_cf_forbidden_clock
#define f_70005c8010 fixture_cf_forbidden_sine
#define CF_MODEL_IMPLEMENTATION 1
#include "native_confessional_model_a.h"
#undef CF_MODEL_IMPLEMENTATION
#pragma pop_macro("f_70005c8010")
#pragma pop_macro("catherine_announcement_frame_clock")
#pragma pop_macro("catherine_native_presentation_enabled")
#pragma pop_macro("catherine_high_refresh_active")
#pragma pop_macro("ST32")
#pragma pop_macro("LD64")
#pragma pop_macro("LD32")
#pragma pop_macro("LD8")
