#pragma once
#include "timing_clock.h"
#include "puzzle_player_timing.h"
#include "npc_clock_scope.h"
// Retain the campaign contract and admit the verified optional puzzle IDs.
// Reaction counters remain authored logic even when spatial motion is native.
static inline int catherine_p1_reaction_stage(uint64_t stage) {
    if (!stage) return 0;
    const uint32_t id=LD32(stage+0x18ull), floor=LD32(stage+0x1cull);
    return (uint32_t)(id-1u)<10u ||
        (id==301u && floor>=1u && floor<=4u) ||
        (id==501u && floor>=1u && floor<=11u) ||
        ((id==701u || id==702u) && floor>=1u && floor<=68u);
}
static inline int catherine_hold_p1_reaction_counter(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull) & 1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor) != 0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor + 0x240ull) != 1 ||
        (LD32(actor + 0x178ull) != 0xcu &&
         !(LD32(actor + 0x18cull) == 1u && LD32(actor + 0x190ull) == 0x40u) &&
         !(LD32(actor + 0x18cull) == 0x80000001u &&
           LD32(actor + 0x190ull) == 0x48u &&
           (LD32(actor + 0x178ull) == 4u || LD32(actor + 0x178ull) == 0xdu ||
            LD32(actor + 0x178ull) == UINT32_MAX)))) return 0;
    const uint64_t registry = LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder = LD64(0x7000cca5d8ull);
    const uint64_t manager = holder ? LD64(holder) : 0;
    const uint64_t stage = manager ? LD64(manager + 0x668ull) : 0;
    if (!catherine_p1_reaction_stage(stage)) return 0;
    const uint32_t state = LD32(actor + 0x18cull);
    const uint32_t state2 = LD32(actor + 0x190ull);
    return (state == 1u && state2 == 0x40u) ||
           (state == 0x80000001u && state2 == 0x48u);
}

/* Conditional clean ledge-release motion7c: keep its counter and expiry on
   the same authored clock, without suppressing common presentation services. */
static inline int catherine_hold_p1_motion7c_counter(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x18cull)!=0x81u ||
        LD32(actor+0x178ull)!=UINT32_MAX) return 0;
    const uint32_t state2=LD32(actor+0x190ull);
    if (state2!=0x10002000u && state2!=0x20002000u &&
        state2!=0x40002000u && state2!=0x80002000u) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage);
}
/* Contact from an authored idle/walking action (12/13): keep counter and expiry on
   the same authored clock, without suppressing common presentation services. */
static inline int catherine_hold_p1_contact_counter(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x18cull)!=0x400001u ||
        (LD32(actor+0x178ull)!=0xcu && LD32(actor+0x178ull)!=0xdu)) return 0;
    const uint32_t state2=LD32(actor+0x190ull);
    if (state2!=0) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage);
}
/* Primary motion8 contact action: keep its counter and expiry on
   the same authored clock, without suppressing common presentation services. */
static inline int catherine_hold_p1_action15_counter(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x18cull)!=0x200001u ||
        LD32(actor+0x178ull)!=0x15u) return 0;
    const uint32_t state2=LD32(actor+0x190ull);
    if (state2!=0) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage);
}

/* Source-qualified item clips 0x42..0x45: age and effect eligibility share
   the authored clock, including the optional-mode item variants. Existing
   actor action is intentionally unrestricted. */
static inline int catherine_hold_p1_itemuse_counter(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x190ull)!=0) return 0;
    const uint32_t state=LD32(actor+0x18cull), item=LD32(actor+0x5f0ull);
    if (!((state==0x10000001u && (item==1 || item==2)) ||
          (state==0x40001u && (item==4 || item==5 || item==6 || item==7 ||
                             item==21 || item==25 || item==26)))) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage);
}
/* Primary contact follow-up peer eligibility: keep its counter and expiry on
   the same authored clock, without suppressing common presentation services. */
static inline int catherine_hold_p1_peer_wait(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x18cull)!=1u ||
        LD32(actor+0x178ull)!=0xcu) return 0;
    const uint32_t state2=LD32(actor+0x190ull);
    if (state2!=0x4000u) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage) && LD8(stage+0x28ull)==0;
}
/* Primary type6 support follow-up flag release: keep its counter and expiry on
   the same authored clock, without suppressing common presentation services. */
static inline int catherine_hold_p1_type6_wait(uint64_t actor) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull)&1u) ||
        catherine_timing_tick() || catherine_npc_clock_contains(actor)) return 0;
    if (LD64(actor)!=0x7000abff90ull || !catherine_puzzle_player_timing(actor) ||
        LD32(actor+0x240ull)!=1 || LD32(actor+0x18cull)!=1u ||
        LD32(actor+0x178ull)!=0xdu) return 0;
    const uint32_t state2=LD32(actor+0x190ull);
    if (state2!=0x400u) return 0;
    const uint64_t registry=LD64(0x7000ccadf0ull);
    if (!registry || (LD64(registry)!=actor && LD64(registry+8ull)!=actor)) return 0;
    const uint64_t holder=LD64(0x7000cca5d8ull);
    const uint64_t manager=holder?LD64(holder):0;
    const uint64_t stage=manager?LD64(manager+0x668ull):0;
    return catherine_p1_reaction_stage(stage) && LD8(stage+0x28ull)==0;
}
