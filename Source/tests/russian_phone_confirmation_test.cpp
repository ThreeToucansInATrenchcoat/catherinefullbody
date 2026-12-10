#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cassert>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <vector>
#include <string>
#include "pc_live_language_assets.h"

static int language;
static bool russian_pack = true;
static std::vector<uint8_t> western;
extern "C" int catherine_text_language_index(){return language;}
extern "C" int asset_pak_contains(const char* name){return russian_pack && !strcmp(name,"western/main.image");}
extern "C" int asset_pak_read_alloc(const char* name,void** out,size_t* size){
    assert(!strcmp(name,"western/main.image"));*size=western.size();*out=malloc(*size);memcpy(*out,western.data(),*size);return 1;
}
extern "C" void asset_pak_free(void* p){free(p);}
extern "C" int asset_pak_read_romfs(void*,uint64_t,size_t){assert(!"Unexpected archive lookup");return 0;}
extern "C" unsigned catherine_pc_text_utf16(uint16_t*,unsigned,const char*){assert(!"Native phone text entered the added-settings catalog");return 0;}
static std::vector<uint8_t> read(const char* path){
    std::ifstream f(path,std::ios::binary|std::ios::ate);assert(f);std::vector<uint8_t> bytes(size_t(f.tellg()));f.seekg(0);assert(f.read((char*)bytes.data(),bytes.size()));return bytes;
}
static std::u16string text(uint64_t p){return {(const char16_t*)(uintptr_t)p};}
int main(int argc,char** argv){
    assert(argc==3);western=read(argv[1]);auto patched=read(argv[2]);assert(western.size()==63758336 && patched.size()==western.size());
    constexpr uint64_t guest=0x7000000000ull;
    auto* memory=VirtualAlloc((void*)(uintptr_t)guest,patched.size(),MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);assert(memory==(void*)(uintptr_t)guest);memcpy(memory,patched.data(),patched.size());
    const unsigned rows[][2]={{0x79db60,0x79db68},{0xacc46a,0xacc46a},{0xacc48a,0xacc48a},{0xad8cf0,0xad8cf0},{0xad8d10,0xad8d10},{0xae0f68,0xae0f68},{0xae0fe8,0xae0fe8},{0xac604c,0xac604c},{0xac608c,0xac608c},{0xac644c,0xac644c},{0xac648c,0xac648c},{0x791e18,0x791e18},{0x794a6e,0x794a6e},{0x79606c,0x79606c},{0x796bb4,0x796bb4}};
    unsigned checks=0;
    for(const auto& row:rows){
        const auto expected=text((uintptr_t)western.data()+row[0]);
        assert(expected==u"Yes" || expected==u"No" || expected==u"Send this message?" || expected==u"Rin, c\u2019mon!" || expected==u"Rin, wait!" || expected==u"Katherine, c'mon!" || expected==u"Katherine, wait!" || expected==u"Autoplay..." || expected==u"Autoplay" || expected==u"Autoplaying..." || expected==u"Autoplay ...");
        language=0;
        auto english=catherine_language_raw_text(guest+row[1]);assert(english && text(english)==expected);++checks;
        // The private raw builder copies captions when retaining font variants.
        auto copied_russian=text(guest+row[1]);
        assert(text(catherine_language_raw_text((uintptr_t)copied_russian.c_str()))==expected);++checks;
        auto copied_english=text(english);language=8;
        auto translated=catherine_language_raw_text((uintptr_t)copied_english.c_str());assert(translated);
        assert(text(translated)==copied_russian);++checks;
        assert(text(catherine_language_raw_text(guest+row[1]))==copied_russian);++checks;
        for(language=1;language<8;++language){assert(!catherine::russian_language::embedded_raw_text(guest+row[1],language));++checks;}
    }
    language=0;
    assert(!catherine_language_raw_text((uintptr_t)u"Unrelated phone text"));
    russian_pack=false;assert(!catherine_language_raw_text((uintptr_t)u"Yes"));
    assert(!catherine_language_raw_text(0));
    assert(VirtualFree(memory,0,MEM_RELEASE));
    printf("PASS: %u real-payload phone/escort/Autoplay cached-caption checks; English and Russian round trips, other languages unchanged.\n",checks);
}
