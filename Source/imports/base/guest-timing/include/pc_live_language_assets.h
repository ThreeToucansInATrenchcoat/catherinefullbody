#pragma once
#include "asset_pak.h"
#include "russian_live_language.h"
#include "pc_localization.h"
#include "community_language.h"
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
#include <map>
#include <vector>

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
// Western revisions keep the same CPK block boundaries. Two French strings
// mention a wireless controller in one revision, and the last embedded story
// bank is 64 bytes earlier in all five languages. Accept only known layouts.
// Offset corrections apply to our read-only mirrors, never the game's files.
namespace revision {
constexpr uint64_t french_bank=0xe1a6e888ce001c12ull;
constexpr uint64_t french_wireless=0x4f652300facbd7d1ull;
constexpr uint64_t french_asset=169181696ull;
inline uint64_t bank_key(uint64_t id) { return id==french_wireless?french_bank:id; }
inline uint64_t page_key(uint64_t id) {
    if(id==0xf5439ec0c9df642aull)return 0xd2c698f65c43ddbeull;
    if(id==0xe6fb90529f99d03full)return 0x74963b15b0211aa3ull;
    return id;
}
inline uint32_t french_offset(uint32_t at) {
    return at + (at>=28824?40:at>=28584?20:0);
}
inline bool read(const CatherineLanguageAsset& spec,const std::vector<uint8_t>& packed,std::vector<uint8_t>& out) {
    if(packed.size()<16 || std::memcmp(packed.data(),"CRILAYLA",8))
        return unpack(packed,out,spec.unpacked);
    const uint64_t size=uint64_t(word32(packed.data()+8))+256;
    if(spec.offset==french_asset && spec.unpacked==48653 && size==48693)
        return unpack(packed,out,size_t(size)) && hash(out.data(),out.size())==0x8d027d5001fd371bull;
    if(size+64==spec.unpacked) {
        struct Layout { uint64_t offset,digest; unsigned last; };
        static constexpr Layout stories[]={
            {169265664,0x63799410c76814b8ull,42832},
            {169277952,0xc7ed58ef90b4150eull,43344},
            {169290240,0xca2872684dc616afull,43024},
            {169302528,0x82397b9e7468c395ull,43216},
            {169314816,0xff7a714b61e8e7e5ull,43216}
        };
        for(const auto& layout:stories)if(spec.offset==layout.offset) {
            if(!unpack(packed,out,size_t(size)) || out.size()<layout.last ||
               hash(out.data(),out.size())!=layout.digest)return false;
            // Include the 24-byte BMD header before the mirrored bank.
            out.insert(out.begin()+layout.last-64-24,64,0);
            return true;
        }
    }
    return unpack(packed,out,spec.unpacked);
}
}
struct Assets {
    std::mutex mutex;
    const CatherineLanguageAsset* specs;
    std::vector<std::vector<uint8_t>> bytes;
    std::vector<uint8_t> attempted;
    Assets(const CatherineLanguageAsset* input,size_t count):specs(input),bytes(count),attempted(count){}
    std::array<std::vector<uint8_t>,6> piano;
    const std::vector<uint8_t>* read(unsigned id) {
        if(id>=bytes.size())return nullptr;
        if(!attempted[id]) {
            attempted[id]=true;const auto& spec=specs[id];
            if(spec.layer && asset_pak_russian_available()){
                void* output=nullptr;size_t size=0;
                if(asset_pak_russian_asset(spec.offset,&output,&size)&&size==spec.unpacked)bytes[id].assign(static_cast<uint8_t*>(output),static_cast<uint8_t*>(output)+size);
                asset_pak_free(output);return bytes[id].empty()?nullptr:&bytes[id];
            }
            if(spec.stored>(64u<<20) || spec.unpacked>(64u<<20))return nullptr;
            std::vector<uint8_t> packed(spec.stored);
            const bool ok=catherine::russian_language::available()&&!spec.layer
                ? catherine::russian_language::read_original(spec.offset,spec.stored,packed)
                : asset_pak_read_romfs(packed.data(),spec.offset,packed.size());
            if(!ok || !(specs==catherine_language_assets ? revision::read(spec,packed,bytes[id])
                                                        : unpack(packed,bytes[id],spec.unpacked)))bytes[id].clear();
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
    for(const auto& group:groups)for(unsigned offset:group)if(bank==0x7000000000ull+offset || (catherine::russian_language::original_address().load()&&bank==catherine::russian_language::original_address().load()+offset) || (asset_pak_russian_available()&&catherine_text_language_index()==8&&bank==catherine::russian_language::russian_address(offset)))return group;
    return nullptr;
}
inline uint64_t embedded_message(uint64_t raw,uint64_t bank,const uint32_t* group,uint64_t* output_bank=nullptr) {
    const unsigned requested=unsigned(catherine_text_language_index()),selected=(requested==8 || catherine::community::selected()>=0)?0:requested;if(selected>=6)return raw;
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
    const uint64_t target=asset_pak_russian_available()&&requested==8?catherine::russian_language::russian_address(group[selected]):(catherine::russian_language::available()&&requested==0&&catherine::russian_language::original_address().load()?catherine::russian_language::original_address().load():0x7000000000ull)+group[selected];const auto* output=reinterpret_cast<const uint8_t*>(uintptr_t(target));
    if(bank==target)return raw;
    const unsigned count=word32(source+4);if(count!=word32(output+4) || count>8192)return raw;
    for(unsigned entry=0;entry<count;++entry) {
        const unsigned from=word32(source+16+4*entry),to=word32(output+16+4*entry);
        if(word32(source+from) || word32(output+to) || std::memcmp(source+from+4,output+to+4,32))continue;
        const unsigned pages=word16(source+from+36);if(pages!=word16(output+to+36))continue;
        for(unsigned page=0;page<pages;++page)
            if(bank+word32(source+from+40+4*page)==raw){
                if(output_bank)*output_bank=target;
                return target+word32(output+to+40+4*page);
            }
    }
    return raw;
}
inline uint64_t translated(uint64_t raw,uint64_t bank,uint64_t* output_bank=nullptr) {
    if(!raw || word16(reinterpret_cast<const void*>(uintptr_t(raw)))!=0xd841)return raw;
    if(const auto* group=embedded_banks(bank))return embedded_message(raw,bank,group,output_bank);
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(raw));
    unsigned words=0;bool complete=false;
    while(words<8192) {
        const auto code=word16(source+2*words++);
        if(code==0xd821){complete=true;break;}
        if(code>=0xd800 && code<=0xdfff)words+=(code>>8)&7;
    }
    if(!complete || words>8192)return raw;
    const uint64_t original_hash=hash(source,size_t(words)*2);
    const uint64_t h=revision::page_key(original_hash);
    if(h!=original_hash && (words==61 || words==107))words-=9;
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
            const uint64_t original_bank=hash(base,size);
            const uint64_t b=revision::bank_key(original_bank);
            auto begin=std::begin(catherine_language_locations),end=std::end(catherine_language_locations);
            auto loc=std::lower_bound(begin,end,b,[](const auto& r,uint64_t key){return r.bank<key;});
            for(;loc!=end && loc->bank==b;++loc) {
                const auto offset=b==original_bank?loc->offset:revision::french_offset(loc->offset+24)-24;
                if(offset==raw-bank && loc->hash==h && loc->words==words){row=loc->row;language=loc->language;break;}
            }
        }
    }
    const unsigned selected=catherine::russian_language::column(unsigned(catherine_text_language_index()));
    if(row==UINT32_MAX || row>=std::size(catherine_language_texts) || selected>=6 || selected==language)return raw;
    const auto& entry=catherine_language_texts[row];auto& cache=assets();std::lock_guard lock(cache.mutex);
    const auto* data=cache.read(entry.asset[selected]);
    if(!data)return raw;
    uint32_t at=entry.offset[selected],length=entry.words[selected];
    if(data->size()==48693 && catherine_language_assets[entry.asset[selected]].offset==revision::french_asset) {
        if(at==28436 || at==28584)length+=9;
        at=revision::french_offset(at);
    }
    const uint64_t end=uint64_t(at)+2ull*length;
    if(!length || end>data->size() || word16(data->data()+end-2)!=0xd821)return raw;
    // A page retained from e.g. the French config menu must first resolve
    // to its English bank and offset, the keys used by the optional packs.
    if(output_bank) {
        for(const auto& candidate:catherine_language_banks) {
            if(candidate.asset!=entry.asset[selected])continue;
            const uint64_t start=uint64_t(candidate.offset)+24;
            if(start>at || start+16>data->size())continue;
            const auto* base=data->data()+start;
            const uint64_t limit=start+word32(base+8);
            if(word32(base)!=16 || limit>data->size() || end>limit)continue;
            *output_bank=uint64_t(uintptr_t(base));break;
        }
    }
    return uint64_t(uintptr_t(data->data()+at));
}
} // namespace catherine::live_language
bool catherine::community::read_sheet_asset(uint64_t offset,unsigned stored,unsigned unpacked,std::vector<uint8_t>& output) {
    // Only descriptors from the compiled Western sheet table reach this path.
    if(!stored || !unpacked || stored>(64u<<20) || unpacked>(64u<<20))return false;
    std::vector<uint8_t> bytes(stored);
    if(!asset_pak_read_romfs(bytes.data(),offset,bytes.size()))return false;
    return catherine::live_language::unpack(bytes,output,unpacked);
}
#include "asian_live_language.h"

namespace catherine::live_language {
inline Assets& raw_databases() {
    static Assets cache(catherine_raw_assets,std::size(catherine_raw_assets));
    return cache;
}

// EX2B uses self-relative string offsets. Resolve by cell, since two questions
// can have identical English choices with different translations.
inline const uint8_t* confessional_cell(const std::vector<uint8_t>& pac, unsigned cell) {
    constexpr char name[]="MF/dbMfZangeQA.ex2b";
    const auto entry=std::search(pac.begin(),pac.end(),name,name+sizeof(name));
    const size_t available=size_t(pac.end()-entry);
    if(available<256+80)return nullptr;
    const auto* table=&*entry+256;
    if(std::memcmp(table,"EX2B",4) || word32(table+24)!=44 ||
       word32(table+32)!=15 || word32(table+36)!=14 || cell>=word32(table+72))return nullptr;
    const size_t size=word32(table+4);
    const uint64_t pos=64ull+word32(table+64)+20+4ull*cell;
    if(size>available-256 || pos+4>size)return nullptr;
    const uint64_t offset=pos+word32(table+pos);
    if((offset&1) || offset<pos+4 || offset+2>size || !word16(table+offset))return nullptr;
    for(size_t end=offset+2;end+2<=size;end+=2)
        if(!word16(table+end))return table+offset;
    return nullptr;
}
}

// A settings change leaves the original database in the running scene.
// Only redirect display strings. The guest still owns the question and vote.
extern "C" uint64_t catherine_confessional_text(uint64_t original, uint32_t cell) {
    using namespace catherine;
    const unsigned language=unsigned(catherine_text_language_index());
    if(community::selected()>=0)return community::confessional_text(original,cell);
    if(language==5 || cell<6 || cell>=294)return original;
    const bool asian=russian_language::asian(language);
    auto& cache=asian?asian_language::raw_texts():live_language::raw_databases();
    // Community packs translate English at the normal text renderer, including
    // the shortened results header. Always supply that source after a switch.
    const unsigned id=asian?asian_language::selected():
        (community::selected()>=0?0u:russian_language::column(language));
    std::lock_guard lock(cache.mutex);
    if(const auto* database=cache.read(id))
        if(const auto* text=live_language::confessional_cell(*database,cell))
            return uint64_t(uintptr_t(text));
    return original;
}

// A dev jump can start an FMV before any ordinary text is drawn. Prepare the
// embedded subtitle pointers here too, so English remains available in a Russian pak.
extern "C" void catherine_prepare_movie_subtitles(void) {
    catherine::russian_language::update(unsigned(catherine_text_language_index()));
}

extern "C" uint64_t catherine_movie_subtitle_table(uint64_t address) {
    using namespace catherine::russian_language;
    if(catherine::community::selected()>=0)return catherine::community::movie_table(address);
    if(asset_pak_russian_available() && catherine_text_language_index()==8){
        constexpr uint64_t guest=0x7000000000ull;
        if(address>=guest && address-guest<63758336)return russian_address(unsigned(address-guest));
        return address;
    }
    if(!available() || catherine_text_language_index()==8)return address;
    const auto& main=original();if(!main.data)return address;
    const auto* bytes=static_cast<const uint8_t*>(main.data);
    constexpr uint64_t guest=0x7000000000ull,table_bytes=60ull*0x648;
    // The patch also overwrites text without changing its pointer. Preserve
    // complete Western FMV tables, including those unchanged pointer slots.
    for(unsigned language=0;language<5;++language) {
        uint64_t table;std::memcpy(&table,bytes+0xcca658+8*language,8);
        if(address!=table || table<guest || table-guest>main.size-table_bytes)continue;
        static std::mutex mutex;static std::array<std::vector<uint8_t>,5> tables;
        std::lock_guard lock(mutex);auto& copy=tables[language];
        if(copy.empty()) {
            copy.assign(bytes+table-guest,bytes+table-guest+table_bytes);
            for(unsigned movie=0;movie<60;++movie)for(unsigned cue=0;cue<100;++cue) {
                auto* slot=copy.data()+movie*0x648+16+16*cue;
                uint64_t text;std::memcpy(&text,slot,8);
                if(text>=guest && text-guest<main.size) {
                    text=uint64_t(uintptr_t(bytes))+text-guest;std::memcpy(slot,&text,8);
                }
            }
        }
        return uint64_t(uintptr_t(copy.data()));
    }
    return address;
}

extern "C" uint64_t catherine_language_bank(uint64_t address) {
    catherine::russian_language::update(unsigned(catherine_text_language_index()));
    if(catherine::russian_language::asian(catherine_text_language_index()))return catherine::asian_language::bank(address);
    using namespace catherine::live_language;
    if(!address || catherine_text_language_index()==5)return 0;
    if(const auto* group=embedded_banks(address)){
        if(catherine::russian_language::available()&&catherine_text_language_index()==0&&catherine::russian_language::original_address().load()){for(unsigned i=0;i<6;++i)if(address==0x7000000000ull+group[i])return catherine::russian_language::original_address().load()+group[i]-24;}
        return address-24;
    }
    const auto* bank=reinterpret_cast<const uint8_t*>(uintptr_t(address));
    const auto size=word32(bank+8),table=word32(bank),count=word32(bank+4);
    if(table!=16 || !count || count>8192 || size>(64u<<20) || size<16+4*count)return 0;
    const auto h=revision::bank_key(hash(bank,size));
    auto begin=std::begin(catherine_language_banks),end=std::end(catherine_language_banks);
    auto found=std::lower_bound(begin,end,h,[](const auto& r,uint64_t key){return r.hash<key;});
    if(found==end || found->hash!=h)return 0;
    auto& cache=assets();std::lock_guard lock(cache.mutex);const auto* data=cache.read(found->asset);
    if(!data || uint64_t(found->offset)+24+size>data->size())return 0;
    return uint64_t(uintptr_t(data->data()+found->offset));
}
extern "C" uint64_t catherine_localized_message(uint64_t source,uint64_t bank) {
    catherine::russian_language::update(unsigned(catherine_text_language_index()));
    if(catherine::community::selected()>=0) {
        const auto direct=catherine::community::message(source,bank);
        if(direct!=source)return direct;
        uint64_t english_bank=bank;
        const auto english=catherine::live_language::translated(source,bank,&english_bank);
        return english==source?source:catherine::community::message(english,english_bank);
    }
    if(catherine::russian_language::asian(catherine_text_language_index()))return catherine::asian_language::message(source,bank);
    if(catherine_text_language_index()==5) {
        const auto* group=catherine::live_language::embedded_banks(bank);
        return group?catherine::live_language::embedded_message(source,bank,group):source;
    }

    return catherine::live_language::translated(source,bank);
}
extern "C" uint64_t catherine_language_raw_text(uint64_t raw) {
    catherine::russian_language::update(unsigned(catherine_text_language_index()));
    // These seven HUD strings are direct references to the Western guest's
    // language table, not BMD pages. Cached handles can survive many switches.
    uint64_t hud=0;
    const auto column=unsigned(catherine_text_language_index());
    if(column<5 && raw>=0x7000790000ull && raw<0x70007a0000ull) {
        static constexpr uint32_t rows[][5]={
            {0x792f12,0x796064,0x792f12,0x796baa,0x794308},
            {0x797916,0x79d8be,0x79bb2a,0x791dfc,0x794a50},
            {0x79956e,0x79c732,0x79245e,0x79e0da,0x791e0a},
            {0x79d8d4,0x79957a,0x795302,0x7999e8,0x798930},
            {0x79b404,0x797922,0x795314,0x793684,0x799f34},
            {0x79606c,0x79ce0a,0x796bb4,0x791e18,0x796bce},
            {0x794a6e,0x7972c6,0x794a6e,0x798e80,0x79d306},
        };
        for(const auto& row:rows)for(auto offset:row)
            if(raw==0x7000000000ull+offset)hud=0x7000000000ull+row[column];
    }
    if(catherine::community::selected()>=0) {
        if(hud)raw=hud;
        const auto phone=catherine::russian_language::phone_raw_text(raw,0);
        if(const auto text=catherine::community::raw_text(phone?phone:raw))return text;
        if(phone)return phone;
    }
    if(hud)return hud;
    if(const auto phone=catherine::russian_language::phone_raw_text(raw,unsigned(catherine_text_language_index())))return phone;
    if(catherine::russian_language::asian(catherine_text_language_index()))return catherine::asian_language::raw_text(raw);
    using namespace catherine::live_language;
    if(!raw)return 0;
    if(catherine::russian_language::available()&&catherine_text_language_index()!=8&&raw>=0x700091f308ull&&raw<0x700091f308ull+8*0x780){const auto original=catherine::russian_language::original_address().load();if(original)return original+raw-0x7000000000ull;}
    const auto* source=reinterpret_cast<const uint8_t*>(uintptr_t(raw));unsigned words=0;
    // Preserve original raw UI literals, including ON/OFF and NORMAL/REVERSE.
    if(catherine_text_language_index()==5)return 0;
    while(words<4096 && word16(source+2*words))++words;
    if(words==4096)return 0;++words;
    const auto h=hash(source,2u*words);
    auto first=std::begin(catherine_raw_keys),last=std::end(catherine_raw_keys);
    auto key=std::lower_bound(first,last,h,[](const auto& entry,uint64_t value){return entry.hash<value;});
    if(key==last || key->hash!=h || key->words!=words)return 0;
    const unsigned language=catherine::russian_language::column(unsigned(catherine_text_language_index()));if(language>=6)return 0;
    auto& cache=raw_databases();std::lock_guard lock(cache.mutex);
    const auto& row=catherine_raw_texts[key->row];const auto* data=cache.read(language);
    if(!data || uint64_t(row.offset[language])+2ull*row.words[language]>data->size())return 0;
    const auto native=uint64_t(uintptr_t(data->data()+row.offset[language]));
    if(catherine::community::selected()>=0)
        if(const auto text=catherine::community::raw_text(native))return text;
    return native;
}

extern "C" unsigned catherine_language_texture_match(const uint8_t* pixels,unsigned size,unsigned width,unsigned height) {
    catherine::russian_language::update(unsigned(catherine_text_language_index()));
    if(catherine::russian_language::asian(catherine_text_language_index()))return pixels?catherine::asian_language::texture_match(pixels,size,width,height):0;
    if(!pixels)return 0;
    using namespace catherine::live_language;
    if(width==1024 && height==4096 && size>=1024*4096) {
        const auto h=hash(pixels+756*1024,1024*4096-756*1024,hash(pixels,452*1024));
        if(std::find(std::begin(catherine_piano_hashes),std::end(catherine_piano_hashes),h)!=std::end(catherine_piano_hashes))return 1;
    }
    // Standalone F/G/I title overrides are BC2; scene model prompts are BC3.
    if(width==1024 && height==128 && size==131072) {
        const auto h=hash(pixels,size);
        if(std::find(std::begin(catherine_title_prompt_bc2_hashes),std::end(catherine_title_prompt_bc2_hashes),h)!=std::end(catherine_title_prompt_bc2_hashes))
            return catherine_title_prompt_bc2_identity;
    }
    bool dimensions=false;
    for(const auto& spec:catherine_language_textures)if((spec.size==size || spec.base_size==size || spec.russian_size==size) && spec.width==width && spec.height==height){dimensions=true;break;}
    if(!dimensions)return 0;
    const auto h=hash(pixels,size);auto begin=std::begin(catherine_language_texture_keys),end=std::end(catherine_language_texture_keys);
    const auto found=std::lower_bound(begin,end,h,[](const auto& key,uint64_t value){return key.hash<value;});
    if(found==end || found->hash!=h)return 0;
    const auto& spec=catherine_language_textures[found->row];
    return (spec.size==size || spec.base_size==size || spec.russian_size==size) && spec.width==width && spec.height==height?found->row+2:0;
}
extern "C" const uint8_t* catherine_language_texture_data(unsigned identity,unsigned* size) {
    if(catherine_text_language_index()==5)return nullptr;
    if(catherine::russian_language::asian(catherine_text_language_index()))return catherine::asian_language::texture_data(identity,size);
    using namespace catherine::live_language;
    const unsigned language=catherine::russian_language::column(unsigned(catherine_text_language_index()));
    if(language>=6 || !size)return nullptr;
    if(identity==catherine_title_prompt_bc2_identity) {
        static std::mutex mutex;static std::array<std::vector<uint8_t>,6> cache;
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
        const unsigned supplied=language==5?spec.russian_size:spec.size,levels=language==5?spec.russian_levels:spec.levels;
        if(!data || uint64_t(spec.offset[language])+supplied>data->size())return nullptr;
        static std::mutex mip_mutex;static std::map<std::pair<unsigned,unsigned>,std::vector<uint8_t>> mip_cache;
        std::lock_guard mip_lock(mip_mutex);auto& result=mip_cache[{row,language}];
        if(result.empty()){result.assign(data->data()+spec.offset[language],data->data()+spec.offset[language]+supplied);if(catherine::russian_language::available())catherine::russian_language::complete_mips(result,spec.width,spec.height,levels,std::max(spec.levels,spec.russian_levels));}
        *size=unsigned(result.size());return result.data();
    }
    if(identity!=1)return nullptr;
    auto& cache=assets();std::lock_guard lock(cache.mutex);auto& result=cache.piano[language];
    if(result.empty()) {
        const auto* source=cache.read(catherine_piano_assets[language]);
        const size_t offset=catherine_piano_offsets[language];
        if(!source || offset+128+1024*4096>source->size())return nullptr;
        const unsigned levels=std::max(1u,word32(source->data()+offset+28));size_t length=0;
        for(unsigned level=0;level<levels;++level)length+=size_t((std::max(1u,1024u>>level)+3)/4)*((std::max(1u,4096u>>level)+3)/4)*16;
        if(offset+128+length>source->size())return nullptr;
        result.assign(source->begin()+offset+128,source->begin()+offset+128+length);
        std::memcpy(result.data()+452*1024,result.data()+604*1024,152*1024);
        catherine_paint_exit_game(result.data()+604*1024,language==5?8:language);
        if(catherine::russian_language::available())catherine::russian_language::complete_mips(result,1024,4096,levels,13);
    }
    *size=unsigned(result.size());return result.data();
}

extern "C" const uint8_t* catherine_pause_model_data(unsigned language,unsigned* size) {
    if(language==5)return nullptr;
    if(catherine::russian_language::asian(language))return catherine::asian_language::pause_model(language,size);
    language=catherine::russian_language::column(language);
    using namespace catherine::live_language;
    if(language>=6 || !size)return nullptr;
    auto& cache=texture_assets();std::lock_guard lock(cache.mutex);const auto* data=cache.read(catherine_pause_model_assets[language]);
    if(!data || data->size()<16 || std::memcmp(data->data(),"GFS0",4))return nullptr;
    *size=unsigned(data->size());return data->data();
}
