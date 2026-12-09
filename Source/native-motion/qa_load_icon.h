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
 uint64_t sequence,creation_frame,frame,serial,handle,job,payload,texture,batch,quad,buffer,producer_caller,quad_caller;
 uint32_t kind,status,age,mode,packed_arg,batch_alpha_bits,first,count,vertex_count,entry,fpcr,version;
 float progress;uint32_t tick;
 unsigned char vertices[96];
 uint64_t index_buffer;uint32_t index_first,index_count;unsigned char indices[12];uint32_t reserved;
 uint64_t source_vertices[4];uint32_t source_alpha_bits[4];
 uint64_t sine_backend;uint32_t loaded_age,used_age,stored_age,fromint_bits,theta_bits,sine_bits;uint64_t texture_id;
} CatherineLoadIconSample;
typedef char CatherineLoadIcon376[(sizeof(CatherineLoadIconSample)==376)?1:-1];
extern volatile uint64_t qa_load_icon_sequence,qa_load_icon_epoch,qa_load_icon_faults;
extern CatherineLoadIconSample qa_load_icon_samples[4096];
uint64_t catherine_qa_load_icon_provenance(uint64_t,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t*,uint32_t*);
void catherine_qa_load_icon_begin(const Cpu*,uint64_t,uint64_t,uint32_t,uint32_t,uint32_t);
void catherine_qa_load_icon_sine(uint32_t,unsigned);
void catherine_qa_load_icon_argument(uint32_t,uint32_t);
void catherine_qa_load_icon_texture(uint64_t);
void catherine_qa_load_icon_finish(const Cpu*);
void catherine_qa_load_icon_end(void);
void catherine_qa_load_icon_retire(uint64_t);
void catherine_qa_load_icon_alloc(uint64_t,uint64_t);
void catherine_qa_load_icon_tag(uint64_t,uint64_t,uint64_t);
uint32_t catherine_qa_load_icon_first(uint64_t);
void catherine_qa_load_icon_vertex_alpha(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t,uint32_t);
void catherine_qa_load_icon_pack(const Cpu*,uint64_t,uint64_t,uint64_t,uint32_t);
void catherine_qa_load_icon_submit(const Cpu*,uint64_t,uint64_t,uint32_t,uint64_t);
#ifdef CATHERINE_LOAD_ICON_QA_IMPLEMENTATION
__attribute__((used)) volatile uint64_t qa_load_icon_sequence,qa_load_icon_epoch,qa_load_icon_faults;
__attribute__((used)) CatherineLoadIconSample qa_load_icon_samples[4096];
typedef struct {uint64_t frame,serial,handle,job,payload,texture,caller;uint32_t age,mode,packed_arg;uint64_t sine_backend;uint32_t loaded_age,used_age,stored_age,fromint_bits,theta_bits,sine_bits;uint64_t texture_id;} CatherineLoadIconContext;
typedef struct {CatherineLoadIconContext c;uint64_t batch,quad,buffer,quad_caller;uint32_t first,packed,index_first,alpha_mask;uint64_t source_vertices[4];uint32_t source_alpha_bits[4];unsigned char bytes[96];} CatherineLoadIconTag;
static CatherineLoadIconContext catherine_load_icon_context;
static CatherineLoadIconTag catherine_load_icon_tags[32];
static uint64_t catherine_load_icon_frame,catherine_load_icon_serial;
static unsigned catherine_load_icon_active,catherine_load_icon_blocked;
static int catherine_load_icon_enabled(void){
 static int enabled=-1;if(enabled<0){const char*e=getenv("CATHERINE_QA_LOAD_ICON");enabled=e&&e[0]&&!(e[0]=='0'&&!e[1]);}return enabled;
}
/* Existing Source-created tags only; pure host lookup, no guest reads or
   native-core cache access. The current raw-LD hook populated this vertex. */
uint64_t catherine_qa_load_icon_provenance(uint64_t frame,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t*used,uint32_t*stored){
 if(!catherine_load_icon_enabled()||catherine_load_icon_blocked||ordinal>=4||!vertex||frame!=catherine_load_icon_frame)return 0;
 for(unsigned i=0;i<32;++i){const CatherineLoadIconTag*t=&catherine_load_icon_tags[i];
  if(t->batch==batch&&t->quad==quad&&!t->packed&&t->c.frame==frame&&t->c.caller==0x70000737d0ull&&t->quad_caller==0x7000073908ull&&t->c.mode==2&&t->c.serial&&(t->alpha_mask&(1u<<ordinal))&&t->source_vertices[ordinal]==vertex){if(used)*used=t->c.used_age;if(stored)*stored=t->c.stored_age;return t->c.serial;}
 }return 0;
}
static uint64_t catherine_load_icon_sync(void){
 const uint64_t frame=catherine_announcement_frame_clock();
 if(frame!=catherine_load_icon_frame){memset(catherine_load_icon_tags,0,sizeof catherine_load_icon_tags);catherine_load_icon_active=0;catherine_load_icon_blocked=0;catherine_load_icon_frame=frame;}
 return frame;
}
static int catherine_load_icon_live(const CatherineLoadIconContext*s){
 if(s->frame!=catherine_announcement_frame_clock()||!s->handle||!s->job||!s->payload)return 0;
 /* Source callback handle may be a temporary reference. It was typed/copied at
    begin; do not dereference its stack address after the producer returns. */
 if(LD64(s->job)!=LD64(0x7000cc9fe8ull)+0x10)return 0; /* JOB_TYPE before fields */
 if(LD64(s->job+0x150)!=0x70000737d0ull||LD64(s->job+0x160)!=0x7000073940ull||LD64(s->job+0x10)!=s->payload)return 0;
 if(LD64(s->payload)!=0x70009f53c0ull)return 0; /* PAYLOAD_TYPE before fields */
 return LD32(s->payload+8)==2&&LD64(s->payload+0x20)==s->texture&&LD32(s->payload+0x28)==s->stored_age&&LD64(0x7000cc8098ull)==s->sine_backend;
}
void catherine_qa_load_icon_begin(const Cpu*c,uint64_t handle,uint64_t payload,uint32_t loaded,uint32_t used,uint32_t fromint_bits){
 if(!catherine_load_icon_enabled())return;
 const uint64_t frame=catherine_load_icon_sync();if(!(frame>>32))return;
 if(catherine_load_icon_active){__atomic_fetch_or(&qa_load_icon_faults,1,__ATOMIC_RELAXED);catherine_load_icon_blocked=1;memset(catherine_load_icon_tags,0,sizeof catherine_load_icon_tags);catherine_load_icon_active=0;return;}
 if(catherine_load_icon_blocked||!handle||!payload)return;
 if(LD64(handle)!=LD64(0x7000cc9058ull)+0x10)return; /* HANDLE_TYPE */
 const uint64_t job=LD64(handle+8);if(!job||LD64(job)!=LD64(0x7000cc9fe8ull)+0x10)return; /* JOB_TYPE */
 if(LD64(job+0x150)!=0x70000737d0ull||LD64(job+0x160)!=0x7000073940ull||LD64(job+0x10)!=payload)return;
 if(LD64(payload)!=0x70009f53c0ull)return; /* PAYLOAD_TYPE */
 if(LD32(payload+8)!=2||LD32(payload+0x28)!=loaded)return;
 CatherineLoadIconContext s={0};s.frame=frame;s.handle=handle;s.job=job;s.payload=payload;s.texture=LD64(payload+0x20);s.age=loaded;s.mode=2;s.caller=0x70000737d0ull;
 s.loaded_age=loaded;s.used_age=used;s.stored_age=loaded;s.fromint_bits=fromint_bits;s.sine_backend=LD64(0x7000cc8098ull);
 if(!s.texture||!catherine_load_icon_live(&s))return;
 s.serial=++catherine_load_icon_serial;if(!s.serial)s.serial=++catherine_load_icon_serial;
 catherine_load_icon_context=s;catherine_load_icon_active=1;(void)c;
}
void catherine_qa_load_icon_sine(uint32_t bits,unsigned after){
 if(!catherine_load_icon_enabled()||!catherine_load_icon_active)return;catherine_load_icon_sync();if(!catherine_load_icon_active)return;
 if(after)catherine_load_icon_context.sine_bits=bits;else catherine_load_icon_context.theta_bits=bits;
}
void catherine_qa_load_icon_argument(uint32_t packed,uint32_t stored){
 if(!catherine_load_icon_enabled()||!catherine_load_icon_active)return;catherine_load_icon_sync();if(!catherine_load_icon_active)return;
 catherine_load_icon_context.packed_arg=packed;catherine_load_icon_context.stored_age=stored;
}
void catherine_qa_load_icon_retire(uint64_t payload){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();
 if(catherine_load_icon_context.payload==payload)catherine_load_icon_active=0;
 for(unsigned i=0;i<32;++i)if(catherine_load_icon_tags[i].c.payload==payload)memset(&catherine_load_icon_tags[i],0,sizeof catherine_load_icon_tags[i]);
}
void catherine_qa_load_icon_end(void){if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();catherine_load_icon_active=0;}
void catherine_qa_load_icon_alloc(uint64_t batch,uint64_t quad){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();
 for(unsigned i=0;i<32;++i)if(catherine_load_icon_tags[i].quad==quad)memset(&catherine_load_icon_tags[i],0,sizeof catherine_load_icon_tags[i]);
 (void)batch;
}
void catherine_qa_load_icon_tag(uint64_t batch,uint64_t quad,uint64_t caller){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();
 /* Every7b4b0-created primitive invalidates a reused address, even unrelated calls. */
 for(unsigned i=0;i<32;++i)if(catherine_load_icon_tags[i].quad==quad)memset(&catherine_load_icon_tags[i],0,sizeof catherine_load_icon_tags[i]);
 if(caller!=0x7000073908ull||catherine_load_icon_blocked||!catherine_load_icon_active||!batch||!quad||!catherine_load_icon_live(&catherine_load_icon_context)||LD32(quad+0x10)!=4||LD64(batch+0x48)!=catherine_load_icon_context.texture)return;
 for(unsigned i=0;i<32;++i)if(!catherine_load_icon_tags[i].quad){CatherineLoadIconTag*t=&catherine_load_icon_tags[i];t->c=catherine_load_icon_context;t->batch=batch;t->quad=quad;t->quad_caller=caller;return;}
 __atomic_fetch_or(&qa_load_icon_faults,2,__ATOMIC_RELAXED);catherine_load_icon_blocked=1;memset(catherine_load_icon_tags,0,sizeof catherine_load_icon_tags);
}
uint32_t catherine_qa_load_icon_first(uint64_t cursor){if(!catherine_load_icon_enabled())return UINT32_MAX;return LD32(cursor);}
void catherine_qa_load_icon_vertex_alpha(const Cpu*c,uint64_t batch,uint64_t quad,uint32_t ordinal,uint64_t vertex,uint32_t alpha_bits){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();
 if(catherine_load_icon_blocked||c->x[30]!=0x700008488cull||ordinal>=4||!vertex)return;
 for(unsigned i=0;i<32;++i){CatherineLoadIconTag*t=&catherine_load_icon_tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(t->packed||(t->alpha_mask&(1u<<ordinal))){memset(t,0,sizeof *t);return;}
 t->source_vertices[ordinal]=vertex;t->source_alpha_bits[ordinal]=alpha_bits;t->alpha_mask|=1u<<ordinal;return;}
}
static void catherine_load_icon_record(const Cpu*c,const CatherineLoadIconTag*t,uint32_t kind,uint32_t status,uint32_t count,uint64_t entry,const unsigned char*bytes,const unsigned char*indices){
 CatherineLoadIconSample r={0};const uint64_t n=__atomic_load_n(&qa_load_icon_sequence,__ATOMIC_RELAXED)+1;
 r.sequence=n;r.creation_frame=t->c.frame;r.frame=catherine_announcement_frame_clock();r.serial=t->c.serial;r.handle=t->c.handle;r.job=t->c.job;r.payload=t->c.payload;r.texture=t->c.texture;r.batch=t->batch;r.quad=t->quad;r.buffer=t->buffer;r.producer_caller=t->c.caller;r.quad_caller=t->quad_caller;
 r.kind=kind;r.status=status;r.age=t->c.age;r.mode=t->c.mode;r.packed_arg=t->c.packed_arg;r.batch_alpha_bits=t->batch?LD32(t->batch+0x50):0;r.first=t->first;r.count=kind?4:0;r.vertex_count=count;r.reserved=kind?24:0;r.entry=(uint32_t)entry;r.fpcr=(uint32_t)c->fpcr;r.version=2;r.progress=catherine_timing_progress();r.tick=catherine_timing_tick();if(bytes)memcpy(r.vertices,bytes,96);
 memcpy(r.source_vertices,t->source_vertices,sizeof r.source_vertices);memcpy(r.source_alpha_bits,t->source_alpha_bits,sizeof r.source_alpha_bits);
 r.index_first=t->index_first;r.index_count=kind?6:0;if(kind==2){r.index_buffer=c->x[4];if(indices)memcpy(r.indices,indices,12);}
 r.sine_backend=t->c.sine_backend;r.loaded_age=t->c.loaded_age;r.used_age=t->c.used_age;r.stored_age=t->c.stored_age;r.fromint_bits=t->c.fromint_bits;r.theta_bits=t->c.theta_bits;r.sine_bits=t->c.sine_bits;r.texture_id=t->c.texture_id;
 __atomic_fetch_add(&qa_load_icon_epoch,1,__ATOMIC_ACQ_REL);qa_load_icon_samples[n%4096]=r;__atomic_store_n(&qa_load_icon_sequence,n,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_load_icon_epoch,1,__ATOMIC_RELEASE);
}
void catherine_qa_load_icon_finish(const Cpu*c){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();
 if(catherine_load_icon_active&&catherine_load_icon_live(&catherine_load_icon_context)){CatherineLoadIconTag t={0};t.c=catherine_load_icon_context;catherine_load_icon_record(c,&t,0,0,0,0,0,0);}
 catherine_load_icon_active=0;
}
void catherine_qa_load_icon_texture(uint64_t id){
 if(!catherine_load_icon_enabled()||!catherine_load_icon_active)return;catherine_load_icon_sync();if(!catherine_load_icon_active)return;
 if(catherine_load_icon_context.texture_id&&catherine_load_icon_context.texture_id!=id){__atomic_fetch_or(&qa_load_icon_faults,4,__ATOMIC_RELAXED);catherine_load_icon_active=0;memset(catherine_load_icon_tags,0,sizeof catherine_load_icon_tags);return;}
 catherine_load_icon_context.texture_id=id;
}
void catherine_qa_load_icon_pack(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t buffer,uint32_t first){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();if(catherine_load_icon_blocked||c->x[30]!=0x700008488cull||first==UINT32_MAX||first>65532||!buffer)return;
 for(unsigned i=0;i<32;++i){CatherineLoadIconTag*t=&catherine_load_icon_tags[i];if(t->batch!=batch||t->quad!=quad)continue;
 if(t->packed||t->alpha_mask!=15||!catherine_load_icon_live(&t->c)||LD32(quad+0x10)!=4||LD64(batch+0x48)!=t->c.texture||LD64(quad+0x18)!=0||c->x[26]<6||c->x[26]>65536){memset(t,0,sizeof *t);return;}
 uint64_t link=LD64(quad+8);for(unsigned k=0;k<4;++k){if(!link||LD64(link+0x18)!=t->source_vertices[k]){memset(t,0,sizeof *t);return;}for(unsigned j=0;j<k;++j)if(t->source_vertices[k]==t->source_vertices[j]){memset(t,0,sizeof *t);return;}link=LD64(link+0x30);}
 if(link){memset(t,0,sizeof *t);return;}
 t->buffer=buffer;t->first=first;t->packed=1;t->index_first=(uint32_t)c->x[26]-6;
 for(unsigned k=0;k<4;++k){const uint64_t p=buffer+24ull*(first+k);for(unsigned j=0;j<3;++j){const uint64_t v=LD64(p+8*j);memcpy(t->bytes+24*k+8*j,&v,8);}}
 catherine_load_icon_record(c,t,1,0,first+4,0,t->bytes,0);return;}
}
void catherine_qa_load_icon_submit(const Cpu*c,uint64_t batch,uint64_t buffer,uint32_t count,uint64_t entry){
 if(!catherine_load_icon_enabled())return;catherine_load_icon_sync();if(catherine_load_icon_blocked||!buffer||count>65536)return;
 for(unsigned i=0;i<32;++i){CatherineLoadIconTag*t=&catherine_load_icon_tags[i];if(t->batch!=batch||!t->packed||t->buffer!=buffer)continue;
 if(!catherine_load_icon_live(&t->c)||LD64(batch+0x48)!=t->c.texture||t->first>count||count-t->first<4||!c->x[4]||c->x[5]>65536||t->index_first>c->x[5]||c->x[5]-t->index_first<6){memset(t,0,sizeof *t);continue;}
 unsigned char bytes[96];for(unsigned k=0;k<4;++k){const uint64_t p=buffer+24ull*(t->first+k);for(unsigned j=0;j<3;++j){const uint64_t v=LD64(p+8*j);memcpy(bytes+24*k+8*j,&v,8);}}
 unsigned char indices[12];const unsigned offsets[6]={0,1,2,2,3,0};unsigned bad_index=0;
 for(unsigned k=0;k<6;++k){const uint16_t v=LD16(c->x[4]+2ull*(t->index_first+k));memcpy(indices+2*k,&v,2);bad_index|=v!=t->first+offsets[k];}
 const unsigned mismatch=memcmp(bytes,t->bytes,96)!=0;catherine_load_icon_record(c,t,2,(mismatch?1:0)|(bad_index?2:0),count,entry,bytes,indices);memset(t,0,sizeof *t);
 }
}
#endif
#ifdef __cplusplus
}
#endif




