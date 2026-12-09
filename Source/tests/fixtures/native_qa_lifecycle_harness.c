#include "cpu.h"
#include "qa_bar_msgwindow.h"
#define catherine_high_refresh_active fixture_native_bar_disabled
#define catherine_native_presentation_enabled fixture_native_bar_disabled
#include "native_bar_mode0.h"
#undef catherine_native_presentation_enabled
#undef catherine_high_refresh_active

#include "simd.h"
#include "native_qa_ornament.h"
extern unsigned char*qa_fixture_memory(uint64_t);
extern void qa_fixture_store(uint64_t,const void*,unsigned);
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
#undef LD8
#define LD8(p) (*(uint8_t*)qa_fixture_memory(p))
#undef ST8
#define ST8(p,v) do{uint8_t qa_v=(uint8_t)(v);qa_fixture_store((p),&qa_v,1);}while(0)
#undef LD16
#define LD16(p) (*(uint16_t*)qa_fixture_memory(p))
#undef ST16
#define ST16(p,v) do{uint16_t qa_v=(uint16_t)(v);qa_fixture_store((p),&qa_v,2);}while(0)
#undef LD32
#define LD32(p) (*(uint32_t*)qa_fixture_memory(p))
#undef ST32
#define ST32(p,v) do{uint32_t qa_v=(uint32_t)(v);qa_fixture_store((p),&qa_v,4);}while(0)
#undef LD64
#define LD64(p) (*(uint64_t*)qa_fixture_memory(p))
#undef ST64
#define ST64(p,v) do{uint64_t qa_v=(uint64_t)(v);qa_fixture_store((p),&qa_v,8);}while(0)
#undef LD128
#define LD128(p) (*(u128*)qa_fixture_memory(p))
#undef ST128
#define ST128(p,v) do{u128 qa_v=(u128)(v);qa_fixture_store((p),&qa_v,16);}while(0)
void f_70000f0910(Cpu*);
void f_70000f2bb0(Cpu*);
void f_70000f3ca0(Cpu*);
void f_70005c7ff0(Cpu*);
void f_70001ef020(Cpu*);
void f_70001f03f0(Cpu*);
void f_70002f26b0(Cpu*);
void f_70002f26c0(Cpu*);
/* QA_CALLBACK_0f0910 */
/* QA_CALLBACK_0f2bb0 */
/* QA_CALLBACK_0f3ca0 */
/* QA_CALLBACK_1ef020 */
/* QA_CALLBACK_1f03f0 */
/* QA_LIFECYCLE_qa_original_construct */
/* QA_LIFECYCLE_qa_candidate_construct */
/* QA_LIFECYCLE_qa_original_bind */
/* QA_LIFECYCLE_qa_candidate_bind */
