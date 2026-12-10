static bool use_common_reset,canonical_filter;
static unsigned common_reset_calls;
struct MovingRow{uint64_t frame;uint32_t profile,moving,rate,tick,admitted,fraction,logical;uint32_t physical[3],cells[3],before[4],after[4],words[7],matrix[16],desired[7],reserved;};
static std::vector<MovingRow> moving_rows;static MovingRow* active_moving;

static uint64_t marker_vtable[8]={0x700003e620ull,0x7000002640ull,0x700003e630ull,0x700003e370ull,0x700003e360ull,0x700003e640ull,0x700003e480ull,0x700003e650ull};
static unsigned char common_vtables[12][0x200];
static unsigned char common_actor_sdk[0x70];
static uint64_t common_strategy[32],common_pose[4],common_actor_vt[64],common_actor_list,common_null;
static std::vector<uint64_t> common_order;
static unsigned char* common_memory(uint64_t p){if(p>=0x7000931b38ull&&p<0x7000931b78ull)return (unsigned char*)marker_vtable+p-0x7000931b38ull;const uint64_t vt[]={0x7000ac2e20ull,0x7000ac2fd0ull,0x7000ac34e0ull,0x7000ac3180ull,0x7000ac3330ull,0x7000ac2220ull,0x7000ac23d8ull,0x7000ac2588ull,0x7000ac2738ull,0x7000ac28e8ull,0x7000ac2a98ull,0x7000ac2c48ull};for(unsigned i=0;i<12;i++)if(p>=vt[i]&&p<vt[i]+0x200)return common_vtables[i]+(p-vt[i]);return nullptr;}
static bool use_authored_parent=false;
void f_7000196010(Cpu*c){common_order.push_back(0x196010);if(use_authored_parent)common_original(c);else{if(LD32(c->x[0]+0x190)==0)++common_reset_calls;common_trial(c);}}

void f_7000196850(Cpu*c){common_order.push_back(0x196850);if(active_moving){memcpy(active_moving->before,boss+0x310,16);memcpy(active_moving->cells,boss+0xf0,12);}last_admitted=0;if(canonical_filter)f_original(c);else f_candidate(c);if(last_admitted){assert(!memcmp(sink_eye+4,last_decision.render,16));assert(!memcmp(sink_target,last_decision.render+4,12));}if(active_moving){active_moving->admitted=last_admitted;active_moving->fraction=last_admitted?last_decision.fraction:0;active_moving->logical=last_admitted?last_decision.logical_update:0;if(last_admitted)memcpy(active_moving->desired,last_decision.desired,28);memcpy(active_moving->words,boss+0x360,16);memcpy(active_moving->words+4,boss+0x380,12);memcpy(active_moving->matrix,sdk_view+0x20,64);}}
void f_7000188fa0(Cpu*c){(canonical_filter?f_original_188fa0:f_candidate_188fa0)(c);}
void f_700018a880(Cpu*c){(canonical_filter?f_original_18a880:f_candidate_18a880)(c);}
void f_700018bd10(Cpu*c){(canonical_filter?f_original_18bd10:f_candidate_18bd10)(c);}
void f_700018d1d0(Cpu*c){(canonical_filter?f_original_18d1d0:f_candidate_18d1d0)(c);}
void f_7000192dd0(Cpu*c){(canonical_filter?f_action8_original:f_action8_candidate)(c);}
void f_7000089380(Cpu*c){action_record(c,0x7000089380);}
void f_700024fb80(Cpu*c){action_record(c,0x700024fb80);}
void f_70000f5590(Cpu*c){action_record(c,0x70000f5590);}
void f_70001bfb10(Cpu*c){action_record(c,0x70001bfb10);}
void f_70001aab80(Cpu*c){fputs("UNEXPECTED feedback path for scopedClass8/9/13\n",stderr);abort();}
void f_7000250950(Cpu*c){action_record(c,0x7000250950);}
void f_7000195920(Cpu*c){action_record(c,0x7000195920);c->x[0]=0;}
void f_700022f2c0(Cpu*c){action_record(c,0x700022f2c0);c->x[0]=0;}
static void common_virtual(Cpu*c){
 common_order.push_back(c->pc);
 switch(c->pc){
 case 0x700003e370ull:f_700003e370(c);return;
 case 0x700003e480ull:f_700003e480(c);return;
 case 0x700003e650ull:f_700003e650(c);return;
 case 0x7000188f20ull:f_7000188f20(c);return;
 case 0x700018bc90ull:f_700018bc90(c);return;
 case 0x7000191180ull:f_7000191180(c);return;
 case 0x700018b160ull:f_700018b160(c);return;
 case 0x700018d860ull:f_700018d860(c);return;
 case 0x70001937b0ull:f_70001937b0(c);return;
 case 0x7000188c20ull:f_7000188c20(c);return;
 case 0x700018b920ull:f_700018b920(c);return;
 case 0x7000190dc0ull:f_7000190dc0(c);return;
 case 0x7000000200ull:action_virtual(c);return;
 case 0x7000000100ull:c->x[0]=0x1234;return;
 case 0x7000000300ull:action_record(c,c->pc);c->x[0]=(uintptr_t)common_pose;return;
 case 0x7000000500ull:c->x[0]=(uintptr_t)&common_actor_list;return;
 case 0x7000000600ull:c->x[0]=(uintptr_t)common_pose;return;
 case 0x7000000400ull:action_record(c,c->pc);c->x[0]=0;return;
 default:fprintf(stderr,"UNSUPPORTED common virtual %llx LR%llx owner%llx\n",(unsigned long long)c->pc,(unsigned long long)c->x[30],(unsigned long long)c->x[0]);abort();}
}

void f_7000197940(Cpu*c){action_record(c,0x7000197940);c->x[0]=0;} /* bounded relative-turn service; not camera/state/clock */

void f_7000189880(Cpu*c){(canonical_filter?action4_original_189880:action4_candidate_189880)(c);}
void f_700018c190(Cpu*c){(canonical_filter?action4_original_18c190:action4_candidate_18c190)(c);}
void f_70002504b0(Cpu*c){action_record(c,0x70002504b0ull);c->x[0]=0;}
void f_700008abf0(Cpu*c){action_record(c,0x700008abf0ull);assert(LD64((uintptr_t)boss+0x588)==0);/* bounded unresolved attachment; Source tests null next */}
void f_7000199bf0(Cpu*c){action_record(c,0x7000199bf0ull);/* bounded attack grid service; camera fixture does not claim grid output */}
