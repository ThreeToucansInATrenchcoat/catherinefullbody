#pragma once
#include "community_language_paths.h"
#include "community_label_renderer.h"
#include "community_phone.h"
#include "community_record_index.h"
#include "community_regional.h"
#include <deque>
#include <algorithm>
#include <array>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <memory>
#include <set>
#include <mutex>
#include <string>
#include <vector>
#include <tuple>
#define MINIZ_NO_ZLIB_APIS
#define MINIZ_NO_DEFLATE_APIS
#define MINIZ_NO_STDIO
#include "../../third_party/miniz/miniz.h"

namespace catherine::community {
using Bytes=std::vector<uint8_t>;

static uint64_t digest(const void* bytes,size_t n,uint64_t value=14695981039346656037ull) {
    const auto* data=static_cast<const uint8_t*>(bytes);
    for(size_t i=0;i<n;++i)value=(value^data[i])*1099511628211ull;
    return value;
}
template<class T> static T get(const void* p){
    T value;std::memcpy(&value,p,sizeof value);return value;
}

struct Archive {
    mz_zip_archive zip{};
    Bytes input;
    ~Archive(){if(zip.m_pState)mz_zip_reader_end(&zip);}
    bool open(const std::filesystem::path& path) {
        std::ifstream stream(path,std::ios::binary|std::ios::ate);
        if(!stream || stream.tellg()<22 || stream.tellg()>128*1024*1024)return false;
        input.resize(size_t(stream.tellg()));stream.seekg(0);
        return stream.read(reinterpret_cast<char*>(input.data()),input.size()) &&
            mz_zip_reader_init_mem(&zip,input.data(),input.size(),0) && mz_zip_reader_get_num_files(&zip)<=32;
    }
    bool extract(const char* path,Bytes& out,size_t cap) {
        const int index=mz_zip_reader_locate_file(&zip,path,nullptr,0);
        mz_zip_archive_file_stat info{};
        if(index<0 || !mz_zip_reader_file_stat(&zip,unsigned(index),&info) ||
           info.m_is_directory || info.m_is_encrypted || !info.m_is_supported ||
           info.m_uncomp_size==0 || info.m_uncomp_size>cap)return false;
        out.resize(size_t(info.m_uncomp_size));
        return mz_zip_reader_extract_to_mem(&zip,unsigned(index),out.data(),out.size(),0)!=0;
    }
    bool read(const char* name,Bytes& out,size_t cap) {
        const std::string path=std::string(name)+".zst";
        if(mz_zip_reader_locate_file(&zip,path.c_str(),nullptr,0)<0)return extract(name,out,cap);
        Bytes src;
        if(!extract(path.c_str(),src,std::min<size_t>(cap,64u<<20))||src.size()<8)return false;
        const auto n=get<uint32_t>(src.data());
        if(!n||n>cap)return false;
        out.resize(n);
        return ZSTD_decompress(out.data(),out.size(),src.data()+4,src.size()-4)==n;
    }
};

struct Record {
    const uint8_t* data;
    uint64_t hash;
    unsigned from,to;
    bool vector=false;
    const labels::Alphabet* alphabet=nullptr;
    bool regional=false;
};
using Key=std::pair<unsigned,uint64_t>;
using Position=std::pair<unsigned,unsigned>;
struct Pack {
    Bytes table,font;
    std::deque<Bytes> regional_programs;
    mutable Bytes subtitles;
    mutable std::once_flag subtitles_ready;
    std::multimap<Position,Record> pages;
    std::map<Key,Record> strings;
    labels::Alphabet glyphs;
    std::array<std::vector<CatherinePhoneDot>,7> headers;
    bool load_header(unsigned index,const Record& r) {
        if(index>=headers.size()||!headers[index].empty()||r.to<28)return false;
        const auto* cmd=r.data+4;
        const unsigned width=labels::u16(cmd+4),height=labels::u16(cmd+6);
        if(width<8||width>400||height<40||height>80||width%4||height%4||
           labels::u16(cmd)||labels::u16(cmd+2)||r.to!=28u+6u*labels::u16(cmd+12)||
           !labels::valid_text({r.data,r.to},width,height,r.from,glyphs))return false;
        labels::Raster dots;
        const unsigned w=width/4,h=height/4;
        dots.word(cmd,.25f,w,h,glyphs);
        const float step=78.f/h;
        if(step*w>(index<2?170.f:424.f))return false;
        auto& out=headers[index];
        // Column order keeps the pink wave moving across the translated word.
        for(unsigned x=0;x<w;++x)for(unsigned y=0;y<h;++y){
            const float ink=dots.coverage[y*w+x];
            if(ink<.16f)continue;
            const float d=step*std::clamp(ink*1.5f,.52f,1.04f);
            const float inset=.5f*(step-d);
            out.push_back({step*x+inset,step*y+inset,d/20.f});
        }
        return !out.empty()&&out.size()<=1200;
    }
    std::multimap<Position,Record> overlays;
    bool load(int id,const std::filesystem::path& path) {
        Archive zip;
        if(path.empty()||!zip.open(path))return false;
        if(!zip.read("locale.bin",table,128u<<20) || !record_index::expand(table))return false;
        if(table.size()<16 || std::memcmp(table.data(),"CATLOC01",8) ||
           get<uint32_t>(&table[8])!=unsigned(id))return false;
        const unsigned count=get<uint32_t>(&table[12]);if(!count||count>120000)return false;
        size_t offset=16;
        for(unsigned i=0;i<count;++i) {
            if(offset+32>table.size())return false;
            const uint8_t* row=table.data()+offset;
            const unsigned kind=get<uint32_t>(row),a=get<uint32_t>(row+4),b=get<uint32_t>(row+8);
            const unsigned from=get<uint32_t>(row+12),to=get<uint32_t>(row+16);
            offset+=32;
            if(!from || !to || to>table.size()-offset)return false;
            const Record rec{table.data()+offset,get<uint64_t>(row+24),from,to,kind==8,&glyphs};
            offset+=(size_t(to)+3)&~size_t(3);
            if(kind==1 || kind==6) {
                if(a>(64u<<20)||b>=a||from>a-b||from>32768||to>32768||
                   to<4||get<uint16_t>(rec.data)!=0xd841||get<uint16_t>(rec.data+to-2)!=0)return false;
                pages.emplace(Position{a,b},rec);
            } else if(kind==2 || kind==3 || kind==4) {
                if(from>8192 || to>8192 || rec.data[to-1])return false;
                if(kind==2) {
                    if(to%2 || to<2 || get<uint16_t>(rec.data+to-2))return false;
                    // Some in-game choices arrive through the literal draw call
                    // with just the BMD start marker and a terminating NUL.
                    if(a>1 || (a && (get<uint16_t>(rec.data)!=0xd841 || from<4)))return false;
                    for(unsigned j=2*a;j<to;j+=2) {
                        const auto u=get<uint16_t>(rec.data+j);
                        if(u>=0xd800 && u<=0xdfff)return false;
                    }
                }
                strings.emplace(Key{kind,rec.hash},rec);
            } else if(kind==7) {
                const labels::Span shape{rec.data,rec.to};
                if(a>65535||!labels::valid_shape(shape)||!glyphs.emplace(a,shape).second)return false;
            } else if(kind==8) {
                if(!labels::valid_text({rec.data,rec.to},a,b,from,glyphs))return false;
                overlays.emplace(Position{a,b},rec);
            } else if(kind==9) {
                if(!load_header(a,rec))return false;
            } else if(kind==5) {
                if(a>8192||b>8192||from>64u<<20)return false;
                // Each overlay contains only changed texture spans. Validate every
                // extent once before applying any of the modifications.
                unsigned last=0;
                for(size_t j=0;j<to;) {
                    if(j+8>to)return false;
                    const unsigned at=get<uint32_t>(rec.data+j),n=get<uint32_t>(rec.data+j+4);
                    j+=8;
                    if(!n||n>to-j||at<last||at>from||n>from-at)return false;
                    last=at+n;j+=n;
                }
                overlays.emplace(Position{a,b},rec);
            } else return false;
        }
        if(offset!=table.size() || pages.empty() || strings.empty())return false;
        if(needs_font(id) && (!zip.read("display.ttf",font,16u<<20)||!approved_font(id,font)))return false;
        if(asset_pak_peek_profile()==1 || asset_pak_peek_profile()==2) add_regional_aliases();
        return true;
    }
    void add_regional_aliases() {
        regional::each([&](const regional::Lookup& source,const regional::Lookup& target,const uint8_t* moves,unsigned count) {
            if(source.kind==1) {
                const auto found=pages.equal_range({target.a,target.b});
                for(auto i=found.first;i!=found.second;++i) {
                    if(i->second.regional || i->second.hash!=target.hash || i->second.from!=target.size)continue;
                    // The canonical interpreter accepts the English page's
                    // verified commands. A manual pack may only change its words.
                    if(regional::control_hash(i->second.data,i->second.to)!=regional::get<uint64_t>(moves))continue;
                    auto record=i->second;
                    record.from=source.size;record.hash=source.hash;record.regional=true;
                    pages.emplace(Position{source.a,source.b},record);
                    break;
                }
            } else if(source.kind==2) {
                const auto found=strings.find({2,target.hash});
                if(found==strings.end() || found->second.from!=target.size)return;
                auto record=found->second;record.from=source.size;record.hash=source.hash;record.regional=true;
                strings.emplace(Key{2,source.hash},record);
            } else if(source.kind==8) {
                const auto found=overlays.equal_range({target.a,target.b});
                for(auto i=found.first;i!=found.second;++i) {
                    if(i->second.regional || !i->second.vector || i->second.hash!=target.hash || i->second.from!=target.size)continue;
                    Bytes program(i->second.data,i->second.data+i->second.to);
                    if(!regional::move_program(program,moves,count) ||
                       !labels::valid_text({program.data(),unsigned(program.size())},source.a,source.b,source.size,glyphs))break;
                    regional_programs.push_back(std::move(program));
                    auto record=i->second;record.data=regional_programs.back().data();
                    record.from=source.size;record.hash=source.hash;record.regional=true;
                    overlays.emplace(Position{source.a,source.b},record);break;
                }
            }
        });
    }
    static bool needs_font(int id) {return id==11||id==12||id==14||id==15||id==17;}
    static bool approved_font(int id,const Bytes& bytes) {
        if(!needs_font(id)||bytes.size()<1024)return false;
        // These pre-shaped faces are built for one specific translation.
        // Their fingerprints bind glyph codes to the expected font.
        const auto h=digest(bytes.data(),bytes.size());
#include "community_font_fingerprints.inc"
        return false;
    }
    const uint8_t* lookup(unsigned kind,const void* text,size_t bytes)const {
        const auto it=strings.find({kind,digest(text,bytes)});
        return it!=strings.end() && it->second.from==bytes ? it->second.data : nullptr;
    }
};
// Probe each code once. Menu positions depend on installed files, stored
// preferences on the stable pack code. A stale/corrupt copy in the data root
// cannot mask a valid one beside the executable. Keep just the texture IDs
// for packs that have not been used. The renderer needs to recognize a sheet
// even when the game starts in English and no overlay is selected.
using Sheet=std::tuple<unsigned,unsigned,unsigned,uint64_t>;
static std::array<std::vector<Sheet>,end-first> sheets;
std::filesystem::path locate(int id) {
    if(!valid(id))return {};
    static std::array<std::once_flag,end-first> checked{};
    static std::array<std::filesystem::path,end-first> paths{};
    const int slot=id-first;
    std::call_once(checked[slot],[=]() {
        const auto data=catherine_data_root(),exe=catherine_executable_root();
        // A manually supplied legacy overlay owns Russian for this run.
        if (id==russian && (std::filesystem::is_regular_file(data/"Russian.pak") ||
                            std::filesystem::is_regular_file(exe/"Russian.pak"))) return;
        const std::string name=std::string(codes[slot])+".pak";
        auto probe=[&](const std::filesystem::path& root) {
            if(root.empty())return false;
            std::error_code ec;
            for(const auto& path:{root/"LanguagePacks"/name,root/name}) {
                if(!std::filesystem::is_regular_file(path,ec))continue;
                try {
                    Pack trial;
                    if(trial.load(id,path)) {
                        std::vector<Sheet> keys;
                        for(const auto& [size,r]:trial.overlays)
                            keys.emplace_back(size.first,size.second,r.from,r.hash);
                        sheets[slot]=std::move(keys);
                        paths[slot]=path;
                        return true;
                    }
                } catch(const std::exception&) {}
                std::fprintf(stderr,"Ignoring invalid language pack %s\n",name.c_str());
            }
            return false;
        };
        if(!probe(data)&&exe!=data)probe(exe);
    });
    return paths[slot];
}
static void trace(const char* kind,uint64_t hash,bool hit) {
    static const bool enabled=std::getenv("CATHERINE_LOCALE_TRACE")!=nullptr;
    if(enabled)std::fprintf(stderr,"[Locale] %s %016llx %s\n",kind,(unsigned long long)hash,hit?"ok":"fallback");
}
// Guest text handles, FMV cues and renderer commands retain pointers. Keep
// each visited pack at a stable address for the lifetime of those handles.
static const Pack* loaded(int id) {
    if(!valid(id))return nullptr;
    static std::array<std::unique_ptr<Pack>,end-first> packs;
    static std::array<std::once_flag,end-first> ready;
    const unsigned slot=unsigned(id-first);
    std::call_once(ready[slot],[id,slot] {
        try {
            auto p=std::make_unique<Pack>();
            if(p->load(id,locate(id))) {
                std::fprintf(stderr,"Language pack %s loaded, %zu pages and %zu strings\n",
                    codes[slot],p->pages.size(),p->strings.size());
                packs[slot]=std::move(p);
                return;
            }
        } catch(const std::exception&) {}
        std::fprintf(stderr,"Language pack %s missing or invalid\n",codes[slot]);
    });
    return packs[slot].get();
}
static const Pack* active() {return loaded(selected());}
bool live_sheets_available() {
    return asset_pak_peek_profile()==0 && !installed().empty();
}
extern "C" int catherine_community_phone_rtl(void) {
    const auto id=selected();
    if(!valid(id))return 0;
    const auto* code=codes[id-first];
    return (std::strcmp(code,"ar")==0 || std::strcmp(code,"ur")==0) && active();
}
extern "C" CatherinePhoneHeader catherine_community_phone_header(unsigned word) {
    const auto* p=active();
    if(!p||word>=p->headers.size())return {};
    const auto& dots=p->headers[word];
    return {dots.data(),unsigned(dots.size())};
}
static const char* localize(const char* text) {
    const auto* p=active();if(!p||!text)return nullptr;
    return reinterpret_cast<const char*>(p->lookup(3,text,std::strlen(text)+1));
}
static const void* font_data() {
    const auto* p=active();return p&&!p->font.empty()?p->font.data():nullptr;
}
// BMD contains host-interpreted control sequences. A replacement may change
// printed words and line breaks, but must retain all commands and operands.
static bool commands_match(const uint8_t* a,unsigned n,const uint8_t* b,unsigned m) {
    auto next=[](const uint8_t* data,unsigned size,unsigned& at){
        while(at+1<size) {
            const unsigned op=get<uint16_t>(data+at);
            if(op>=0xd800 && op<=0xdfff)return 2+2*((op>>8)&7);
            at+=2;
        }
        return 0u;
    };
    unsigned i=0,j=0;
    while(true) {
        unsigned na=next(a,n,i),nb=next(b,m,j);
        if(na!=nb || i+na>n || j+nb>m)return false;
        if(!na)return true;
        if(std::memcmp(a+i,b+j,na))return false;
        i+=na;j+=nb;
    }
}
uint64_t message(uint64_t address,uint64_t bank) {
    const auto* p=active();if(!p||!bank||address<bank||address-bank>=(64u<<20))return address;
    const auto* base=reinterpret_cast<const uint8_t*>(uintptr_t(bank));
    unsigned at=unsigned(address-bank);
    const auto size=get<uint32_t>(base+8);
    if(size>(64u<<20)||at+2>size)return address;
    const unsigned aligned=at+(at&1);
    const auto range=p->pages.equal_range({size,aligned});
    for(auto it=range.first;it!=range.second;++it){
        const auto& r=it->second;
        if(digest(base+aligned,r.from)==r.hash && (r.regional || commands_match(base+aligned,r.from,r.data,r.to))) {
            trace("message",r.hash,true);
            return uint64_t(uintptr_t(r.data));
        }
    }
    trace("message",uint64_t(size)<<32|aligned,false);
    return address;
}
// The phone measures and wraps complete messages before submitting separate
// lines to the text renderer. Work on the phone's private copy of each row,
// while every source string is still intact. Never touch the reply metadata.
extern "C" void catherine_community_mail_row(void* row) {
    const auto* pack=active();
    if(!pack || !row)return;
    const auto field=[&](size_t offset,size_t capacity){
        auto* data=static_cast<uint8_t*>(row)+offset;
        size_t length=0;
        while(length<capacity && get<uint16_t>(data+2*length))++length;
        if(!length || length==capacity)return;
        const size_t bytes=(length+1)*2;
        const auto hash=digest(data,bytes);
        const auto it=pack->strings.find({2,hash});
        if(it==pack->strings.end() || it->second.from!=bytes || it->second.to>2*capacity)return;
        const auto& record=it->second;
        if(get<uint16_t>(record.data)==0xd841)return;
        std::memcpy(data,record.data,record.to);
        if(bytes>record.to)std::memset(data+record.to,0,bytes-record.to);
        trace("mail",hash,true);
    };
    field(0xb0,400);
    for(unsigned i=0;i<128;++i)field(0x3d4+i*0xc4,96);
}
bool confessional_ready(unsigned question) {
    const auto* p=active();if(!p || question<2 || question>97)return false;
    for(unsigned cell=question*3;cell<question*3+3;++cell) {
        const auto& key=regional::western_confessional[cell];
        const auto it=p->strings.find({2,key.hash});
        if(!key.bytes || it==p->strings.end() || it->second.from!=key.bytes)return false;
    }
    return true;
}

uint64_t confessional_text(uint64_t source,unsigned cell) {
    const auto* p=active();
    if(!p || cell>=std::size(regional::western_confessional))return source;
    if(cell>=6 && !confessional_ready(cell/3))return source;
    // Always use the canonical Western cell and answer ordering for overlays,
    // including when the original regional wording differs.
    const auto& key=regional::western_confessional[cell];
    const auto it=p->strings.find({2,key.hash});
    if(it!=p->strings.end() && it->second.from==key.bytes)
        return uint64_t(uintptr_t(it->second.data));
    return source;
}

uint64_t raw_text(uint64_t address) {
    const auto* p=active();if(!p||!address)return 0;
    const auto* text=reinterpret_cast<const uint8_t*>(uintptr_t(address));
    unsigned length=0;
    while(length<8192 && get<uint16_t>(text+length))length+=2;
    if(!length||length==8192)return 0;
    const auto* translated=p->lookup(2,text,length+2);
    if(translated && (get<uint16_t>(translated)==0xd841)!=(get<uint16_t>(text)==0xd841))
        return 0;
    if(std::getenv("CATHERINE_LOCALE_TRACE"))trace("raw",digest(text,length+2),translated!=nullptr);
    return uint64_t(uintptr_t(translated));
}
uint64_t movie_table(uint64_t address) {
    constexpr uint64_t guest=0x7000000000ull;
    const auto* p=active();
    if(!p || address!=guest+0x9fd1d8)return address;
    std::call_once(p->subtitles_ready,[p,address](){
        const auto* src=reinterpret_cast<const uint8_t*>(uintptr_t(address));
        Bytes data(src,src+60*0x648);
        for(unsigned i=0;i<60;++i)for(unsigned j=0;j<100;++j){
            auto* slot=data.data()+i*0x648+16+j*16;
            const auto text=get<uint64_t>(slot);
            if(text<guest || text>=guest+63758336)continue;
            const auto* source=reinterpret_cast<const char*>(uintptr_t(text));
            if(auto target=p->lookup(4,source,std::strlen(source)+1)){
                uint64_t out=uint64_t(uintptr_t(target));std::memcpy(slot,&out,sizeof out);
            }
        }
        trace("movie",address,true);
        p->subtitles=std::move(data);
    });
    return uint64_t(uintptr_t(p->subtitles.data()));
}
static uint64_t sheet_hash(const uint8_t* pixels,size_t n,unsigned width,unsigned height) {
    // Config and Exit move into two cells of the piano keys on PC.
    if(width==1024 && height==4096 && n==1024*4096)
        return digest(pixels+756*1024,n-756*1024,digest(pixels,452*1024));
    return digest(pixels,n);
}
uint64_t texture_identity(const uint8_t* pixels,size_t size,unsigned width,unsigned height) {
    if(!pixels)return 0;
    static const auto index=[] {
        std::map<Position,std::map<unsigned,std::set<uint64_t>>> result;
        for(int id:installed())for(const auto& [w,h,n,key]:sheets[id-first])
            result[{w,h}][n].insert(key);
        return result;
    }();
    const auto it=index.find({width,height});
    if(it==index.end())return 0;
    for(const auto& [bytes,keys]:it->second) {
        if(bytes>size)break;
        const auto key=sheet_hash(pixels,bytes,width,height);
        if(keys.count(key))return key;
    }
    return 0;
}
const void* find_texture(const uint8_t* pixels,size_t size,unsigned width,unsigned height) {
    const auto* p=active();if(!p||!pixels)return nullptr;
    const auto range=p->overlays.equal_range({width,height});
    size_t last_size=0;uint64_t hash=0;
    for(auto it=range.first;it!=range.second;++it){
        const auto& r=it->second;
        if(r.from>size)continue;
        if(last_size!=r.from){
            last_size=r.from;
            hash=sheet_hash(pixels,last_size,width,height);
        }
        if(hash==r.hash)return &r;
    }
    return nullptr;
}
void arrange_labels(const void* plan,std::vector<LabelSlot>& slots,unsigned width,unsigned& height) {
    if(!plan || !width || height>=4096)return;
    const auto& r=*static_cast<const Record*>(plan);
    if(!r.vector || r.data[0]!=5)return;
    // Only independent word sprites can be remapped. Composite signs, labels
    // on an existing picture and brush/repair operations stay in the base.
    for(unsigned pos=4;pos<r.to && slots.size()<96;){
        const auto* cmd=r.data+pos;
        unsigned n=labels::u16(cmd+12);
        pos+=24+6*n;
        if(!n || (labels::u16(cmd+14)&~7u) || (labels::u32(cmd+20)>>24))continue;
        unsigned x=labels::u16(cmd),y=labels::u16(cmd+2),w=labels::u16(cmd+4),h=labels::u16(cmd+6);
        if(h>128 || w>720 || w<8 || h<8)continue;
        slots.push_back({cmd,plan,x,y,w,h,0,0,h<=48?3u:2u});
    }
    // Put the smallest labels first; larger stamps are already legible on
    // the normal sheet. Bound extra GPU space per atlas even for custom packs.
    std::stable_sort(slots.begin(),slots.end(),[](const auto& a,const auto& b){
        if(a.scale!=b.scale)return a.scale>b.scale;
        return a.h!=b.h?a.h>b.h:a.w>b.w;
    });
    constexpr unsigned gap=10;
    const unsigned limit=(std::min)(4096u,height+(1408u*1024u)/width);
    struct Shelf {unsigned left,top,h;};
    std::vector<Shelf> rows;
    size_t count=0;
    for(auto cell:slots){
        for(;cell.scale>=2;--cell.scale) {
            unsigned w=cell.w*cell.scale+2*gap,h=cell.h*cell.scale+2*gap;
            if(w>width)continue;
            auto it=std::find_if(rows.begin(),rows.end(),[&](const Shelf& row){
                return row.left+w<=width && row.h>=h;
            });
            if(it==rows.end()) {
                if(height+h>limit)continue;
                rows.push_back({0,height,h});
                height+=h;it=rows.end()-1;
            }
            cell.left=it->left+gap;cell.top=it->top+gap;
            slots[count++]=cell;
            it->left+=w;
            break;
        }
    }
    slots.resize(count);
}
void paint_labels(const std::vector<LabelSlot>& slots,uint8_t* rgba,unsigned width,unsigned height) {
    if(slots.empty() || !rgba)return;
    labels::Raster raster;
    for(const auto& cell:slots) {
        if(cell.left+cell.scale*cell.w>width || cell.top+cell.scale*cell.h>height)continue;
        const auto& record=*static_cast<const Record*>(cell.owner);
        raster.word_rgba(*record.alphabet,cell.command,cell.scale,rgba+4*(size_t(cell.top)*width+cell.left),width);
    }
}
void apply_texture(const void* plan,uint8_t* pixels,size_t size,unsigned width,unsigned height) {
    if(!plan || !pixels)return;
    const auto& r=*static_cast<const Record*>(plan);
    if(size<r.from)return;
    trace("art",r.hash,true);
    if(r.vector) {
        labels::Raster{}.draw(*r.alphabet,{r.data,r.to},pixels,size,width,height);
    } else {
        for(unsigned j=0;j<r.to;){
            const auto at=get<uint32_t>(r.data+j),n=get<uint32_t>(r.data+j+4);
            std::memcpy(pixels+at,r.data+j+8,n);j+=8+n;
        }
    }
}
} // namespace catherine::community
