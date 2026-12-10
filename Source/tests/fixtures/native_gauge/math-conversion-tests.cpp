#include "math-test-api.h"
#include "test-recorded.h"
#include "test-board-recorded.h"
static float mf(uint32_t x){float f;memcpy(&f,&x,4);return f;}
static float mop(float a,float b,unsigned mode){Cpu c{};c.v[0]=fb(a);c.v[1]=fb(b);fp_op_s(&c,mode,0,0,1);return mf((uint32_t)c.v[0]);}
static void math_conversion_tests(){
 setup_full(5,0,1000,0);Cpu source{};source.fpsr=0x80000010;unsigned count=0;
 const float impulses[10]={.02617993950843811f,-.02617993950843811f,.015707964077591896f,-.013089969754219055f,.010908307507634163f,-.008726646192371845f,.005235987715423107f,-.005235987715423107f,.001745329238474369f,-.001745329238474369f};
 for(unsigned i=1;i<32;i++){
  auto*r=actual_needle[i];float used=mf(r[0]);
  if(i==14){float previous=mf(actual_needle[13][0]);used=mop(previous,mop(mop(mf(r[2]),previous,FOP_SUB),.25f,FOP_MUL),FOP_ADD);}
  NeedleOperands in{fb(used),r[2],r[4],i>=5&&i<=14?fb(impulses[i-5]):0,r[11],1,5,0,0,0,i<=4?1u:2u,i-1,r[10],r[6],r[0],r[3],r[9],r[5]};
  for(float p:{.125f,.25f,.5f,.75f,.875f}){
   auto before=source;unsigned mx=_mm_getcsr();NeedleVisual v{};NeedleBoardOutput b{};
   assert(gauge_test_needle(&source,&in,p,&v,&b)&&v.applied&&v.angle==b.angle);
   assert(!memcmp(&before,&source,sizeof source)&&mx==_mm_getcsr());
   double retention=pow(.75,(double)p),n=mf(in.used_normal)+(mf(in.target_normal)-mf(in.used_normal))*(1-retention);
   double d=in.damping_segment==2?mf(in.damping24)*retention:((in.used_counter+(double)p)/in.ramp_threshold)*mf(in.ramp_amplitude);
   double expected=(n+mf(in.current_impulse)-.5)*mf(0x3f490fdb)-d;
   if(d>0)expected=fmax(-mf(0x3ec90fdb),fmin(mf(0x3ec90fdb),expected));
   assert(fabs(mf(v.angle)-expected)<1.5e-7);++count;
  }
 }
 unsigned dcount=0;for(unsigned phase:{4u,5u,6u})for(unsigned counter:{0u,1u,16u,63u})for(uint32_t angle:{0u,0x3dc6b250u,0xbec90fdbu,0x3ec90fdbu}){
  GaugeDInput in{1,phase,1,counter,angle,0,0};uint32_t original[4],fresh[4];assert(gauge_test_D(&source,&in,original));
  for(float p:{.25f,.5f,.75f}){in.progress=p;auto before=source;unsigned mx=_mm_getcsr();assert(gauge_test_D(&source,&in,fresh));assert(memcmp(original,fresh,16));assert(!memcmp(&before,&source,sizeof source)&&mx==_mm_getcsr());++dcount;}
 }
 printf("PURE_C conversion needle%u D%u SourceCpu/MXCSR exact PASS\n",count,dcount);
}
