#pragma once
#include <cstdint>
#include <cstring>
// Inline BMD commands are copied to transient nodes. Classify their owning
// message by its authored label, not by a copied command's address or cue ID.
namespace catherine::confessional_voice {
template<class T> inline T read(uint64_t p){T n;std::memcpy(&n,(const void*)(uintptr_t)p,sizeof n);return n;}
inline bool question(uint64_t message) {
    if(!message)return false;
    const auto header=read<uint64_t>(message+0x18),bank=read<uint64_t>(message+0x278);
    if(!header||!bank)return false;
    const auto size=read<uint32_t>(bank+8),table=read<uint32_t>(header+0x18);
    const auto index=read<uint16_t>(message+0x86);
    if(size>(64u<<20)||uint64_t(table)+4ull*index+4>size)return false;
    const auto at=read<uint32_t>(bank+table+4ull*index);
    if(uint64_t(at)+40>size||read<uint32_t>(bank+at)!=0)return false;
    const auto* name=(const char*)(uintptr_t)(bank+at+4);
    return !std::memcmp(name,"MSG_ZANGE_",10)&&name[13]==0&&
        name[10]>='0'&&name[10]<='9'&&name[11]>='0'&&name[11]<='9'&&name[12]>='0'&&name[12]<='9';
}
inline thread_local bool muted=false;
inline int begin(uint64_t message,bool pack_active){const int previous=muted;muted=pack_active&&question(message);return previous;}
inline void restore(int previous){muted=previous!=0;}
}
