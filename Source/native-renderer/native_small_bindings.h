#pragma once
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include "nvn.h"

namespace nx::nvn::small_bindings {
inline constexpr uint32_t magic=0x53424e31u,oracle_magic=0x53424e32u;
struct Item {uint64_t address,size;int32_t stage,slot;uint32_t mask,blob;};
static_assert(sizeof(Item)==32);
static_assert(offsetof(Cmd,blob)-offsetof(Cmd,a)>=3*sizeof(Item)+3);
inline int mode(){
    static const int value=[] {
        // Preserve the original per-command trace, including its visit limit.
        if(std::getenv("NX_TRACE_CMDS")||std::getenv("NX_TRACE_SKINLISTS")||std::getenv("NX_NVN_LISTS"))return 0;
        const auto* e=std::getenv("CATHERINE_NATIVE_SMALL_BINDINGS");
        const int n=e?std::atoi(e):0;return n==1||n==2?n:0;
    }();return value;
}
inline int record_mode(){static const int value=[] {const auto* e=std::getenv("CATHERINE_NATIVE_BINDING_RECORD");const int n=e?std::atoi(e):1;return n==1||n==2?n:0;}();return value;}
inline void record_count(int mode){if(mode==2){static thread_local uint64_t n=0;if(++n==1||n%100000==0)std::fprintf(stderr,"Native simple binding recording: %llu original bindings\n",(unsigned long long)n);}}
inline bool supported(Cmd::Op op){return op==Cmd::BindUniformBuffer||op==Cmd::BindTexture||op==Cmd::BindVertexBuffer;}
inline bool same(const Cmd& a,const Cmd& b){
    return a.op==b.op&&a.n==b.n&&a.mask==b.mask&&a.blob==b.blob&&
        !std::memcmp(a.a,b.a,sizeof a.a)&&!std::memcmp(a.f,b.f,sizeof a.f)&&!std::memcmp(a.i,b.i,sizeof a.i);
}
inline bool canonical(const Cmd& c){
    if(!supported(c.op))return false;
    uint64_t bits[2];std::memcpy(bits,c.f,sizeof bits);
    // These are precisely the fields omitted by Item. Inspect their integer
    // object representations, preserving nonzero NaNs and signed zero bits.
    return !(uint64_t(c.n)|c.a[2]|c.a[3]|c.a[4]|c.a[5]|c.a[6]|c.a[7]|c.a[8]|
        bits[0]|bits[1]|uint32_t(c.i[2])|uint32_t(c.i[3]));
}
inline uint8_t* payload(Cmd& c){return reinterpret_cast<uint8_t*>(&c)+offsetof(Cmd,a);}
inline const uint8_t* payload(const Cmd& c){return reinterpret_cast<const uint8_t*>(&c)+offsetof(Cmd,a);}
inline Cmd::Op op(const Cmd& c,unsigned i){return Cmd::Op(payload(c)[3*sizeof(Item)+i]);}
inline Item item(const Cmd& c,unsigned i){Item v;std::memcpy(&v,payload(c)+i*sizeof(Item),sizeof v);return v;}
inline void store_item(Cmd& packet,unsigned i,const Item& v,Cmd::Op op){
    std::memcpy(payload(packet)+i*sizeof(Item),&v,sizeof v);payload(packet)[3*sizeof(Item)+i]=uint8_t(op);
}
inline bool valid(const Cmd& c){
    if(c.op!=Cmd::BindSmallPacket||(c.mask!=magic&&c.mask!=oracle_magic)||c.n<2||c.n>3)return false;
    for(unsigned i=0;i<c.n;++i)if(!supported(op(c,i)))return false;
    return true;
}
inline Cmd expand(const Cmd& c,unsigned i){
    const auto v=item(c,i);Cmd out{op(c,i)};out.a[0]=v.address;out.a[1]=v.size;
    out.i[0]=v.stage;out.i[1]=v.slot;out.mask=v.mask;out.blob=v.blob;return out;
}
inline size_t logical_count(const std::vector<Cmd>& cmds){size_t n=0;for(const auto& c:cmds)n+=valid(c)?c.n:1;return n;}
// Called only after ordinary capture, blob publication, memo decisions and
// logical accounting. Adjacent immutable captured binds can cross a producer
// lease boundary: no lock, guest pointer or live owner is retained here.
inline bool append(std::vector<Cmd>& cmds,std::vector<Cmd>& reference,const Cmd& c,int m){
    if(!m||!canonical(c)||cmds.empty())return false;
    const Item right{c.a[0],c.a[1],c.i[0],c.i[1],c.mask,c.blob};const auto right_op=c.op;
    auto& last=cmds.back();
    if(last.op==Cmd::BindSmallPacket){
        if(last.n==3||last.mask!=(m==2?oracle_magic:magic)||!valid(last))return false;
        if(m==2){
            if(size_t(last.blob)+last.n!=reference.size())return false;
            reference.push_back(c);
        }
        store_item(last,last.n,right,right_op);++last.n;
    }else{
        if(!canonical(last)||(m==2&&reference.size()>UINT32_MAX-2))return false;
        const Item left{last.a[0],last.a[1],last.i[0],last.i[1],last.mask,last.blob};const auto left_op=last.op;
        uint32_t reference_index=0;
        if(m==2){reference_index=uint32_t(reference.size());reference.push_back(last);reference.push_back(c);}
        // Every byte read for n items is written below. Unused third-item
        // bytes have no semantic meaning until a subsequent append fills it.
        last.op=Cmd::BindSmallPacket;last.n=2;last.mask=m==2?oracle_magic:magic;last.blob=reference_index;
        store_item(last,0,left,left_op);store_item(last,1,right,right_op);
    }
    if(m==2){static thread_local uint64_t merged=0;if(++merged==1||merged%100000==0)std::fprintf(stderr,"Native binding packets recorded: %llu merges\n",(unsigned long long)merged);}
    return true;
}
}
