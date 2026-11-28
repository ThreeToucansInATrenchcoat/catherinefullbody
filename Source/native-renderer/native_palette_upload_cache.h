#pragma once
#include <array>
#include <cstdint>
#include <cstring>
namespace experimental_skin {
// Replay-owner only. Entries are discarded before the submission's upload
// allocations can be reused. Every hit checks all live palette bytes against
// immutable bytes in the retained upload, never just pointer identity.
template<class Upload> class PaletteUploadCache {
public:
    struct Entry {const uint8_t* source=nullptr;uint64_t size=0;Upload upload{};bool admitted=false;};
private:
    std::array<std::array<Entry,2>,64> entries{};
    std::array<unsigned,64> victims{};
    static size_t bucket(const uint8_t* source,uint64_t size){return ((reinterpret_cast<uintptr_t>(source)>>4)^(size>>6))&63;}
public:
    void reset(){for(auto& group:entries)for(auto& entry:group)entry.source=nullptr;}
    template<class Buffer>const Entry* find(const uint8_t* source,uint64_t size,Buffer buffer)const {
        if(!source||!size||!buffer)return nullptr;
        for(const auto& entry:entries[bucket(source,size)])
            if(entry.source==source&&entry.size==size&&entry.upload.buffer==buffer&&entry.upload.ptr&&!std::memcmp(entry.upload.ptr,source,size))return &entry;
        return nullptr;
    }
    void remember(const uint8_t* source,uint64_t size,Upload upload,bool admitted){
        if(!source||!size||!upload.buffer||!upload.ptr)return;
        const size_t at=bucket(source,size);auto& group=entries[at];
        for(auto& entry:group)if(entry.source==source&&entry.size==size){entry={source,size,upload,admitted};return;}
        group[victims[at]++&1]={source,size,upload,admitted};
    }
};
}
