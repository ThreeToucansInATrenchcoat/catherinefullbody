#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

extern "C" size_t ZSTD_decompress(void*,size_t,const void*,size_t);

namespace catherine::community::record_index {
#include "community_record_index.inc"

template<class T> static T word(const uint8_t* p) {
    T value;
    std::memcpy(&value,p,sizeof(value));
    return value;
}

// Version 2 stores a length and a translation for each shared position. A zero
// skips the position. Other records (e.g. vector labels) have ordinary headers.
// Restore the normal table so the same bounds and identity checks guard both
// formats. The shared map identifies the English source by position and hash.
inline bool expand(std::vector<uint8_t>& table) {
    constexpr size_t stride=24, count=map_bytes/stride;
    static_assert(map_bytes%stride==0);
    if(table.size()<16)return false;
    if(!std::memcmp(table.data(),"CATLOC01",8))return true;
    const auto* src=table.data();
    size_t pos=32+2*count;
    if(table.size()<pos || std::memcmp(src,"CATLOC02",8) ||
        word<uint64_t>(src+16)!=identity || word<uint32_t>(src+24)!=count)return false;
    const uint32_t records=word<uint32_t>(src+12);
    const size_t bytes=word<uint32_t>(src+28);
    if(!records||records>120000||bytes>128u<<20||bytes<16+36*size_t(records))return false;
    std::vector<uint8_t> keys(map_bytes);
    if(ZSTD_decompress(keys.data(),keys.size(),map_data,sizeof(map_data))!=keys.size())return false;
    std::vector<uint8_t> out(bytes,0);
    std::memcpy(out.data(),src,16);
    out[7]='1';
    size_t offset=16;
    uint32_t seen=0;
    for(size_t i=0;i<count;++i) {
        const uint32_t n=word<uint16_t>(src+32+i*2);
        if(!n)continue;
        const size_t padded=(n+3u)&~3u;
        if(++seen>records || n>32768 || n>table.size()-pos || 32+padded>out.size()-offset)return false;
        uint8_t* row=out.data()+offset;
        const auto* key=keys.data()+stride*i;
        std::memcpy(row,key,16);
        std::memcpy(row+16,&n,sizeof(n));
        std::memcpy(row+24,key+16,8);
        std::memcpy(row+32,src+pos,n);
        pos+=n;
        offset+=32+padded;
    }
    if(table.size()-pos!=out.size()-offset || (records-seen)*36u>out.size()-offset)return false;
    if(pos!=table.size())std::memcpy(out.data()+offset,src+pos,table.size()-pos);
    table.swap(out);
    return true;
}
} // namespace catherine::community::record_index
