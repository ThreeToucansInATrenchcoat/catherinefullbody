#pragma once
#include <cstddef>
#include <cstdint>
#include <array>
#include <cstring>
#include "C:/catherine/native-gpu-experiment/Source/native_byte_equal.h"
namespace experimental_record {
inline constexpr uint64_t layout_oracle_marker=0x4e41544c41594f32ull;
// Each interned blob index is immutable for this unpublished recording. The
// replay reads n/blob and, for native trailers, a[5]/a[6] on these two setters.
template<class Command> class LayoutMemo {
    struct Entry {uint32_t n=0,blob=0;uint64_t prefix=0,tag=0;bool valid=false;} entries[2];
public:
    size_t logical_commands=0;
    void reset(){logical_commands=0;invalidate();}
    void invalidate(){entries[0].valid=entries[1].valid=false;}
    void count_record(){++logical_commands;}
    bool observe(const Command& c,bool complete_prefix){
        switch(c.op){
          case Command::CallList:case Command::BindDeferred:case Command::ClearColor:case Command::ClearDepthStencil:
          case Command::ClearTexture:case Command::CopyTextureToTexture:case Command::CopyBufferToTexture:case Command::SetRenderTargets:
            invalidate();return false;
          case Command::BindVertexAttribs:case Command::BindVertexStreams:break;
          default:return false;
        }
        auto& previous=entries[c.op==Command::BindVertexStreams?1:0];
        if(!complete_prefix||!c.n||c.n>32||c.a[7]){previous.valid=false;return false;}
        const bool same=previous.valid&&previous.n==c.n&&previous.blob==c.blob&&previous.prefix==c.a[5]&&previous.tag==c.a[6];
        if(!same)previous={c.n,c.blob,c.a[5],c.a[6],true};
        return same;
    }
};
// Before lowering, these two setters are solely a copied integer array when
// producer_pipeline mode is off. Same n/size/bytes therefore means same effect.
template<class Command>class RawLayoutMemo {
    struct Entry {std::array<uint8_t,384> bytes{};const void* identity=nullptr;const uint8_t* immutable_bytes=nullptr;uint32_t n=0;size_t size=0;uint64_t stamp=0;bool valid=false;} entries[2];
    uint64_t clock=0;
public:
    void invalidate(){entries[0].valid=entries[1].valid=false;}
    uint64_t revision(unsigned kind)const{return kind<2&&entries[kind].valid?entries[kind].stamp:0;}
    bool observe(const Command& c,const void* blob,size_t bytes,size_t stride,bool enabled){
        switch(c.op){
          case Command::CallList:case Command::BindDeferred:case Command::ClearColor:case Command::ClearDepthStencil:
          case Command::ClearTexture:case Command::CopyTextureToTexture:case Command::CopyBufferToTexture:case Command::SetRenderTargets:invalidate();return false;
          case Command::BindVertexAttribs:case Command::BindVertexStreams:break;
          default:return false;
        }
        auto& old=entries[c.op==Command::BindVertexStreams?1:0];
        if(!enabled||!blob||!c.n||c.n>32||!stride||bytes!=size_t(c.n)*stride||bytes>old.bytes.size()||c.a[5]||c.a[6]||c.a[7]){old.valid=false;return false;}
        if(old.valid&&old.n==c.n&&old.size==bytes&&experimental_bytes::native(old.immutable_bytes?old.immutable_bytes:old.bytes.data(),blob,bytes))return true;
        std::memcpy(old.bytes.data(),blob,bytes);old.identity=nullptr;old.immutable_bytes=nullptr;old.n=c.n;old.size=bytes;old.valid=true;
        old.stamp=clock==UINT64_MAX?0:++clock;
        return false;
    }
    // The caller authenticates a canonical process-owned row for this exact
    // layout kind/count. Generic setters still compare the complete old bytes.
    bool observe_immutable(const Command& c,const void* blob,size_t bytes,size_t stride,bool enabled,const void* identity){
        if((c.op!=Command::BindVertexAttribs&&c.op!=Command::BindVertexStreams)||!identity||!enabled||!blob||!c.n||c.n>32||!stride||bytes!=size_t(c.n)*stride||bytes>384||c.a[5]||c.a[6]||c.a[7])return observe(c,blob,bytes,stride,enabled);
        auto& old=entries[c.op==Command::BindVertexStreams?1:0];
        const bool same=old.valid&&old.n==c.n&&old.size==bytes&&
            (old.identity?old.identity==identity:experimental_bytes::native(old.bytes.data(),blob,bytes));
        old.identity=identity;old.immutable_bytes=static_cast<const uint8_t*>(blob);old.n=c.n;old.size=bytes;old.valid=true;
        if(!same)old.stamp=clock==UINT64_MAX?0:++clock;
        return same;
    }
};
// A packed producer may reuse only the exact current authoritative raw entry.
// Generic/HLE setters and every raw invalidation change or remove its revision.
// A revision never wraps; saturation disables the optional shortcut.
class PackedLayoutMemo {
    struct Entry {std::array<uint8_t,256> bytes{};uint64_t revision=0;uint32_t count=0;} entries[2];
public:
    bool matches(unsigned kind,uint32_t count,const void* packed,uint64_t revision)const {
        if(kind>=2||!revision||!packed||!count||count>32)return false;
        const auto& e=entries[kind];
        return e.revision==revision&&e.count==count&&experimental_bytes::native(e.bytes.data(),packed,size_t(count)*(kind?8:4));
    }
    void learn(unsigned kind,uint32_t count,const void* packed,uint64_t revision) {
        if(kind>=2||!revision||!packed||!count||count>32)return;
        auto& e=entries[kind];std::memcpy(e.bytes.data(),packed,size_t(count)*(kind?8:4));e.count=count;e.revision=revision;
    }
};
}
