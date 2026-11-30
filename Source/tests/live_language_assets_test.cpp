// Full-corpus asset check; packed fixtures are generated privately from assets.pak.
#include <cstdio>
#include <fstream>
#include <string>
#include <vector>
#include <cassert>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#else
#include <sys/mman.h>
#endif
#include "pc_live_language_assets.h"

static int selected;
static std::string directory;
extern "C" int catherine_text_language_index(void){return selected;}
extern "C" int asset_pak_read_romfs(void* output,uint64_t offset,size_t size) {
    std::ifstream file(directory+"/"+std::to_string(offset)+".packed",std::ios::binary);
    return bool(file.read(static_cast<char*>(output),std::streamsize(size)));
}
extern "C" int asset_pak_read_alloc(const char*,void**,size_t*){assert(!"Asian resource read in Western/Japanese test");return 0;}
extern "C" void asset_pak_free(void*){assert(!"Asian resource free in Western/Japanese test");}
extern "C" unsigned catherine_pc_text_utf16(uint16_t*,unsigned,const char*){assert(!"Asian PC text conversion in Western/Japanese test");return 0;}
int main(int argc,char** argv) {
    assert(argc==2 || argc==3);directory=argv[1];using namespace catherine::live_language;
    unsigned checked=0;auto& cache=assets();
    for(unsigned row=0;row<std::size(catherine_language_texts);++row) {
        const auto& entry=catherine_language_texts[row];
        for(unsigned source=0;source<5;++source) {
            const auto* input=cache.read(entry.asset[source]);assert(input);
            const uint8_t* raw=input->data()+entry.offset[source];uint64_t bank=0;
            for(const auto& loc:catherine_language_locations)
                if(loc.row==row && loc.language==source){bank=uint64_t(uintptr_t(raw-loc.offset));break;}
            for(selected=0;selected<5;++selected) {
                const auto* target=cache.read(entry.asset[selected]);assert(target);
                const auto result=catherine_localized_message(uint64_t(uintptr_t(raw)),bank);
                if(std::memcmp(reinterpret_cast<const void*>(uintptr_t(result)),target->data()+entry.offset[selected],2*entry.words[selected])) {
                    std::fprintf(stderr,"Translation mismatch row=%u source=%u target=%d\n",row,source,selected);return 1;
                }
                ++checked;
            }
        }
    }
    selected=8;unsigned inu_checks=0;
    for(const auto& row:catherine_language_texts) {
        const auto* input=cache.read(row.asset[0]);assert(input);
        const auto* raw=reinterpret_cast<const uint16_t*>(input->data()+row.offset[0]);
        const auto expected=catherine::inu::transform(raw,row.words[0]);assert(!expected.empty());
        const auto translated=catherine_localized_message(uint64_t(uintptr_t(raw)),0);
        assert(!std::memcmp(reinterpret_cast<const void*>(uintptr_t(translated)),expected.data(),expected.size()*2));
        assert(catherine_localized_message(uint64_t(uintptr_t(raw)),0)==translated);++inu_checks;
    }
    std::printf("PASS %u Inu corpus messages and stable cached pointers\n",inu_checks);
    selected=0;
    for(const auto& spec:catherine_language_banks) {
        const auto* data=cache.read(spec.asset);assert(data);
        const auto* bank=data->data()+spec.offset+24;
        const auto retained=catherine_language_bank(uint64_t(uintptr_t(bank)));assert(retained);
        assert(!std::memcmp(reinterpret_cast<const void*>(uintptr_t(retained+24)),bank,word32(bank+8)));
    }
    for(selected=0;selected<5;++selected) {
        unsigned size=0;const auto* pixels=catherine_language_texture_data(1,&size);
        assert(pixels && size==1024*4096);
        assert(catherine_language_texture_match(pixels,size,1024,4096)==1);
    }
    Assets raw_cache(catherine_raw_assets,std::size(catherine_raw_assets));
    unsigned raw_checks=0;
    for(const auto& key:catherine_raw_keys) {
        const auto& row=catherine_raw_texts[key.row];
        for(unsigned from=0;from<5;++from) {
            const auto* source=raw_cache.read(from);assert(source);
            const auto* raw=source->data()+row.offset[from];
            if(hash(raw,2u*row.words[from])!=key.hash)continue;
            for(selected=0;selected<5;++selected) {
                const auto* target=raw_cache.read(selected);assert(target);
                const auto result=catherine_language_raw_text(uint64_t(uintptr_t(raw)));assert(result);
                assert(!std::memcmp(reinterpret_cast<const void*>(uintptr_t(result)),target->data()+row.offset[selected],2u*row.words[selected]));++raw_checks;
            }
        }
    }
    selected=8;
    for(const auto& row:catherine_raw_texts) {
        const auto* english=raw_cache.read(0);assert(english);
        const auto* raw=reinterpret_cast<const uint16_t*>(english->data()+row.offset[0]);
        const auto wanted=catherine::inu::transform(raw,row.words[0],false);
        const auto result=catherine_language_raw_text(uint64_t(uintptr_t(raw)));assert(result);
        assert(!std::memcmp(reinterpret_cast<const void*>(uintptr_t(result)),wanted.data(),wanted.size()*2));
    }
    assert(raw_checks>1900);
    std::printf("PASS %u native field UTF-16 translations\n",raw_checks);
    unsigned texture_checks=0;
    for(unsigned row=0;row<std::size(catherine_language_textures);++row) {
        const auto& spec=catherine_language_textures[row];auto& cache=texture_assets();
        for(unsigned source=0;source<5;++source) {
            const auto* data=cache.read(spec.asset[source]);assert(data);
            const auto* pixels=data->data()+spec.offset[source];
            const unsigned identity=catherine_language_texture_match(pixels,spec.size,spec.width,spec.height);
            if(!identity || identity==1)continue; // Piano has a PC-only Exit label; ambiguous identical source atlases are left native.
            for(selected=0;selected<5;++selected) {
                unsigned size=0;const auto* result=catherine_language_texture_data(identity,&size);
                const auto* target=cache.read(spec.asset[selected]);assert(target);
                if(!result || size!=spec.size || std::memcmp(result,target->data()+spec.offset[selected],size)) { std::fprintf(stderr,"Texture mismatch row=%u source=%u target=%d identity=%u\n",row,source,selected,identity);return 1; }
                ++texture_checks;
            }
        }
    }
    // Cold F/G/I boots can load a standalone prompt with only one mip.
    Assets overrides(catherine_title_prompt_overrides,std::size(catherine_title_prompt_overrides));
    for(unsigned source=0;source<std::size(catherine_title_prompt_overrides);++source) {
        const auto* data=overrides.read(source);assert(data && data->size()==128+131072);
        selected=0;
        const unsigned identity=catherine_language_texture_match(data->data()+128,131072,1024,128);
        assert(identity==catherine_title_prompt_bc2_identity);
        for(selected=0;selected<=8;++selected) {
            if(selected>=5 && selected!=8)continue;
            unsigned size=0;const auto* result=catherine_language_texture_data(identity,&size);
            const auto& spec=catherine_language_textures[catherine_title_prompt_row];
            const unsigned target=selected==8?0:unsigned(selected);
            const auto* wanted=texture_assets().read(spec.asset[target]);assert(wanted);
            assert(result && size==131072);
            // Independently decode both alpha formats at every texel.
            for(unsigned at=0;at<size;at+=16) {
                const auto* bc3=wanted->data()+spec.offset[target]+at;
                assert(!std::memcmp(result+at+8,bc3+8,8));
                unsigned alpha[8]={bc3[0],bc3[1]};
                if(alpha[0]>alpha[1])for(unsigned i=2;i<8;++i)alpha[i]=((8-i)*alpha[0]+(i-1)*alpha[1])/7;
                else {for(unsigned i=2;i<6;++i)alpha[i]=((6-i)*alpha[0]+(i-1)*alpha[1])/5;alpha[6]=0;alpha[7]=255;}
                uint64_t codes=0;for(unsigned i=0;i<6;++i)codes|=uint64_t(bc3[2+i])<<(8*i);
                for(unsigned i=0;i<16;++i) {
                    const int actual=((result[at+i/2]>>(4*(i%2)))&15)*17;
                    assert(std::abs(actual-int(alpha[(codes>>(3*i))&7]))<=8);
                }
            }
        }
    }
    std::puts("PASS standalone title prompts refresh to all Western languages and Inu");
    for(unsigned language=0;language<5;++language) {
        unsigned size=0;const auto* data=catherine_pause_model_data(language,&size);
        assert(data && size>16 && !std::memcmp(data,"GFS0",4));
    }
    unsigned embedded_checks=0;
    if(argc==3) {
        void* requested=reinterpret_cast<void*>(0x7000ad0000ull);
#ifdef _WIN32
        void* memory=VirtualAlloc(requested,0x30000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE);
#else
        void* memory=mmap(requested,0x30000,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);
#endif
        assert(memory==requested);std::ifstream main(argv[2],std::ios::binary);main.seekg(0xad0000);assert(main.read(static_cast<char*>(memory),0x30000));
        const uint32_t groups[2][6]={{0xad4744,0xad47e4,0xad4954,0xad48a4,0xad4a08,0xad46b8},{0xae8b1c,0xaea804,0xaee4d8,0xaec700,0xaf02ac,0xae7848}};
        for(const auto& group:groups)for(unsigned from=0;from<6;++from) {
            const uint64_t bank=0x7000000000ull+group[from];const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
            selected=0;assert(catherine_language_bank(bank)==bank-24);
            for(unsigned entry=0;entry<word32(source+4);++entry) {
                const unsigned at=word32(source+16+4*entry),pages=word16(source+at+36);
                for(unsigned page=0;page<pages;++page)for(selected=0;selected<6;++selected) {
                    const uint64_t target=0x7000000000ull+group[selected];const auto* output=reinterpret_cast<const uint8_t*>(uintptr_t(target));const unsigned to=word32(output+16+4*entry);
                    const uint64_t expected=target+word32(output+to+40+4*page);
                    assert(catherine_localized_message(bank+word32(source+at+40+4*page),bank)==expected);++embedded_checks;
                }
            }
        }
#ifdef _WIN32
        assert(VirtualFree(memory,0,MEM_RELEASE));
#else
        assert(!munmap(memory,0x30000));
#endif
    }
    selected=5;
    for(const auto& caption:catherine_japanese_raw_captions) {
        const auto result=catherine_language_raw_text(uint64_t(uintptr_t(caption.source)));
        assert(result==uint64_t(uintptr_t(caption.translated)));
    }
    const char16_t unknown[]=u"Confirm selection";
    const char16_t japanese[]=u"\u78ba\u5b9a";
    assert(!catherine_language_raw_text(uint64_t(uintptr_t(unknown))));
    assert(!catherine_language_raw_text(uint64_t(uintptr_t(japanese))));
    std::vector<uint8_t> invalid(16),output;
    std::memcpy(invalid.data(),"CRILAYLA",8);assert(!unpack(invalid,output,256));
    std::printf("PASS %u live text translations, %u texture translations, %u embedded menu translations, five pause models and piano atlases, malformed compressed input\n",checked,texture_checks,embedded_checks);
}
