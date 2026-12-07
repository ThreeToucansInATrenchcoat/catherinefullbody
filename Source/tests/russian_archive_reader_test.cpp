#include "russian_live_language.h"
#include <cassert>
#include <filesystem>
#include <fstream>
#include <cstdio>

extern "C" int catherine_text_language_index(void){return 0;}

int wmain(int argc,wchar_t** argv){
    assert(argc==3);
    assert(asset_pak_initialize_for_test(argv[1])==1);
    using namespace catherine::russian_language;
    const wchar_t* names[]={L"Base.cpk",L"Keyfree.cpk",L"Model.cpk",L"Patch.cpk",L"Puzzle.cpk"};
    for(size_t i=0;i<std::size(catherine_original_archives);++i){
        std::ifstream input(std::filesystem::path(argv[2])/L"romfs"/L"data"/names[i],std::ios::binary);
        assert(input);input.seekg(4096);std::vector<uint8_t> expected(128),actual;
        assert(input.read(reinterpret_cast<char*>(expected.data()),expected.size()));
        assert(read_original(catherine_original_archives[i].before+4096,128,actual));
        assert(actual==expected);
    }
    std::puts("All five original archive reads match the specified Western source.");
}
