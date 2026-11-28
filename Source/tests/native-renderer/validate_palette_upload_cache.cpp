#include "native_palette_upload_cache.h"
#include <vector>
#include <random>
#include <cstdio>
#include <cstdlib>
struct Upload {uint64_t buffer=0,offset=0;uint8_t* ptr=nullptr;};
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Palette upload check failed line %d: %s\n",__LINE__,#x);std::abort();}}while(0)
int main(){
    experimental_skin::PaletteUploadCache<Upload> cache;
    std::mt19937 rng(0x271155);
    std::array<std::vector<uint8_t>,48> sources;
    std::vector<std::vector<uint8_t>> uploads;uploads.reserve(200000);
    for(auto& source:sources){source.resize((1+rng()%103)*64);for(auto& b:source)b=uint8_t(rng());}
    uint64_t hits=0,changed=0,buffer=1;
    for(unsigned n=0;n<180000;++n){
        if(n%181==0){cache.reset();++buffer;uploads.clear();}
        const unsigned slot=n%3?rng()%4:rng()%sources.size();auto& source=sources[slot];
        if(n%13==0){source[rng()%source.size()]^=uint8_t(1+rng()%255);++changed;}
        const auto* found=cache.find(source.data(),source.size(),buffer);
        if(found){CHECK(found->admitted&&found->upload.buffer==buffer&&!std::memcmp(found->upload.ptr,source.data(),source.size()));++hits;}
        else{uploads.push_back(source);cache.remember(source.data(),source.size(),Upload{buffer,0,uploads.back().data()},true);CHECK(cache.find(source.data(),source.size(),buffer));}
        CHECK(!cache.find(source.data(),source.size(),buffer+1));
        if(n%43==0){const auto old=source[0];source[0]^=1;CHECK(!cache.find(source.data(),source.size(),buffer));source[0]=old;}
    }
    CHECK(hits>70000&&changed>10000);cache.reset();for(const auto& source:sources)CHECK(!cache.find(source.data(),source.size(),buffer));
    CHECK(!cache.find(nullptr,64,buffer));CHECK(!cache.find(sources[0].data(),0,buffer));CHECK(!cache.find(sources[0].data(),64,0));
    std::printf("Palette uploads: 180000 live-byte checks, %llu exact reused uploads, %llu live mutations; frame reset, ring changes, bounds and ABA reuse passed\n",(unsigned long long)hits,(unsigned long long)changed);
}
