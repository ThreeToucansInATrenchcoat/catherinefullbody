#include "../imports/base/asset_pak.cpp"
#include "../imports/base/guest-timing/include/russian_live_language.h"
#include <cassert>
#include "../imports/base/guest-timing/include/pc_language_index.h"
#include "../imports/base/guest-timing/include/pc_language_texture_index.h"
#include "../imports/base/guest-timing/include/pc_language_raw_index.h"
static int selected=8;
extern "C" int catherine_text_language_index(void){return selected;}
int wmain(int argc,wchar_t** argv){
    assert(argc==2);assert(asset_pak_initialize_from(argv[1])==1);
    auto& r=optional_russian::reader();
    if(!r.ready){std::fprintf(stderr,"Russian overlay failed: %s\n",r.failure.c_str());return 1;}
    unsigned checks=0;std::vector<unsigned char> bytes;
    for(const auto& archive:r.archives){
        bytes.resize(2048);assert(asset_pak_read_romfs(bytes.data(),archive.at,bytes.size()));assert(bytes==archive.header);
        bytes.resize(4096);assert(asset_pak_read_romfs(bytes.data(),archive.at+4096,bytes.size()));std::vector<unsigned char> original(bytes.size());assert(asset_pak_read_romfs_base(original.data(),archive.original_at+4096,original.size()));assert(bytes==original);
        for(const auto& segment:archive.segments){
            const auto& spec=r.assets[segment.asset];bytes.resize(spec.size);
            assert(asset_pak_read_romfs(bytes.data(),archive.at+segment.at,bytes.size()));assert(libdeflate_crc32(0,bytes.data(),bytes.size())==spec.crc);++checks;
        }
    }
    unsigned indexed=0;
    auto verify_index=[&](const auto& specs){for(const auto& spec:specs)if(spec.layer){void* data=nullptr;size_t size=0;if(!asset_pak_russian_asset(spec.offset,&data,&size)){std::fprintf(stderr,"Missing indexed Russian resource at %llu\n",(unsigned long long)spec.offset);std::abort();}assert(size==spec.unpacked);asset_pak_free(data);++indexed;}};
    verify_index(catherine_language_assets);verify_index(catherine_language_texture_assets);verify_index(catherine_raw_assets);
    std::printf("Verified %u indexed Russian text/texture resources\n",indexed);
    assert(checks==350);assert(asset_pak_romfs_size()>asset_pak_peek_romfs_size());
    void* main=nullptr;size_t size=0;assert(asset_pak_read_alloc("main.image",&main,&size));assert(size==63758336);
    void* mapped=VirtualAlloc(reinterpret_cast<void*>(0x7000000000ull),size,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);assert(mapped==reinterpret_cast<void*>(0x7000000000ull));std::memcpy(mapped,main,size);
    auto code=libdeflate_crc32(0,mapped,0x5ca000);catherine::russian_language::update(8);
    const auto& translated=catherine::russian_language::translated_main();assert(translated.data);
    unsigned pointers=0;
    for(const auto& row:catherine_russian_pointers){uint64_t value;std::memcpy(&value,static_cast<unsigned char*>(mapped)+row.slot,8);assert(value==uint64_t(uintptr_t(translated.data))+row.russian);++pointers;}
    assert(libdeflate_crc32(0,mapped,0x5ca000)==code);
    selected=0;catherine::russian_language::update(0);assert(libdeflate_crc32(0,mapped,0x5ca000)==code);
    for(const auto& row:catherine_russian_pointers){uint64_t value;std::memcpy(&value,static_cast<unsigned char*>(mapped)+row.slot,8);assert(value==uint64_t(uintptr_t(catherine::russian_language::original().data))+row.original);}
    asset_pak_free(main);VirtualFree(mapped,0,MEM_RELEASE);
    std::printf("PASS region=%d resources=%u translated pointers=%u; original CPK data/code preserved; Russian/English data-view round trip\n",asset_pak_peek_profile(),checks,pointers);
}
