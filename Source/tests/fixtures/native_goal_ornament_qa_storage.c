#include "cpu.h"
#include "simd.h"
#include <math.h>
#include <string.h>
extern unsigned char *goal_qa_memory(uint64_t);
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#define LD8(p) (*(uint8_t*)goal_qa_memory(p))
#define LD16(p) (*(uint16_t*)goal_qa_memory(p))
#define LD32(p) (*(uint32_t*)goal_qa_memory(p))
#define LD64(p) (*(uint64_t*)goal_qa_memory(p))
#define LD128(p) (*(u128*)goal_qa_memory(p))
extern int goal_qa_high(void),goal_qa_presentation(void);
extern uint64_t goal_qa_clock(void);
extern float catherine_timing_progress(void);
extern void goal_qa_curve(Cpu*);
#define catherine_high_refresh_active goal_qa_high
#define catherine_native_presentation_enabled goal_qa_presentation
#define catherine_announcement_frame_clock goal_qa_clock
#define f_70001f17d0 goal_qa_curve
#define CATHERINE_NATIVE_QA_IMPLEMENTATION
#include "native_qa_ornament.h"
unsigned goal_qa_untouched(void){
 const CatherineQaState zero={0};
 return !memcmp(&catherine_qa_parameters,&zero,sizeof zero)&&!catherine_qa_depth&&
 catherine_qa_tail_pending==UINT32_MAX&&!catherine_qa_completed_epoch&&!catherine_qa_completed_count;
}
