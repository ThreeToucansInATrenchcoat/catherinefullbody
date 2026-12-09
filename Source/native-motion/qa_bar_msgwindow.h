#ifndef CATHERINE_BAR_MSGWINDOW_QA_H
#define CATHERINE_BAR_MSGWINDOW_QA_H
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
/* Build-only prototype. Source integration must be minimal additive insertions. */
typedef struct {uint64_t sequence,frame,creation_frame,serial,job,root,actor,batch,quad;uint32_t version,kind,status,role,mode,opacity,enable_flags,fpcr,fpsr,first,count,rgba[4],progress_bits;uint64_t source_vertices[4];uint32_t source_alpha[4];unsigned char vertices[64],indices[12];uint32_t tick;uint64_t submit_entry,index_buffer;uint32_t index_first,index_count,batch_alpha_bits,reserved;} CatherineBarSample;
extern volatile uint64_t qa_bar_sequence,qa_bar_epoch,qa_bar_faults;
extern CatherineBarSample qa_bar_samples[4096];
void catherine_qa_bar_begin(const Cpu*,uint64_t);
void catherine_qa_bar_scalar(const Cpu*,uint32_t,uint32_t);
void catherine_qa_bar_creator(uint64_t);
void catherine_qa_bar_end(const Cpu*);
void catherine_qa_bar_retire(void);
void catherine_qa_bar_alloc(uint64_t,uint64_t);
void catherine_qa_bar_tag(uint64_t,uint64_t,uint64_t,const uint32_t*);
uint32_t catherine_qa_bar_first(uint64_t);
void catherine_qa_bar_alpha(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t,uint32_t);
void catherine_qa_bar_pack(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t);
void catherine_qa_bar_submit(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t);
#ifdef CATHERINE_BAR_MSGWINDOW_QA_IMPLEMENTATION
_Static_assert(sizeof(CatherineBarSample)==296,"bar wire296");
__attribute__((used)) volatile uint64_t qa_bar_sequence,qa_bar_epoch,qa_bar_faults;
__attribute__((used)) CatherineBarSample qa_bar_samples[4096];
typedef struct {CatherineBarSample r;uint64_t buffer;uint32_t alpha_mask,index_first,packed;} CatherineBarTag;
static CatherineBarSample bar_current;static CatherineBarTag bar_tags[32];static uint64_t bar_frame,bar_serial;static unsigned bar_active,bar_blocked,bar_called,bar_tagged;
static int bar_enabled(void){static int e=-1;if(e<0){const char*s=getenv("CATHERINE_QA_BAR_MSGWINDOW");e=s&&s[0]&&!(s[0]=='0'&&!s[1]);}return e;}
static uint64_t bar_sync(void){uint64_t f=catherine_announcement_frame_clock();if(f!=bar_frame){memset(bar_tags,0,sizeof bar_tags);bar_active=bar_blocked=bar_called=bar_tagged=0;bar_frame=f;}return f;}
static int bar_live(const CatherineBarSample*r){
 if(r->frame!=catherine_announcement_frame_clock()||!r->job||!r->root)return 0;
 if(LD64(r->job)!=LD64(0x7000cc9fe8ull)+16)return 0;
 if(LD64(r->job+0x150)!=0x700006c670ull||LD64(r->job+0x160)!=0x700006c810ull)return 0;
 const uint64_t slot=LD64(0x7000cca2c8ull);if(!slot||LD64(slot)!=r->root)return 0;
 if(LD64(r->root)!=LD64(0x7000cc9058ull)+16)return 0;
 if(r->actor!=r->root+0x80||LD64(r->actor)!=LD64(0x7000cca128ull)+16)return 0;
 return LD32(0x7000d00b98ull)==0&&LD32(0x7000d00b9cull)==r->opacity&&LD8(0x7000d00b80ull)==(r->enable_flags&255);
}
static void bar_emit(const Cpu*c,const CatherineBarSample*in,uint32_t kind,uint32_t status){CatherineBarSample r=*in;uint64_t n=__atomic_load_n(&qa_bar_sequence,__ATOMIC_RELAXED)+1;r.sequence=n;r.version=1;r.kind=kind;r.status=status;r.fpcr=c->fpcr;r.fpsr=c->fpsr;float progress=catherine_timing_progress();memcpy(&r.progress_bits,&progress,4);r.tick=catherine_timing_tick();__atomic_fetch_add(&qa_bar_epoch,1,__ATOMIC_ACQ_REL);qa_bar_samples[n%4096]=r;__atomic_store_n(&qa_bar_sequence,n,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_bar_epoch,1,__ATOMIC_RELEASE);}
void catherine_qa_bar_begin(const Cpu*c,uint64_t handle){
 if(!bar_enabled())return;uint64_t f=bar_sync();if(!(f>>32))return;
 if(bar_active){bar_blocked=1;bar_active=0;memset(bar_tags,0,sizeof bar_tags);__atomic_fetch_or(&qa_bar_faults,1,__ATOMIC_RELAXED);return;}
 if(bar_blocked||!handle||LD64(handle)!=LD64(0x7000cc9058ull)+16)return;
 uint64_t job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+16)return;
 if(LD64(job+0x150)!=0x700006c670ull||LD64(job+0x160)!=0x700006c810ull)return;
 const uint64_t slot=LD64(0x7000cca2c8ull);if(!slot)return;uint64_t root=LD64(slot);if(!root||LD64(root)!=LD64(0x7000cc9058ull)+16)return;
 if(LD64(root+0x80)!=LD64(0x7000cca128ull)+16||LD32(0x7000d00b98ull))return;
 memset(&bar_current,0,sizeof bar_current);bar_current.frame=bar_current.creation_frame=f;bar_current.job=job;bar_current.root=root;bar_current.actor=root+0x80;bar_current.opacity=LD32(0x7000d00b9cull);bar_current.enable_flags=LD8(0x7000d00b80ull);bar_current.serial=++bar_serial;if(!bar_current.serial)bar_current.serial=++bar_serial;bar_active=1;bar_called=bar_tagged=0;(void)c;
}
void catherine_qa_bar_scalar(const Cpu*c,uint32_t opacity,uint32_t source_step){if(!bar_enabled()||!bar_active)return;bar_sync();if(!bar_active)return;bar_current.opacity=opacity;bar_current.enable_flags=(bar_current.enable_flags&255)|((source_step!=0)<<8);if(opacity>153||!bar_live(&bar_current)){bar_active=0;return;}(void)c;}
void catherine_qa_bar_creator(uint64_t caller){if(!bar_enabled())return;bar_sync();if(!bar_active)return;if(caller!=(bar_called?0x700006c69cull:0x700006c518ull)||bar_called>=2){bar_blocked=1;__atomic_fetch_or(&qa_bar_faults,4,__ATOMIC_RELAXED);return;}++bar_called;}
void catherine_qa_bar_end(const Cpu*c){if(!bar_enabled())return;bar_sync();if(bar_active&&bar_live(&bar_current)){bar_current.count=bar_called;bar_current.role=bar_tagged;bar_emit(c,&bar_current,0,bar_blocked?4:0);}bar_active=0;}
void catherine_qa_bar_retire(void){if(!bar_enabled())return;bar_sync();bar_active=0;memset(bar_tags,0,sizeof bar_tags);}
void catherine_qa_bar_alloc(uint64_t batch,uint64_t quad){if(!bar_enabled())return;bar_sync();for(unsigned i=0;i<32;i++)if(bar_tags[i].r.quad==quad)memset(&bar_tags[i],0,sizeof bar_tags[i]);(void)batch;}
void catherine_qa_bar_tag(uint64_t batch,uint64_t quad,uint64_t caller,const uint32_t*rgba){
 if(!bar_enabled())return;bar_sync();for(unsigned i=0;i<32;i++)if(bar_tags[i].r.quad==quad)memset(&bar_tags[i],0,sizeof bar_tags[i]);
 if(!bar_active||bar_blocked||!batch||!quad||!bar_live(&bar_current)||!bar_called||bar_called>2)return;
 if(caller!=(bar_called==2?0x700006c69cull:0x700006c518ull)||LD64(batch+0x48)||LD32(quad+0x10)!=4||LD64(quad+0x18))return;
 const uint32_t a=bar_current.opacity,expected[2][4]={{0,a,a,0},{a,0,0,a}};if(memcmp(rgba,expected[bar_called-1],16))return;
 for(unsigned i=0;i<32;i++)if(!bar_tags[i].r.quad){CatherineBarTag*t=&bar_tags[i];t->r=bar_current;t->r.batch=batch;t->r.quad=quad;t->r.role=bar_called-1;++bar_tagged;memcpy(t->r.rgba,rgba,16);return;}
 bar_blocked=1;bar_active=0;memset(bar_tags,0,sizeof bar_tags);__atomic_fetch_or(&qa_bar_faults,2,__ATOMIC_RELAXED);
}
uint32_t catherine_qa_bar_first(uint64_t p){if(!bar_enabled())return UINT32_MAX;return LD32(p);}
void catherine_qa_bar_alpha(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t alpha,uint32_t factor){if(!bar_enabled())return;bar_sync();if(bar_blocked||c->x[30]!=0x70000849d4ull||ordinal>=4||!vertex)return;for(unsigned i=0;i<32;i++){CatherineBarTag*t=&bar_tags[i];if(t->r.batch!=batch||t->r.quad!=quad)continue;if(t->packed||(t->alpha_mask&(1u<<ordinal))||(t->alpha_mask&&t->r.batch_alpha_bits!=factor)){memset(t,0,sizeof *t);return;}t->r.batch_alpha_bits=factor;t->r.source_vertices[ordinal]=vertex;t->r.source_alpha[ordinal]=alpha;t->alpha_mask|=1u<<ordinal;return;}}
void catherine_qa_bar_pack(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t buffer,uint32_t first){if(!bar_enabled())return;bar_sync();if(bar_blocked||c->x[30]!=0x70000849d4ull||first>65532||!buffer)return;for(unsigned i=0;i<32;i++){CatherineBarTag*t=&bar_tags[i];if(t->r.batch!=batch||t->r.quad!=quad)continue;if(t->packed||t->alpha_mask!=15||!bar_live(&t->r)||LD32(quad+0x10)!=4||LD64(quad+0x18)||c->x[26]<6||c->x[26]>65536){memset(t,0,sizeof *t);return;}uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;k++){if(!link||LD64(link+0x18)!=t->r.source_vertices[k]){memset(t,0,sizeof *t);return;}for(unsigned j=0;j<k;j++)if(t->r.source_vertices[j]==t->r.source_vertices[k]){memset(t,0,sizeof *t);return;}link=LD64(link+0x30);}if(link){memset(t,0,sizeof *t);return;}t->r.first=first;t->r.count=4;t->r.index_count=6;t->index_first=(uint32_t)c->x[26]-6;t->r.index_first=t->index_first;t->buffer=buffer;t->packed=1;for(unsigned k=0;k<4;k++){u128 v=LD128(buffer+16ull*(first+k));memcpy(t->r.vertices+16*k,&v,16);}bar_emit(c,&t->r,1,0);return;}}
void catherine_qa_bar_submit(const Cpu*c,uint64_t batch,uint64_t buffer,uint32_t count,uint64_t entry){if(!bar_enabled())return;bar_sync();if(bar_blocked||!buffer||count>65536)return;for(unsigned i=0;i<32;i++){CatherineBarTag*t=&bar_tags[i];if(t->r.batch!=batch||!t->packed||t->buffer!=buffer)continue;if(!bar_live(&t->r)||t->r.first>count||count-t->r.first<4||!c->x[4]||c->x[5]>65536||t->index_first>c->x[5]||c->x[5]-t->index_first<6){memset(t,0,sizeof *t);continue;}CatherineBarSample r=t->r;unsigned status=0;for(unsigned k=0;k<4;k++){u128 v=LD128(buffer+16ull*(r.first+k));memcpy(r.vertices+16*k,&v,16);}status|=memcmp(r.vertices,t->r.vertices,64)!=0;const unsigned offsets[6]={0,1,2,2,3,0};for(unsigned k=0;k<6;k++){uint16_t v=LD16(c->x[4]+2ull*(t->index_first+k));memcpy(r.indices+2*k,&v,2);if(v!=r.first+offsets[k])status|=2;}r.count=count;r.submit_entry=entry;r.index_buffer=c->x[4];r.index_first=t->index_first;r.index_count=6;bar_emit(c,&r,2,status);memset(t,0,sizeof *t);}(void)entry;}
#endif
#ifdef __cplusplus
}
#endif
#endif
