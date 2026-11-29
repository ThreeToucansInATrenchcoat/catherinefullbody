#include "shadow_filter_spirv.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>

int main(int argc,char** argv) {
    using namespace nx::nvn;
    std::vector<uint32_t> output;
    unsigned count=9;
    assert(!filter_shadow_comparisons({},output,count) && count==0);
    assert(!filter_shadow_comparisons({0x07230203,0x10000,0,5,0,0},output,count));
    assert(argc==3);
    std::filesystem::create_directories(argv[2]);
    unsigned changed=0,total=0;
    for(const auto& file:std::filesystem::directory_iterator(argv[1])) {
        if(file.path().extension()!=".spv")continue;
        std::ifstream source(file.path(),std::ios::binary|std::ios::ate);
        const auto bytes=source.tellg();assert(bytes>0 && bytes%4==0);
        std::vector<uint32_t> words(size_t(bytes)/4);
        source.seekg(0);source.read(reinterpret_cast<char*>(words.data()),bytes);
        ++total;
        if(!filter_shadow_comparisons(words,output,count)) {assert(count==0);continue;}
        assert(count>0 && output.size()>words.size() && output[3]>words[3]);
        std::vector<uint32_t> again;unsigned repeated=0;
        assert(!filter_shadow_comparisons(output,again,repeated) && repeated==0);
        const auto destination=std::filesystem::path(argv[2])/file.path().filename();
        std::ofstream target(destination,std::ios::binary);
        target.write(reinterpret_cast<const char*>(output.data()),output.size()*4);
        ++changed;
    }
    std::cout<<"total="<<total<<" changed="<<changed<<'\n';
    assert(total && changed);
}
