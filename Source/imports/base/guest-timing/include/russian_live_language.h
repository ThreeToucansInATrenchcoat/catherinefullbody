#pragma once
#include "asset_pak.h"
#include "pc_localization.h"
#include "russian_pointer_index.h"
#include "russian_archive_layout.h"
#include <atomic>
#include <algorithm>
#include <mutex>
#include <vector>
#include <cstring>
#include <cstdio>

namespace catherine::russian_language {
inline bool available(){return asset_pak_russian_available() || asset_pak_contains("western/main.image")!=0;}
inline unsigned column(unsigned language){return language==8?5:language;}
inline bool asian(unsigned language){return language==6||language==7;}
struct Main {
    void* data=nullptr;size_t size=0;
    Main(){const char* path=asset_pak_contains("western/main.image")?"western/main.image":"main.image";if(!asset_pak_read_alloc(path,&data,&size)||size!=63758336){asset_pak_free(data);data=nullptr;size=0;}}
    ~Main(){asset_pak_free(data);}
};
inline Main& original(){static Main value;return value;}
struct RussianMain {void* data=nullptr;size_t size=0;RussianMain(){asset_pak_russian_main(&data,&size);}~RussianMain(){asset_pak_free(data);}};
inline RussianMain& translated_main(){static RussianMain value;return value;}
inline uint64_t russian_address(unsigned offset){if(asset_pak_russian_available()){const auto& main=translated_main();return main.data?uint64_t(uintptr_t(main.data))+offset:0;}return 0x7000000000ull+offset;}
inline std::atomic<uintptr_t>& original_address(){static std::atomic<uintptr_t> value{0};return value;}
// These raw phone captions are edited in place (and the send question moves
// eight bytes). They have no changed absolute pointer for the pointer index to
// restore. Font handles may also retain a private copy of their UTF-16 text.
inline uint64_t phone_raw_text(uint64_t raw,unsigned language){
    if(!raw || (language!=0 && language!=8) || !available())return 0;
    if(language==8 && !original_address().load())return 0;
    const auto& main=original();if(!main.data)return 0;
    constexpr uint64_t guest=0x7000000000ull;
    static const unsigned rows[][2]={
        {0x79db60,0x79db68},
        {0xacc46a,0xacc46a},{0xacc48a,0xacc48a},
        {0xad8cf0,0xad8cf0},{0xad8d10,0xad8d10},
        {0xae0f68,0xae0f68},{0xae0fe8,0xae0fe8}
    };
    const auto source=uint64_t(uintptr_t(main.data));
    auto equal=[](uint64_t a,uint64_t b){
        const auto* left=reinterpret_cast<const uint16_t*>(uintptr_t(a));
        const auto* right=reinterpret_cast<const uint16_t*>(uintptr_t(b));
        for(unsigned i=0;i<128;++i){if(left[i]!=right[i])return false;if(!left[i])return true;}
        return false;
    };
    for(const auto& row:rows){
        const uint64_t english=source+row[0],russian=russian_address(row[1]);
        if(!russian)continue;
        if(raw==guest+row[0] || raw==russian || raw==english || equal(raw,english) || equal(raw,russian))
            return language==8?russian:english;
    }
    return 0;
}
// Invoked only by guest rendering hooks, after the module is mapped. Change
// immutable caption-table pointers, preserving any slot the game has repurposed.
inline void update(unsigned language){
    if(!available())return;
    static std::mutex mutex;static int applied=-1;
    std::lock_guard lock(mutex);if(applied==int(language))return;
    if(asset_pak_russian_available() && language!=8 && applied==-1)return;
    uintptr_t source=original_address().load();
    if(language!=8 || asset_pak_russian_available()){source=uintptr_t(original().data);if(!source)return;original_address().store(source);}
    for(const auto& row:catherine_russian_pointers){
        auto* slot=reinterpret_cast<uint64_t*>(uintptr_t(0x7000000000ull+row.slot));
        const uint64_t current=*slot,english=source+row.original,russian=russian_address(row.russian);
        if(!russian)continue;
        if(current==0x7000000000ull+row.original||current==russian||(source&&current==english))
            *slot=language==8?russian:english;
    }
    applied=int(language);
}
struct ArchiveLayout {
    std::vector<CatherineOriginalArchive> rows;
    bool valid=true;
    ArchiveLayout(){
        if(!asset_pak_contains(archive_layout_entry)){
            rows.assign(std::begin(catherine_original_archives),std::end(catherine_original_archives));return;
        }
        void* data=nullptr;size_t size=0;
        valid=asset_pak_read_alloc(archive_layout_entry,&data,&size)&&parse_archive_layout(data,size,rows);
        asset_pak_free(data);
    }
};
inline bool read_original(uint64_t offset,unsigned stored,std::vector<uint8_t>& output){
    if(asset_pak_russian_available()){output.resize(stored);return asset_pak_read_romfs(output.data(),offset,stored)!=0;}
    static const ArchiveLayout layout;
    if(!layout.valid)return false;
    output.resize(stored);
    for(const auto& archive:layout.rows)if(offset>=archive.before&&stored<=archive.size&&offset-archive.before<=archive.size-stored)
        return asset_pak_read_romfs(output.data(),archive.after+offset-archive.before,stored)!=0;
    return asset_pak_read_romfs(output.data(),offset,stored)!=0;
}
// Preserve all native mip levels when the translation supplied a longer chain.
// Missing tiny levels use nearest compressed blocks from the previous level.
inline void complete_mips(std::vector<uint8_t>& data,unsigned width,unsigned height,unsigned supplied,unsigned levels){
    size_t at=0,last=0;unsigned last_w=width,last_h=height;
    for(unsigned level=0;level<levels;++level){
        const unsigned w=std::max(1u,width>>level),h=std::max(1u,height>>level);
        const unsigned bx=(w+3)/4,by=(h+3)/4;const size_t bytes=size_t(bx)*by*16;
        if(level>=supplied){
            data.resize(at+bytes);const unsigned source_bx=(last_w+3)/4,source_by=(last_h+3)/4;
            for(unsigned y=0;y<by;++y)for(unsigned x=0;x<bx;++x)
                std::memcpy(data.data()+at+(size_t(y)*bx+x)*16,data.data()+last+(size_t(std::min(y*2,source_by-1))*source_bx+std::min(x*2,source_bx-1))*16,16);
        }
        last=at;at+=bytes;last_w=w;last_h=h;
    }
}
}
