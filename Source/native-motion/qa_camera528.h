#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

extern uint64_t catherine_announcement_frame_clock(void);
/* These C-linkage exported atomics have the platform's scalar atomic ABI. */
extern uint64_t native_camera_owner;
extern unsigned native_camera_layout;

typedef struct {
    uint64_t sequence, frame, owner, caller_lr;
    uint32_t before_bits, after_bits, returned_bits, actor_direction;
    uint32_t override_byte, native_layout, guest_dt_bits, base_bits;
    uint64_t selected_actor, native_owner;
    uint32_t selected_index, high_refresh, authored_tick, legacy_byte;
} CatherineQaCamera528;
typedef char CatherineQaCamera528Size[(sizeof(CatherineQaCamera528)==96)?1:-1];
__attribute__((used)) volatile uint64_t qa_camera528_epoch=0,qa_camera528_sequence=0;
__attribute__((used)) CatherineQaCamera528 qa_camera528_samples[4096]={0};

/* Guest-producer observations only; no pose cache or gameplay writes. */
static int catherine_qa_camera528_begin(Cpu *c,CatherineQaCamera528 *row) {
    static int mode=-1;
    if(mode<0) { const char *p=getenv("CATHERINE_QA_NATIVE_CAMERA528");mode=p&&strcmp(p,"0"); }
    if(!mode)return 0; /* No added guest dereferences when QA is off. */
    const uint64_t holder=LD64(0x7000ccaca0ull),owner=c->x[0];
    const uint64_t klass=LD64(0x7000ccaca8ull),vt=klass+0x10ull;
    if(!holder||!owner||!klass||LD64(holder)!=owner||LD64(owner)!=vt||
       LD64(vt)!=0x700012ed30ull||LD64(vt+8)!=0x700012e5e0ull||
       LD64(vt+16)!=0x700012e5f0ull)return 0;
    memset(row,0,sizeof *row);
    row->owner=owner;row->caller_lr=c->x[30];
    row->frame=catherine_announcement_frame_clock();
    row->before_bits=LD32(owner+0x528ull);
    row->native_owner=__atomic_load_n(&native_camera_owner,__ATOMIC_ACQUIRE);
    row->native_layout=__atomic_load_n(&native_camera_layout,__ATOMIC_ACQUIRE);
    row->guest_dt_bits=LD32(0x70031cc1e8ull);
    row->high_refresh=catherine_high_refresh_active();
    row->authored_tick=catherine_timing_tick();
    row->legacy_byte=LD8(0x7000d06360ull);
    row->selected_index=0xffffffffu;row->actor_direction=0xffffffffu;
    const uint64_t selected=LD64(0x7000ccadf8ull),registry=LD64(0x7000ccadf0ull);
    if(selected&&registry) {
        const uint32_t index=LD32(selected);
        row->selected_index=index;
        if(index<2u) {
            const uint64_t actor=LD64(registry+8ull*index);
            if(actor&&LD64(actor)==0x7000abff90ull) {
                row->selected_actor=actor;row->actor_direction=LD32(actor+0x170ull);
            }
        }
    }
    return 1;
}

static void catherine_qa_camera528_end(CatherineQaCamera528 *row,uint32_t returned_bits) {
    /* Same guest-producer call; refuse a replaced owner before dereference. */
    const uint64_t holder=LD64(0x7000ccaca0ull),klass=LD64(0x7000ccaca8ull);
    if(!holder||!klass||LD64(holder)!=row->owner||LD64(row->owner)!=klass+0x10ull)return;
    row->after_bits=LD32(row->owner+0x528ull);row->returned_bits=returned_bits;
    row->sequence=__atomic_load_n(&qa_camera528_sequence,__ATOMIC_RELAXED)+1;
    __atomic_add_fetch(&qa_camera528_epoch,1,__ATOMIC_ACQ_REL);
    qa_camera528_samples[row->sequence%4096u]=*row;
    __atomic_store_n(&qa_camera528_sequence,row->sequence,__ATOMIC_RELEASE);
    __atomic_add_fetch(&qa_camera528_epoch,1,__ATOMIC_RELEASE);
}
