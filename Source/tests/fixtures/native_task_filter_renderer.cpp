#include "cpu.h"
#include "simd.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <array>
#include <vector>
#include <cassert>
alignas(16) static unsigned char cc[0x7000],constants[0x1000],display[0x6600],ctx[0x1600],frames[4][0x60],texrefs[4][0x10],pipelines[4][0x28],descriptors[4][0x140],allocation[0x60],uniformbytes[40],stackbytes[0x2000],input[28],dummy[0x30],cmd[0x100];
static unsigned padding_reads=0;
static unsigned char* memory(uint64_t p,unsigned bytes=0){if(p>=(uintptr_t)input&&p<(uintptr_t)input+28&&p+bytes>(uintptr_t)input+25)++padding_reads;if(p>=0x7000cc9000ull&&p<0x7000cd0000ull)return cc+p-0x7000cc9000ull;if(p>=0x7000719000ull&&p<0x700071a000ull)return constants+p-0x7000719000ull;if(p<0x10000ull||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped renderer %llx\n",(unsigned long long)p);abort();}return (unsigned char*)(uintptr_t)p;}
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
#define LD8(p) (*(uint8_t*)memory(p,1))
#define LD16(p) (*(uint16_t*)memory(p,2))
#define LD32(p) (*(uint32_t*)memory(p,4))
#define LD64(p) (*(uint64_t*)memory(p,8))
#define LD128(p) (*(u128*)memory(p,16))
#define ST8(p,v) (*(uint8_t*)memory(p)=(uint8_t)(v))
#define ST16(p,v) (*(uint16_t*)memory(p)=(uint16_t)(v))
#define ST32(p,v) (*(uint32_t*)memory(p)=(uint32_t)(v))
#define ST64(p,v) (*(uint64_t*)memory(p)=(uint64_t)(v))
#define ST128(p,v) (*(u128*)memory(p)=(u128)(v))
#undef FN_ENTER
#define FN_ENTER(p) ((void)0)
using Event=std::array<uint64_t,9>;static std::vector<Event> ledger;
static void note(Cpu*c,unsigned n){Event e={};e[0]=n;for(unsigned i=0;i<8;++i)e[i+1]=c->x[i];ledger.push_back(e);}
void f_700032b968(Cpu*c){note(c,1);}
void f_7000305b30(Cpu*c){c->x[0]=1280;}
void f_7000305b40(Cpu*c){c->x[0]=720;}
void f_7000311410(Cpu*c){note(c,2);}
void f_7000311560(Cpu*c){note(c,3);}
void f_7000314570(Cpu*c){note(c,4);}
void f_7000311610(Cpu*c){note(c,5);}
void f_7000311720(Cpu*c){note(c,6);}
void f_700030f660(Cpu*c){assert(c->x[1]==40);c->x[0]=0;}
void f_700032b2dc(Cpu*c){assert(c->x[1]>=(uintptr_t)stackbytes&&c->x[1]<(uintptr_t)stackbytes+sizeof stackbytes);ST64(c->x[1],0x12340000ull);}
void f_700032c2cc(Cpu*c){note(c,7);}
void f_7000314240(Cpu*c){note(c,8);}
void f_700032c40c(Cpu*c){assert(c->x[2]==4&&c->x[4]==40);note(c,9);}
void rt_udf(Cpu*,uint64_t){abort();}
/* CURRENT_RENDERER */


template<class T>static void put(unsigned char*p,unsigned off,T v){memcpy(p+off,&v,sizeof v);}
static float f(const unsigned char*p){float v;memcpy(&v,p,4);return v;}
static void setup(){memset(cc,0,sizeof cc);memset(display,0,sizeof display);memset(ctx,0,sizeof ctx);memset(uniformbytes,0xcd,sizeof uniformbytes);memset(stackbytes,0xcd,sizeof stackbytes);put(cc,0x498,(uintptr_t)display);put(cc,0x5d98,(uintptr_t)ctx);put(constants,0x6b0,0x3b808081u);put(display,0x5ca0,(uintptr_t)cmd);put(display,0x6570,(uintptr_t)allocation);put(allocation,0x50,(uintptr_t)uniformbytes);put(ctx,0x1218,(uintptr_t)dummy);put(dummy,0x20,(uint64_t)0x8888);
 for(unsigned i=0;i<4;++i){put(frames[i],0x50,(uintptr_t)texrefs[i]);put(texrefs[i],8,(uint64_t)(0x9000+i));put(pipelines[i],0x20,(uintptr_t)descriptors[i]);put(descriptors[i],0x128,100u+i);}
 for(unsigned i=0;i<3;++i)put(display,0x64b0+i*8,(uintptr_t)frames[i]);put(display,0x6528,(uintptr_t)frames[3]);put(ctx,0x13b0,(uintptr_t)pipelines[0]);put(ctx,0x14b0,(uintptr_t)pipelines[1]);put(ctx,0x1518,(uintptr_t)pipelines[2]);put(ctx,0x1520,(uintptr_t)pipelines[3]);ledger.clear();}
struct Output{std::array<unsigned char,40>uniform;std::vector<Event>events;Cpu cpu;};
static Output consume(){setup();Cpu c={};c.x[0]=(uintptr_t)input;c.sp=(uintptr_t)(stackbytes+sizeof stackbytes);rt_fpcr_sync(&c);f_7000302990(&c);Output o={};memcpy(o.uniform.data(),uniformbytes,40);o.events=ledger;o.cpu=c;return o;}
static unsigned samples=0,uniform_bad=0,padding_bad=0,byte24_controls=0;
static void validate(const Output&o){float expected[10]={f(input+8)/1280.f,f(input+8)/720.f,f(input+12)/1280.f,f(input+12)/720.f,0,0,0,0,(f(input)+1)*.5f,(f(input+4)+1)*.5f};for(unsigned i=0;i<4;++i)expected[4+i]=(float)input[20+i]*(1.f/255);if(memcmp(expected,o.uniform.data(),40)){++uniform_bad;if(uniform_bad<4){fprintf(stderr,"uniform mismatch radius%.9g\n",f(input+8));for(unsigned i=0;i<10;++i)fprintf(stderr,"%u got%.9g want%.9g\n",i,f(o.uniform.data()+4*i),expected[i]);}}++samples;}
int main(int argc,char**argv){assert(argc==2);FILE*in=fopen(argv[1],"rb");assert(in);while(fread(input,28,1,in)==1){auto base=consume();validate(base);for(unsigned pattern:{0u,0x12u,0xa5u,0xffu}){input[25]=pattern;input[26]=pattern^0x55;input[27]=pattern^0xaa;auto changed=consume();if(changed.uniform!=base.uniform||changed.events!=base.events||memcmp(&changed.cpu,&base.cpu,sizeof(Cpu)))++padding_bad;}}
 fclose(in);
 // Byte24 is semantic: state/uniform location and second texture binding differ.
 memset(input,0,sizeof input);put(input,4,-2.f);put(input,8,3.f);put(input,12,1.f);put(input,16,1u);put(input,20,0xffffffffu);input[24]=0;auto zero=consume();validate(zero);input[24]=1;auto one=consume();validate(one);assert(zero.uniform==one.uniform);if(zero.events==one.events)++padding_bad;else ++byte24_controls;
 printf("{\"packets\":%u,\"uniform_mismatches\":%u,\"padding_controls_mismatches\":%u,\"padding_bytes_read\":%u,\"byte24_discriminating_controls\":%u}\n",samples,uniform_bad,padding_bad,padding_reads,byte24_controls);return uniform_bad||padding_bad||padding_reads||byte24_controls!=1?2:0;
}
