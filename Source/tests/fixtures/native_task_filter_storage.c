#include "cpu.h"
#include "native_task_filter.h"
CatherineUndoFilterDerived catherine_native_undo_filter_state;
CatherineTaskFilterDerived catherine_native_task_filter_state;

/* Real trace implementation: this focused fixture explicitly keeps it disabled.
   The separate alpha regression exercises default/off/on and all trace payloads. */
#define CATHERINE_STAGE_ALPHA_QA_IMPLEMENTATION
#include "qa_stage_alpha.h"
#undef CATHERINE_STAGE_ALPHA_QA_IMPLEMENTATION

/* Real native-alpha implementation; this independent no-op regression disables
   its admission, while the dedicated native-alpha suite exercises admission. */
#define catherine_high_refresh_active harness_high
#define catherine_native_presentation_enabled harness_alpha_disabled
#define CATHERINE_NATIVE_STAGE_ALPHA_IMPLEMENTATION 1
#include "native_stage_alpha.h"
int harness_alpha_disabled(void){return 0;}

#define CATHERINE_NATIVE_STAGE_ALPHA_QA_IMPLEMENTATION 1
#include "qa_native_stage_alpha.h"
