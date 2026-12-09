
#include "cpu.h"
#include "qa_bar_msgwindow.h"
#define catherine_high_refresh_active fixture_native_bar_disabled
#define catherine_native_presentation_enabled fixture_native_bar_disabled
#include "native_bar_mode0.h"
#undef catherine_native_presentation_enabled
#undef catherine_high_refresh_active

#include "simd.h"
#include "app_elapsed.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cassert>
#include <array>
#include <vector>
#include <algorithm>

#include "qa_readonly_constants.h"

static uint64_t fixture_private_lo,fixture_private_hi,fixture_private_collisions;
static int fixture_boundary_negative;
struct FixtureCurveStack{uint64_t oldlo,oldhi;FixtureCurveStack(uint64_t sp):oldlo(fixture_private_lo),oldhi(fixture_private_hi){fixture_private_lo=sp-128;fixture_private_hi=sp;}~FixtureCurveStack(){fixture_private_lo=oldlo;fixture_private_hi=oldhi;}};

static unsigned char qa_cc[0x5000];static uint64_t denied_base;static unsigned denied_reads;
static void qa_corner(const Cpu*,unsigned,uint64_t);
static void qa_before_quad(const Cpu*);
static void qa_after_colors(const Cpu*,uint64_t,uint64_t);static void qa_source_note(const Cpu*,uint64_t,uint64_t);extern "C" {void catherine_native_qa_corner(unsigned,uint64_t,uint32_t);void catherine_native_qa_quad(const Cpu*);void catherine_native_qa_colors(const Cpu*,uint64_t,uint64_t);}

alignas(16) static unsigned char rootbytes[0xdf60],root_holder[8],app_holder[8],seed[0x440],app[0x100],stackbytes[0x4000],buffer[40],otherbuffer[40],sprite[64],textureholder[24];
static unsigned char(&owner)[0x440]=*reinterpret_cast<unsigned char(*)[0x440]>(rootbytes+0x6a30);static uint64_t root_global=(uintptr_t)root_holder,app_global=(uintptr_t)app_holder;alignas(16)static unsigned char taskbytes[0x100],worldbytes[0x700],stagebytes[0x700],modebytes[8];static uint64_t task_holder=(uintptr_t)taskbytes,world_holder=(uintptr_t)worldbytes,task_global=(uintptr_t)&task_holder,world_global=(uintptr_t)&world_holder,mode_global=(uintptr_t)modebytes,taskclass=0x7000ad96a8ull,stageclass=0x7000ad96d0ull;
static bool high=false,tick=true;static uint8_t legacy=0;static float dt=1.f/30;
static unsigned rngstate=17,rngcalls=0;static unsigned writes=0,draws=0;
static std::vector<uint64_t>observer_accesses;static bool track_observer=false;
static bool forbid_world668=false;static unsigned world668_tripwire_reads=0;static unsigned char*memory(uint64_t p){if(track_observer)observer_accesses.push_back(p);if(fixture_private_hi){if((p>=fixture_private_lo-16&&p<fixture_private_lo)||(p>=fixture_private_hi&&p<fixture_private_hi+16)){fprintf(stderr,"PRIVATE_BOUNDARY %llx span[%llx,%llx)\n",(unsigned long long)p,(unsigned long long)fixture_private_lo,(unsigned long long)fixture_private_hi);abort();}if(p>=fixture_private_lo&&p<fixture_private_hi){if(p>=0x7000000000ull&&p<0x7100000000ull){if(!fixture_private_collisions)fprintf(stderr,"ACTUAL_HOST_STACK_COLLISION access%llx span[%llx,%llx)\n",(unsigned long long)p,(unsigned long long)fixture_private_lo,(unsigned long long)fixture_private_hi);++fixture_private_collisions;}return(unsigned char*)(uintptr_t)p;}}if(denied_base&&p>=denied_base+8&&p<denied_base+0x800){++denied_reads;fprintf(stderr,"tiny bounds tripwire %llx\n",(unsigned long long)(p-denied_base));abort();}if(forbid_world668&&p==world_holder+0x668){++world668_tripwire_reads;assert(!forbid_world668);}if(p>=0x7000710000ull&&p<0x70007a0000ull)return qa_readonly(p);if(p==0x7000ccb640ull)return(unsigned char*)&task_global;if(p==0x7000cca5d8ull)return(unsigned char*)&world_global;if(p==0x7000ccb628ull)return(unsigned char*)&mode_global;if(p==0x7000ccb638ull)return(unsigned char*)&taskclass;if(p==0x7000ccb650ull)return(unsigned char*)&stageclass;if(p==0x7000ccb3b0ull)return(unsigned char*)&root_global;if(p==0x7000cc9f98ull)return(unsigned char*)&app_global;if(p==0x7000d06360ull)return &legacy;if(p==0x70031cc1e8ull)return(unsigned char*)&dt;if(p>=0x7000cc9000ull&&p<0x7000cce000ull)return qa_cc+p-0x7000cc9000ull;if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped guest %llx\n",(unsigned long long)p);abort();}return(unsigned char*)(uintptr_t)p;}

struct Write {uint64_t address;unsigned size;u128 value;bool operator==(const Write&b)const{return address==b.address&&size==b.size&&value==b.value;}};
static std::vector<Write>write_log;static bool capture_writes=false;static uint64_t host_stack_marker=0;static unsigned private_writes=0;
template<class T>static void traced_store(uint64_t p,T v){if(capture_writes)write_log.push_back(Write{p,sizeof(T),(u128)v});*(T*)memory(p)=v;}
static std::vector<Write>guest_ledger(bool native){std::vector<Write>out;for(auto&w:write_log){if(w.address>=(uintptr_t)buffer&&w.address+w.size<=(uintptr_t)buffer+40)continue;if(native&&w.address>host_stack_marker-65536&&w.address+w.size<host_stack_marker+65536){assert(w.size==8);++private_writes;continue;}out.push_back(w);}return out;}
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
#define LD8(p) (*(uint8_t*)memory(p))
#define LD16(p) (*(uint16_t*)memory(p))
#define LD32(p) (*(uint32_t*)memory(p))
#define LD64(p) (*(uint64_t*)memory(p))
#define LD128(p) (*(u128*)memory(p))
#define ST8(p,v) traced_store<uint8_t>(p,(uint8_t)(v))
#define ST16(p,v) traced_store<uint16_t>(p,(uint16_t)(v))
#define ST32(p,v) traced_store<uint32_t>(p,(uint32_t)(v))
#define ST64(p,v) traced_store<uint64_t>(p,(uint64_t)(v))
#define ST128(p,v) traced_store<u128>(p,(u128)(v))
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
extern "C" unsigned actual_timing_tick(void);
extern "C" uint64_t actual_frame_clock(void);
extern "C" void catherine_timing_publish(uint32_t);
extern "C" float catherine_timing_progress(void);
static bool oracle_override=false,clock_override=false,native_enabled=true;static uint64_t fake_clock=0;
static unsigned catherine_timing_tick(){return oracle_override?tick:actual_timing_tick();}
static uint64_t catherine_announcement_frame_clock(){return clock_override?fake_clock:actual_frame_clock();}
static int catherine_native_presentation_enabled(){return native_enabled;}
extern "C" int harness_high(void){return high;}
extern "C" int harness_native(void){return 1;}

void f_700009c1a0(Cpu*c){c->x[0]=(uintptr_t)app;}
void f_70002f38a0(Cpu*c){rngstate=1664525u*rngstate+1013904223u;c->x[0]=rngstate;++rngcalls;}
void f_70005c8010(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=sinf(a);memcpy(&c->v[0],&a,4);}
void f_70005c8020(Cpu*c){float a;memcpy(&a,&c->v[0],4);a=cosf(a);memcpy(&c->v[0],&a,4);}
void f_7000090600(Cpu*c){c->x[0]=1;}
void f_7000090610(Cpu*c){c->v[0]=0x44c80000;}
void f_7000090630(Cpu*c){c->v[0]=0x44610000;}
void f_7000090660(Cpu*c){c->x[0]=0;}
void f_7000090640(Cpu*c){c->x[0]=0;}
void f_700007ce30(Cpu *c) {
    FN_ENTER(0x700007ce30ull);
    Flags F = {0};
    uint64_t x0 = c->x[0], x1 = c->x[1], x8 = c->x[8], x9 = c->x[9], x10 = c->x[10], x11 = c->x[11];
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0xcb8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    x8 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0x0ull; uint64_t v = LD32(ea); x10 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0xcc0ull; uint64_t v = LD64(ea); x8 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; uint64_t v = LD32(ea); x11 = (uint64_t)(v); }
    (void)(fsub32(&F, (uint32_t)x10, (uint32_t)((uint32_t)x0)));
    if (fc_sub32(&F, CC_EQ)) F.nz = nz_sub32((uint32_t)x11, (uint32_t)x1); else F.nz = 0x0ull;
    if (fc_nz(&F, CC_EQ)) { goto L_700007ce6c; }
    { uint64_t ea = x9 + 0x0ull; ST32(ea, (uint32_t)x0); }
    x9 = (uint64_t)(0x7000cc9000ull);
    { uint64_t ea = x9 + 0xac8ull; uint64_t v = LD64(ea); x9 = (uint64_t)(v); }
    { uint64_t ea = x8 + 0x0ull; ST32(ea, (uint32_t)x1); }
    x8 = (uint32_t)(0u | 0x1ull);
    { uint64_t ea = x9 + 0x0ull; ST8(ea, (uint32_t)x8); }
L_700007ce6c:;
    c->x[8] = x8; c->x[9] = x9; c->x[10] = x10; c->x[11] = x11; return;
}
void f_7000090030(Cpu*){}
void f_700008fd00(Cpu*){}
void f_70002f0a30(Cpu*c){c->x[0]=1;}
void f_700008dca0(Cpu*c){c->x[0]=(uintptr_t)sprite;}
void f_700008ddb0(Cpu*c){c->x[0]=(uintptr_t)textureholder;}
void f_7000305b30(Cpu*c){c->x[0]=256;}
void f_7000305b40(Cpu*c){c->x[0]=128;}
struct Draw{uint64_t x[6];uint32_t v[8];unsigned char stack[68];};static std::vector<Draw>commands;
void f_700007cab0(Cpu*);

void rt_udf(Cpu*,uint64_t){abort();}void rt_dispatch(Cpu*){abort();}

void f_700007b660(Cpu*){}
void f_700007b490(Cpu*){}

#include "qa_art_timing.h"

static void catherine_qa_stage_alpha_alloc(uint64_t,uint64_t){} // Existing QA bridge disabled for this controlled fixture.
static void catherine_native_stage_alpha_alloc(uint64_t,uint64_t){} // Stage Alpha is tested enabled by native_stage_alpha_test.py; this fixture isolates ornament callbacks.
struct Pool{alignas(16)unsigned char batch[0xc0],nodes[45][0x40],quads[45][0x40],links[45][4][0x40],vertices[45][4][0x50],display[0x7000];uint64_t holder;unsigned scissor[3];unsigned used;}pool;
static void rawput(void*p,unsigned o,uint64_t v){memcpy((unsigned char*)p+o,&v,8);}
void f_700007b270(Cpu*c){c->x[0]=(uintptr_t)pool.batch;}
void f_700029b2e0(Cpu*c){if(c->x[1]==1){assert(pool.used<45);c->x[0]=(uintptr_t)pool.nodes[pool.used++];}else{assert(c->x[1]==4&&pool.used);c->x[0]=(uintptr_t)pool.links[pool.used-1][0];}}
void f_700029ae50(Cpu*c){uint64_t old=LD64(c->x[0]+0x10);if(old)ST64(old+0x30,c->x[1]);else ST64(c->x[0]+8,c->x[1]);ST64(c->x[1]+0x38,old);ST64(c->x[0]+0x10,c->x[1]);}
static float test_age=.2f,test_start=.1f,test_duration=.8f;static uint64_t test_fpcr;static unsigned test_mode,test_fps;static unsigned long native_changes,callback_cases;static bool qa_enabled=false;static uint64_t qa_corners[4];static uint32_t qa_factor;static unsigned qa_writes;
static void qa_corner(const Cpu*c,unsigned k,uint64_t p){qa_corners[k]=p;if(qa_enabled)catherine_native_qa_corner(k,p,(uint32_t)c->v[k+2]);}
static void qa_before_quad(const Cpu*c){qa_factor=(uint32_t)c->v[14];if(qa_enabled)catherine_native_qa_quad(c);Draw d={};memcpy(d.x,c->x,sizeof d.x);for(unsigned i=0;i<8;++i)d.v[i]=(uint32_t)c->v[i];memcpy(d.stack,(void*)(uintptr_t)c->sp,sizeof d.stack);commands.push_back(d);}
/* QA_CALLBACK_083fb0 */
/* QA_CALLBACK_084200 */
/* QA_CALLBACK_084490 */
/* QA_CALLBACK_084520 */
/* QA_CALLBACK_07cab0 */

static unsigned observer_on=0;
#define CATHERINE_QA_OBSERVER_TEST_ROW(row) do{for(unsigned qi=0;qi<4;++qi)assert(*(uint32_t*)(uintptr_t)((row)->vertices[qi]+0x34)==(row)->native_alpha[qi]);}while(0)
#define CATHERINE_QA_OBSERVER_ENABLED() observer_on
#define CATHERINE_NATIVE_QA_IMPLEMENTATION
#include "native_qa_ornament.h"
/* QA_CALLBACK_1f17d0 */
void f_70001f17d0(Cpu*c){if(c->sp>=(uintptr_t)stackbytes&&c->sp<=(uintptr_t)(stackbytes+sizeof stackbytes)){actual_curve_body(c);return;}FixtureCurveStack own(c->sp);if(fixture_boundary_negative)memory(fixture_boundary_negative<0?fixture_private_lo-1:fixture_private_hi);actual_curve_body(c);}

/* QA_CALLBACK_1f0410 */

/* QA_CALLBACK_1ef0e0 */

/* QA_CALLBACK_1efd10 */

static uint32_t fb(float v){uint32_t b;memcpy(&b,&v,4);return b;}
static float lf(uint64_t p){uint32_t b=LD32(p);float v;memcpy(&v,&b,4);return v;}
/* QA_ORIGINAL_PRODUCER */
/* QA_CANDIDATE_PRODUCER */
alignas(16)static unsigned char ownedP[0x2906d0],typedH[0x168];static unsigned char(&widget)[0x1d60]=*reinterpret_cast<unsigned char(*)[0x1d60]>(ownedP+0x138);static unsigned char buf[64],other[64];static uint64_t widgetvt[16],handlevt[16];
template<class T>static void put(unsigned char*p,unsigned o,T v){memcpy(p+o,&v,sizeof v);}
static void setup(){memset(widget,0,sizeof widget);memset(app,0,sizeof app);memset(buf,0,sizeof buf);memset(other,0,sizeof other);put(widget,0x10,(uintptr_t)sprite);put(widget,0x8,0u);put(widget,0xc,1u);put(widget,0x1c,100.f);put(widget,0x20,100.f);put(widget,0x34,1.f);put(widget,0x98,0x200u);put(widget,0x130,(uintptr_t)buf);put(widget,0x138,(uintptr_t)other);put(widget,0x140,16u);put(widget,0x144,4u);put(app,0x64,1.f/30);put(sprite,32,0u);put(sprite,36,0u);put(sprite,40,256u);put(sprite,44,128u);put(textureholder,8,(uintptr_t)0x12345678);for(unsigned i=0;i<64;++i){put(widget,0x148+i*0x70+0x38,.1f);put(widget,0x148+i*0x70+0x44,test_age);put(widget,0x148+i*0x70+0x48,test_start);put(widget,0x148+i*0x70+0x4c,test_duration);}rngstate=17;rngcalls=0;commands.clear();put(app,0x64,0.f);high=false;for(unsigned i=0;i<64;++i){put(widget,0x148+i*0x70+0x60,test_start);put(widget,0x148+i*0x70+0x64,test_start);put(widget,0x148+i*0x70+0x68,test_duration);put(widget,0x148+i*0x70+0x6c,test_duration);Cpu q={};q.fpcr=test_fpcr;rt_fpcr_sync(&q);q.sp=(uintptr_t)(stackbytes+sizeof stackbytes);q.x[0]=(uintptr_t)(widget+0x148+i*0x70);f_70001f0410(&q);}high=true;put(app,0x64,1.f/30);memset(stackbytes,0,sizeof stackbytes);}
static Cpu cpu(){Cpu c={};c.fpcr=test_fpcr;c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);c.x[0]=(uintptr_t)widget;rt_fpcr_sync(&c);return c;}

static uint32_t native_byte(const Cpu*c,unsigned index,bool native){unsigned row=index%16,ch=index/16;uint64_t o=(uintptr_t)widget+0x148+row*0x1c0+ch*0x70;Cpu q=*c;alignas(16)unsigned char priv[128];q.sp=(uintptr_t)(priv+128);uint32_t value=LD32(o+0x38);
 if(native){q.v[0]=LD32((uintptr_t)app+0x64);float fraction=0.f;CatherineQaIdentity identity;int admitted=catherine_native_qa_admit(c,(uintptr_t)widget,0,&identity);int evaluated=admitted?catherine_native_qa_fraction(c,&identity,o,&fraction):0;if(!evaluated){static unsigned dbg;if(dbg++<4)fprintf(stderr,"blocked admit%d fpcr%llx index%u role%u\n",admitted,(unsigned long long)c->fpcr,index,admitted?identity.role:99);return native_byte(c,index,false);}q.v[1]=fb(fraction);fp_op_s(&q,FOP_MUL,0,0,1);q.v[2]=LD32(o+0x44);fp_op_s(&q,FOP_ADD,0,0,2);uint32_t time=(uint32_t)q.v[0];q.v[1]=LD32(o+0x48);q.v[2]=LD32(o+0x4c);fp_op_s(&q,FOP_SUB,3,2,1);q.v[2]=LD32(0x700071a7d8ull);q.v[4]=LD32(0x7000719ba8ull);fp_op_s(&q,FOP_MUL,2,3,2);fp_op_s(&q,FOP_MUL,3,3,4);fp_op_s(&q,FOP_ADD,2,1,2);fp_op_s(&q,FOP_ADD,8,1,3);q.x[0]=1;f_70001f17d0(&q);uint32_t first=(uint32_t)q.v[0];q.v[0]=time;q.v[2]=LD32(o+0x4c);q.v[1]=q.v[8];q.x[0]=1;f_70001f17d0(&q);q.v[9]=first;fp_op_s(&q,FOP_SUB,0,9,0);value=(uint32_t)q.v[0];}
 q.v[0]=value;q.v[1]=0x40800000;q.v[8]=0x40400000;q.v[12]=0x3e800000;q.v[13]=LD32(0x700071a190ull);
 if(ch==0){fp_op_s(&q,FOP_MUL,3,0,1);fp_op_s(&q,FOP_MUL,0,3,12);}if(ch==1){fp_op_s(&q,FOP_MUL,1,0,8);fp_op_s(&q,FOP_MUL,0,1,12);}if(ch==2){fp_op_s(&q,FOP_ADD,0,0,0);fp_op_s(&q,FOP_MUL,0,0,12);}if(ch==3)fp_op_s(&q,FOP_MUL,0,0,12);fp_op_s(&q,FOP_MUL,0,0,13);return(uint32_t)toint_s(&q,((float*)&q.v[0])[0],3,0,32,0)&255;
}
static void qa_after_colors(const Cpu*c,uint64_t quad,uint64_t caller){if(qa_enabled)catherine_native_qa_colors(c,quad,caller);}
static void reset_pool(){memset(&pool,0,sizeof pool);memset(qa_cc,0,sizeof qa_cc);pool.holder=(uintptr_t)pool.nodes;ST64(0x7000cc9e58,(uintptr_t)&pool.holder);ST64(0x7000cc9e40,(uintptr_t)&pool.holder);ST64(0x7000cc9498,(uintptr_t)pool.display);ST32((uintptr_t)pool.display+0x6480,1280);ST32((uintptr_t)pool.display+0x6484,720);ST64(0x7000cc9cb8ull,(uintptr_t)&pool.scissor[0]);ST64(0x7000cc9cc0ull,(uintptr_t)&pool.scissor[1]);ST64(0x7000cc9ac8ull,(uintptr_t)&pool.scissor[2]);for(unsigned k=0;k<45;++k){rawput(pool.nodes[k],0x18,(uintptr_t)pool.quads[k]);for(unsigned j=0;j<4;++j){rawput(pool.links[k][j],0x18,(uintptr_t)pool.vertices[k][j]);rawput(pool.links[k][j],0x30,j<3?(uintptr_t)pool.links[k][j+1]:0);}}}

static void typed_roots(){rawput(app_holder,0,(uintptr_t)app);rawput(worldbytes,0,stageclass+16);rawput(worldbytes,0x668,(uintptr_t)stagebytes);rawput(stagebytes,0,stageclass+16);rawput(stagebytes,0x178,(uintptr_t)typedH);put(stagebytes,0x18,2u);put(stagebytes,0x1c,1u);put(stagebytes,0x28,(uint8_t)0);rawput(taskbytes,0,taskclass+16);rawput(typedH,0,(uintptr_t)handlevt);rawput(typedH,0x10,(uintptr_t)ownedP);rawput(typedH,0x150,0x70000ddee0ull);rawput(typedH,0x160,0x70000deb70ull);ST64(0x7000cc9fe8ull,(uintptr_t)handlevt-16);ST64(0x7000cca5e0ull,(uintptr_t)widgetvt-16);widgetvt[8]=0x70000f1680ull;put(widget,0,(uintptr_t)widgetvt);}
static void qa_source_note(const Cpu*c,uint64_t o,uint64_t caller){if(qa_enabled)catherine_native_qa_actual_note(c,o,caller);}
static void dump_records(){const char*p=getenv("CATHERINE_QA_DUMP");if(p){FILE*f=fopen(p,"wb");assert(f);uint64_t qe=__atomic_load_n(&catherine_qa_completed_epoch,__ATOMIC_ACQUIRE),qc=__atomic_load_n(&catherine_qa_completed_count,__ATOMIC_ACQUIRE);fwrite(&qe,8,1,f);fwrite(&qc,8,1,f);fwrite(catherine_qa_completed_records,sizeof catherine_qa_completed_records,1,f);fclose(f);}}
int main(int argc,char**argv){if(argc>1){assert(argc==7);test_age=strtof(argv[1],nullptr);test_start=strtof(argv[2],nullptr);test_duration=strtof(argv[3],nullptr);test_fpcr=strtoull(argv[4],nullptr,0);test_mode=(unsigned)strtoul(argv[5],nullptr,0);test_fps=(unsigned)strtoul(argv[6],nullptr,0);if(test_mode==98)fixture_boundary_negative=-1;if(test_mode==99)fixture_boundary_negative=1;}setvbuf(stdout,nullptr,_IONBF,0);high=true;oracle_override=true;catherine_qa_art_scope=1;reset_pool();setup();typed_roots();catherine_native_qa_construct((uintptr_t)ownedP+0x28);if(argc>1){high=test_mode!=2;native_enabled=test_mode!=1;legacy=test_mode==3;}
 struct Row{float dt;bool pause,logical;}rows[]={{1.f/30,false,true},{1.f/60,false,false},{1.f/120,true,false},{1.f/30,true,false},{0,false,false},{1.f/120,false,false},{1.f/30,false,true}};
 uint32_t lastalpha[180]={};float lastfraction=0;
 for(unsigned n=0;n<(argc>1?(test_fps?test_fps:1000):sizeof rows/sizeof*rows);++n){auto row=rows[n%(sizeof rows/sizeof*rows)];if(argc>1){row.dt=test_fps?1.f/test_fps:(n%4==0?.0006f:n%4==1?.0014f:n%4==2?.0008f:.0012f);row.pause=(n%113>=101&&n%113<109);}catherine_timing_publish(fb(row.dt));tick=argc>1?actual_timing_tick():row.logical;put(app,0x11,(uint8_t)(row.pause?4:0));
 std::array<unsigned char,sizeof widget>prewidget;memcpy(prewidget.data(),widget,sizeof widget);std::array<unsigned char,64>prebuf,preother;memcpy(prebuf.data(),buf,64);memcpy(preother.data(),other,64);auto prerng=rngstate;auto precalls=rngcalls;
 reset_pool();typed_roots();commands.clear();memset(stackbytes,0,sizeof stackbytes);Cpu a=cpu();qa_enabled=false;const unsigned start_mxcsr=__builtin_ia32_stmxcsr();original_widget(&a);const unsigned source_mxcsr=__builtin_ia32_stmxcsr();Pool oldpool=pool;auto oldcommands=commands;auto oldrng=rngstate;auto oldcalls=rngcalls;std::array<unsigned char,sizeof stackbytes>oldstack;memcpy(oldstack.data(),stackbytes,sizeof stackbytes);std::array<unsigned char,sizeof widget>oldwidget;memcpy(oldwidget.data(),widget,sizeof widget);std::array<unsigned char,64>oldbuf,oldother;memcpy(oldbuf.data(),buf,64);memcpy(oldother.data(),other,64);
 memcpy(widget,prewidget.data(),sizeof widget);memcpy(buf,prebuf.data(),64);memcpy(other,preother.data(),64);rngstate=prerng;rngcalls=precalls;reset_pool();typed_roots();commands.clear();memset(stackbytes,0,sizeof stackbytes);qa_writes=0;auto saved_parameters=catherine_qa_parameters;auto saved_tail=catherine_qa_tail_pending;Cpu b=cpu();observer_on=0;observer_accesses.clear();track_observer=true;const uint64_t off_count=catherine_qa_completed_count;qa_enabled=true;__builtin_ia32_ldmxcsr(start_mxcsr);candidate_widget(&b);track_observer=false;assert(__builtin_ia32_stmxcsr()==source_mxcsr);
 assert(catherine_qa_completed_count==off_count);auto off_accesses=observer_accesses;Pool off_pool=pool;auto off_commands=commands;auto off_rng=rngstate;auto off_calls=rngcalls;auto off_parameters=catherine_qa_parameters;std::array<unsigned char,sizeof stackbytes>off_stack;memcpy(off_stack.data(),stackbytes,sizeof stackbytes);
 memcpy(widget,prewidget.data(),sizeof widget);memcpy(buf,prebuf.data(),64);memcpy(other,preother.data(),64);rngstate=prerng;rngcalls=precalls;reset_pool();typed_roots();commands.clear();memset(stackbytes,0,sizeof stackbytes);catherine_qa_parameters=saved_parameters;catherine_qa_tail_pending=saved_tail;catherine_qa_depth=0;observer_on=1;observer_accesses.clear();track_observer=true;Cpu observed=cpu();const uint64_t before_count=catherine_qa_completed_count;__builtin_ia32_ldmxcsr(start_mxcsr);candidate_widget(&observed);track_observer=false;
 assert(!memcmp(&b,&observed,sizeof b));assert(observer_accesses==off_accesses);assert(!memcmp(&pool,&off_pool,sizeof pool));assert(commands.size()==off_commands.size()&&!memcmp(commands.data(),off_commands.data(),commands.size()*sizeof(Draw)));assert(rngstate==off_rng&&rngcalls==off_calls);assert(!memcmp(stackbytes,off_stack.data(),sizeof stackbytes));assert(!memcmp(&catherine_qa_parameters,&off_parameters,sizeof off_parameters));assert(__builtin_ia32_stmxcsr()==source_mxcsr);
 if(argc==1)assert(catherine_qa_completed_count==before_count+45);for(uint64_t seq=before_count+1;seq<=catherine_qa_completed_count;++seq){const auto&r=catherine_qa_completed_records[(seq-1)&4095];assert(r.sequence==seq&&r.version==1&&r.bytes==496&&r.completion==1&&r.fpcr==b.fpcr&&r.generation==catherine_qa_parameters.generation&&r.frame==catherine_announcement_frame_clock()>>32);assert(r.role==0&&r.w==(uintptr_t)widget);for(unsigned k=0;k<4;++k){assert(LD32(r.vertices[k]+0x34)==r.native_alpha[k]);assert(r.logical_bytes[k]==LD8(r.corners[k]));const size_t vertex_offset=r.vertices[k]-(uintptr_t)&pool;assert(r.source_alpha[k]==*(uint32_t*)((unsigned char*)&oldpool+vertex_offset+0x34));assert(r.operand[k].serial&&r.operand[k].clock==catherine_announcement_frame_clock());float age=catherine_qa_float(r.operand[k].age),step=catherine_qa_float(r.operand[k].step),progress=catherine_qa_float(r.operand[k].progress),duration=catherine_qa_float(r.operand[k].duration);float independently_evaluated=step*progress;independently_evaluated=independently_evaluated+age;if(independently_evaluated>duration)independently_evaluated=duration;assert(catherine_qa_bits(independently_evaluated)==r.operand[k].time);assert(r.operand[k].age==LD32((uintptr_t)widget+0x148+((r.corners[k]-r.b0)%16)*0x1c0+((r.corners[k]-r.b0)/16)*0x70+0x44));}}
 observer_on=0;

 assert(!memcmp(&a,&b,sizeof a));assert(oldrng==rngstate&&oldcalls==rngcalls);assert(!memcmp(widget,oldwidget.data(),sizeof widget));assert(!memcmp(buf,oldbuf.data(),64));assert(!memcmp(other,oldother.data(),64));assert(!memcmp(stackbytes,oldstack.data(),sizeof stackbytes));assert(oldcommands.size()==commands.size()&&!memcmp(commands.data(),oldcommands.data(),commands.size()*sizeof(Draw)));unsigned changed=0;for(unsigned i=0;i<45;++i)for(unsigned j=0;j<4;++j){auto x=LD32((uintptr_t)pool.vertices[i][j]+0x34);changed+=x!=*(uint32_t*)(oldpool.vertices[i][j]+0x34);memcpy(oldpool.vertices[i][j]+0x34,&x,4);}assert(!memcmp(&oldpool,&pool,sizeof pool));if(argc==1)printf("checkrow%u factor%x fraction%.9g\n",n,qa_factor,catherine_qa_parameters.roles[0].slots[0].fraction);for(unsigned i=0;i<180;++i){uint32_t value=LD32((uintptr_t)pool.vertices[i/4][i%4]+0x34);if(argc==1&&row.pause)assert(value==lastalpha[i]);lastalpha[i]=value;}if(argc==1&&(row.pause||row.dt==0.f))assert(catherine_qa_parameters.roles[0].slots[0].fraction==lastfraction);lastfraction=catherine_qa_parameters.roles[0].slots[0].fraction;if(argc==1&&(n==0||n==6))assert(changed==0);if(argc==1&&n==1)assert(changed==180);if(argc>1&&(!high||!native_enabled||legacy||(test_fpcr&0xc00000u)))assert(changed==0);native_changes+=changed;++callback_cases;assert(catherine_qa_depth==0);assert(fixture_private_lo==0&&fixture_private_hi==0);if(argc==1)printf("row%u changed%u fraction%.9g serial%llu valid%u noted%u clock%llx pub%.9g\n",n,changed,catherine_qa_parameters.roles[0].slots[0].fraction,(unsigned long long)catherine_qa_parameters.roles[0].slots[0].serial,catherine_qa_parameters.roles[0].slots[0].valid,catherine_qa_parameters.roles[0].slots[0].noted,(unsigned long long)catherine_announcement_frame_clock(),catherine_timing_progress());
 }
 if(argc>1){dump_records();printf("PASS broad cases%lu changes%lu rng%u fpcr%llx mode%u fps%u\n",callback_cases,native_changes,rngcalls,(unsigned long long)test_fpcr,test_mode,test_fps);return 0;}
 /* Controlled consumer refusal controls use the final actual created Source quad. */
 {Pool baseline=pool;unsigned positive=0,rejected=0;Cpu g=cpu(),same=cpu();const uint64_t W=(uintptr_t)widget;const uint64_t addresses[4]={qa_corners[0],qa_corners[1],qa_corners[2],qa_corners[3]};const auto command=commands.back();
 auto run=[&](unsigned kind){pool=baseline;auto token=catherine_native_qa_begin(&same,W,0);g=cpu();g.x[0]=W+0x130;g.x[1]=LD64(W+0x10);g.x[2]=LD32(W+0xc);if(kind==1)g.x[0]++;if(kind==2)g.x[1]++;if(kind==3)g.x[2]=99;catherine_native_qa_geometry(&g,0);for(unsigned k=0;k<4;++k)catherine_native_qa_corner(k,addresses[k]+(kind==4&&k==0?64:0),LD8(addresses[k]));if(kind==5)catherine_native_qa_corner(0,addresses[0],LD8(addresses[0]));g=cpu();for(unsigned k=0;k<4;++k)g.x[k]=command.x[k];g.v[14]=qa_factor;catherine_native_qa_quad(&g);auto*d=catherine_native_qa_current();assert(d);if(kind==6)d->words[0]^=1;if(kind==7){auto v=(uintptr_t)pool.vertices[44][0]+0x34;ST32(v,LD32(v)+1);}if(kind==8)rawput(pool.links[44][1],0x18,(uintptr_t)pool.vertices[44][0]);Pool expected=pool;write_log.clear();capture_writes=true;__builtin_ia32_ldmxcsr(0x1f80u);const unsigned early_mxcsr=__builtin_ia32_stmxcsr();catherine_native_qa_colors(&same,(uintptr_t)pool.quads[44],kind==9?0:0x70001f0024ull);assert(__builtin_ia32_stmxcsr()==early_mxcsr);capture_writes=false;unsigned alpha=0;for(auto&w:write_log)for(unsigned j=0;j<4;++j)if(w.address==(uintptr_t)pool.vertices[44][j]+0x34)++alpha;if(kind==0){assert(alpha==4);++positive;}else{assert(alpha==0);assert(!memcmp(&pool,&expected,sizeof pool));++rejected;}catherine_native_qa_end(token);assert(catherine_qa_depth==0);};for(unsigned k=0;k<10;++k)run(k);pool=baseline;dump_records();printf("PASS actualOperandConsumer positive%u refusal%u depth%u\n",positive,rejected,catherine_qa_depth);}


 CatherineQaIdentity id;Cpu check=cpu();assert(catherine_native_qa_admit(&check,(uintptr_t)widget,0,&id));unsigned negatives=0;
 auto no=[&](){CatherineQaIdentity out;assert(!catherine_native_qa_admit(&check,(uintptr_t)widget,0,&out));++negatives;};
 uint64_t tiny=0,save;save=world_holder;world_holder=(uintptr_t)&tiny;denied_base=(uintptr_t)&tiny;no();denied_base=0;world_holder=save;
 save=LD64((uintptr_t)worldbytes+0x668);rawput(worldbytes,0x668,(uintptr_t)&tiny);denied_base=(uintptr_t)&tiny;no();denied_base=0;rawput(worldbytes,0x668,save);
 save=task_holder;task_holder=(uintptr_t)&tiny;denied_base=(uintptr_t)&tiny;no();denied_base=0;task_holder=save;
 save=LD64((uintptr_t)stagebytes+0x178);rawput(stagebytes,0x178,(uintptr_t)&tiny);denied_base=(uintptr_t)&tiny;no();denied_base=0;rawput(stagebytes,0x178,save);
 save=LD64((uintptr_t)widget);put(widget,0,0ull);denied_base=(uintptr_t)widget;no();denied_base=0;put(widget,0,save);
 put(stagebytes,0x18,11u);no();put(stagebytes,0x18,2u);put(stagebytes,0x1c,4u);no();put(stagebytes,0x1c,1u);put(stagebytes,0x28,(uint8_t)1);no();put(stagebytes,0x28,(uint8_t)0);put(modebytes,0,(uint16_t)1);no();put(modebytes,0,(uint16_t)0);
 put(widget,0x140,15u);no();put(widget,0x140,16u);put(widget,0x144,3u);no();put(widget,0x144,4u);save=LD64((uintptr_t)widget+0x130);put(widget,0x130,0ull);no();put(widget,0x130,save);save=LD64((uintptr_t)widget+0x138);put(widget,0x138,(uintptr_t)buf);no();put(widget,0x138,save);
 put(widget,0x98,0u);no();put(widget,0x98,0x200u);save=LD64((uintptr_t)widget+0x10);put(widget,0x10,0ull);no();put(widget,0x10,save);put(widget,8,0xffffu);no();put(widget,8,0u);
 check.fpcr=0x400000;no();check.fpcr=0;high=false;no();high=true;native_enabled=false;no();native_enabled=true;legacy=1;no();legacy=0;
 assert(catherine_native_qa_admit(&check,(uintptr_t)widget,0,&id));float fraction;auto current=catherine_announcement_frame_clock();fake_clock=(((current>>32)+3)<<32)|(uint32_t)current;clock_override=true;assert(!catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));
 catherine_native_qa_note(&check,&id,(uintptr_t)widget+0x148,0x70000f1d94ull);assert(catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));auto serial=catherine_qa_parameters.roles[0].slots[0].serial;catherine_native_qa_note(&check,&id,(uintptr_t)widget+0x148,0x70000f1d94ull);assert(catherine_qa_parameters.roles[0].slots[0].serial==serial+1);assert(catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));
 catherine_native_qa_rebind((uintptr_t)widget);assert(!catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));catherine_native_qa_note(&check,&id,(uintptr_t)widget+0x148,0x70000f1d94ull);assert(catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));auto generation=catherine_qa_parameters.generation;catherine_native_qa_construct((uintptr_t)ownedP+0x28);assert(catherine_qa_parameters.generation==generation+1);assert(!catherine_native_qa_fraction(&check,&id,(uintptr_t)widget+0x148,&fraction));assert(denied_reads==0);printf("PASS negatives=%u tinyReads=%u gap/samebitserial/rebind/generation\n",negatives,denied_reads);

}