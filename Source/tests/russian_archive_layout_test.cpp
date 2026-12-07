#include "russian_archive_layout.h"
#include <array>
#include <cassert>
#include <fstream>
#include <iterator>
#include <cstdio>

int main(int argc,char** argv){
    using namespace catherine::russian_language;
    constexpr size_t count=std::size(catherine_original_archives);
    std::array<uint8_t,16+24*count> data{};
    auto put=[&](size_t at,uint64_t n,unsigned width){for(unsigned i=0;i<width;++i)data[at+i]=uint8_t(n>>(8*i));};
    std::memcpy(data.data(),"CTHRMAP1",8);put(8,1,4);put(12,count,4);
    for(size_t i=0;i<count;++i){const auto& row=catherine_original_archives[i];put(16+24*i,row.before,8);put(24+24*i,row.size,8);put(32+24*i,row.after,8);}
    std::vector<CatherineOriginalArchive> result;
    assert(parse_archive_layout(data.data(),data.size(),result));
    for(size_t i=1;i<count;++i)put(32+24*i,catherine_original_archives[i].after+61584,8);
    assert(parse_archive_layout(data.data(),data.size(),result));
    assert(result[1].after==catherine_original_archives[1].after+61584);
    const auto good=data;
    assert(!parse_archive_layout(nullptr,data.size(),result));
    assert(!parse_archive_layout(data.data(),data.size()-1,result));
    data[0]^=1;assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(8,2,4);assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(12,count+1,4);assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(16,0,8);assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(24,UINT64_MAX,8);assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(32,UINT64_MAX,8);assert(!parse_archive_layout(data.data(),data.size(),result));data=good;
    put(32+24,512,8);assert(!parse_archive_layout(data.data(),data.size(),result));
    if(argc==2){
        std::ifstream file(argv[1],std::ios::binary);
        assert(file);
        std::vector<uint8_t> packet((std::istreambuf_iterator<char>(file)),{});
        assert(parse_archive_layout(packet.data(),packet.size(),result));
        for(const auto& row:result)std::printf("%llu %llu %llu\n",(unsigned long long)row.before,(unsigned long long)row.size,(unsigned long long)row.after);
    }
}
