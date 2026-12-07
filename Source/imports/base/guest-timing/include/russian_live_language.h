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
inline bool available(){return asset_pak_contains("western/main.image")!=0;}
inline unsigned column(unsigned language){return language==8?5:language;}
inline bool asian(unsigned language){return language==6||language==7;}
struct Main {
    void* data=nullptr;size_t size=0;
    Main(){if(!asset_pak_read_alloc("western/main.image",&data,&size)||size!=63758336){asset_pak_free(data);data=nullptr;size=0;}}
    ~Main(){asset_pak_free(data);}
};
inline Main& original(){static Main value;return value;}
inline std::atomic<uintptr_t>& original_address(){static std::atomic<uintptr_t> value{0};return value;}
// Invoked only by guest rendering hooks, after the module is mapped. Change
// immutable caption-table pointers, preserving any slot the game has repurposed.
inline void update(unsigned language){
    if(!available())return;
    static std::mutex mutex;static int applied=-1;
    std::lock_guard lock(mutex);if(applied==int(language))return;
    uintptr_t source=original_address().load();
    if(language!=8){source=uintptr_t(original().data);if(!source)return;original_address().store(source);}
    for(const auto& row:catherine_russian_pointers){
        auto* slot=reinterpret_cast<uint64_t*>(uintptr_t(0x7000000000ull+row.slot));
        const uint64_t current=*slot,english=source+row.original,russian=0x7000000000ull+row.russian;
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
