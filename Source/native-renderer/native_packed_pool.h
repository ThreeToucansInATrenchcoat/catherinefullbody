#pragma once
#include "C:/catherine/native-gpu-experiment/Source/native_immutable_layout.h"
namespace experimental_layout {
inline int packed_mode(){static const int value=[] {const auto* e=std::getenv("CATHERINE_NATIVE_PACKED_POOL");return e?std::atoi(e):0;}();return value;}
inline int identity_mode(){static const int value=[] {const auto* e=std::getenv("CATHERINE_NATIVE_LAYOUT_IDENTITIES");return e?std::atoi(e):0;}();return value;}
// Keys are copied at each authenticated callback. Rows belong to the bounded,
// process-lifetime pool; neither guest pointers nor mutable decoded arrays live
// in this cache. Collisions request an ordinary decoder/intern fallback.
template<class Value,size_t PackedStride>class PackedFront {
    static_assert(PackedStride==4||PackedStride==8);
    struct Entry {std::array<uint8_t,32*PackedStride> key{};const Row<Value>* row=nullptr;uint32_t count=0;};
    Entry rows[64][4];uint8_t next[64]{};
    static unsigned bucket(uint32_t count,const void* key){
        const size_t size=size_t(count)*PackedStride,n=std::min(size,size_t(8));
        uint64_t first=0,last=0,middle=0;
        const auto* p=static_cast<const uint8_t*>(key);
        std::memcpy(&first,p,n);std::memcpy(&last,p+size-n,n);std::memcpy(&middle,p+(size-n)/2,n);
        uint64_t hash=first^(last*0x9e3779b97f4a7c15ull)^(middle*0xbf58476d1ce4e5b9ull)^count;
        hash^=hash>>32;hash^=hash>>16;return unsigned(hash)&63;
    }
public:
    const Row<Value>* find(uint32_t count,const void* key)const{
        if(!count||count>32||!key)return nullptr;
        for(const auto& e:rows[bucket(count,key)])if(e.row&&e.count==count&&!std::memcmp(e.key.data(),key,size_t(count)*PackedStride))return e.row;
        return nullptr;
    }
    void learn(uint32_t count,const void* key,const Row<Value>* row){
        if(!count||count>32||!key||!row||row->count!=count)return;
        const auto at=bucket(count,key);auto& e=rows[at][next[at]++&3];
        std::memcpy(e.key.data(),key,size_t(count)*PackedStride);e.count=count;e.row=row;
    }
};
}
