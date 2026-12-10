#include <atomic>
#include "cpu.h"
#include "simd.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <vector>
#include <string>
#include <initializer_list>
extern "C" void catherine_timing_publish(uint32_t);
extern "C" uint64_t actual_frame_clock(void);
static bool clock_override=false;static uint64_t fake_clock=0;
extern "C" uint64_t catherine_announcement_frame_clock(){return clock_override?fake_clock:actual_frame_clock();}
static unsigned char action_static[0x2000],action_environment[0x100];
static bool action_backend;static float action_clip;static unsigned action_calls_count;static void action_virtual(Cpu*);
static unsigned high=0,tick=1,legacy=0,layout=2,native_on=1;
static int axis_x=0,axis_y=0;
static float dt=1.f/30;
alignas(16) static unsigned char constants[0x2000],rodata[0x90000],globals[0x5000],boss[0x800],actor[0x800],component[0x800],config[0x1000],point[0x800],app[128],stack_mem[0x4000];
static unsigned char manager[0x700],stage[0x500];static uint64_t manager_pointer=(uintptr_t)manager;
static uint64_t component_vt[1]={0x7000000100ull};
static std::vector<uint64_t> ledger;
static uint32_t bits(float f){uint32_t u;memcpy(&u,&f,4);return u;}
static float value(uint32_t u){float f;memcpy(&f,&u,4);return f;}
static uint64_t addresses[16];static unsigned ai;
#include "neutral_constants.h"
static unsigned char* mem(uint64_t p){addresses[ai++%16]=p;
 if(p>=0x7000710000ull&&p<0x70007a0000ull){for(auto &k:test_constants)if(k.address==p)return rodata+p-0x7000710000ull;fprintf(stderr,"unqualified constant %llx\n",(unsigned long long)p);abort();}
 if(p>=0x7000719000ull&&p<0x700071b000ull)return constants+p-0x7000719000ull;
 if(p>=0x7000cc9000ull&&p<0x7000cce000ull)return globals+p-0x7000cc9000ull;
 if(p>=0x7003184000ull&&p<0x7003186000ull)return action_static+p-0x7003184000ull;
 if(p==0x7000d06360ull)return (unsigned char*)&legacy;
 if(p==0x70031cc1e8ull)return (unsigned char*)&dt;
 if(p<0x10000){fprintf(stderr,"bad guest address %llx ledger:",(unsigned long long)p);for(auto n:ledger)fprintf(stderr," %llu",(unsigned long long)n);fprintf(stderr," addresses:");for(unsigned j=0;j<16;++j)fprintf(stderr," %llx",(unsigned long long)addresses[(ai+j)%16]);fprintf(stderr,"\n");abort();}
 return (unsigned char*)(uintptr_t)p;
}
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
#define LD8(p) (*(uint8_t*)mem(p))
#define LD16(p) (*(uint16_t*)mem(p))
#define LD32(p) (*(uint32_t*)mem(p))
#define LD64(p) (*(uint64_t*)mem(p))
#define LD128(p) (*(u128*)mem(p))
#define ST8(p,v) (*(uint8_t*)mem(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)mem(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)mem(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)mem(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)mem(p)=(u128)(v))
#define lda8(p) __atomic_load_n((uint8_t*)mem(p),__ATOMIC_ACQUIRE)
#include "config_pc_host.h"
int catherine_config_setting(int field,int){return field==PC_CAMERA_INPUT_LAYOUT?layout:0;}
extern "C" int catherine_menu_cursor_visible(void){return 0;}
unsigned catherine_timing_tick(void){return tick;}
int catherine_high_refresh_active(void){return high;}
int catherine_native_camera_active(void){return native_on&&high&&!(legacy&1)&&std::isfinite(dt)&&dt>=0&&dt<=.1f;}
void catherine_native_camera_note(unsigned long long,unsigned){ledger.push_back(1);}
uint64_t catherine_camera_render_clock(void){return 0;}
#include "app_elapsed.h"
#include "camera_filter_clock.h"
#include "native_camera_response.h"
#define memory_order_relaxed __ATOMIC_RELAXED
#define memory_order_acquire __ATOMIC_ACQUIRE
#define memory_order_release __ATOMIC_RELEASE
#define atomic_load_explicit __c11_atomic_load
#define atomic_store_explicit __c11_atomic_store
#define atomic_compare_exchange_weak_explicit __c11_atomic_compare_exchange_weak
#include "boss_camera_presentation.h"

void rt_dispatch(Cpu*c){if(action_backend&&c->pc==0x7000000200ull){action_virtual(c);return;}ledger.push_back(2);assert(c->pc==0x7000000100ull);c->x[0]=0x1234;}
void rt_udf(Cpu*,uint64_t){abort();}
void f_700012ebe0(Cpu*){ledger.push_back(3);}
void f_700008bdb0(Cpu*c){ledger.push_back(4);c->x[0]=(uintptr_t)component;}
void f_7000154c30(Cpu*c){ledger.push_back(5);c->x[0]=(uintptr_t)actor;}
void f_700009bed0(Cpu*c){ledger.push_back(6);c->x[0]=(uintptr_t)config;}
void f_700009c1a0(Cpu*c){ledger.push_back(7);c->x[0]=(uintptr_t)app;}
void f_700008b170(Cpu*c){ledger.push_back(8);memset((void*)(uintptr_t)c->x[1],0,0x30);ST32(c->x[1]+0x18,bits(1));}
void f_700019da80(Cpu*c){ledger.push_back(9);c->x[0]=(uintptr_t)point;}
void f_700019bed0(Cpu*c){ledger.push_back(10);c->x[0]=1;}
void f_700007f750(Cpu*){ledger.push_back(11);}
void f_7000236720(Cpu*c){ledger.push_back(12);c->x[0]=(uint32_t)axis_x;}
void f_7000236790(Cpu*c){ledger.push_back(13);c->x[0]=(uint32_t)axis_y;}
void f_700022f2d0(Cpu*c){ledger.push_back(14);c->x[0]=0;}
void f_700008ac70(Cpu*){ledger.push_back(15);}
void f_700007fa00(Cpu*){ledger.push_back(16);}
void f_700007fb80(Cpu*){ledger.push_back(17);}
void f_700007d9a0(Cpu*){ledger.push_back(18);}
void f_70005c82c0(Cpu*c){ledger.push_back(19);c->v[0]=bits(acosf(value((uint32_t)c->v[0])));}
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}
static void setup(float p,float y){
 catherine_boss_camera_presentation_invalidate();
 memset(boss,0,sizeof boss);memset(actor,0,sizeof actor);memset(component,0,sizeof component);memset(config,0,sizeof config);memset(point,0,sizeof point);memset(app,0,sizeof app);memset(stack_mem,0,sizeof stack_mem);memset(globals,0,sizeof globals);
 ST64((uintptr_t)boss,0x7000ac2fd0ull);ST32((uintptr_t)boss+0x10,0x150);ST32((uintptr_t)boss+0x148,9);ST32((uintptr_t)boss+0x1a4,10);ST32((uintptr_t)boss+0x1ac,bits(70));ST32((uintptr_t)boss+0x344,bits(p));ST32((uintptr_t)boss+0x3b0,bits(y));
 ST64(0x7000cca5d8ull,(uintptr_t)&manager_pointer);ST64((uintptr_t)manager+0x668,(uintptr_t)stage);ST32((uintptr_t)stage+0x18,9);ST32((uintptr_t)stage+0x1c,6);ST64(0x7000cc9a90ull,(uintptr_t)point);ST32((uintptr_t)point+0x10,bits(1));ST64((uintptr_t)component,(uintptr_t)component_vt);ST64(0x7000cc9658ull,0x1234);ST32((uintptr_t)point+0x38,bits(1));ST32((uintptr_t)point+0x678,bits(1.5707963705062866f));
 ST32((uintptr_t)app+0x68,bits(1.f/30));ST32((uintptr_t)app+0x70,bits(1.f/30));ledger.clear();
}
static Cpu cpu(){Cpu c{};c.x[0]=(uintptr_t)boss;c.x[1]=0;c.x[30]=0x70001962d4ull;c.sp=(uintptr_t)(stack_mem+0x3000);return c;}

#undef memory_order_relaxed
#undef memory_order_acquire
#undef memory_order_release
#undef atomic_load_explicit
#undef atomic_store_explicit
#undef atomic_compare_exchange_weak_explicit
