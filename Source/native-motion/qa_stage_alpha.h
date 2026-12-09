#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#ifdef __cplusplus
extern "C" {
#endif
uint64_t catherine_announcement_frame_clock(void);
float catherine_timing_progress(void);
unsigned catherine_timing_tick(void);
/* Baseline-only, exact source-created primitive. No color substitution. */
typedef struct {
 uint64_t sequence,creation_frame,frame,serial,world,stage,task,counter,batch,quad,buffer,producer_caller,quad_caller;
 uint32_t kind,status,age,stage_id,packed_arg,batch_alpha_bits,first,count,vertex_count,entry,fpcr,version;
 float progress;uint32_t tick;
 unsigned char vertices[64];
 uint64_t index_buffer;uint32_t index_first,index_count;unsigned char indices[12];uint32_t reserved;
 uint64_t source_vertices[4];uint32_t source_alpha_bits[4];
} CatherineStageAlphaSample;
typedef char CatherineStageAlpha304[(sizeof(CatherineStageAlphaSample)==304)?1:-1];
extern volatile uint64_t qa_stage_alpha_sequence,qa_stage_alpha_epoch,qa_stage_alpha_faults;
extern CatherineStageAlphaSample qa_stage_alpha_samples[4096];
void catherine_qa_stage_alpha_begin(uint64_t,uint64_t,uint32_t,unsigned);
void catherine_qa_stage_alpha_end(void);
void catherine_qa_stage_alpha_alloc(uint64_t,uint64_t);
void catherine_qa_stage_alpha_tag(uint64_t,uint64_t,uint64_t);
uint32_t catherine_qa_stage_alpha_first(uint64_t);
uint64_t catherine_qa_stage_alpha_provenance(uint64_t,uint64_t,uint64_t,uint32_t,uint64_t);
void catherine_qa_stage_alpha_vertex_alpha(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t);
void catherine_qa_stage_alpha_pack(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t);
void catherine_qa_stage_alpha_submit(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t);
#ifdef CATHERINE_STAGE_ALPHA_QA_IMPLEMENTATION
__attribute__((used)) volatile uint64_t qa_stage_alpha_sequence,qa_stage_alpha_epoch,qa_stage_alpha_faults;
__attribute__((used)) CatherineStageAlphaSample qa_stage_alpha_samples[4096];
typedef struct {uint64_t frame,serial,world,stage,task,counter,caller;uint32_t age,stage_id,packed_arg;} CatherineStageAlphaContext;
typedef struct {CatherineStageAlphaContext c;uint64_t batch,quad,buffer,quad_caller;uint32_t first,packed,index_first,alpha_mask;uint64_t source_vertices[4];uint32_t source_alpha_bits[4];unsigned char bytes[64];} CatherineStageAlphaTag;
static CatherineStageAlphaContext catherine_stage_alpha_context;
static CatherineStageAlphaTag catherine_stage_alpha_tags[32];
static uint64_t catherine_stage_alpha_frame,catherine_stage_alpha_serial;
static unsigned catherine_stage_alpha_active,catherine_stage_alpha_blocked;
static int catherine_stage_alpha_enabled(void){
 static int enabled=-1;if(enabled<0){const char*e=getenv("CATHERINE_QA_STAGE_ALPHA");enabled=e&&e[0]&&!(e[0]=='0'&&!e[1]);}return enabled;
}
static uint64_t catherine_stage_alpha_sync(void){
 const uint64_t frame=catherine_announcement_frame_clock();
 if(frame!=catherine_stage_alpha_frame){memset(catherine_stage_alpha_tags,0,sizeof catherine_stage_alpha_tags);catherine_stage_alpha_active=0;catherine_stage_alpha_blocked=0;catherine_stage_alpha_frame=frame;}
 return frame;
}
/* Pure opaque QA provenance: the existing typed producer/creator and per-load
   observation populated this tag. No guest reads, native-core state or bits. */
uint64_t catherine_qa_stage_alpha_provenance(uint64_t frame,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex){
 if(!catherine_stage_alpha_enabled()||catherine_stage_alpha_blocked||ordinal>=4||!vertex||frame!=catherine_stage_alpha_frame)return 0;
 for(unsigned i=0;i<32;++i){const CatherineStageAlphaTag*t=&catherine_stage_alpha_tags[i];
  if(t->batch==batch&&t->quad==quad&&t->c.frame==frame&&t->c.caller==0x70002219c4ull&&t->quad_caller==0x700005490cull&&t->c.age>=1&&t->c.age<=19&&
     (t->alpha_mask&(1u<<ordinal))&&t->source_vertices[ordinal]==vertex)return t->c.serial;
 }
 return 0;
}
static int catherine_stage_alpha_roots(uint64_t*world_out,uint64_t*stage_out,uint64_t*task_out){
 const uint64_t wh=LD64(0x7000cca5d8ull),world=wh?LD64(wh):0;
 if(!world)return 0;
 const uint64_t world_type=LD64(0x7000ccb650ull)+0x10;
 if(LD64(world)!=world_type)return 0; /* WORLD_TYPE_FENCE before+668 */
 const uint64_t stage=LD64(world+0x668);
 if(!stage)return 0;
 if(LD64(stage)!=world_type)return 0; /* STAGE_TYPE_FENCE before fields */
 const uint64_t th=LD64(0x7000ccb640ull),task=th?LD64(th):0;
 if(!task)return 0;
 if(LD64(task)!=LD64(0x7000ccb638ull)+0x10)return 0; /* TASK_TYPE_FENCE before+8 */
 *world_out=world;*stage_out=stage;*task_out=task;return 1;
}
static int catherine_stage_alpha_live(const CatherineStageAlphaContext*s){
 /* Exact byte width: stage+28 is an8-bit mode. No LD32 widening. */
 if(!s->frame||s->frame!=catherine_announcement_frame_clock())return 0;
 uint64_t world,stage,task;if(!catherine_stage_alpha_roots(&world,&stage,&task))return 0;
 const uint64_t counter=LD64(0x7000cc9900ull);
 return world==s->world&&stage==s->stage&&task==s->task&&counter==s->counter&&counter&&LD32(task+8)==10&&
 LD32(stage+0x18)==s->stage_id&&LD8(stage+0x28)==0&&LD32(stage+0x494)==0&&LD32(counter)==s->age;
}
void catherine_qa_stage_alpha_begin(uint64_t caller,uint64_t counter,uint32_t packed,unsigned ordinary){
 if(!catherine_stage_alpha_enabled())return;
 const uint64_t frame=catherine_stage_alpha_sync();
 if(catherine_stage_alpha_active){__atomic_fetch_or(&qa_stage_alpha_faults,1,__ATOMIC_RELAXED);catherine_stage_alpha_blocked=1;memset(catherine_stage_alpha_tags,0,sizeof catherine_stage_alpha_tags);catherine_stage_alpha_active=0;return;}
 if(catherine_stage_alpha_blocked||caller!=0x70002219c4ull||!ordinary)return;
 const uint32_t age=counter?LD32(counter):0;if(age<1||age>19)return;
 uint64_t world,stage,task;if(!catherine_stage_alpha_roots(&world,&stage,&task))return;
 CatherineStageAlphaContext s={0};s.frame=frame;s.world=world;s.stage=stage;s.task=task;s.counter=counter;s.age=age;s.packed_arg=packed;s.caller=caller;s.stage_id=LD32(stage+0x18);
 if(s.stage_id<1||s.stage_id>10||!catherine_stage_alpha_live(&s))return;
 s.serial=++catherine_stage_alpha_serial;if(!s.serial)s.serial=++catherine_stage_alpha_serial;
 catherine_stage_alpha_context=s;catherine_stage_alpha_active=1;
}
void catherine_qa_stage_alpha_end(void){if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();catherine_stage_alpha_active=0;}
void catherine_qa_stage_alpha_alloc(uint64_t batch,uint64_t quad){
 if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();
 for(unsigned i=0;i<32;++i)if(catherine_stage_alpha_tags[i].quad==quad)memset(&catherine_stage_alpha_tags[i],0,sizeof catherine_stage_alpha_tags[i]);
 (void)batch;
}
void catherine_qa_stage_alpha_tag(uint64_t batch,uint64_t quad,uint64_t caller){
 if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();
 /* Every7bf50-created primitive invalidates a reused address, even unrelated calls. */
 for(unsigned i=0;i<32;++i)if(catherine_stage_alpha_tags[i].quad==quad)memset(&catherine_stage_alpha_tags[i],0,sizeof catherine_stage_alpha_tags[i]);
 if(caller!=0x700005490cull||catherine_stage_alpha_blocked||!catherine_stage_alpha_active||!batch||!quad||!catherine_stage_alpha_live(&catherine_stage_alpha_context)||LD32(quad+0x10)!=4)return;
 for(unsigned i=0;i<32;++i)if(!catherine_stage_alpha_tags[i].quad){CatherineStageAlphaTag*t=&catherine_stage_alpha_tags[i];t->c=catherine_stage_alpha_context;t->batch=batch;t->quad=quad;t->quad_caller=caller;return;}
 __atomic_fetch_or(&qa_stage_alpha_faults,2,__ATOMIC_RELAXED);catherine_stage_alpha_blocked=1;memset(catherine_stage_alpha_tags,0,sizeof catherine_stage_alpha_tags);
}
uint32_t catherine_qa_stage_alpha_first(uint64_t cursor){if(!catherine_stage_alpha_enabled())return UINT32_MAX;return LD32(cursor);}
void catherine_qa_stage_alpha_vertex_alpha(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t alpha_bits){
 if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();
 if(catherine_stage_alpha_blocked||c->x[30]!=0x70000849d4ull||ordinal>=4||!vertex)return;
 for(unsigned i=0;i<32;++i){CatherineStageAlphaTag*t=&catherine_stage_alpha_tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(t->packed||(t->alpha_mask&(1u<<ordinal))){memset(t,0,sizeof *t);return;}
 t->source_vertices[ordinal]=vertex;t->source_alpha_bits[ordinal]=alpha_bits;t->alpha_mask|=1u<<ordinal;return;}
}
static void catherine_stage_alpha_record(const Cpu*c,const CatherineStageAlphaTag*t,uint32_t kind,uint32_t status,uint32_t count,uint64_t entry,const unsigned char*bytes,const unsigned char*indices){
 CatherineStageAlphaSample r={0};const uint64_t n=__atomic_load_n(&qa_stage_alpha_sequence,__ATOMIC_RELAXED)+1;
 r.sequence=n;r.creation_frame=t->c.frame;r.frame=catherine_announcement_frame_clock();r.serial=t->c.serial;r.world=t->c.world;r.stage=t->c.stage;r.task=t->c.task;r.counter=t->c.counter;r.batch=t->batch;r.quad=t->quad;r.buffer=t->buffer;r.producer_caller=t->c.caller;r.quad_caller=t->quad_caller;
 r.kind=kind;r.status=status;r.age=t->c.age;r.stage_id=t->c.stage_id;r.packed_arg=t->c.packed_arg;r.batch_alpha_bits=LD32(t->batch+0x50);r.first=t->first;r.count=4;r.vertex_count=count;r.entry=(uint32_t)entry;r.fpcr=(uint32_t)c->fpcr;r.version=2;r.progress=catherine_timing_progress();r.tick=catherine_timing_tick();memcpy(r.vertices,bytes,64);
 memcpy(r.source_vertices,t->source_vertices,sizeof r.source_vertices);memcpy(r.source_alpha_bits,t->source_alpha_bits,sizeof r.source_alpha_bits);
 r.index_first=t->index_first;r.index_count=6;if(kind==2){r.index_buffer=c->x[4];memcpy(r.indices,indices,12);}
 __atomic_fetch_add(&qa_stage_alpha_epoch,1,__ATOMIC_ACQ_REL);qa_stage_alpha_samples[n%4096]=r;__atomic_store_n(&qa_stage_alpha_sequence,n,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_stage_alpha_epoch,1,__ATOMIC_RELEASE);
}
void catherine_qa_stage_alpha_pack(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t buffer,uint32_t first){
 if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();if(catherine_stage_alpha_blocked||c->x[30]!=0x70000849d4ull||first==UINT32_MAX||first>65532||!buffer)return;
 for(unsigned i=0;i<32;++i){CatherineStageAlphaTag*t=&catherine_stage_alpha_tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(t->packed||t->alpha_mask!=15||!catherine_stage_alpha_live(&t->c)||LD32(quad+0x10)!=4||LD64(quad+0x18)!=0||c->x[26]<6||c->x[26]>65536){memset(t,0,sizeof *t);return;}
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link||LD64(link+0x18)!=t->source_vertices[k]){memset(t,0,sizeof *t);return;}for(unsigned j=0;j<k;++j)if(t->source_vertices[k]==t->source_vertices[j]){memset(t,0,sizeof *t);return;}link=LD64(link+0x30);}
 t->buffer=buffer;t->first=first;t->packed=1;t->index_first=(uint32_t)c->x[26]-6;
 for(unsigned k=0;k<4;++k){const u128 v=LD128(buffer+16ull*(first+k));memcpy(t->bytes+16*k,&v,16);}
 catherine_stage_alpha_record(c,t,1,0,first+4,0,t->bytes,0);return;}
}
void catherine_qa_stage_alpha_submit(const Cpu*c,uint64_t batch,uint64_t buffer,uint32_t count,uint64_t entry){
 if(!catherine_stage_alpha_enabled())return;catherine_stage_alpha_sync();if(catherine_stage_alpha_blocked||!buffer||count>65536)return;
 for(unsigned i=0;i<32;++i){CatherineStageAlphaTag*t=&catherine_stage_alpha_tags[i];if(t->batch!=batch||!t->packed||t->buffer!=buffer)continue;
 if(!catherine_stage_alpha_live(&t->c)||t->first>count||count-t->first<4||!c->x[4]||c->x[5]>65536||t->index_first>c->x[5]||c->x[5]-t->index_first<6){memset(t,0,sizeof *t);continue;}
 unsigned char bytes[64];for(unsigned k=0;k<4;++k){const u128 v=LD128(buffer+16ull*(t->first+k));memcpy(bytes+16*k,&v,16);}
 unsigned char indices[12];const unsigned offsets[6]={0,1,2,2,3,0};unsigned bad_index=0;
 for(unsigned k=0;k<6;++k){const uint16_t v=LD16(c->x[4]+2ull*(t->index_first+k));memcpy(indices+2*k,&v,2);bad_index|=v!=t->first+offsets[k];}
 const unsigned mismatch=memcmp(bytes,t->bytes,64)!=0;catherine_stage_alpha_record(c,t,2,(mismatch?1:0)|(bad_index?2:0),count,entry,bytes,indices);memset(t,0,sizeof *t);
 }
}
#endif
#ifdef __cplusplus
}
#endif




