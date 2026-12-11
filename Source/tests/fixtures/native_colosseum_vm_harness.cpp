#include "cpu.h"
#include "simd.h"
#include <array>
#include <cstring>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <utility>
alignas(16) static unsigned char stage[0x800],world[0x700],task[64],vm[0x800],other_vm[0x800],flow[0x1000],queue[32],jobs[2][0x180],nodes[2][0x80],stack[0x1000],scratch[0x8000];
static uint64_t worldptr=(uintptr_t)world,worldholder=(uintptr_t)&worldptr,taskptr=(uintptr_t)task,taskholder=(uintptr_t)&taskptr,active_vm;
static uint64_t opcodes[32],dummy_holder=(uintptr_t)scratch,job_vtable[2],current_job,type_sentinel=(uintptr_t)(scratch+0x7000);
static int32_t argtypes[5],returntypes[5],tasktable[100];
static bool high=false,tick=true,legacy=false,destroyed=false;
static bool forbid_child_read=false;
static bool oracle_original=false;
static uint64_t observed_scratch[2];
static unsigned frame=0,refs=0,releases=0,ends=0,entered=0,cleanup_calls=0,cleanup_all=0,body_visits=0;
static unsigned char* mem(uint64_t p){
 if(forbid_child_read&&p==(uintptr_t)world+0x668){fprintf(stderr,"forbidden untyped-world child read\n");abort();}
 if(p==0x7000cca5d8ull)return(unsigned char*)&worldholder;
 if(p==0x7000ccb640ull)return(unsigned char*)&taskholder;
 if(p==0x7000d06360ull)return(unsigned char*)&legacy;
 if(p==0x7003195c88ull)return(unsigned char*)&active_vm;
 if(p==0x7000cc9058ull||p==0x7000cc9c40ull)return(unsigned char*)&dummy_holder;
 if(p==0x7000cc9fc8ull)return(unsigned char*)&type_sentinel;
 if(p==0x7000d026b0ull)return(unsigned char*)&current_job;
 if(p>=0x7000ae7648ull&&p<0x7000ae7748ull)return(unsigned char*)opcodes+(p-0x7000ae7648ull);
 if(p>=0x70007f1390ull&&p<0x70007f13a4ull)return(unsigned char*)argtypes+(p-0x70007f1390ull);
 if(p>=0x70007f13dcull&&p<0x70007f13f0ull)return(unsigned char*)returntypes+(p-0x70007f13dcull);
 if(p>=0x70007cd338ull&&p<0x70007cd4c8ull)return(unsigned char*)tasktable+(p-0x70007cd338ull);
 if(p<65536||(p>=0x7000000000ull&&p<0x7100000000ull)){fprintf(stderr,"unmapped %llx\n",(unsigned long long)p);abort();}
 return(unsigned char*)(uintptr_t)p;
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
#undef FN_ENTER
#define FN_ENTER(a) ((void)0)
static int catherine_high_refresh_active(){return high;}
static unsigned catherine_timing_tick(){return tick;}
uint64_t catherine_announcement_frame_clock(){return(uint64_t)frame<<32;}
#include "native_colosseum_terminal.h"
void rt_udf(Cpu*,uint64_t){abort();}
/* PROTOTYPES */
static void catherine_dev_puzzle_before_vm(Cpu*,uint64_t){}
static uint32_t catherine_dev_optional_vm_branch(uint64_t,uint32_t*){return UINT32_MAX;}
static uint32_t catherine_announcement_credits(uint64_t){return UINT32_MAX;}
static int catherine_dev_loader_skip_puzzle_loading_ui(){return 0;}
/* HELPERS */
/* STUBS */
/* OPCODES */
/* ORIGINAL */
/* CANDIDATE */
/* COMM's external formatting is omitted; actual argument lookup, WAIT arithmetic,
   operand stack, interpreter pending epilogue and PROC/CALL/END remain native. */
void rt_dispatch(Cpu*c){switch(c->pc){
 case 0x9999ull:c->x[0]=type_sentinel;return;
 case 0x70002729b0ull:{const unsigned i=LD64(c->x[0]+8)==(uintptr_t)jobs[1];observed_scratch[i]=c->x[0];(oracle_original?original_2729b0:f_70002729b0)(c);return;}
 case 0x7000273080ull:f_7000273080(c);return;
 case 0x7000273430ull:f_7000273430(c);return;
 case 0x7000273330ull:f_7000273330(c);return;
 case 0x7000273bc0ull:f_7000273bc0(c);return;
 case 0x70002730a0ull:{++body_visits;const uint64_t v=c->x[0];ST64(0x7003195c88ull,v);f_7000271050(c);if(c->x[0]){ST32(v+0x1c,LD32(v+0x1c)-1);ST32(v+0x18,LD32(v+0x18)+1);c->x[0]=1;}else c->x[0]=2;return;}
 default:fprintf(stderr,"dispatch %llx\n",(unsigned long long)c->pc);abort();}}
static void reset(unsigned root=3){
 for(auto p:{std::pair{stage,sizeof stage},std::pair{world,sizeof world},std::pair{task,sizeof task},std::pair{vm,sizeof vm},std::pair{other_vm,sizeof other_vm},std::pair{flow,sizeof flow},std::pair{queue,sizeof queue},std::pair{(unsigned char*)jobs,sizeof jobs},std::pair{(unsigned char*)nodes,sizeof nodes},std::pair{stack,sizeof stack},std::pair{scratch,sizeof scratch}})memset(p.first,0,p.second);
 memset(catherine_colosseum_vm_deliveries,0,sizeof catherine_colosseum_vm_deliveries);high=false;tick=true;legacy=false;destroyed=false;forbid_child_read=false;frame=refs=releases=ends=entered=cleanup_calls=cleanup_all=body_visits=0;active_vm=0;observed_scratch[0]=observed_scratch[1]=0;job_vtable[0]=0x9999;
 ST64((uintptr_t)world,0x7000ad96e0ull);ST64((uintptr_t)world+0x668,(uintptr_t)stage);ST64((uintptr_t)stage,0x7000ad96e0ull);ST32((uintptr_t)stage+0x18,501);ST32((uintptr_t)stage+0x1c,1);ST64((uintptr_t)task,0x7000ad96b8ull);ST32((uintptr_t)task+8,55);ST64((uintptr_t)queue+8,(uintptr_t)jobs[0]);
 const char*names[]={"pzl_00_00_dead_2","pzl_00_00_dead_3","pzl_compe_draw"};unsigned callees[]={30,31,26};
 ST32((uintptr_t)flow+8,0x30574c46);ST32((uintptr_t)flow+0x28,34);ST32((uintptr_t)flow+0x2c,112);ST32((uintptr_t)flow+0x48,256);ST32((uintptr_t)flow+0x4c,0x500);
 const auto proc=(uintptr_t)flow+112+32*root,code=(uintptr_t)flow+0x500;const unsigned start=11+4*(root-3);
 strcpy((char*)vm,names[root-3]);strcpy((char*)proc,names[root-3]);ST32(proc+24,start);ST32((uintptr_t)flow+112+32*callees[root-3]+24,128);
 ST64((uintptr_t)vm+0x1d0,(uintptr_t)flow);ST64((uintptr_t)vm+0x1e0,(uintptr_t)flow+112);ST64((uintptr_t)vm+0x1f0,code);ST32((uintptr_t)vm+0x208,root);ST32((uintptr_t)vm+0x18,start);
 ST64((uintptr_t)vm+0x238,(uintptr_t)jobs[0]);memcpy(other_vm,vm,sizeof vm);strcpy((char*)other_vm,"background");ST32((uintptr_t)other_vm+0x208,0);ST64((uintptr_t)other_vm+0x238,(uintptr_t)jobs[1]);
 for(unsigned i=0;i<2;++i){ST64((uintptr_t)jobs[i],(uintptr_t)job_vtable);ST64((uintptr_t)jobs[i]+0x10,(uintptr_t)(i?other_vm:vm));ST64((uintptr_t)jobs[i]+0x150,0x70002729b0);ST64((uintptr_t)nodes[i]+0x48,(uintptr_t)jobs[i]);}
 ST32(code+4*start,(root<<16)|7);ST32(code+4*(start+1),(callees[root-3]<<16)|11);ST32(code+4*(start+2),9);ST32(code+4*(start+3),9);
 for(unsigned i=0;i<3;++i){ST32(code+4*(128+2*i),((i==2?20:50)<<16)|29);ST32(code+4*(129+2*i),0x00090008);}ST32(code+4*134,9);
 opcodes[7]=0x7000273080;opcodes[8]=0x70002730a0;opcodes[9]=0x7000273330;opcodes[11]=0x7000273430;opcodes[29]=0x7000273bc0;
 argtypes[0]=(int32_t)(0x7000272bdcull-0x70007f1390ull);returntypes[4]=(int32_t)(0x7000273378ull-0x70007f13dcull);
 for(unsigned i=0;i<100;++i)tasktable[i]=(int32_t)(0x7000222e10ull-0x70007cd338ull);
 for(auto q:{std::pair{47u,0x7000221700ull},std::pair{50u,0x7000222404ull},std::pair{51u,0x7000222444ull},std::pair{52u,0x700022245cull},std::pair{53u,0x700022247cull},std::pair{54u,0x70002224a0ull},std::pair{55u,0x70002224c4ull},std::pair{56u,0x70002224f0ull}})tasktable[q.first]=(int32_t)(q.second-0x70007cd338ull);
}
static Cpu call(void(*fn)(Cpu*),uint64_t arg){Cpu c={};for(unsigned i=0;i<31;++i)c.x[i]=0xabc000+i;c.sp=(uintptr_t)(stack+sizeof stack);c.x[0]=arg;rt_fpcr_sync(&c);fn(&c);assert(c.sp==(uintptr_t)(stack+sizeof stack));return c;}
static auto guest_snapshot(){std::array<unsigned char,sizeof stage+sizeof world+sizeof task+sizeof vm+sizeof flow+sizeof queue+sizeof jobs+sizeof stack>r={};unsigned n=0;for(auto p:{std::pair{stage,sizeof stage},std::pair{world,sizeof world},std::pair{task,sizeof task},std::pair{vm,sizeof vm},std::pair{flow,sizeof flow},std::pair{queue,sizeof queue},std::pair{(unsigned char*)jobs,sizeof jobs},std::pair{stack,sizeof stack}}){memcpy(r.data()+n,p.first,p.second);n+=(unsigned)p.second;}return r;}
static unsigned timeline(bool original,unsigned ratio,unsigned root){reset(root);high=ratio>1;oracle_original=original;unsigned cleanup_at=0,complete=0;for(frame=1;frame<126*ratio;++frame){tick=frame%ratio==0;
  call(original?original_2216c0:f_70002216c0,(uintptr_t)task);if(LD32((uintptr_t)task+8)==56){complete=frame;break;}
  if(cleanup_at==frame){call(original?original_272a10:f_7000272a10,(uintptr_t)queue);cleanup_at=0;}
  else if(!destroyed&&!cleanup_at){auto c=call(f_700009dfc0,(uintptr_t)nodes[0]);if(c.x[0]==UINT64_MAX)cleanup_at=frame+1;}
  /* The actual caller supplies the SAME sp+0 reference record for another VM.
     Its update and cleanup must not invalidate the primary completion record. */
  ST32((uintptr_t)other_vm+0x18,11+4*(root-3)+2);ST32((uintptr_t)other_vm+0x1c,0);auto other=call(f_700009dfc0,(uintptr_t)nodes[1]);assert(other.x[0]==UINT64_MAX);
  ST64((uintptr_t)queue+8,(uintptr_t)jobs[1]);call(original?original_272a10:f_7000272a10,(uintptr_t)queue);ST64((uintptr_t)queue+8,(uintptr_t)jobs[0]);assert(observed_scratch[0]==observed_scratch[1]);
 }
 assert(ends==2&&entered==1&&cleanup_calls==1&&destroyed);assert(refs+cleanup_all==releases);return complete;
}
int main(){unsigned checks=0;
 /* On authored/default/legacy fallbacks the actual callbacks retain every Cpu
    field and every guest byte, including their real stack saves and operands. */
 for(unsigned root:{3u,4u,5u})for(unsigned mode=0;mode<4;++mode)for(unsigned which=0;which<3;++which)for(bool terminal:{false,true}){
  if(mode==3&&which==0&&terminal)continue; /* Qualified completion deliberately rendezvouses. */
  auto prepare=[&](){reset(root);high=mode!=0;legacy=mode==1;tick=mode!=2;if(mode==2)ST32((uintptr_t)stage+0x18,301);if(terminal){ST32((uintptr_t)vm+0x18,11+4*(root-3)+2);ST32((uintptr_t)vm+0x210,120);}};
  prepare();auto a=call(which==0?original_2729b0:which==1?original_272a10:original_2216c0,which==2?(uintptr_t)task:(uintptr_t)queue);auto bytes=guest_snapshot();auto old_refs=refs,old_releases=releases,old_ends=ends,old_cleanup=cleanup_calls;
  prepare();auto b=call(which==0?f_70002729b0:which==1?f_7000272a10:f_70002216c0,which==2?(uintptr_t)task:(uintptr_t)queue);assert(!memcmp(&a,&b,sizeof a)&&bytes==guest_snapshot());assert(refs==old_refs&&releases==old_releases&&ends==old_ends&&cleanup_calls==old_cleanup);++checks;
 }
 for(unsigned root:{3u,4u,5u}){assert(timeline(true,1,root)==123);for(unsigned ratio:{1u,2u,4u,8u}){auto n=timeline(false,ratio,root);assert(n==123*ratio);++checks;}}
 /* Validity and pause/lifecycle fallback are independent of boundary position. */
 for(unsigned kind=0;kind<12;++kind){reset();high=true;tick=false;switch(kind){case 1:ST32((uintptr_t)stage+0x18,301);break;case 2:ST32((uintptr_t)stage+0x1c,0);break;case 3:ST32((uintptr_t)stage+0x1c,12);break;case 4:ST64((uintptr_t)task,0);break;case 5:ST32((uintptr_t)task+8,33);break;case 6:ST8((uintptr_t)vm,'x');break;case 7:ST32((uintptr_t)vm+0x208,2);break;case 8:ST32((uintptr_t)flow+0x500+4*12,0);break;case 9:legacy=true;break;case 10:high=false;break;case 11:tick=true;break;}
  assert(catherine_hold_colosseum_vm_boundary((uintptr_t)vm)==(kind==0));++checks;
 }
 /* WAIT/body operands remain admitted on every render; only common WAIT's
    existing age gate remains in the actual interpreter. */
 reset();high=true;tick=false;ST32((uintptr_t)vm+0x18,129);assert(!catherine_hold_colosseum_vm_boundary((uintptr_t)vm));++checks;
 reset();high=true;tick=false;ST64((uintptr_t)world,0);forbid_child_read=true;assert(!catherine_hold_colosseum_vm_boundary((uintptr_t)vm));assert(!catherine_hold_colosseum_task_boundary((uintptr_t)task));forbid_child_read=false;++checks;
 for(unsigned phase:{47u,50u,51u,52u,53u,54u,55u,56u})for(unsigned floor=1;floor<=11;++floor){reset();high=true;tick=false;ST32((uintptr_t)task+8,phase);ST32((uintptr_t)stage+0x1c,floor);auto before=std::array<unsigned char,sizeof task>{};memcpy(before.data(),task,sizeof task);auto c=call(f_70002216c0,(uintptr_t)task);assert(c.x[0]==0&&!memcmp(before.data(),task,sizeof task));tick=true;assert(!catherine_hold_colosseum_task_boundary((uintptr_t)task));++checks;}
 /* Cleanup must erase a pending delivery before the queue/VM address is reused. */
 reset();high=true;tick=true;frame=10;ST32((uintptr_t)vm+0x18,13);assert(catherine_colosseum_vm_delivery_after((uintptr_t)queue,(uintptr_t)vm,2)==1);assert(catherine_colosseum_vm_delivery_before((uintptr_t)queue,(uintptr_t)vm)==1);call(f_7000272a10,(uintptr_t)queue);assert(!catherine_colosseum_vm_delivery_before((uintptr_t)queue,(uintptr_t)vm));++checks;
 reset();high=true;tick=true;frame=10;ST32((uintptr_t)vm+0x18,13);assert(catherine_colosseum_vm_delivery_after((uintptr_t)queue,(uintptr_t)vm,2)==1);tick=false;ST32((uintptr_t)task+8,33);assert(catherine_colosseum_vm_delivery_before((uintptr_t)queue,(uintptr_t)vm)==2);++checks;
 printf("{\"passed\":true,\"actual_callback_checks\":%u,\"native_wait_ticks\":120,\"authored_total_ticks\":123,\"end_calls_per_run\":2}\n",checks);
}
