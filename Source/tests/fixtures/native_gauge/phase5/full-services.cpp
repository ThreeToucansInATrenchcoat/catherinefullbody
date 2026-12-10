static bool getter_mode6,active_clip;
alignas(16)static unsigned char models[2][0x1000],sdk_nodes[2][0x200],camera_mem[0x400];
#include "bridge_core.cpp"
struct Call{Cpu cpu;};static std::vector<Call>ledger;
static void note(Cpu*c){ledger.push_back({*c});}
extern "C" int catherine_high_refresh_active(){return high;}
extern "C" unsigned actual_timing_tick();
extern "C" int fixture_high(){return high;}
extern "C" int fixture_native(){return 1;}
extern "C" unsigned catherine_timing_tick(){return actual_timing_tick();}
void rt_udf(Cpu*,uint64_t){throw std::runtime_error("UDF");}
void f_700008bdb0(Cpu*c){note(c);c->x[0]=0;}
void f_700009c1a0(Cpu*c){note(c);c->x[0]=(uintptr_t)app;}
void f_700009bed0(Cpu*c){note(c);c->x[0]=(uintptr_t)app;}
void f_700009a990(Cpu*c){note(c);c->x[0]=getter_mode6&&c->x[1]==6;}
void f_70000f6320(Cpu*c){note(c);c->x[0]=0;}
void f_7000080300(Cpu*c){note(c);ST32(c->x[1]+0x10,0);ST32(c->x[1]+0x14,0);ST32(c->x[1]+0x18,0);ST32(c->x[1]+0x1c,0x3f800000);}
void f_7000080060(Cpu*c){note(c);ST32(c->x[1]+0x10,0x3f800000);ST32(c->x[1]+0x14,0x40000000);ST32(c->x[1]+0x18,0x40400000);ST32(c->x[1]+0x1c,0);}
void f_70002e71d0(Cpu*c){note(c);if(late_edit&&!late_done){late_done=true;uint64_t o=(uintptr_t)job;if(late_edit==1)catherine_native_gauge_reset();if(late_edit==2)ST32(o+0x3c,LD32(o+0x3c)+1);if(late_edit==3)ST32(o+0x40,LD32(o+0x40)+1);if(late_edit==4)ST8(o+0xd,1);if(late_edit==5)ST32(o+0x38,0x44000000);if(late_edit==6)ST32(o+0x84,0x3f800000);if(late_edit==7)ST64((uintptr_t)models[0],7);}c->x[0]=active_clip?(uintptr_t)parent:0;}
void f_7000087a60(Cpu*c){note(c);}
void f_7000089380(Cpu*c){note(c);}
void f_7000089110(Cpu*c){note(c);}
void f_7000277ff0(Cpu*c){note(c);}
void catherine_c02_movement_begin(uint64_t,uint64_t,uint64_t,uint64_t){}
void catherine_c02_movement_published(uint64_t){}
void catherine_qa_native_model_observe(uint64_t,uint64_t){}

alignas(16)static unsigned char aux[0x800],ref[0x80];
void f_7000088650(Cpu*c){note(c);unsigned n=c->x[1]==0x700072dca7ull?0:c->x[1]==0x700072409bull?1:c->x[1]==0x700074139bull?2:c->x[1]==0x700074463eull?3:4;c->x[0]=(uintptr_t)aux+n*0x180;}
void f_700008aa10(Cpu*c){note(c);}
void f_700008ad20(Cpu*c){note(c);c->x[0]=(uintptr_t)ref;}
void f_700008ad80(Cpu*c){note(c);}
void f_700008adc0(Cpu*c){note(c);}
void f_70002dc8a0(Cpu*c){note(c);c->x[0]=(uintptr_t)aux;}
void f_70002e1980(Cpu*c){note(c);}
void f_70002e28a0(Cpu*c){note(c);}
void f_70002ad690(Cpu*c){note(c);}
void f_70002ad730(Cpu*c){note(c);c->v[0]=0;}
void f_70002af320(Cpu*c){note(c);c->v[0]=0;}
void f_70002afa10(Cpu*c){note(c);c->x[0]=0;}
void f_70002b7240(Cpu*c){note(c);c->x[0]=0;}
void f_70002acf50(Cpu*c){note(c);}
void f_70002e6a80(Cpu*c){note(c);c->x[0]=(uintptr_t)aux;}
void f_70002e91f0(Cpu*c){note(c);}

void f_700009ac00(Cpu*c){note(c);c->x[0]=0;}

void f_7000089340(Cpu*c){note(c);}

void f_7000087f90(Cpu*c){note(c);}

void f_7000086800(Cpu*c){note(c);}

void f_70000881d0(Cpu*c){note(c);}

void f_7000088220(Cpu*c){note(c);}

void f_7000089130(Cpu*c){note(c);}

void f_70000891d0(Cpu*c){note(c);}

void f_7000089880(Cpu*c){note(c);}

void f_70000860a0(Cpu*c){note(c);}

void f_70002e6510(Cpu*c){note(c);}

void f_70002afa90(Cpu*c){note(c);if(c->x[1]){ST32(c->x[1],0x40a00000);ST32(c->x[1]+4,0x40e00000);ST32(c->x[1]+8,0x41300000);}if(c->x[2]){ST32(c->x[2],0);ST32(c->x[2]+4,0);ST32(c->x[2]+8,0x3f3504f3);ST32(c->x[2]+12,0x3f3504f3);}c->x[0]=1;}

void f_70002e7230(Cpu*c){note(c);}

static std::vector<uint64_t> facing_ledger;
void catherine_p1_facing_begin(uint64_t a,uint64_t b){facing_ledger.insert(facing_ledger.end(),{1,a,b});}
void catherine_c04_facing_begin(uint64_t a,uint64_t b){facing_ledger.insert(facing_ledger.end(),{2,a,b});}
void catherine_p1_facing_published(uint64_t a){facing_ledger.insert(facing_ledger.end(),{3,a});}
void catherine_c04_facing_published(uint64_t a){facing_ledger.insert(facing_ledger.end(),{4,a});}
void f_7000088060(Cpu*c){note(c);c->x[0]=LD32((uintptr_t)job+0x3c)>=32;}

extern "C" void gauge_test_D_copy(uint64_t*);
static bool bad_rotation_upper,bad_rotation_wrapper;static unsigned wrong_upper_checks;
static unsigned dbg_prepares,dbg_armed,dbg_valid,dbg_matched,dbg_wrongquat;
static void debug_D(Cpu*c,uint64_t o,uint64_t wrapper){uint64_t t[16]={};gauge_test_D_copy(t);dbg_prepares++;dbg_armed+=t[0];dbg_valid+=t[1];if(dbg_prepares<8)fprintf(stderr,"DP lr%llx phase%u c%u flags%u/%u active%llu armed%llu valid%llu ptr%llx/%llx node%llx p%g\n",(unsigned long long)c->x[30],LD32(o+8),LD32(o+0x3c),LD8(o+0xd),LD8(o+0x10),(unsigned long long)t[10],(unsigned long long)t[0],(unsigned long long)t[1],(unsigned long long)wrapper,(unsigned long long)t[2],(unsigned long long)t[5],fraction);}
static u128 rotation_trace(const Cpu*c,uint64_t sdk,u128 original){uint64_t t[16]={};gauge_test_D_copy(t);if(candidate_enabled&&t[1]&&t[5]==sdk){dbg_matched++;dbg_wrongquat+=memcmp(&original,t+6,16)!=0;if(dbg_matched<4)fprintf(stderr,"MATCH wrapper%llx expected%llx wrong%u\n",(unsigned long long)c->x[20],(unsigned long long)t[2],dbg_wrongquat);}if(bad_rotation_upper&&candidate_enabled){auto upper=LD64(c->sp+24);ST64(c->sp+24,0x7000000000ull);auto out=catherine_native_gauge_rotation_bits(c,sdk,original);ST64(c->sp+24,upper);assert(out==original);wrong_upper_checks++;return out;}return catherine_native_gauge_rotation_bits(c,sdk,original);}
