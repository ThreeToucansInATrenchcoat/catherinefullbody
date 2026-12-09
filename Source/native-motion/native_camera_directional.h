#pragma once
#include <stdint.h>
#include <string.h>
#include <math.h>

extern int catherine_native_camera_active(void);
extern uint32_t catherine_native_camera_step(uint32_t);
extern uint64_t native_camera_owner;
extern unsigned native_camera_layout;

/* Live scalar response only. No saved camera poses, elapsed cache, or history.
 * Other helper callers can invoke authored integration repeatedly per render;
 * only this source-proven N=1 native follow call site is admitted. */
static int catherine_native_camera_directional(Cpu *c) {
    if(c->x[30]!=0x7000132408ull||(c->fpcr&((uint64_t)3<<22))||
       !catherine_native_camera_active())return 0;
    const uint64_t owner=c->x[0],holder=LD64(0x7000ccaca0ull);
    const uint64_t klass=LD64(0x7000ccaca8ull);
    if(!owner||!holder||!klass||LD64(holder)!=owner||LD64(owner)!=klass+16||
       LD64(klass+16)!=0x700012ed30ull||LD64(klass+24)!=0x700012e5e0ull||
       LD64(klass+32)!=0x700012e5f0ull||LD32(owner+0x34ull)!=0)return 0;
    if(__atomic_load_n(&native_camera_owner,__ATOMIC_ACQUIRE)!=owner||
       __atomic_load_n(&native_camera_layout,__ATOMIC_ACQUIRE)!=201)return 0;
    const uint64_t stage_holder=LD64(0x7000cca5d8ull);
    if(!stage_holder)return 0;
    const uint64_t manager=LD64(stage_holder);
    if(!manager)return 0;
    const uint64_t stage=LD64(manager+0x668ull);
    if(!stage||LD8(stage+0x28ull)!=0||LD32(stage+0x494ull)!=0||(uint32_t)(LD32(stage+0x18ull)-1u)>=10u)return 0;
    const uint64_t task_holder=LD64(0x7000ccb640ull);
    if(!task_holder)return 0;
    const uint64_t task=LD64(task_holder);
    if(!task||LD32(task+8ull)!=32u)return 0;
    uint32_t bits=LD32(owner+0x528ull);float value;memcpy(&value,&bits,4);
    return isfinite(value);
}
