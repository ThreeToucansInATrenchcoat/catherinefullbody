#pragma once
/* Colosseum's death decision has six authored counter visits. Its surrounding
   gameplay/resource services and all spatial producers still run per render. */
static inline int catherine_hold_colosseum_death_counter(uint64_t stage) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || !stage) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull),manager=holder?LD64(holder):0;
    const uint64_t taskholder=LD64(0x7000ccb640ull),task=taskholder?LD64(taskholder):0;
    if (!manager || LD64(manager)!=0x7000ad96e0ull ||
        LD64(manager+0x668ull)!=stage || LD64(stage)!=0x7000ad96e0ull ||
        !task || LD64(task)!=0x7000ad96b8ull || LD32(task+8)!=32u) return 0;
    return LD32(stage+0x18)==501u && LD32(stage+0x1c)>=1u && LD32(stage+0x1c)<=11u;
}

static inline int catherine_hold_colosseum_task_boundary(uint64_t task) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || !task || LD64(task)!=0x7000ad96b8ull) return 0;
    const uint32_t phase=LD32(task+8);
    if (phase!=47u && (phase<50u || phase>56u)) return 0;
    const uint64_t taskholder=LD64(0x7000ccb640ull),current=taskholder?LD64(taskholder):0;
    const uint64_t holder=LD64(0x7000cca5d8ull),manager=holder?LD64(holder):0;
    if (!manager || LD64(manager)!=0x7000ad96e0ull) return 0;
    const uint64_t stage=LD64(manager+0x668ull);
    return task==current &&
        stage && LD64(stage)==0x7000ad96e0ull && LD32(stage+0x18)==501u &&
        LD32(stage+0x1c)>=1u && LD32(stage+0x1c)<=11u;
}

/* The named terminal wrappers have one queued visit before their body and one
   END visit after it. Only those logical boundaries use the authored clock;
   their COMM handlers and independently scheduled visual jobs stay native. */
static inline int catherine_colosseum_terminal_vm(uint64_t vm) {
    if (!vm) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull),manager=holder?LD64(holder):0;
    const uint64_t taskholder=LD64(0x7000ccb640ull),task=taskholder?LD64(taskholder):0;
    if (!manager || LD64(manager)!=0x7000ad96e0ull) return 0;
    const uint64_t stage=LD64(manager+0x668ull);
    if (!stage ||
        LD64(stage)!=0x7000ad96e0ull || LD32(stage+0x18)!=501u ||
        LD32(stage+0x1c)<1u || LD32(stage+0x1c)>11u || !task ||
        LD64(task)!=0x7000ad96b8ull || LD32(task+8)!=55u) return 0;
    const uint32_t root=LD32(vm+0x208ull);
    if (root<3u || root>5u) return 0;
    const char *names[]={"pzl_00_00_dead_2","pzl_00_00_dead_3","pzl_compe_draw"};
    const uint32_t callees[]={30u,31u,26u};
    const uint64_t flow=LD64(vm+0x1d0ull),procedures=LD64(vm+0x1e0ull),code=LD64(vm+0x1f0ull);
    if (!flow || LD32(flow+8)!=0x30574c46u || LD32(flow+0x28)<=callees[root-3u] ||
        procedures!=flow+LD32(flow+0x2c) || code!=flow+LD32(flow+0x4c)) return 0;
    const uint64_t proc=procedures+32ull*root;
    const char *name=names[root-3u];
    for (unsigned i=0;;++i) {
        if (LD8(vm+i)!=(uint8_t)name[i] || LD8(proc+i)!=(uint8_t)name[i]) return 0;
        if (!name[i]) break;
    }
    const uint32_t start=LD32(proc+24),pc=LD32(vm+0x18ull),words=LD32(flow+0x48);
    if (start>words || words-start<4u || pc>=words ||
        LD32(code+4ull*start)!=((root<<16)|7u) ||
        LD32(code+4ull*(start+1u))!=((callees[root-3u]<<16)|11u) ||
        LD32(code+4ull*(start+2u))!=9u || LD32(code+4ull*(start+3u))!=9u) return 0;
    return 1;
}

static inline int catherine_hold_colosseum_vm_boundary(uint64_t vm) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || !catherine_colosseum_terminal_vm(vm)) return 0;
    const uint32_t root=LD32(vm+0x208ull);
    return LD32(vm+0x18ull)==LD32(LD64(vm+0x1e0ull)+32ull*root+24ull);
}

uint64_t catherine_announcement_frame_clock(void);
typedef struct CatherineColosseumVmDelivery {
    uint64_t job,vm,flow,frame;
} CatherineColosseumVmDelivery;
static CatherineColosseumVmDelivery catherine_colosseum_vm_deliveries[4];

/* Native completion and the next scheduler-cleanup visit are distinct at30Hz.
   Keep that one authored visit without executing END (and its nesting decrement)
   a second time. The native reference acquisition/release still runs each render. */
static inline uint32_t catherine_colosseum_vm_delivery_before(uint64_t queue,uint64_t vm) {
    (void)queue; /* Native f9dfc0 reuses this stack argument across jobs. */
    for (unsigned i=0;i<4;++i) {
        CatherineColosseumVmDelivery *s=&catherine_colosseum_vm_deliveries[i];
        if (s->vm!=vm || !vm) continue;
        if (s->job!=LD64(vm+0x238ull) || s->flow!=LD64(vm+0x1d0ull)) { *s=(CatherineColosseumVmDelivery){0};return 0; }
        if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
            !catherine_colosseum_terminal_vm(vm) ||
            (catherine_timing_tick() && s->frame!=(catherine_announcement_frame_clock()>>32))) return 2;
        return 1;
    }
    return 0;
}
static inline uint32_t catherine_colosseum_vm_delivery_after(uint64_t queue,uint64_t vm,uint32_t result) {
    (void)queue;
    if (result!=2u || !catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        !catherine_colosseum_terminal_vm(vm)) return result;
    const uint32_t root=LD32(vm+0x208ull),start=LD32(LD64(vm+0x1e0ull)+32ull*root+24ull);
    if (LD32(vm+0x18ull)!=start+2u || LD32(vm+0x214ull)!=0) return result;
    const uint64_t job=LD64(vm+0x238ull);
    if (!job) return result;
    for (unsigned i=0;i<4;++i) if (!catherine_colosseum_vm_deliveries[i].job) {
        catherine_colosseum_vm_deliveries[i]=(CatherineColosseumVmDelivery){job,vm,LD64(vm+0x1d0ull),catherine_announcement_frame_clock()>>32};
        return 1;
    }
    return result;
}
static inline void catherine_colosseum_vm_delivery_release(uint64_t vm) {
    if (!vm) return;
    for (unsigned i=0;i<4;++i) if (catherine_colosseum_vm_deliveries[i].vm==vm &&
        catherine_colosseum_vm_deliveries[i].job==LD64(vm+0x238ull))
        catherine_colosseum_vm_deliveries[i]=(CatherineColosseumVmDelivery){0};
}
