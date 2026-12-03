#pragma once
#include "cpu.h"
#include "../../../../platform/error_log.h"

/* The lounge duplicate is optional: normal updates already accept a null
   +0x6c0 pointer. A script may request its removal after it is already absent. */
static int catherine_lounge_clone_inactive(Cpu *c) {
    if (LD64(c->x[0] + 0x6c0ull)) return 0;
    static unsigned reported;
    if (!__atomic_exchange_n(&reported, 1u, __ATOMIC_RELAXED))
        catherine_error_report("Lounge duplicate model", "LG_VIN_DISABLE_CLONE_MODEL",
            "Duplicate-model disable requested with no active model; skipped teardown. owner=0x%llx caller=0x%llx",
            (unsigned long long)c->x[0], (unsigned long long)c->x[30]);
    return 1;
}
