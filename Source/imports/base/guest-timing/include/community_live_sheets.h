#pragma once
#include "community_language.h"
#include <algorithm>
#include <cmath>
#include <iterator>

// Sprite IDs survive a language change, but some original atlases pack
// their rectangles in different places. Treat the initial UVs as immutable
// and translate just the renderer's draw copy to the new layout.
namespace catherine::live_sheets {
struct Rect {uint16_t x,y,w,h;};
struct Move {Rect slots[5];};
struct Layer {uint64_t quick,hash,offset;uint32_t stored,unpacked,start;};
struct Sheet {uint16_t width,height;uint32_t bytes;uint16_t first,count;Layer slots[5];};
#include "community_live_sheets.inc"

// High bits identify the original row, initial UVs and displayed UVs.
// Retain the ordinary controller identity in the low half for HD prompts.
constexpr uint32_t marker=0x80000000u;
static_assert(std::size(sheets)<512);
inline bool recognized(uint32_t id){return (id&marker)!=0;}
inline unsigned controller(uint32_t id){return recognized(id)?id&0xffffu:id;}
inline const Sheet& sheet(uint32_t id){return sheets[(id>>22)&511];}
inline unsigned original(uint32_t id){return (id>>19)&7;}
inline unsigned current(uint32_t id){return (id>>16)&7;}
inline uint32_t select(uint32_t id,unsigned slot,unsigned control){
    return (id&0xfff80000u)|(slot<<16)|control;
}
inline uint64_t digest(const uint8_t* p,size_t n,uint64_t value=14695981039346656037ull) {
    for(size_t i=0;i<n;++i)value=(value^p[i])*1099511628211ull;
    return value;
}
inline uint32_t identify(const uint8_t* p,size_t n,unsigned width,unsigned height,int preferred) {
    if(!p || n<256 || unsigned(preferred)>=5 || !community::live_sheets_available())return 0;
    uint64_t quick=0,hash=0;
    for(unsigned i=0;i<std::size(sheets);++i) {
        const auto& row=sheets[i];
        if(width!=row.width || height!=row.height || n!=row.bytes)continue;
        if(!quick) {
            quick=14695981039346656037ull;
            for(unsigned step:{1u,4u,9u,12u})quick=digest(p+n*step/16,16,quick);
        }
        for(unsigned j=0;j<5;++j) {
            const unsigned slot=(unsigned(preferred)+j)%5;
            if(row.slots[slot].quick!=quick)continue;
            if(!hash)hash=digest(p,n);
            if(row.slots[slot].hash==hash)
                return marker|(i<<22)|(slot<<19)|(slot<<16);
        }
    }
    return 0;
}
inline bool read(uint32_t id,unsigned slot,std::vector<uint8_t>& pixels) {
    const auto& row=sheet(id);
    if(slot>=5)return false;
    const auto& src=row.slots[slot];
    std::vector<uint8_t> file;
    if(!community::read_sheet_asset(src.offset,src.stored,src.unpacked,file) ||
       uint64_t(src.start)+row.bytes>file.size())return false;
    const auto* start=file.data()+src.start;
    if(digest(start,row.bytes)!=src.hash)return false;
    pixels.assign(start,start+row.bytes);
    return true;
}
inline bool remapped(uint32_t id) {
    return recognized(id) && original(id)!=current(id) && sheet(id).count;
}
inline int region(uint32_t id,float u0,float v0,float u1,float v1) {
    if(!remapped(id))return -1;
    const auto& row=sheet(id);
    const float x0=u0*row.width,y0=v0*row.height,x1=u1*row.width,y1=v1*row.height;
    for(unsigned i=row.first;i<unsigned(row.first)+row.count;++i) {
        const auto& r=moves[i].slots[original(id)];
        if(std::abs(x0-r.x)<1.6f && std::abs(x1-(r.x+r.w))<1.6f &&
           std::abs(y0-r.y)<1.6f && std::abs(y1-(r.y+r.h))<1.6f)return int(i);
    }
    return -1;
}
inline void correct(uint32_t id,int index,float& u,float& v) {
    if(index<0)return;
    const auto& row=sheet(id);
    const auto& from=moves[index].slots[original(id)];
    const auto& to=moves[index].slots[current(id)];
    u=(to.x+(u*row.width-from.x)*to.w/from.w)/row.width;
    v=(to.y+(v*row.height-from.y)*to.h/from.h)/row.height;
}
} // namespace catherine::live_sheets
