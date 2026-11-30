#pragma once
#include "asset_pak.h"
#include "pc_localization.h"
#include "pc_localization_data.h"
#include "pc_language_index.h"
#include "pc_language_texture_index.h"
#include "pc_language_raw_index.h"
#include "asian_language_index.h"
#include "asian_embedded_text.h"
#include "../../third_party/miniz/miniz_tinfl.h"
#include "native_menu_exit_paint.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <mutex>
#include <vector>
#include <map>
#include <cstdio>
#include <cstdlib>
#include "inu_language.h"

namespace catherine::live_language {
inline uint32_t word32(const uint8_t* p) { uint32_t n;std::memcpy(&n,p,4);return n; }
inline uint16_t word16(const void* p) { uint16_t n;std::memcpy(&n,p,2);return n; }
inline uint64_t hash(const uint8_t* p,size_t n,uint64_t h=14695981039346656037ull) {
    for(size_t i=0;i<n;++i)h=(h^p[i])*1099511628211ull;
    return h;
}
inline bool unpack_cri(const std::vector<uint8_t>& input,std::vector<uint8_t>& output,size_t size) {
    if(input.size()<16 || std::memcmp(input.data(),"CRILAYLA",8)) {
        if(input.size()!=size)return false;
        output=input;return true;
    }
    const uint32_t packed=word32(input.data()+12);
    if(uint64_t(packed)+272>input.size() || uint64_t(word32(input.data()+8))+256!=size)return false;
    output.resize(size);std::memcpy(output.data(),input.data()+16+packed,256);
    int64_t position=int64_t(packed)+15,index=int64_t(size)-1;
    uint64_t bits=0;unsigned count=0;bool valid=true;
    auto read=[&](unsigned n) {
        while(count<n) {
            if(position<16){valid=false;return uint32_t(0);}
            bits=(bits<<8)|input[size_t(position--)];count+=8;
        }
        count-=n;const uint32_t value=uint32_t(bits>>count);bits&=(uint64_t(1)<<count)-1;return value;
    };
    while(index>=256 && valid) {
        if(!read(1)){const auto v=read(8);if(valid)output[size_t(index--)]=uint8_t(v);continue;}
        const uint32_t offset=read(13)+3;uint32_t length=3;
        bool more=true;
        for(unsigned n:{2u,3u,5u,8u}) {
            const auto v=read(n);length+=v;
            if(v<(1u<<n)-1){more=false;break;}
        }
        while(more && valid){const auto v=read(8);length+=v;more=v==255;if(length>size){valid=false;break;}}
        if(!valid || length>uint64_t(index-255) || uint64_t(index)+offset>=size)return false;
        while(length--){output[size_t(index)]=output[size_t(index)+offset];--index;}
    }
    return valid && index==255;
}
// Native ZZZ1 resources hold independently compressed, bounded zlib chunks.
inline bool unpack(const std::vector<uint8_t>& input,std::vector<uint8_t>& output,size_t size) {
    std::vector<uint8_t> decoded;const std::vector<uint8_t>* source=&input;
    if(input.size()>=16 && !std::memcmp(input.data(),"CRILAYLA",8)) {
        const uint64_t length=uint64_t(word32(input.data()+8))+256;
        if(length>(64u<<20) || !unpack_cri(input,decoded,size_t(length)))return false;
        source=&decoded;
    }
    const auto& bytes=*source;
    if(bytes.size()>=32 && !std::memcmp(bytes.data(),"ZZZ1",4)) {
        const unsigned chunk=word32(bytes.data()+8),length=word32(bytes.data()+12),count=word32(bytes.data()+16);
        const uint64_t base=32+16ull*count;
        if(length!=size || !chunk || chunk>(1u<<20) || count!=(size+chunk-1)/chunk || base>bytes.size())return false;
        output.resize(size);size_t written=0;
        for(unsigned i=0;i<count;++i) {
            const auto* entry=bytes.data()+32+16*i;const unsigned packed=word32(entry),offset=word32(entry+4);
            const size_t wanted=std::min<size_t>(chunk,size-written);
            if(base+offset+packed>bytes.size() || tinfl_decompress_mem_to_mem(output.data()+written,wanted,bytes.data()+base+offset,packed,TINFL_FLAG_PARSE_ZLIB_HEADER)!=wanted)return false;
            written+=wanted;
        }
        return written==size;
    }
    if(bytes.size()!=size)return false;output=bytes;return true;
}
struct Assets {
    std::mutex mutex;
    const CatherineLanguageAsset* specs;
    std::vector<std::vector<uint8_t>> bytes;
    std::vector<uint8_t> attempted;
    Assets(const CatherineLanguageAsset* input,size_t count):specs(input),bytes(count),attempted(count){}
    std::array<std::vector<uint8_t>,5> piano;
    const std::vector<uint8_t>* read(unsigned id) {
        if(id>=bytes.size())return nullptr;
        if(!attempted[id]) {
            attempted[id]=true;const auto& spec=specs[id];
            if(spec.stored>(64u<<20) || spec.unpacked>(64u<<20))return nullptr;
            std::vector<uint8_t> packed(spec.stored);
            if(!asset_pak_read_romfs(packed.data(),spec.offset,packed.size()) || !unpack(packed,bytes[id],spec.unpacked))bytes[id].clear();
        }
        return bytes[id].empty()?nullptr:&bytes[id];
    }
};
inline Assets& assets(){static Assets cache(catherine_language_assets,std::size(catherine_language_assets));return cache;}
inline Assets& texture_assets(){static Assets cache(catherine_language_texture_assets,std::size(catherine_language_texture_assets));return cache;}
// The original executable embeds the title descriptions and credit prompts
// separately from the CPK banks. Offsets refer to the canonical mapped image.
inline const uint32_t* embedded_banks(uint64_t bank) {
    static const uint32_t groups[2][6]={{0xad4744,0xad47e4,0xad4954,0xad48a4,0xad4a08,0xad46b8},{0xae8b1c,0xaea804,0xaee4d8,0xaec700,0xaf02ac,0xae7848}};
    for(const auto& group:groups)for(unsigned offset:group)if(bank==0x7000000000ull+offset)return group;
    return nullptr;
}
inline uint64_t embedded_message(uint64_t raw,uint64_t bank,const uint32_t* group) {
    const unsigned selected=unsigned(catherine_menu_language_index());if(selected>=6)return raw;
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
    const uint64_t target=0x7000000000ull+group[selected];const auto* output=reinterpret_cast<const uint8_t*>(uintptr_t(target));
    if(bank==target)return raw;
    const unsigned count=word32(source+4);if(count!=word32(output+4) || count>8192)return raw;
    for(unsigned entry=0;entry<count;++entry) {
        const unsigned from=word32(source+16+4*entry),to=word32(output+16+4*entry);
        if(word32(source+from) || word32(output+to) || std::memcmp(source+from+4,output+to+4,32))continue;
        const unsigned pages=word16(source+from+36);if(pages!=word16(output+to+36))continue;
        for(unsigned page=0;page<pages;++page)
            if(bank+word32(source+from+40+4*page)==raw)return target+word32(output+to+40+4*page);
    }
    return raw;
}
inline uint64_t translated(uint64_t raw,uint64_t bank) {
    if(!raw || word16(reinterpret_cast<const void*>(uintptr_t(raw)))!=0xd841)return raw;
    if(const auto* group=embedded_banks(bank))return embedded_message(raw,bank,group);
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(raw));
    unsigned words=0;bool complete=false;
    while(words<8192) {
        const auto code=word16(source+2*words++);
        if(code==0xd821){complete=true;break;}
        if(code>=0xd800 && code<=0xdfff)words+=(code>>8)&7;
    }
    if(!complete || words>8192)return raw;
    const uint64_t h=hash(source,size_t(words)*2);
    unsigned row=UINT32_MAX,language=0;
    auto first=std::begin(catherine_language_keys),last=std::end(catherine_language_keys);
    auto found=std::lower_bound(first,last,h,[](const auto& r,uint64_t key){return r.hash<key;});
    for(;found!=last && found->hash==h;++found)if(found->words==words){row=found->row;language=found->language;break;}
    // Repeated words can have context-dependent translations. Resolve those
    // against their complete immutable native BMD bank, rather than guessing.
    if(row==UINT32_MAX && bank && raw>=bank && raw-bank<(64u<<20)) {
        const auto* base=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
        const unsigned size=word32(base+8),table=word32(base),count=word32(base+4);
        if(table==16 && count && count<=8192 && size<=(64u<<20) && size>=16+4*count && raw-bank<size) {
            const uint64_t b=hash(base,size);
            auto begin=std::begin(catherine_language_locations),end=std::end(catherine_language_locations);
            auto loc=std::lower_bound(begin,end,b,[](const auto& r,uint64_t key){return r.bank<key;});
            for(;loc!=end && loc->bank==b;++loc)
                if(loc->offset==raw-bank && loc->hash==h && loc->words==words){row=loc->row;language=loc->language;break;}
        }
    }
    const unsigned selected=unsigned(catherine_menu_language_index());
    if(row==UINT32_MAX || row>=std::size(catherine_language_texts) || selected>=5 || selected==language)return raw;
    const auto& entry=catherine_language_texts[row];auto& cache=assets();std::lock_guard lock(cache.mutex);
    const auto* data=cache.read(entry.asset[selected]);
    const uint64_t end=uint64_t(entry.offset[selected])+2ull*entry.words[selected];
    if(!data || end>data->size())return raw;
    return uint64_t(uintptr_t(data->data()+entry.offset[selected]));
}
} // namespace catherine::live_language
#include "asian_live_language.h"

extern "C" uint64_t catherine_language_bank(uint64_t address) {
    if(catherine_menu_language_index()>=6)return catherine::asian_language::bank(address);
    using namespace catherine::live_language;
    if(!address || catherine_menu_language_index()>=5)return 0;
    if(embedded_banks(address))return address-24;
    const auto* bank=reinterpret_cast<const uint8_t*>(uintptr_t(address));
    const auto size=word32(bank+8),table=word32(bank),count=word32(bank+4);
    if(table!=16 || !count || count>8192 || size>(64u<<20) || size<16+4*count)return 0;
    const auto h=hash(bank,size);
    auto begin=std::begin(catherine_language_banks),end=std::end(catherine_language_banks);
    auto found=std::lower_bound(begin,end,h,[](const auto& r,uint64_t key){return r.hash<key;});
    if(found==end || found->hash!=h)return 0;
    auto& cache=assets();std::lock_guard lock(cache.mutex);const auto* data=cache.read(found->asset);
    if(!data || uint64_t(found->offset)+24+size>data->size())return 0;
    return uint64_t(uintptr_t(data->data()+found->offset));
}
namespace catherine::inu {
inline uint64_t retain(std::u16string text,uint64_t fallback) {
    if(text.empty())return fallback;
    static std::mutex mutex;static std::map<std::u16string,std::u16string> cache;
    std::lock_guard lock(mutex);auto [entry,inserted]=cache.try_emplace(text,text);
    return uint64_t(uintptr_t(entry->second.data()));
}
inline uint64_t message(uint64_t source,uint64_t bank) {
    using namespace catherine::live_language;
    const uint64_t english=translated(source,bank);
    // Embedded piano descriptions and the generic Config/save/confirmation
    // bank are navigation. Keep them readable in English, like menu artwork.
    if(embedded_banks(bank))return english;
    if(bank) {
        const auto* bytes=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
        const unsigned size=word32(bytes+8),first=word32(bytes+16);
        if(word32(bytes)==16 && size>=56 && first<=size-40 &&
           !std::memcmp(bytes+first+4,"MSG_2P_error_Babel",18))return english;
    }
    auto text=transform(reinterpret_cast<const uint16_t*>(uintptr_t(english)),8192);
    if(!text.empty() && std::getenv("CATHERINE_INU_TRACE")) {
        static unsigned traces=0;if(traces++<200) {
            std::string printable;for(auto c:text)if(c<128)printable+=c?char(c):' ';
            std::fprintf(stderr,"Inu message: %s\n",printable.c_str());
        }
    }
    return retain(std::move(text),english);
}
}
extern "C" uint64_t catherine_localized_message(uint64_t source,uint64_t bank) {
    if(catherine_text_language_index()==8)return catherine::inu::message(source,bank);
    if(catherine_menu_language_index()>=6)return catherine::asian_language::message(source,bank);
    if(catherine_menu_language_index()==5) {
        const auto* group=catherine::live_language::embedded_banks(bank);
        return group?catherine::live_language::embedded_message(source,bank,group):source;
    }
    return catherine::live_language::translated(source,bank);
}
extern "C" uint64_t catherine_language_raw_text(uint64_t raw) {
    if(catherine_menu_language_index()>=6)return catherine::asian_language::raw_text(raw);
    using namespace catherine::live_language;
    if(!raw)return 0;
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(raw));unsigned words=0;
    if(catherine_menu_language_index()==5) {
        // These native footer/option literals use the canonical module's English
        // table. Translate only complete, catalogued captions for this profile.
        for(const auto& caption:catherine_japanese_raw_captions) {
            unsigned i=0;
            while(caption.source[i] && word16(source+2*i)==caption.source[i])++i;
            if(!caption.source[i] && !word16(source+2*i))
                return uint64_t(uintptr_t(caption.translated));
        }
        return 0;
    }
    while(words<4096 && word16(source+2*words))++words;
    if(words==4096)return 0;++words;
    const auto h=hash(source,2u*words);
    auto first=std::begin(catherine_raw_keys),last=std::end(catherine_raw_keys);
    auto key=std::lower_bound(first,last,h,[](const auto& entry,uint64_t value){return entry.hash<value;});
    if(key==last || key->hash!=h || key->words!=words)return 0;
    const unsigned language=unsigned(catherine_menu_language_index());if(language>=5)return 0;
    static Assets cache(catherine_raw_assets,std::size(catherine_raw_assets));std::lock_guard lock(cache.mutex);
    const auto& row=catherine_raw_texts[key->row];const auto* data=cache.read(language);
    if(!data || uint64_t(row.offset[language])+2ull*row.words[language]>data->size())return 0;
    const auto* result=data->data()+row.offset[language];
    if(catherine_text_language_index()==8)return catherine::inu::retain(catherine::inu::transform(reinterpret_cast<const uint16_t*>(result),row.words[language],false),raw);
    return uint64_t(uintptr_t(result));
}

extern "C" unsigned catherine_language_texture_match(const uint8_t* pixels,unsigned size,unsigned width,unsigned height) {
    if(catherine_menu_language_index()>=6)return pixels?catherine::asian_language::texture_match(pixels,size,width,height):0;
    if(!pixels)return 0;
    using namespace catherine::live_language;
    if(width==1024 && height==4096 && size==1024*4096) {
        const auto h=hash(pixels+756*1024,size-756*1024,hash(pixels,452*1024));
        if(std::find(std::begin(catherine_piano_hashes),std::end(catherine_piano_hashes),h)!=std::end(catherine_piano_hashes))return 1;
    }
    // Standalone F/G/I title overrides are BC2; scene model prompts are BC3.
    if(width==1024 && height==128 && size==131072) {
        const auto h=hash(pixels,size);
        if(std::find(std::begin(catherine_title_prompt_bc2_hashes),std::end(catherine_title_prompt_bc2_hashes),h)!=std::end(catherine_title_prompt_bc2_hashes))
            return catherine_title_prompt_bc2_identity;
    }
    bool dimensions=false;
    for(const auto& spec:catherine_language_textures)if((spec.size==size || spec.base_size==size) && spec.width==width && spec.height==height){dimensions=true;break;}
    if(!dimensions)return 0;
    const auto h=hash(pixels,size);auto begin=std::begin(catherine_language_texture_keys),end=std::end(catherine_language_texture_keys);
    const auto found=std::lower_bound(begin,end,h,[](const auto& key,uint64_t value){return key.hash<value;});
    if(found==end || found->hash!=h)return 0;
    const auto& spec=catherine_language_textures[found->row];
    return (spec.size==size || spec.base_size==size) && spec.width==width && spec.height==height?found->row+2:0;
}
extern "C" const uint8_t* catherine_language_texture_data(unsigned identity,unsigned* size) {
    if(catherine_menu_language_index()>=6)return catherine::asian_language::texture_data(identity,size);
    using namespace catherine::live_language;
    const unsigned language=unsigned(catherine_menu_language_index());
    if(language>=5 || !size)return nullptr;
    if(identity==catherine_title_prompt_bc2_identity) {
        static std::mutex mutex;static std::array<std::vector<uint8_t>,5> cache;
        std::lock_guard lock(mutex);auto& result=cache[language];
        if(result.empty()) {
            unsigned count=0;const auto* source=catherine_language_texture_data(catherine_title_prompt_row+2,&count);
            if(!source || count<131072)return nullptr;
            result.assign(source,source+131072);
            // BC2/BC3 share color blocks. Expand each BC3 alpha index into
            // BC2's explicit four-bit alpha, preserving transparent pixels.
            for(unsigned at=0;at<result.size();at+=16) {
                const auto* block=source+at;unsigned alpha[8]={block[0],block[1]};
                if(alpha[0]>alpha[1])for(unsigned i=1;i<=6;++i)alpha[i+1]=((7-i)*alpha[0]+i*alpha[1])/7;
                else {for(unsigned i=1;i<=4;++i)alpha[i+1]=((5-i)*alpha[0]+i*alpha[1])/5;alpha[6]=0;alpha[7]=255;}
                uint64_t codes=0,explicit_alpha=0;
                for(unsigned i=0;i<6;++i)codes|=uint64_t(block[2+i])<<(8*i);
                for(unsigned i=0;i<16;++i)explicit_alpha|=uint64_t((alpha[(codes>>(3*i))&7]+8)/17)<<(4*i);
                for(unsigned i=0;i<8;++i)result[at+i]=uint8_t(explicit_alpha>>(8*i));
            }
        }
        *size=unsigned(result.size());return result.data();
    }
    if(identity>=2) {
        const unsigned row=identity-2;if(row>=std::size(catherine_language_textures))return nullptr;
        const auto& spec=catherine_language_textures[row];auto& cache=texture_assets();std::lock_guard lock(cache.mutex);
        const auto* data=cache.read(spec.asset[language]);
        if(!data || uint64_t(spec.offset[language])+spec.size>data->size())return nullptr;
        *size=spec.size;return data->data()+spec.offset[language];
    }
    if(identity!=1)return nullptr;
    auto& cache=assets();std::lock_guard lock(cache.mutex);auto& result=cache.piano[language];
    if(result.empty()) {
        const auto* source=cache.read(catherine_piano_assets[language]);
        const size_t offset=catherine_piano_offsets[language];
        if(!source || offset+128+1024*4096>source->size())return nullptr;
        result.assign(source->begin()+offset+128,source->begin()+offset+128+1024*4096);
        std::memcpy(result.data()+452*1024,result.data()+604*1024,152*1024);
        catherine_paint_exit_game(result.data()+604*1024,language);
    }
    *size=unsigned(result.size());return result.data();
}

extern "C" const uint8_t* catherine_pause_model_data(unsigned language,unsigned* size) {
    if(language==8)language=0;
    if(language>=6)return catherine::asian_language::pause_model(language,size);
    using namespace catherine::live_language;
    if(language>=5 || !size)return nullptr;
    auto& cache=texture_assets();std::lock_guard lock(cache.mutex);const auto* data=cache.read(catherine_pause_model_assets[language]);
    if(!data || data->size()<16 || std::memcmp(data->data(),"GFS0",4))return nullptr;
    *size=unsigned(data->size());return data->data();
}
