#include "cpu.h"
#include <stddef.h>
#include <stdlib.h>
/* REAL disabled core. Any unexpected metadata guest read is a hard failure. */
static void* bf_disabled_memory(uint64_t address,size_t size){(void)address;(void)size;abort();}
#undef LD8
#undef LD32
#undef LD64
#define LD8(p) (*(uint8_t*)bf_disabled_memory(p,1))
#define LD32(p) (*(uint32_t*)bf_disabled_memory(p,4))
#define LD64(p) (*(uint64_t*)bf_disabled_memory(p,8))
#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_boss_disabled
int harness_boss_disabled(void){return 0;}
#define CATHERINE_BOSS_FEEDBACK_IMPLEMENTATION
#include "native_boss_feedback_split.h"

unsigned catherine_timing_tick(void);
#include "native_boss_block_color.h"
#define CATHERINE_BOSS_FEEDBACK_QA_IMPLEMENTATION
#include "qa_native_boss_feedback.h"
