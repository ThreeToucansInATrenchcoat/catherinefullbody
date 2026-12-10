typedef struct {
 uint32_t used_normal, target_normal, damping24, current_impulse, source_angle;
 uint32_t initialized, phase, flag10, mode6, source_fpcr;
 uint32_t damping_segment, used_counter, ramp_threshold, ramp_amplitude, post_normal;
 uint32_t damping20, ramp_threshold20, ramp_amplitude20;
} NeedleOperands;
typedef struct { uint32_t angle, damping20, damping24, used_normal, applied; } NeedleVisual;
typedef struct { uint32_t a0[4],e0[4],angle; } NeedleBoardOutput;
typedef struct{uint32_t initialized,phase,ownerD,counter,source_angle,legacy_mode;float progress;} GaugeDInput;
extern "C" unsigned gauge_test_needle(const Cpu*,const NeedleOperands*,float,NeedleVisual*,NeedleBoardOutput*);
extern "C" unsigned gauge_test_D(const Cpu*,const GaugeDInput*,uint32_t*);
