#pragma once
#include <cstring>
#include <algorithm>
#include <vector>
#include <cstdint>
namespace catherine::community::regional {
#include "community_regional_index.inc"
inline const std::vector<uint8_t>& data() {
    static const auto bytes=[] {
        std::vector<uint8_t> result(decoded_bytes);
        if(ZSTD_decompress(result.data(),result.size(),compressed,sizeof(compressed))!=result.size())result.clear();
        return result;
    }();
    return bytes;
}
template<class T> T get(const uint8_t* p) {T result;std::memcpy(&result,p,sizeof result);return result;}
struct Lookup {
    unsigned kind,a,b,size;
    uint64_t hash;
    explicit Lookup(const uint8_t* p):kind(get<uint32_t>(p)),a(get<uint32_t>(p+4)),
        b(get<uint32_t>(p+8)),size(get<uint32_t>(p+12)),hash(get<uint64_t>(p+16)){}
};
template<class F> void each(F use) {
    const auto& bytes=data();
    if(bytes.size()!=size_t(alias_count)*56+size_t(move_count)*16)return;
    for(unsigned i=0;i<alias_count;++i) {
        const auto* p=bytes.data()+size_t(i)*56;
        const unsigned first=get<uint32_t>(p+48),count=get<uint32_t>(p+52);
        const Lookup source(p),target(p+24);
        if(source.kind==8) {
            if(first>move_count||count>move_count-first)continue;
            use(source,target,bytes.data()+size_t(alias_count)*56+size_t(first)*16,count);
        } else use(source,target,p+48,0);
    }
}
inline uint64_t control_hash(const uint8_t* text,unsigned size) {
    uint64_t hash=14695981039346656037ull;
    for(unsigned at=0;at+2<=size;) {
        const unsigned op=get<uint16_t>(text+at);
        if(op>=0xd800 && op<=0xdfff) {
            const unsigned n=2+2*((op>>8)&7);
            if(n>size-at)return 0;
            for(unsigned i=0;i<n;++i)hash=(hash^text[at+i])*1099511628211ull;
            at+=n;
        } else at+=2;
    }
    return hash;
}

inline bool move_program(std::vector<uint8_t>& program,const uint8_t* rectangles,unsigned count) {
    auto put=[](uint8_t* p,int value) {const uint16_t v=uint16_t(value);std::memcpy(p,&v,2);};
    for(size_t at=4;at+24<=program.size();) {
        auto* p=program.data()+at;
        const unsigned n=get<uint16_t>(p+12),flags=get<uint16_t>(p+14);
        if(at+24+6*n>program.size())return false;
        // Composite repairs copy pixels within their own atlas. They cannot
        // be moved safely without matching both source and destination.
        if(flags&(256u|1024u)) {if(count)return false;}
        const int x=get<uint16_t>(p),y=get<uint16_t>(p+2),w=get<uint16_t>(p+4),h=get<uint16_t>(p+6);
        const uint8_t* best=nullptr;unsigned area=~0u;
        for(unsigned i=0;i<count;++i) {
            const auto* r=rectangles+16*i;
            const int left=get<uint16_t>(r),top=get<uint16_t>(r+2),width=get<uint16_t>(r+4),height=get<uint16_t>(r+6);
            if(x<left||y<top||x+w>left+width||y+h>top+height||unsigned(width*height)>=area)continue;
            best=r;area=unsigned(width*height);
        }
        if(best) {
            const float sx=float(get<uint16_t>(best+12))/get<uint16_t>(best+4);
            const float sy=float(get<uint16_t>(best+14))/get<uint16_t>(best+6);
            put(p,int(get<uint16_t>(best+8)+(x-get<uint16_t>(best))*sx+.5f));
            put(p+2,int(get<uint16_t>(best+10)+(y-get<uint16_t>(best+2))*sy+.5f));
            put(p+4,(std::max)(1,int(w*sx+.5f)));put(p+6,(std::max)(1,int(h*sy+.5f)));
            put(p+8,(std::min)(16384,int(get<uint16_t>(p+8)*sx+.5f)));
            put(p+10,(std::min)(16384,int(get<uint16_t>(p+10)*sy+.5f)));
            for(unsigned j=0;j<n;++j) {
                auto* g=p+24+6*j;
                put(g+2,int(get<int16_t>(g+2)*sx));put(g+4,int(get<int16_t>(g+4)*sy));
            }
        }
        at+=24+6*n;
    }
    return true;
}
}
