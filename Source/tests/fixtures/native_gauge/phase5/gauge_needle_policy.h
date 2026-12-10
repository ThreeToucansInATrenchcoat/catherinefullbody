/* Current Source operands only. No rendered result is retained between frames. */
typedef struct {
 GaugeBegin owner;
 NeedleOperands input;
 uint32_t post[15],board[8];
 unsigned staged,normal,committed;
} GaugeNeedleState;
static GaugeNeedleState ng_needle;
typedef struct {uint64_t model,sdk,frame,generation;uint32_t original[4],native[4];unsigned valid;} GaugeRotationSink;
static GaugeRotationSink ng_rotation[2];
static struct {GaugeRotationSink sink;GaugeBegin interval;uint64_t wrapper;uint32_t counter,angle;unsigned armed,ownerD,flag10,uses_needle;} ng_D;
static const unsigned ng_needle_offsets[15]={0x14,0x1c,0x20,0x24,0x28,0x2c,0x30,0x34,0x3c,0x40,0x44,0x48,0x4c,0x50,0xf0};
static int ng_needle_event(const Cpu*c,uint64_t o){
 return __atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)==ng_thread()&&ng.active&&!ng.blocked&&o==ng.begin.owner&&!c->fpcr&&ng.begin.frame==catherine_announcement_frame_clock()&&ng.begin.generation==__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE)&&catherine_timing_tick()&&LD32(o+8)==5;
}
void catherine_native_gauge_needle_begin(const Cpu*c,uint64_t o,uint32_t used_counter){
 if(!ng_needle_event(c,o))return;
 ng_needle.staged=ng_needle.normal=ng_needle.committed=0;
 NeedleOperands in;memset(&in,0,sizeof in);
 in.initialized=1;in.phase=5;in.used_counter=used_counter;
 in.damping20=(uint32_t)c->v[0];
 in.source_fpcr=c->fpcr;ng_needle.input=in;ng_needle.owner=ng.begin;ng_needle.staged=1;
}
void catherine_native_gauge_capture_normal(const Cpu*c,uint64_t o,uint32_t used_normal){
 if(!ng_needle_event(c,o)||!ng_needle.staged||ng_needle.owner.frame!=ng.begin.frame)return;
 ng_needle.input.used_normal=used_normal;ng_needle.input.target_normal=LD32(o+0x1c);
 ng_needle.normal=1;
}
void catherine_native_gauge_capture_impulse(const Cpu*c,uint64_t o,uint32_t impulse){
 if(!ng_needle_event(c,o)||!ng_needle.staged||!ng_needle.normal||ng_needle.owner.frame!=ng.begin.frame)return;
 ng_needle.input.current_impulse=impulse;
}
void catherine_native_gauge_needle_commit(const Cpu*c,uint64_t o){
 if(!ng_needle_event(c,o)||!ng_needle.staged||!ng_needle.normal||ng_needle.owner.frame!=ng.begin.frame)return;
 /* Source can retarget at 6F8D0 after damping. The next fractional interval uses
    the actual current parameters published by that retarget, not their old values. */
 ng_needle.input.ramp_threshold=LD32(o+0x48);ng_needle.input.ramp_amplitude=LD32(o+0x2c);
 ng_needle.input.ramp_threshold20=LD32(o+0x44);ng_needle.input.ramp_amplitude20=LD32(o+0x28);
 ng_needle.input.damping_segment=ng_needle.input.used_counter<ng_needle.input.ramp_threshold?1:2;
 ng_needle.input.damping24=LD32(o+0x24);ng_needle.input.source_angle=LD32(o+0xf0);ng_needle.input.post_normal=LD32(o+0x14);
 for(unsigned k=0;k<15;k++)ng_needle.post[k]=LD32(o+ng_needle_offsets[k]);
 for(unsigned r=0;r<2;r++)for(unsigned k=0;k<4;k++)ng_needle.board[r*4+k]=LD32(o+(r?0xe0:0xa0)+k*4);
 ng_needle.committed=1;
}
static int ng_needle_current(const Cpu*c,uint64_t o){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread()||!ng.active||ng.blocked||!ng_needle.committed||o!=ng.begin.owner||c->fpcr)return 0;
 if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE)||!ng_same(&ng.begin,&ng_needle.owner)||LD32(o+8)!=5||LD8(o+0x10))return 0;
 /* Commit precedes the original counter increment. Permit that exact increment only. */
 for(unsigned k=0;k<15;k++)if(LD32(o+ng_needle_offsets[k])!=ng_needle.post[k]+(ng_needle_offsets[k]==0x3c?1u:0u))return 0;
 for(unsigned r=0;r<2;r++)for(unsigned k=0;k<4;k++)if(LD32(o+(r?0xe0:0xa0)+k*4)!=ng_needle.board[r*4+k])return 0;
 return 1;
}
static int ng_needle_evaluate(const Cpu*c,uint64_t o,float p,NeedleVisual*v,NeedleBoardOutput*b){
 if(!ng_needle_current(c,o))return 0;
 if(LD64(0x7000cc8098ull)!=0x70054f6928ull||LD64(0x7000cc80a0ull)!=0x70054efd38ull)return 0;
 needle_curve(c,&ng_needle.input,p,1,v);if(!v->applied)return 0;
 return needle_board_curve(c,&ng_needle.input,p,1,b);
}
static void ng_rotation_prepare(const Cpu*c,uint64_t o,unsigned role){
 if(role>=2)return;ng_rotation[role].valid=0;
 if(c->x[30]!=(role?0x7000070150ull:0x700006ff1cull))return;
 NeedleVisual visual;NeedleBoardOutput board;
 if(!ng_needle_evaluate(c,o,ng.begin.pre.progress,&visual,&board))return;
 if(!ng.begin.models[role]||!ng.begin.sdk[role])return;
 _Alignas(16)unsigned char frame[0x400]={0},pose[16]={0};
 CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)frame,sizeof frame);CATHERINE_GAUGE_PRIVATE_BEGIN((uintptr_t)pose,sizeof pose);
 unsigned host=_mm_getcsr();GaugeRotationSink*t=&ng_rotation[role];
 for(unsigned pass=0;pass<2;pass++){
  memcpy(frame+0x200-144,(const void*)(uintptr_t)(c->x[29]-144),144);
  Cpu copy=*c;copy.x[29]=(uintptr_t)frame+0x200;rt_fpcr_sync(&copy);
  memcpy(pose,pass?(role?board.e0:board.a0):ng_needle.board+role*4,16);
  gauge_rotation_argument(&copy,(uintptr_t)pose);
  memcpy(pass?t->native:t->original,frame+0x200-128,16);
 }
 _mm_setcsr(host);CATHERINE_GAUGE_PRIVATE_END();CATHERINE_GAUGE_PRIVATE_END();
 t->model=ng.begin.models[role];t->sdk=ng.begin.sdk[role];t->frame=ng.begin.frame;t->generation=ng.begin.generation;t->valid=1;
}
void catherine_native_gauge_D_prepare(const Cpu*c,uint64_t o,uint64_t wrapper){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread())return;
 ng_D.sink.valid=0;
 if(!ng.active||ng.blocked||o!=ng.begin.owner||c->fpcr||c->x[30]!=0x7000070308ull||wrapper!=c->sp+0x150ull)return;
 if(ng.begin.frame!=catherine_announcement_frame_clock()||ng.begin.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE))return;
 unsigned ownerD=LD8(o+0xd);if(ownerD>1||(LD8(0x7000d06360ull)&1u))return;
 uint32_t counter=LD32(o+0x3c),angle=LD32(o+0xf0),phase=LD32(o+8);
 if((!ownerD&&phase!=5)||phase!=ng.begin.pre.phase||(uint32_t)c->v[3]!=(angle^0x80000000u))return;
 if(catherine_timing_tick()){ng_D.interval=ng.begin;ng_D.counter=counter;ng_D.angle=angle;ng_D.ownerD=ownerD;ng_D.armed=1;}
 else if(!ng_D.armed||ownerD!=ng_D.ownerD||!ng_same(&ng.begin,&ng_D.interval)||counter!=ng_D.counter||angle!=ng_D.angle)return;
 uint64_t sdk=LD64(wrapper+8);if(!sdk)return;
 float p=ng.begin.pre.progress;uint32_t pb;memcpy(&pb,&p,4);if(!pb||pb>=0x3f800000u)return;
 if(LD64(0x7000cc8098ull)!=0x70054f6928ull||LD64(0x7000cc80a0ull)!=0x70054efd38ull)return;
 GaugeDInput zero={1,phase,1,counter,angle,0,0},fresh=zero;fresh.progress=p;
 ng_D.flag10=LD8(o+0x10);ng_D.uses_needle=phase==5&&!ng_D.flag10;
 if(ng_D.uses_needle){NeedleVisual v;NeedleBoardOutput b;if(ng_needle_evaluate(c,o,p,&v,&b))fresh.source_angle=v.angle;else return;}
 if(ownerD){if(!gauge_D_curve(c,&zero,ng_D.sink.original)||!gauge_D_curve(c,&fresh,ng_D.sink.native))return;}
 else {if(!gauge_D0_curve(c,angle,ng_D.sink.original)||!gauge_D0_curve(c,fresh.source_angle,ng_D.sink.native))return;}
 ng_D.wrapper=wrapper;ng_D.counter=counter;ng_D.angle=angle;ng_D.ownerD=ownerD;
 ng_D.sink.sdk=sdk;ng_D.sink.frame=ng.begin.frame;ng_D.sink.generation=ng.begin.generation;ng_D.sink.valid=1;
}
u128 catherine_native_gauge_rotation_bits(const Cpu*c,uint64_t sdk,u128 original){
 if(__atomic_load_n(&ng_owner_thread,__ATOMIC_ACQUIRE)!=ng_thread()||!ng.active||ng.blocked||c->x[30]!=0x700008ad50ull)return original;
 if(ng_D.sink.valid&&ng_D.sink.sdk==sdk&&c->x[20]==ng_D.wrapper){
  ng_D.sink.valid=0;uint64_t o=ng.begin.owner;
  if(c->x[29]!=c->sp+16||LD64(c->sp+24)!=0x7000070670ull)return original;
  if(c->fpcr||!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u))return original;
  if(ng_D.sink.frame!=catherine_announcement_frame_clock()||ng_D.sink.frame!=ng.begin.frame||ng_D.sink.generation!=__atomic_load_n(&ng_generation,__ATOMIC_ACQUIRE))return original;
  uint64_t job,models[2],nodes[2];if(!ng_scope(o,&job,models,nodes)||job!=ng.begin.job||models[0]!=ng.begin.models[0]||models[1]!=ng.begin.models[1])return original;
  if(LD32(o+8)!=ng.begin.pre.phase||LD32(o+0x3c)!=ng_D.counter||LD32(o+0xf0)!=ng_D.angle||LD8(o+0xd)!=ng_D.ownerD||LD8(o+0x10)!=ng_D.flag10||(ng_D.uses_needle&&!ng_needle_current(c,o))||LD64(ng_D.wrapper+8)!=sdk||memcmp(&original,ng_D.sink.original,16))return original;
  u128 out;memcpy(&out,ng_D.sink.native,16);return out;
 }
 unsigned match=0;for(unsigned r=0;r<2;r++)match|=ng_rotation[r].valid&&ng_rotation[r].sdk==sdk&&c->x[20]==ng_rotation[r].model+0x4a0;
 if(!match)return original;
 if(c->x[29]!=c->sp+16||LD64(c->sp+24)!=0x7000088bfcull)return original;
 if(!catherine_high_refresh_active()||!catherine_native_presentation_enabled()||(LD8(0x7000d06360ull)&1u)||!ng_needle_current(c,ng.begin.owner))return original;
 uint64_t job,models[2],nodes[2];if(!ng_scope(ng.begin.owner,&job,models,nodes)||job!=ng.begin.job)return original;
 for(unsigned r=0;r<2;r++){
  GaugeRotationSink*t=&ng_rotation[r];if(!t->valid||t->sdk!=sdk||c->x[20]!=t->model+0x4a0||models[r]!=t->model||nodes[r]!=sdk)continue;t->valid=0;
  if(t->frame!=ng.begin.frame||t->generation!=ng.begin.generation||memcmp(&original,t->original,16))return original;
  u128 out;memcpy(&out,t->native,16);return out;
 }
 return original;
}
