// Included by asset_pak.cpp. Optional translation data never modifies assets.pak.
// All payloads stay in Russian.pak; virtual CPKs append language-named resources.
namespace optional_russian {
struct Asset {std::string entry;uint32_t size=0,crc=0;uint64_t age=0;std::vector<unsigned char> bytes;};
struct Segment {uint64_t at;unsigned asset;};
struct Archive {
    std::string name,header_entry,toc_entry;
    uint64_t original_size=0,length=0,toc_at=0,original_at=0,at=0;
    uint32_t header_crc=0;
    std::vector<unsigned char> header,toc;
    std::vector<Segment> segments;
};
struct Legacy {uint64_t at;uint32_t stored,size,id;};
struct Variant {unsigned profile;std::vector<Archive> archives;};
struct Reader {
    State file;
    std::once_flag once;
    std::mutex lock;
    bool ready=false;
    uint64_t length=0,table_at=0,tick=0;
    uint32_t main_before=0,main_after=0;
    std::vector<unsigned char> table;
    std::vector<Asset> assets;
    std::vector<unsigned char> font;
    std::vector<Archive> archives;
    std::vector<Legacy> legacy;
    std::vector<std::string> inner_paths;
    std::string failure;
};
Reader& reader(){static Reader* r=new Reader;return *r;}
thread_local bool initializing=false;
struct Cursor {
    const unsigned char* p;size_t left;
    uint64_t number(unsigned n){if(n>left)fail("Russian.pak runtime index is truncated");uint64_t v=0;for(unsigned i=0;i<n;++i)v|=uint64_t(*p++)<<(8*i);left-=n;return v;}
    unsigned count(unsigned max){auto n=number(4);if(n>max)fail("Russian.pak runtime index count is invalid");return unsigned(n);}
    std::string text(){auto n=count(511);if(n>left)fail("Russian.pak runtime path is truncated");std::string s(reinterpret_cast<const char*>(p),n);p+=n;left-=n;if(!valid_name(s))fail("Russian.pak has an unsafe runtime path");return s;}
};
uint64_t little64(const unsigned char* p){uint64_t v;std::memcpy(&v,p,8);return v;}
uint32_t little32(const unsigned char* p){uint32_t v;std::memcpy(&v,p,4);return v;}
std::vector<unsigned char> entry(Reader& r,const std::string& name,size_t limit=16u<<20){
    const auto& e=find(r.file,name.c_str());if(e.size>limit)fail("Russian.pak metadata is oversized");
    std::vector<unsigned char> bytes(size_t(e.size));extract(r.file,e,bytes.data(),bytes.size());return bytes;
}
const std::vector<unsigned char>& asset(Reader& r,unsigned id){
    if(id>=r.assets.size())fail("Invalid Russian.pak resource identity");auto& a=r.assets[id];
    if(a.bytes.empty()){
        size_t cached=0;for(const auto& row:r.assets)cached+=row.bytes.size();
        while(cached+a.size>(128u<<20)){
            auto old=std::min_element(r.assets.begin(),r.assets.end(),[](const auto& a,const auto& b){return (a.bytes.empty()?UINT64_MAX:a.age)<(b.bytes.empty()?UINT64_MAX:b.age);});
            if(old==r.assets.end()||old->bytes.empty())break;cached-=old->bytes.size();std::vector<unsigned char>().swap(old->bytes);
        }
        auto compressed=entry(r,a.entry,128u<<20);a.bytes.resize(a.size);
        auto n=ZSTD_decompress(a.bytes.data(),a.bytes.size(),compressed.data(),compressed.size());
        if(ZSTD_isError(n)||n!=a.size||libdeflate_crc32(0,a.bytes.data(),a.bytes.size())!=a.crc){a.bytes.clear();fail("Russian.pak resource decompression/checksum failed: "+a.entry);}
    }
    a.age=++r.tick;return a.bytes;
}
void open(Reader& r,const std::filesystem::path& path){
    auto& s=r.file;
#ifdef _WIN32
    s.file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    LARGE_INTEGER length;if(s.file==INVALID_HANDLE_VALUE||!GetFileSizeEx(s.file,&length))fail("Cannot open Russian.pak");s.file_size=uint64_t(length.QuadPart);
#else
    s.file=::open(path.c_str(),O_RDONLY|O_CLOEXEC);struct stat info{};if(s.file<0||fstat(s.file,&info))fail("Cannot open Russian.pak");s.file_size=uint64_t(info.st_size);
#endif
    if(s.file_size>512ull*1024*1024)fail("Russian.pak is oversized");s.zip.m_pRead=read_archive;s.zip.m_pIO_opaque=&s;
    if(!mz_zip_reader_init(&s.zip,s.file_size,0))fail("Invalid Russian.pak directory");
    auto count=mz_zip_reader_get_num_files(&s.zip);if(!count||count>4096)fail("Invalid Russian.pak entry count");
    for(mz_uint i=0;i<count;++i){mz_zip_archive_file_stat f{};
        if(!mz_zip_reader_file_stat(&s.zip,i,&f)||!f.m_is_supported||f.m_is_encrypted||f.m_is_directory||f.m_uncomp_size>max_entry||mz_zip_reader_get_filename(&s.zip,i,nullptr,0)>sizeof f.m_filename||!valid_name(f.m_filename))fail("Unsupported Russian.pak entry");
        if(!s.entries.emplace(f.m_filename,Entry{i,f.m_uncomp_size,f.m_crc32,f.m_method}).second)fail("Duplicate Russian.pak entry");
    }
}
void initialize(){
    if(initializing||!asset_package_ready.load(std::memory_order_acquire)||state().profile==3)return;
    auto& r=reader();std::call_once(r.once,[&]{
        initializing=true;
        try{
            auto path=catherine_executable_root()/"Russian.pak";
            if(!std::filesystem::exists(path)){initializing=false;return;}
            open(r,path);auto bytes=entry(r,"runtime/index.bin");
            if(bytes.size()<8||std::memcmp(bytes.data(),"CATRRU01",8))fail("Russian.pak requires a runtime integration index");
            Cursor c{bytes.data()+8,bytes.size()-8};unsigned count=c.count(1024);
            for(unsigned i=0;i<count;++i){Asset a;a.entry=c.text();a.size=c.count(128u<<20);a.crc=uint32_t(c.number(4));r.assets.push_back(std::move(a));}
            count=c.count(2048);for(unsigned i=0;i<count;++i){Legacy row;row.at=c.number(8);row.stored=uint32_t(c.number(4));row.size=uint32_t(c.number(4));row.id=c.count(1023);if(row.id>=r.assets.size()||r.assets[row.id].size!=row.size)fail("Invalid Russian.pak legacy map");r.legacy.push_back(row);}
            std::vector<Variant> variants;count=c.count(16);
            for(unsigned v=0;v<count;++v){Variant variant;variant.profile=c.count(3);unsigned archives=c.count(8);
                for(unsigned i=0;i<archives;++i){Archive a;a.name=c.text();a.original_size=c.number(8);a.header_crc=uint32_t(c.number(4));a.length=c.number(8);a.header_entry=c.text();a.toc_at=c.number(8);a.toc_entry=c.text();unsigned segments=c.count(1024);
                    for(unsigned j=0;j<segments;++j){Segment s;s.at=c.number(8);s.asset=c.count(1023);if(s.asset>=r.assets.size()||s.at>a.length||r.assets[s.asset].size>a.length-s.at)fail("Invalid Russian.pak CPK range");a.segments.push_back(s);}variant.archives.push_back(std::move(a));}
                variants.push_back(std::move(variant));}
            r.main_before=uint32_t(c.number(4));r.main_after=uint32_t(c.number(4));
            count=c.count(4096);for(unsigned i=0;i<count;++i)r.inner_paths.push_back(c.text());std::sort(r.inner_paths.begin(),r.inner_paths.end());
            if(c.left)fail("Trailing Russian.pak runtime index data");
            unsigned char header[80];if(!asset_pak_read_romfs(header,0,sizeof header))fail("Cannot read base RomFS metadata");
            r.table_at=little64(header+56);auto table_size=little64(header+64),data_at=little64(header+72);
            if(table_size>(8u<<20)||r.table_at>state().romfs_size||table_size>state().romfs_size-r.table_at)fail("Invalid base RomFS file table");
            r.table.resize(size_t(table_size));if(!asset_pak_read_romfs(r.table.data(),r.table_at,r.table.size()))fail("Cannot read base RomFS file table");
            struct File{uint64_t at,size;size_t row;};std::map<std::string,File> files;
            for(size_t at=0;at<r.table.size();){
                if(r.table.size()-at<32)fail("Invalid base RomFS file row");unsigned n=little32(r.table.data()+at+28);if(n>r.table.size()-at-32)fail("Invalid base RomFS filename");
                std::string name(reinterpret_cast<char*>(r.table.data()+at+32),n);if(name.size()>4&&name.substr(name.size()-4)==".cpk"){
                    File f{data_at+little64(r.table.data()+at+8),little64(r.table.data()+at+16),at};if(!files.emplace(name,f).second)fail("Ambiguous base CPK filename");}
                at+=32+((size_t(n)+3)&~size_t(3));
            }
            Variant* selected=nullptr;
            for(auto& variant:variants)if(variant.profile==unsigned(state().profile)){
                bool match=true;for(const auto& archive:variant.archives){auto f=files.find(archive.name);unsigned char probe[2048];
                    if(f==files.end()||!asset_pak_read_romfs(probe,f->second.at,sizeof probe)||libdeflate_crc32(0,probe,sizeof probe)!=archive.header_crc){match=false;break;}}
                if(match){if(selected)fail("Ambiguous Russian.pak base variant");selected=&variant;}
            }
            if(!selected)fail("Russian.pak does not support this game archive variant");r.archives=std::move(selected->archives);r.length=state().romfs_size;
            for(auto& a:r.archives){const auto& f=files.at(a.name);if(f.size!=a.original_size)fail("Russian.pak base archive layout differs");a.original_at=f.at;a.at=(r.length+2047)&~uint64_t(2047);r.length=a.at+a.length;
                a.header=entry(r,a.header_entry);a.toc=entry(r,a.toc_entry);if(a.header.size()!=2048||a.toc_at>a.length||a.toc.size()!=a.length-a.toc_at)fail("Invalid Russian.pak CPK metadata");
                uint64_t at=a.at-data_at;std::memcpy(r.table.data()+f.row+8,&at,8);std::memcpy(r.table.data()+f.row+16,&a.length,8);
            }
            r.ready=true;
        }catch(const std::exception& e){r.failure=e.what();FILE* log=std::fopen("russian-errors.log","a");if(log){std::fprintf(log,"%s\n",e.what());std::fclose(log);}}
        initializing=false;
    });
}
// Return 1 for a virtual interval, 0 for a base interval. Split reads at all
// boundaries so unmodified game bytes always come from the user's own package.
bool read(void* output,uint64_t offset,size_t count){
    auto& r=reader();if(!r.ready)return false;std::lock_guard guard(r.lock);auto* out=static_cast<unsigned char*>(output);
    if(offset>r.length||count>r.length-offset)fail("Translation RomFS read is out of range");
    while(count){size_t take=count;const unsigned char* source=nullptr;uint64_t base=offset;bool original=offset<state().romfs_size;
        if(offset>=r.table_at&&offset-r.table_at<r.table.size()){take=std::min(take,r.table.size()-size_t(offset-r.table_at));source=r.table.data()+size_t(offset-r.table_at);original=false;}
        else if(offset<r.table_at)take=std::min<uint64_t>(take,r.table_at-offset);
        for(const auto& a:r.archives){if(offset<a.at){take=std::min<uint64_t>(take,a.at-offset);continue;}if(offset-a.at>=a.length)continue;
            uint64_t local=offset-a.at;take=std::min<uint64_t>(take,a.length-local);original=false;
            if(local<a.header.size()){take=std::min(take,a.header.size()-size_t(local));source=a.header.data()+local;}
            else if(local<a.original_size){original=true;base=a.original_at+local;take=std::min<uint64_t>(take,a.original_size-local);}
            else if(local>=a.toc_at){take=std::min(take,a.toc.size()-size_t(local-a.toc_at));source=a.toc.data()+local-a.toc_at;}
            else for(const auto& segment:a.segments){const auto& spec=r.assets[segment.asset];if(local<segment.at){take=std::min<uint64_t>(take,segment.at-local);continue;}if(local-segment.at>=spec.size)continue;const auto& data=asset(r,segment.asset);take=std::min(take,data.size()-size_t(local-segment.at));source=data.data()+local-segment.at;break;}
            break;
        }
        if(!take)fail("Empty translation RomFS interval");
        if(source)std::memcpy(out,source,take);else if(original){if(!asset_pak_read_romfs_base(out,base,take))fail("Cannot read original RomFS resource");}else std::memset(out,0,take);
        out+=take;offset+=take;count-=take;
    }
    return true;
}
} // namespace optional_russian
