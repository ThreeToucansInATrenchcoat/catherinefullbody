/* REAL implementation, forced off. Forbidden guest, clock or math work aborts. */
#ifndef CATHERINE_TEST_REAL_DISABLED_GAUGE
#define CATHERINE_TEST_REAL_DISABLED_GAUGE
#include "cpu.h"
#include "simd.h"
#include <stdlib.h>
#ifdef __cplusplus
extern "C" {
#endif
#pragma push_macro("LD8")
#undef LD8
#pragma push_macro("LD16")
#undef LD16
#pragma push_macro("LD32")
#undef LD32
#pragma push_macro("LD64")
#undef LD64
#pragma push_macro("LD128")
#undef LD128
#pragma push_macro("ST8")
#undef ST8
#pragma push_macro("ST16")
#undef ST16
#pragma push_macro("ST32")
#undef ST32
#pragma push_macro("ST64")
#undef ST64
#pragma push_macro("ST128")
#undef ST128
#pragma push_macro("catherine_high_refresh_active")
#undef catherine_high_refresh_active
#pragma push_macro("catherine_native_presentation_enabled")
#undef catherine_native_presentation_enabled
#pragma push_macro("catherine_announcement_frame_clock")
#undef catherine_announcement_frame_clock
#pragma push_macro("catherine_timing_progress")
#undef catherine_timing_progress
#pragma push_macro("catherine_timing_tick")
#undef catherine_timing_tick
#pragma push_macro("f_70005c8010")
#undef f_70005c8010
#pragma push_macro("f_70005c8020")
#undef f_70005c8020
#pragma push_macro("f_70002f3a50")
#undef f_70002f3a50
#pragma push_macro("CATHERINE_NATIVE_GAUGE_IMPLEMENTATION")
#undef CATHERINE_NATIVE_GAUGE_IMPLEMENTATION
static void*gauge_fixture_forbidden_memory(uint64_t p,unsigned n,unsigned w){(void)p;(void)n;(void)w;abort();}
static int gauge_fixture_false(void){return 0;}
static uint64_t gauge_fixture_forbidden_clock(void){abort();}
static float gauge_fixture_forbidden_progress(void){abort();}
static unsigned gauge_fixture_forbidden_tick(void){abort();}
static void gauge_fixture_forbidden_sin(Cpu*c){(void)c;abort();}
static void gauge_fixture_forbidden_cos(Cpu*c){(void)c;abort();}
static void gauge_fixture_forbidden_matrix(Cpu*c){(void)c;abort();}
#define LD8(p) (*(uint8_t*)gauge_fixture_forbidden_memory(p,sizeof(uint8_t),0))
#define ST8(p,v) (*(uint8_t*)gauge_fixture_forbidden_memory(p,sizeof(uint8_t),1)=(uint8_t)(v))
#define LD16(p) (*(uint16_t*)gauge_fixture_forbidden_memory(p,sizeof(uint16_t),0))
#define ST16(p,v) (*(uint16_t*)gauge_fixture_forbidden_memory(p,sizeof(uint16_t),1)=(uint16_t)(v))
#define LD32(p) (*(uint32_t*)gauge_fixture_forbidden_memory(p,sizeof(uint32_t),0))
#define ST32(p,v) (*(uint32_t*)gauge_fixture_forbidden_memory(p,sizeof(uint32_t),1)=(uint32_t)(v))
#define LD64(p) (*(uint64_t*)gauge_fixture_forbidden_memory(p,sizeof(uint64_t),0))
#define ST64(p,v) (*(uint64_t*)gauge_fixture_forbidden_memory(p,sizeof(uint64_t),1)=(uint64_t)(v))
#define LD128(p) (*(u128*)gauge_fixture_forbidden_memory(p,sizeof(u128),0))
#define ST128(p,v) (*(u128*)gauge_fixture_forbidden_memory(p,sizeof(u128),1)=(u128)(v))
#define catherine_high_refresh_active gauge_fixture_false
#define catherine_native_presentation_enabled gauge_fixture_false
#define catherine_announcement_frame_clock gauge_fixture_forbidden_clock
#define catherine_timing_progress gauge_fixture_forbidden_progress
#define catherine_timing_tick gauge_fixture_forbidden_tick
#define f_70005c8010 gauge_fixture_forbidden_sin
#define f_70005c8020 gauge_fixture_forbidden_cos
#define f_70002f3a50 gauge_fixture_forbidden_matrix
#define CATHERINE_NATIVE_GAUGE_IMPLEMENTATION 1
#ifndef CATHERINE_GAUGE_TEST_HEADER
#define CATHERINE_GAUGE_TEST_HEADER "native_gauge_curve.h"
#endif
#include CATHERINE_GAUGE_TEST_HEADER
#pragma pop_macro("CATHERINE_NATIVE_GAUGE_IMPLEMENTATION")
#pragma pop_macro("f_70002f3a50")
#pragma pop_macro("f_70005c8020")
#pragma pop_macro("f_70005c8010")
#pragma pop_macro("catherine_timing_tick")
#pragma pop_macro("catherine_timing_progress")
#pragma pop_macro("catherine_announcement_frame_clock")
#pragma pop_macro("catherine_native_presentation_enabled")
#pragma pop_macro("catherine_high_refresh_active")
#pragma pop_macro("ST128")
#pragma pop_macro("ST64")
#pragma pop_macro("ST32")
#pragma pop_macro("ST16")
#pragma pop_macro("ST8")
#pragma pop_macro("LD128")
#pragma pop_macro("LD64")
#pragma pop_macro("LD32")
#pragma pop_macro("LD16")
#pragma pop_macro("LD8")
#ifdef __cplusplus
}
#endif
#endif
