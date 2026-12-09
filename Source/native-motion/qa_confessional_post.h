#pragma once
#include "cpu.h"
#include "qa_confessional.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
typedef struct{
 CatherineConfessionalRecord source;
 uint64_t sequence,frame,token,batch,core_frame,core_generation,core_serial,model_phase_bits,app_holder,app,app_vtable,expected_app_vtable;
 uint32_t post_alpha[4];
 uint32_t version,rate,post,color,have,armed,core_flags,pure_high,pure_native,legacy,app_flags,app_type_ok,batch_factor_bits,batch_factor_valid,fpcr,join_flags;
}CatherineConfessionalPostRecord;
#ifdef __cplusplus
static_assert(sizeof(CatherineConfessionalPostRecord)==368,"CF post wire368");
extern "C" {
#else
_Static_assert(sizeof(CatherineConfessionalPostRecord)==368,"CF post wire368");
#endif
extern volatile uint64_t qa_confessional_post_epoch,qa_confessional_post_sequence;
extern volatile uint32_t qa_confessional_post_faults;
extern CatherineConfessionalPostRecord qa_confessional_post_records[4096];
uint64_t qa_cf_post_begin(uint64_t batch,uint64_t quad,uint64_t caller);
void qa_cf_post_complete(const Cpu*,uint64_t batch,uint64_t quad,uint64_t caller,uint64_t token);
#ifdef CATHERINE_CONFESSIONAL_POST_QA_IMPLEMENTATION
/* Implement AFTER the unchanged native core, in its ONE C storage unit.
   Only current model parameters are observed; no calls/API changes to core. */
__attribute__((used)) volatile uint64_t qa_confessional_post_epoch,qa_confessional_post_sequence;
__attribute__((used)) volatile uint32_t qa_confessional_post_faults;
__attribute__((used)) CatherineConfessionalPostRecord qa_confessional_post_records[4096];
static int qa_cf_post_cached=-1;
static unsigned qa_cf_post_enabled(void){if(qa_cf_post_cached<0){const char*s=getenv("CATHERINE_QA_CONFESSIONAL_POST");qa_cf_post_cached=s&&s[0]=='1'&&!s[1];}return(unsigned)qa_cf_post_cached;}
static struct{uint64_t id,expected,frame,batch,quad,caller;unsigned active;}qa_cf_post_stage;
uint64_t qa_cf_post_begin(uint64_t batch,uint64_t quad,uint64_t caller){
 if(!qa_cf_post_enabled())return 0; /* no guest/policy/clock/core reads off */
 qa_cf_post_stage.active=0;
 if(!qa_cf_enabled()||!batch||!quad||caller!=0x70000d14a4ull)return 0;
 uint64_t n=__atomic_load_n(&qa_confessional_sequence,__ATOMIC_ACQUIRE);
 if(n==UINT64_MAX||qa_cf_post_stage.id==UINT64_MAX){__atomic_fetch_or(&qa_confessional_post_faults,1u,__ATOMIC_RELAXED);return 0;}
 ++qa_cf_post_stage.id;qa_cf_post_stage.expected=n+1;qa_cf_post_stage.frame=catherine_announcement_frame_clock();qa_cf_post_stage.batch=batch;qa_cf_post_stage.quad=quad;qa_cf_post_stage.caller=caller;qa_cf_post_stage.active=1;return qa_cf_post_stage.id;
}
static void qa_cf_post_emit(CatherineConfessionalPostRecord*r){
 uint64_t n=__atomic_load_n(&qa_confessional_post_sequence,__ATOMIC_RELAXED);if(n==UINT64_MAX){__atomic_fetch_or(&qa_confessional_post_faults,2u,__ATOMIC_RELAXED);return;}
 __atomic_fetch_add(&qa_confessional_post_epoch,1,__ATOMIC_ACQ_REL);r->sequence=++n;qa_confessional_post_records[n&4095]=*r;__atomic_store_n(&qa_confessional_post_sequence,n,__ATOMIC_RELEASE);__atomic_fetch_add(&qa_confessional_post_epoch,1,__ATOMIC_RELEASE);
}
void qa_cf_post_complete(const Cpu*c,uint64_t batch,uint64_t quad,uint64_t caller,uint64_t token){
 if(!qa_cf_post_enabled()||!token)return; /* no guest/policy/clock reads off */
 if(!qa_cf_post_stage.active||token!=qa_cf_post_stage.id)return;
 qa_cf_post_stage.active=0;
 if(!qa_cf_enabled()||!c||batch!=qa_cf_post_stage.batch||quad!=qa_cf_post_stage.quad||caller!=qa_cf_post_stage.caller||caller!=0x70000d14a4ull)return;
 const uint64_t frame=catherine_announcement_frame_clock(),se=__atomic_load_n(&qa_confessional_epoch,__ATOMIC_ACQUIRE),n=__atomic_load_n(&qa_confessional_sequence,__ATOMIC_ACQUIRE);
 if(se&1u||__atomic_load_n(&qa_confessional_faults,__ATOMIC_RELAXED)||frame!=qa_cf_post_stage.frame||n!=qa_cf_post_stage.expected)return;
 CatherineConfessionalPostRecord out;memset(&out,0,sizeof out);out.source=qa_confessional_records[n&4095];const CatherineConfessionalRecord*r=&out.source;
 if(r->sequence!=n||r->kind!=1||r->frame!=(frame>>32)||r->guest_dt!=(uint32_t)frame||r->quad!=quad||r->fpcr!=c->fpcr||r->scope_flags!=1||r->bank>1||r->index>=64||r->h!=r->p+0x38||!qa_cf_live(r->p,r->c))return;
 if(r->generation!=qa_cf.generation||r->serial!=qa_cf.slots[r->bank*64+r->index].serial||r->post!=qa_cf.slots[r->bank*64+r->index].post||r->delta!=qa_cf.slots[r->bank*64+r->index].delta||r->color!=qa_cf.slots[r->bank*64+r->index].color)return;
 if(LD32(r->p+8)!=r->owner_phase||LD32(r->p+0xc)!=r->owner_age)return;
 if(r->resource!=LD64(r->h+8+8*r->bank)||r->palette!=r->h+(r->bank?0x324:0x11c)||LD32(r->palette+4*r->index)!=r->color||LD32(r->h+(r->bank?0x224:0x1c)+4*r->index)!=r->post)return;
 if(LD32(quad+0x10)!=4)return;
 uint64_t link=LD64(quad+8);
 for(unsigned k=0;k<4;++k){if(!link||!r->vertex[k]||LD64(link+0x18)!=r->vertex[k])return;for(unsigned j=0;j<k;++j)if(r->vertex[k]==r->vertex[j])return;out.post_alpha[k]=LD32(r->vertex[k]+0x34);link=LD64(link+0x30);}if(link)return;
 out.frame=frame;out.token=token;out.batch=batch;out.version=1;out.fpcr=c->fpcr;out.join_flags=7;
 /* These flags are CURRENT observations, not a fabricated admission decision. */
 out.pure_high=!!catherine_high_refresh_active();out.pure_native=!!catherine_native_presentation_enabled();out.legacy=LD8(0x7000d06360ull);out.app_flags=UINT32_MAX;
 out.app_holder=LD64(0x7000cc9f98ull);out.app=out.app_holder?LD64(out.app_holder):0;const uint64_t av=LD64(0x7000cc9f80ull);out.expected_app_vtable=av?av+0x10:0;out.app_vtable=out.app?LD64(out.app):0;
 if(out.app&&av&&out.app_vtable==av+0x10){out.app_type_ok=1;out.app_flags=LD8(out.app+0x11);out.join_flags|=16;}
 /* Source f7b270 allocates0xb8; f83d40 installs q(cc9e60)+10 before +50.
    Unknown firstword: no +50 access, fallback row stays observable. */
 const uint64_t bv=LD64(0x7000cc9e60ull);
 if(bv&&LD64(batch)==bv+0x10){out.join_flags|=8;out.batch_factor_bits=LD32(batch+0x50);out.batch_factor_valid=out.batch_factor_bits<=0x3f800000u;}
 out.core_frame=cf_model.frame;out.core_generation=cf_model.generation;
 out.core_flags=(cf_model.valid?2u:0u)|(cf_model.producer?4u:0u)|(cf_model.owner_phase==17?8u:0u)|(cf_model.palette_valid?16u:0u);
 const int bound=cf_model.c==r->c&&cf_model.p==r->p&&cf_model.h==r->h&&cf_model.r[r->bank]==r->resource&&cf_model.frame==frame&&cf_model.bank==r->bank&&cf_model.index==r->index&&cf_model.palette==r->palette&&cf_model.quad==quad;
 if(bound){out.core_flags|=1;const CfModelSlot*s=&cf_model.slots[r->bank*64+r->index];out.core_serial=s->serial;memcpy(&out.model_phase_bits,&s->phase,8);out.rate=s->rate;out.post=s->post;out.color=s->color;out.have=s->have;out.armed=s->armed;if(s->rate==r->delta&&s->post==r->post&&s->color==r->color)out.core_flags|=32;}
 if(catherine_announcement_frame_clock()!=frame||__atomic_load_n(&qa_confessional_epoch,__ATOMIC_ACQUIRE)!=se||__atomic_load_n(&qa_confessional_sequence,__ATOMIC_ACQUIRE)!=n)return;
 qa_cf_post_emit(&out);
}
#endif
#ifdef __cplusplus
}
#endif
