#pragma once

/* The round-result controller owns a logical wait/ready state machine. Its
   resource service and the independent widget producers remain per render. */
static inline int catherine_colosseum_results_authored(uint64_t owner) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull) & 1u) || !owner)
        return 0;
    if (LD64(owner) != 0x7000ad4cb0ull) return 0;
    const uint32_t phase = LD32(owner + 0x1cull);
    if (phase != 3u && phase != 4u && phase != 5u && phase != 20u) return 0;
    const uint64_t fh = LD64(0x7000ccb3b0ull), frontend = fh ? LD64(fh) : 0;
    if (!frontend || LD64(frontend + 0x6a28ull) != owner) return 0;
    const uint64_t wh = LD64(0x7000cca5d8ull), world = wh ? LD64(wh) : 0;
    if (!world || LD64(world) != 0x7000ad96e0ull) return 0;
    const uint64_t stage = LD64(world + 0x668ull);
    if (!stage || LD64(stage) != 0x7000ad96e0ull || LD32(stage + 0x18ull) != 501u)
        return 0;
    const uint32_t floor = LD32(stage + 0x1cull);
    if (floor < 1u || floor > 11u) return 0;
    const uint64_t th = LD64(0x7000ccb640ull), task = th ? LD64(th) : 0;
    if (!task || LD64(task) != 0x7000ad96b8ull) return 0;
    const uint32_t task_phase = LD32(task + 8ull);
    return task_phase == 55u || task_phase == 56u || task_phase == 50u;
}
