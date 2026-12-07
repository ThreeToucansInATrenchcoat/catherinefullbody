#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>
#include "russian_archive_index.h"

namespace catherine::russian_language {
inline constexpr const char* archive_layout_entry="catherine/russian-archive-layout.bin";
inline bool parse_archive_layout(const void* input,size_t bytes,std::vector<CatherineOriginalArchive>& output) {
    output.clear();
    constexpr size_t count=sizeof(catherine_original_archives)/sizeof(catherine_original_archives[0]);
    if(!input||bytes!=16+count*24)return false;
    const auto* p=static_cast<const uint8_t*>(input);
    auto number=[&](size_t at,unsigned width){uint64_t value=0;for(unsigned i=0;i<width;++i)value|=uint64_t(p[at+i])<<(8*i);return value;};
    if(std::memcmp(p,"CTHRMAP1",8)||number(8,4)!=1||number(12,4)!=count)return false;
    std::vector<CatherineOriginalArchive> rows;
    for(size_t i=0;i<count;++i){
        const size_t at=16+i*24;
        CatherineOriginalArchive row{number(at,8),number(at+8,8),number(at+16,8)};
        const auto& original=catherine_original_archives[i];
        if(row.before!=original.before||row.size!=original.size||row.after<row.before||
           row.after>64ull*1024*1024*1024-row.size||
           (i&&row.after<rows.back().after+rows.back().size))return false;
        rows.push_back(row);
    }
    output=std::move(rows);return true;
}
}
