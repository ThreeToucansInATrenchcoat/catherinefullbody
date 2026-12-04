#pragma once
#include "dev_loader_native.h"
#include <stdint.h>

/* Shared by both checkpoint restore paths. The native stage setup reads this
   campaign scalar to initialise its bottle tier before creating the player. */
static int catherine_dev_intoxication_restore(uint64_t config) {
 int32_t enabled=0,value=0;
 if(!catherine_dev_loader_intoxication(&enabled,&value) ||
    (enabled!=0 && enabled!=1) || value<0 || value>36 || !config)return -43;
 const uint64_t holder=LD64(0x7000cc9f60ull);
 if(!holder || LD64(holder)!=config)return -43;
 if(enabled)ST32(config+0xc4e8,(uint32_t)value);
 return 1;
}
