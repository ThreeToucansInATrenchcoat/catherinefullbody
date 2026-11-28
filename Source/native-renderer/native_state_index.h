#pragma once
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "cpu.h"

// Remember the ORIGINAL first node with the requested hash. Every skipped
// prefix node failed on the integer hash alone; all key comparisons, floating
// status effects, allocations and final guest scratch still run unchanged.
typedef struct NativeStateIndex {
    uint64_t owner,head,generation,node;
    uint32_t count,hash,kind;
} NativeStateIndex;
static uint64_t native_state_generation=1;
static _Thread_local NativeStateIndex native_state_entries[512][4];
static _Thread_local unsigned native_state_victim[512];
static _Thread_local uint64_t native_state_hits,native_state_compared;
static inline int native_state_index_mode(void) {
    static _Thread_local int mode=-1;
    if(mode<0){const char* e=getenv("CATHERINE_NATIVE_STATE_INDEX");mode=e?atoi(e):0;}
    return mode;
}
static inline void native_state_index_invalidate(void) {
    uint64_t old=__atomic_load_n(&native_state_generation,__ATOMIC_ACQUIRE);
    while(old!=UINT64_MAX&&!__atomic_compare_exchange_n(&native_state_generation,&old,old+1,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){}
}
static inline unsigned native_state_bucket(uint64_t owner,uint32_t hash,unsigned kind) {
    return (unsigned)((owner>>4)^(owner>>17)^hash^(hash>>11)^(kind*131u))&511u;
}
static inline NativeStateIndex native_state_index_begin(unsigned kind,uint64_t owner,uint64_t head,uint32_t hash) {
    NativeStateIndex key={0};
    if(!native_state_index_mode())return key;
    const uint64_t generation=__atomic_load_n(&native_state_generation,__ATOMIC_ACQUIRE);
    if(generation==UINT64_MAX)return key;
    key.kind=kind;key.owner=owner;key.head=head;key.hash=hash;key.generation=generation;key.count=LD32(owner+24);
    return key;
}
static inline uint64_t native_state_hash_address(unsigned kind,uint64_t node) {
    return node+(kind==0?0x88:kind==1?0x68:0x60);
}
static inline uint64_t native_state_index_find(const NativeStateIndex* key) {
    if(!key->owner)return 0;
    const NativeStateIndex* bucket=native_state_entries[native_state_bucket(key->owner,key->hash,key->kind)];
    for(unsigned n=0;n<4;++n) {
        const NativeStateIndex* e=bucket+n;
        if(e->owner!=key->owner||e->head!=key->head||e->count!=key->count||e->generation!=key->generation||e->hash!=key->hash||e->kind!=key->kind)continue;
        if(LD32(native_state_hash_address(key->kind,e->node))!=key->hash)return 0;
        ++native_state_hits;return e->node;
    }
    return 0;
}
static inline void native_state_index_observe(NativeStateIndex* key,uint64_t node,uint64_t prediction) {
    if(!key->owner||key->node)return;
    if(prediction&&prediction!=node){fprintf(stderr,"Native state index first-hash mismatch\n");abort();}
    native_state_compared+=prediction!=0&&native_state_index_mode()==2;
    if(LD64(key->owner+8)!=key->head||LD32(key->owner+24)!=key->count||__atomic_load_n(&native_state_generation,__ATOMIC_ACQUIRE)!=key->generation)return;
    const unsigned at=native_state_bucket(key->owner,key->hash,key->kind);
    NativeStateIndex* bucket=native_state_entries[at];
    unsigned slot=4;
    for(unsigned n=0;n<4;++n)if(bucket[n].owner==key->owner&&bucket[n].node==node){slot=n;break;}
    if(slot==4)slot=native_state_victim[at]++&3;
    key->node=node;bucket[slot]=*key;
    if(native_state_hits&&(native_state_hits&65535)==0)
        fprintf(stderr,"Native state index: hits %llu compared %llu\n",(unsigned long long)native_state_hits,(unsigned long long)native_state_compared);
}
