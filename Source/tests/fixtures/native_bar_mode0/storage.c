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

/* Real NativeIcon implementation, explicitly unadmitted in this independent
   suite. Source calls stay intact; enabled coverage lives in native_load_icon_test. */
#undef catherine_native_presentation_enabled
#define catherine_native_presentation_enabled harness_icon_disabled
int harness_icon_disabled(void){return 0;}
#define CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION 1
#include "native_load_icon.h"

#define CATHERINE_LOAD_ICON_QA_IMPLEMENTATION 1
#include "qa_load_icon.candidate.h"
#define CATHERINE_NATIVE_LOAD_ICON_IMPLEMENTATION 1
#include "native_load_icon.h"
#define CATHERINE_BAR_MSGWINDOW_QA_IMPLEMENTATION 1
#include "qa_bar_msgwindow.h"
#undef catherine_native_presentation_enabled
#define catherine_native_presentation_enabled harness_bar_policy
#define catherine_announcement_frame_clock harness_bar_clock
#define CATHERINE_NATIVE_BAR_MODE0_IMPLEMENTATION 1
#include "native_bar_mode0.h"

#include "native_bar_alt_disabled.c"
