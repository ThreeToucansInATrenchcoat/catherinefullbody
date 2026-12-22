// ZIP64 asset reader. Standard ZIP entries, raw Deflate, CRC on every cache fill.
// Archive or extracted-folder reads share a bounded RAM cache for the process.
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <cerrno>
#include <filesystem>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif
#include "asset_pak.h"
#include "guest-timing/include/community_language_paths.h"
#include "third_party/zstd/zstddeclib.c"
#include "third_party/libdeflate/libdeflate.h"
#include "../../platform/launcher_paths.h"
#include <filesystem>
#include <fstream>
#include <algorithm>
#include <atomic>
#include <array>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include "guest-timing/include/pc_localization.h"
#ifdef _WIN32
#ifndef CATHERINE_PAK_TESTING
#include "asset_setup_impl.h"
#else
extern "C" int catherine_translate_shader(const char*,const uint8_t*,size_t,const uint8_t*,void**,size_t*,char**){return 0;}
#endif
#elif defined(__linux__) && !defined(__ANDROID__)
#include "../../platform/shader_translation_linux.inc"
#endif
#ifndef MINIZ_NO_ZLIB_APIS
#define MINIZ_NO_ZLIB_APIS
#endif
#ifndef MINIZ_NO_DEFLATE_APIS
#define MINIZ_NO_DEFLATE_APIS
#endif
#ifndef MINIZ_NO_STDIO
#define MINIZ_NO_STDIO
#endif
#include "third_party/miniz/miniz.h"
static int asset_pak_read_romfs_base(void*,uint64_t,size_t);
namespace {
std::atomic<bool> asset_package_ready{false};
uint64_t asset_decoder_fast_blocks136=0,asset_decoder_verified_blocks136=0,asset_decoder_fallbacks136=0;
constexpr uint64_t block_size=256*1024, max_entry=512ull*1024*1024;
constexpr char manifest_name[]="catherine-pak.manifest";
struct Entry { mz_uint index; uint64_t size; uint32_t crc; uint16_t method; std::string path; };
struct FolderRange { uint64_t offset=0,size=0; std::filesystem::path path; std::vector<unsigned char> metadata; };
struct CachedBlock { uint64_t index=UINT64_MAX,last=0; std::vector<unsigned char> bytes; };
struct State {
    std::once_flag initialized;
    std::once_flag romfs_indexed;
    std::vector<unsigned char> romfs_directories,romfs_files;
    std::mutex lock;
#ifdef _WIN32
    HANDLE file=INVALID_HANDLE_VALUE;
#else
    int file=-1;
#endif
    uint64_t file_size=0,romfs_size=0,tick=0;
    mz_zip_archive zip{};
    libdeflate_decompressor* inflater=nullptr;
    std::vector<unsigned char> compressed;
    const int decoder_mode=[] {const char* e=std::getenv("CATHERINE_ASSET_DECODER");return e?std::atoi(e):1;}();
    std::filesystem::path folder;
    std::vector<FolderRange> ranges;
    int mode=0,profile=0;
    std::string failure;
    std::map<std::string,Entry> entries;
    std::array<CachedBlock,128> cache; // At most32MiB uncompressed; no on-disk cache.
};
State& state(){static State* s=new State;return *s;}
thread_local std::string last_error;
[[noreturn]] void fail(const std::string& why){
    #ifdef _WIN32
    FILE* log=nullptr;fopen_s(&log,"assets-errors.log","a");
#else
    FILE* log=std::fopen("assets-errors.log","a");
#endif
    if(log){fprintf(log,"assets.pak: %s\n",why.c_str());fclose(log);}
    throw std::runtime_error(why);
}
size_t read_archive(void* opaque,mz_uint64 offset,void* destination,size_t count){
    auto& s=*static_cast<State*>(opaque);
    if(offset>s.file_size || count>s.file_size-offset)return 0;
#ifdef _WIN32
    LARGE_INTEGER where;where.QuadPart=static_cast<LONGLONG>(offset);
    if(!SetFilePointerEx(s.file,where,nullptr,FILE_BEGIN))return 0;
    size_t done=0;
    while(done<count){DWORD got=0,part=DWORD(std::min<size_t>(count-done,1u<<20));
        if(!ReadFile(s.file,static_cast<unsigned char*>(destination)+done,part,&got,nullptr)||!got)break;
        done+=got;
    }
#else
    size_t done=0;
    while(done<count){
        const size_t part=std::min<size_t>(count-done,1u<<20);
        const ssize_t got=pread(s.file,static_cast<unsigned char*>(destination)+done,
                               part,static_cast<off_t>(offset+done));
        if(got<0 && errno==EINTR)continue;
        if(got<=0)break;
        done+=static_cast<size_t>(got);
    }
#endif
    return done;
}
bool valid_name(const std::string& name){
    if(name.empty()||name.size()>=512||name.front()=='/'||name.back()=='/')return false;
    for(unsigned char ch:name)if(ch<32||ch>=127||ch=='\\'||ch==':')return false;
    size_t at=0;
    for(;;){size_t end=name.find('/',at);auto component=name.substr(at,end-at);
        if(component.empty()||component=="."||component=="..")return false;
        if(end==std::string::npos)return true;at=end+1;
    }
}
#include "asset_folder_reader.h"

const Entry& find(State& s,const char* name){
    auto it=s.entries.find(name?name:"");
    if(it==s.entries.end())fail(std::string("Package entry missing: ")+(name?name:"(null)"));
    return it->second;
}
// Keep ZIP bounds/header validation in miniz; only replace whole-buffer decoding and CRC.
bool extract_fast(State& s,const Entry& e,void* destination,size_t count){
    if(!count||!s.decoder_mode||(e.method!=0&&e.method!=8))return false;
    mz_zip_archive_file_stat stat{};
    if(!mz_zip_reader_file_stat(&s.zip,e.index,&stat)||stat.m_comp_size>max_entry)return false;
    if(e.method==0){
        if(stat.m_comp_size!=count||!mz_zip_reader_extract_to_mem(&s.zip,e.index,destination,count,MZ_ZIP_FLAG_COMPRESSED_DATA))return false;
    }else{
        if(!s.inflater)s.inflater=libdeflate_alloc_decompressor();
        if(!s.inflater)return false;
        try{s.compressed.resize(size_t(stat.m_comp_size));}catch(const std::bad_alloc&){return false;}
        if(!mz_zip_reader_extract_to_mem(&s.zip,e.index,s.compressed.data(),s.compressed.size(),MZ_ZIP_FLAG_COMPRESSED_DATA))return false;
        size_t consumed=0,produced=0;
        if(libdeflate_deflate_decompress_ex(s.inflater,s.compressed.data(),s.compressed.size(),destination,count,&consumed,&produced)!=LIBDEFLATE_SUCCESS||
           consumed!=s.compressed.size()||produced!=count)return false;
    }
    if(libdeflate_crc32(0,destination,count)!=e.crc)return false;
    if(s.decoder_mode==2){
        std::vector<unsigned char> original;
        try{original.resize(count);}catch(const std::bad_alloc&){return false;}
        if(!mz_zip_reader_extract_to_mem(&s.zip,e.index,original.data(),count,0)||std::memcmp(original.data(),destination,count))
            fail("Native asset decoder differs from the original reader");
        ++asset_decoder_verified_blocks136;
    }
    ++asset_decoder_fast_blocks136;
    return true;
}
void extract(State& s,const Entry& e,void* destination,size_t count){
    if(count!=e.size || (!destination&&count))fail("Package output size mismatch");
    if(!s.folder.empty()){folder_extract(s,e,destination,count);return;}
    if(extract_fast(s,e,destination,count))return;
    if(s.decoder_mode)++asset_decoder_fallbacks136;
    unsigned char dummy=0;
    if(!mz_zip_reader_extract_to_mem(&s.zip,e.index,count?destination:&dummy,count,0))
        fail(std::string("Package inflate/CRC failure: ")+mz_zip_get_error_string(mz_zip_get_last_error(&s.zip)));
}
uint32_t directory_crc(const State& s){
    mz_ulong crc=0;
    for(const auto& pair:s.entries){
        if(pair.first==manifest_name)continue;
        const auto& name=pair.first;const Entry& e=pair.second;
        unsigned char length[2]={static_cast<unsigned char>(name.size()),static_cast<unsigned char>(name.size()>>8)};
        unsigned char metadata[14];
        for(unsigned i=0;i<8;++i)metadata[i]=static_cast<unsigned char>(e.size>>(8*i));
        for(unsigned i=0;i<4;++i)metadata[8+i]=static_cast<unsigned char>(e.crc>>(8*i));
        metadata[12]=static_cast<unsigned char>(e.method);metadata[13]=static_cast<unsigned char>(e.method>>8);
        crc=mz_crc32(crc,length,2);crc=mz_crc32(crc,reinterpret_cast<const unsigned char*>(name.data()),name.size());crc=mz_crc32(crc,metadata,sizeof metadata);
    }
    return static_cast<uint32_t>(crc);
}
bool indexed_contains(const std::vector<unsigned char>& directories,const std::vector<unsigned char>& files,const std::string& path){
        const auto word=[](const auto& bytes,size_t offset){if(offset>bytes.size() || bytes.size()-offset<4)throw std::runtime_error("Invalid RomFS entry");uint32_t n;std::memcpy(&n,bytes.data()+offset,4);return n;};
        const auto matches=[&](const auto& bytes,unsigned offset,unsigned header,const std::string& name){
            const auto length=word(bytes,size_t(offset)+header-4);const uint64_t start=uint64_t(offset)+header;
            if(start>bytes.size() || length>bytes.size()-start)fail("Invalid RomFS name");
            return length==name.size() && !std::memcmp(bytes.data()+start,name.data(),length);
        };
        unsigned directory=0;size_t cursor=0;
        while(cursor<path.size()){
            const auto slash=path.find('/',cursor);const auto name=path.substr(cursor,slash==std::string::npos?slash:slash-cursor);
            if(name.empty()||name=="."||name=="..")return 0;
            const bool file=slash==std::string::npos;const auto& entries=file?files:directories;
            unsigned entry=word(directories,size_t(directory)+(file?12:8)),visited=0;bool found=false;
            while(entry!=UINT32_MAX){
                if(++visited>entries.size()/4+1)fail("Cyclic RomFS directory");
                if(matches(entries,entry,file?32:24,name)){if(file)return 1;directory=entry;found=true;break;}
                entry=word(entries,size_t(entry)+4);
            }
            if(!found)return 0;cursor=slash+1;
        }
        return 0;
}
void validate_manifest(State& s){
    const auto& manifest=find(s,manifest_name);
    if(manifest.size>512)fail("Package manifest is oversized");
    std::string text(static_cast<size_t>(manifest.size),'\0');extract(s,manifest,text.data(),text.size());
    unsigned long long romfs=0,block=0,entries=0;unsigned crc=0;int end=0;
    if(std::sscanf(text.c_str(),"CATHERINE_PAK 1\nROMFS_SIZE %llu\nBLOCK_SIZE %llu\nENTRY_COUNT %llu\nDIRECTORY_CRC32 %x\n%n",&romfs,&block,&entries,&crc,&end)!=4 ||
        size_t(end)!=text.size() || !romfs || block!=block_size || entries+1!=s.entries.size() || crc!=directory_crc(s))
        fail("Package manifest/directory mismatch");
    s.romfs_size=romfs;
    const uint64_t blocks=romfs/block_size+(romfs%block_size!=0);
    if(blocks>s.entries.size())fail("Package ROMFS chunk count is invalid");
    for(uint64_t i=0;i<blocks;++i){char name[64];std::snprintf(name,sizeof name,"romfs/blocks/%06llu.bin",static_cast<unsigned long long>(i));
        const Entry& e=find(s,name);if(e.size!=std::min<uint64_t>(block_size,romfs-i*block_size))fail("Package ROMFS chunk length mismatch");
    }
    size_t actual_blocks=0;for(const auto& pair:s.entries)if(pair.first.compare(0,13,"romfs/blocks/")==0)++actual_blocks;
    if(actual_blocks!=blocks)fail("Unexpected package ROMFS chunks");
    for(const char* name:{"main.image","subsdk0.image","subsdk1.image","sdk.image","spirv/results.tsv"})
        if(!find(s,name).size)fail(std::string("Empty required package entry: ")+name);
}
int identify_profile(State& s){
        std::map<uint64_t,std::vector<unsigned char>> blocks;
        auto read=[&](uint64_t offset,uint64_t size){
            if(offset>s.romfs_size||size>s.romfs_size-offset||size>(64u<<20))fail("Invalid RomFS index range");
            std::vector<unsigned char> bytes(size_t(size),0);size_t done=0;
            if(!s.folder.empty()){folder_read_romfs(s,offset,bytes.data(),bytes.size());return bytes;}
            while(done<size){
                uint64_t index=offset/block_size;auto found=blocks.find(index);
                if(found==blocks.end()){
                    char name[64];std::snprintf(name,sizeof name,"romfs/blocks/%06llu.bin",(unsigned long long)index);
                    const auto& entry=find(s,name);if(entry.size!=std::min(block_size,s.romfs_size-index*block_size))fail("Invalid RomFS index block");
                    std::vector<unsigned char> block(size_t(entry.size));extract(s,entry,block.data(),block.size());
                    found=blocks.emplace(index,std::move(block)).first;
                }
                size_t within=size_t(offset%block_size),count=std::min<size_t>(size-done,found->second.size()-within);
                std::memcpy(bytes.data()+done,found->second.data()+within,count);done+=count;offset+=count;
            }
            return bytes;
        };
        auto raw=read(0,80);uint64_t header[10];std::memcpy(header,raw.data(),80);if(header[0]!=80)return -1;
        auto directories=read(header[3],header[4]),files=read(header[7],header[8]);
        bool western=indexed_contains(directories,files,"data/sound_JP/catherineFB.acf");
        bool japanese=indexed_contains(directories,files,"data/system/font/font0.fnt")&&indexed_contains(directories,files,"data/system/image/overlay.png");
        bool asian=indexed_contains(directories,files,"data/movie/C_mov021.usm")&&indexed_contains(directories,files,"data/movie/K_mov021.usm");
        if(unsigned(western)+unsigned(japanese)+unsigned(asian)!=1)return -1;
        s.romfs_directories=std::move(directories);s.romfs_files=std::move(files);
        return s.entries.count("western/main.image")?3:western?0:japanese?1:2;
}
void open_archive(State& s,const wchar_t* supplied,const char* native_path,bool complete=true){
#ifdef _WIN32
    (void)native_path;
    std::wstring path;
    if(supplied)path=supplied;
    else path=(catherine_data_root()/L"assets.pak").wstring();
    s.file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_RANDOM_ACCESS,nullptr);
    if(s.file==INVALID_HANDLE_VALUE){
        const DWORD error=GetLastError();
        if(error==ERROR_FILE_NOT_FOUND||error==ERROR_PATH_NOT_FOUND){
            if(supplied)fail("The specified assets.pak does not exist");
            s.mode=0;return;
        }
        fail("Cannot open assets.pak (Windows error "+std::to_string(error)+")");
    }
    LARGE_INTEGER length;if(!GetFileSizeEx(s.file,&length)||length.QuadPart<22)fail("Package is truncated");s.file_size=uint64_t(length.QuadPart);
#else
    static_assert(sizeof(off_t)>=sizeof(int64_t));
    auto path=native_path?std::filesystem::path(native_path)
                        :supplied?std::filesystem::path(supplied)
                                 :catherine_data_root()/"assets.pak";
    s.file=::open(path.c_str(),O_RDONLY|O_CLOEXEC|O_NONBLOCK);
    if(s.file<0){
        const int error=errno;
        if(error==ENOENT||error==ENOTDIR){
            if(supplied||native_path)fail("The specified assets.pak does not exist");
            s.mode=0;return;
        }
        fail("Cannot open assets.pak: "+std::string(std::strerror(error)));
    }
    struct stat info{};
    if(fstat(s.file,&info)<0||!S_ISREG(info.st_mode))fail("assets.pak is not a readable regular file");
    if(info.st_size<22)fail("Package is truncated");
    s.file_size=static_cast<uint64_t>(info.st_size);
#endif
    s.zip.m_pRead=read_archive;s.zip.m_pIO_opaque=&s;
    if(!mz_zip_reader_init(&s.zip,s.file_size,0))fail("Invalid ZIP/ZIP64 package directory");
    mz_uint count=mz_zip_reader_get_num_files(&s.zip);if(!count||count>1000000)fail("Invalid package entry count");
    for(mz_uint i=0;i<count;++i){mz_zip_archive_file_stat stat{};
        if(!mz_zip_reader_file_stat(&s.zip,i,&stat)||!stat.m_is_supported||stat.m_is_encrypted||stat.m_is_directory||
            stat.m_uncomp_size>max_entry||(stat.m_method!=0&&stat.m_method!=8)||
            mz_zip_reader_get_filename(&s.zip,i,nullptr,0)>sizeof stat.m_filename)
            fail("Unsupported package entry");
        std::string name=stat.m_filename;if(!valid_name(name))fail("Invalid package entry path");
        if(!s.entries.emplace(name,Entry{i,stat.m_uncomp_size,stat.m_crc32,stat.m_method}).second)fail("Duplicate package entry");
    }
    if(complete)validate_manifest(s);
    else {
        const auto& manifest=find(s,manifest_name);if(manifest.size>512)fail("Package manifest is oversized");
        std::string text(size_t(manifest.size),'\0');extract(s,manifest,text.data(),text.size());
        unsigned long long size=0;
        if(std::sscanf(text.c_str(),"CATHERINE_PAK 1\nROMFS_SIZE %llu\n",&size)!=1||!size)fail("Invalid package region metadata");
        s.romfs_size=size;
    }
    try{s.profile=identify_profile(s);}catch(const std::exception&){s.profile=-1;}s.mode=1;
}
int initialize(const wchar_t* supplied,const char* native_path=nullptr){
    State& s=state();
    std::call_once(s.initialized,[&]{
        try{
#ifndef CATHERINE_PAK_TESTING
            if(!supplied&&!native_path&&catherine_alt_build_mode()&&!std::filesystem::exists(catherine_data_root()/"assets.pak")) {
                open_folder(s,catherine_data_root()/"assets");s.profile=identify_profile(s);
            } else
#endif
            open_archive(s,supplied,native_path);
        }catch(const std::exception& e){
            s.failure=e.what();
            s.mode=-1;
            if(s.zip.m_pState)mz_zip_reader_end(&s.zip);
#ifdef _WIN32
            if(s.file!=INVALID_HANDLE_VALUE){
                CloseHandle(s.file);
                s.file=INVALID_HANDLE_VALUE;
            }
#else
            if(s.file>=0){
                close(s.file);
                s.file=-1;
            }
#endif
            s.entries.clear();
        }
    });
    if(s.mode==1)asset_package_ready.store(true,std::memory_order_release);
    if(s.mode<0)last_error=s.failure;return s.mode;
}
State& required(){if(initialize(nullptr)!=1)fail(state().mode<0?state().failure:"assets.pak is absent");return state();}
}
#include "russian_optional_pak.h"
extern "C" int asset_pak_initialize(void){int code=initialize(nullptr);if(code==1)optional_russian::initialize();return code;}
extern "C" int asset_pak_probe_profile(const wchar_t* path,const char* native_path){
    State probe;int profile=-1;
    try {
        open_archive(probe,path,native_path,false);
        profile=probe.profile;
    }catch(const std::exception&){}
    if(probe.zip.m_pState)mz_zip_reader_end(&probe.zip);
    if(probe.inflater)libdeflate_free_decompressor(probe.inflater);
#ifdef _WIN32
    if(probe.file!=INVALID_HANDLE_VALUE)CloseHandle(probe.file);
#else
    if(probe.file>=0)close(probe.file);
#endif
    return profile;
}
extern "C" int asset_pak_initialize_from(const wchar_t* path){int code=initialize(path);if(code==1)optional_russian::initialize();return code;}
#ifndef _WIN32
extern "C" int asset_pak_initialize_from_native_path(const char* path){int code=initialize(nullptr,path);if(code==1)optional_russian::initialize();return code;}
#endif
#ifdef CATHERINE_PAK_TESTING
extern "C" uint64_t asset_pak_decoder_count_for_test(unsigned which){return which==0?asset_decoder_fast_blocks136:which==1?asset_decoder_verified_blocks136:asset_decoder_fallbacks136;}
extern "C" int asset_pak_initialize_for_test(const wchar_t* path){return initialize(path);}
extern "C" int asset_folder_initialize_for_test(const wchar_t* path){
    auto& s=state();std::call_once(s.initialized,[&]{try{open_folder(s,std::filesystem::path(path));s.profile=identify_profile(s);}
        catch(const std::exception& e){s.failure=e.what();s.mode=-1;}});
    if(s.mode<0)last_error=s.failure;return s.mode;
}
#endif
extern "C" const char* asset_pak_error(void){return last_error.c_str();}
extern "C" int asset_pak_peek_profile(void){return asset_package_ready.load(std::memory_order_acquire)?state().profile:0;}
extern "C" uint64_t asset_pak_peek_romfs_size(void){return asset_package_ready.load(std::memory_order_acquire)?state().romfs_size:0;}
extern "C" int asset_pak_peek_contains(const char* name){return name&&asset_package_ready.load(std::memory_order_acquire)&&state().entries.find(name)!=state().entries.end();}
extern "C" void asset_pak_free(void* allocation){std::free(allocation);}
extern "C" int asset_pak_read(const char* name,void* output,size_t size){try{auto& s=required();std::lock_guard guard(s.lock);extract(s,find(s,name),output,size);return 1;}catch(const std::exception& e){last_error=e.what();return 0;}}
extern "C" int asset_pak_contains(const char* name){try{auto& s=required();std::lock_guard guard(s.lock);return name&&s.entries.find(name)!=s.entries.end();}catch(const std::exception& e){last_error=e.what();return 0;}}
extern "C" int asset_pak_read_alloc(const char* name,void** output,size_t* size){
    if(!output||!size)return 0;*output=nullptr;*size=0;
    try{auto& s=required();std::lock_guard guard(s.lock);const Entry& e=find(s,name);
        void* data=std::malloc(static_cast<size_t>(std::max<uint64_t>(1,e.size)));if(!data)fail("Out of memory reading package entry");
        try{extract(s,e,data,static_cast<size_t>(e.size));}catch(...){std::free(data);throw;}
        *output=data;*size=static_cast<size_t>(e.size);return 1;
    }catch(const std::exception& e){last_error=e.what();return 0;}
}
extern "C" uint64_t asset_pak_romfs_size(void){try{auto& s=required();optional_russian::initialize();return optional_russian::reader().ready?optional_russian::reader().length:s.romfs_size;}catch(const std::exception& e){last_error=e.what();return 0;}}
static int asset_pak_read_romfs_base(void* output,uint64_t offset,size_t count){try{
    auto& s=required();if(offset>s.romfs_size||count>s.romfs_size-offset||(!output&&count))fail("ROMFS read outside package image");
    std::lock_guard guard(s.lock);size_t done=0;
    while(done<count){uint64_t position=offset+done,index=position/block_size;CachedBlock* cached=nullptr;
        for(auto& candidate:s.cache)if(candidate.index==index){cached=&candidate;break;}
        if(!cached){cached=&*std::min_element(s.cache.begin(),s.cache.end(),[](const auto& a,const auto& b){return a.last<b.last;});
            cached->index=UINT64_MAX;cached->last=0;char name[64];std::snprintf(name,sizeof name,"romfs/blocks/%06llu.bin",static_cast<unsigned long long>(index));
            if(!s.folder.empty()) {
                cached->bytes.resize(static_cast<size_t>(std::min<uint64_t>(block_size,s.romfs_size-index*block_size)));
                folder_read_romfs(s,index*block_size,cached->bytes.data(),cached->bytes.size());
            } else {
                const Entry& e=find(s,name);cached->bytes.resize(static_cast<size_t>(e.size));extract(s,e,cached->bytes.data(),cached->bytes.size());
            }
            cached->index=index;
        }
        cached->last=++s.tick;size_t within=size_t(position%block_size),take=std::min(count-done,cached->bytes.size()-within);
        std::memcpy(static_cast<unsigned char*>(output)+done,cached->bytes.data()+within,take);done+=take;
    }
    return 1;
}catch(const std::exception& e){last_error=e.what();return 0;}}

extern "C" int asset_pak_romfs_file_exists(const char* relative) {
    try {
        if(!relative || !*relative || std::strlen(relative)>1024)return 0;
        std::string path(relative);if(path.front()=='/' || path.find('\\')!=std::string::npos || path.find(':')!=std::string::npos)return 0;
        auto& s=required();
        std::call_once(s.romfs_indexed,[&]{
            if(!s.romfs_directories.empty()&&!s.romfs_files.empty())return;
            uint64_t header[10];if(!asset_pak_read_romfs(header,0,sizeof header) || header[0]!=80)fail("Invalid RomFS directory header");
            for(unsigned index:{3u,7u})if(header[index+1]>(64u<<20) || header[index]>s.romfs_size || header[index+1]>s.romfs_size-header[index])fail("RomFS directory outside image");
            s.romfs_directories.resize(size_t(header[4]));s.romfs_files.resize(size_t(header[8]));
            if(!asset_pak_read_romfs(s.romfs_directories.data(),header[3],s.romfs_directories.size()) || !asset_pak_read_romfs(s.romfs_files.data(),header[7],s.romfs_files.size()))fail("Cannot read RomFS directory");
        });
        return indexed_contains(s.romfs_directories,s.romfs_files,path);
    }catch(const std::exception& e){last_error=e.what();return -1;}
}

extern "C" void catherine_movie_log_error(unsigned id,const char* reason) {
    static std::mutex logging;std::lock_guard guard(logging);
    const int language=catherine_text_language_index();const char* folder=id>299?"movie2":"movie";
    char usual[80],regional[80];std::snprintf(usual,sizeof usual,"data/%s/mov%03u.usm",folder,id);
    std::snprintf(regional,sizeof regional,"data/%s/%s_mov%03u.usm",folder,language==7?"K":"C",id);
    const auto now=std::time(nullptr);const auto* utc=std::gmtime(&now);
    std::ofstream output(catherine_data_root()/"movie-errors.log",std::ios::app);
    if(utc)output<<std::put_time(utc,"%Y-%m-%dT%H:%M:%SZ")<<' ';
    output<<"movie="<<id<<" language="<<(language==7?"ko":language==6?"zh-TW":language==5?"ja":"western")<<" normal="<<usual;
    if(language>=6)output<<" fallback="<<regional;
    output<<" action=skip reason="<<(reason?reason:"unknown movie failure")<<'\n';
    std::fprintf(stderr,"Movie %u skipped: %s (see movie-errors.log)\n",id,reason?reason:"unknown failure");
}

extern "C" int catherine_movie_asset_route(unsigned id,int report) {
    if(!id || asset_pak_initialize()!=1)return 0;
    const char* folder=id>299?"movie2":"movie";char path[80];
    std::snprintf(path,sizeof path,"data/%s/mov%03u.usm",folder,id);
    const int normal=asset_pak_romfs_file_exists(path);if(normal==1)return 0;
    const int language=catherine_text_language_index();int fallback=0;
    if(language==6||language==7){
        std::snprintf(path,sizeof path,"data/%s/%c_mov%03u.usm",folder,language==7?'K':'C',id);
        fallback=asset_pak_romfs_file_exists(path);if(fallback==1)return 1;
    }
    if(report)catherine_movie_log_error(id,normal<0||fallback<0?"movie directory could not be read":"normal and selected-language movie files are unavailable");
    return -1;
}

extern "C" int asset_pak_read_romfs(void* output,uint64_t offset,size_t count){try{
    optional_russian::initialize();
    if(optional_russian::read(output,offset,count))return 1;
    return asset_pak_read_romfs_base(output,offset,count);
}catch(const std::exception& e){last_error=e.what();return 0;}}
extern "C" int asset_pak_russian_present(void){
    try{
        return std::filesystem::exists(catherine_data_root()/"Russian.pak") ||
               std::filesystem::exists(catherine_executable_root()/"Russian.pak");
    }catch(...){return 0;}
}
extern "C" int asset_pak_russian_available(void){return optional_russian::reader().ready;}
extern "C" int asset_pak_russian_asset(uint64_t offset,void** output,size_t* size){
    if(!output||!size)return 0;*output=nullptr;*size=0;
    try{auto& r=optional_russian::reader();if(!r.ready)return 0;std::lock_guard guard(r.lock);
        for(const auto& row:r.legacy)if(row.at==offset){const auto& bytes=optional_russian::asset(r,row.id);auto p=std::malloc(bytes.size());if(!p)fail("Out of memory reading Russian resource");std::memcpy(p,bytes.data(),bytes.size());*output=p;*size=bytes.size();return 1;}
    }catch(const std::exception& e){last_error=e.what();}return 0;
}
extern "C" int asset_pak_russian_main(void** output,size_t* size){
    if(!output||!size)return 0;*output=nullptr;*size=0;
    try{auto& r=optional_russian::reader();if(!r.ready)return 0;
        void* allocation=nullptr;size_t length=0;if(!asset_pak_read_alloc("main.image",&allocation,&length))return 0;
        std::unique_ptr<void,decltype(&std::free)> owned(allocation,std::free);auto* bytes=static_cast<unsigned char*>(allocation);
        if(length!=63758336||libdeflate_crc32(0,bytes,length)!=r.main_before)fail("Russian translation requires the canonical game module");
        std::lock_guard guard(r.lock);auto edits=optional_russian::entry(r,"runtime/main.edits");
        if(edits.size()<12||std::memcmp(edits.data(),"CATRED01",8))fail("Invalid Russian module data edits");
        optional_russian::Cursor c{edits.data()+8,edits.size()-8};auto count=c.count(100000);
        for(unsigned i=0;i<count;++i){auto at=c.number(4),n=c.number(4);if(at<0x5ca000||at>length||n>length-at||n>c.left)fail("Russian module edit is outside initialized data");std::memcpy(bytes+at,c.p,n);c.p+=n;c.left-=n;}
        if(c.left||libdeflate_crc32(0,bytes,length)!=r.main_after)fail("Russian module data edits failed checksum verification");
        // Rebase the translated data view's native relative pointers to this
        // owned allocation. The live canonical executable remains untouched.
        auto word32=[&](size_t at){return optional_russian::little32(bytes+at);};auto word64=[&](size_t at){return optional_russian::little64(bytes+at);};
        size_t mod=word32(4),dynamic=mod+word32(mod+4);std::map<uint64_t,uint64_t> tags;
        for(unsigned i=0;i<4096;++i){if(dynamic>length-16)fail("Invalid module dynamic table");auto tag=word64(dynamic),value=word64(dynamic+8);dynamic+=16;if(!tag)break;tags[tag]=value;}
        for(auto pair:{std::pair<unsigned,unsigned>{7,8},{23,2}}){uint64_t at=tags[pair.first],n=tags[pair.second];if(at>length||n>length-at||n%24)fail("Invalid module relocation range");
            for(uint64_t end=at+n;at<end;at+=24){uint64_t target=word64(at),info=word64(at+8),addend=word64(at+16);if(info!=1027||target>length-8||addend>=length)continue;uint64_t pointer=uint64_t(uintptr_t(bytes))+addend;std::memcpy(bytes+target,&pointer,8);}}
        *output=owned.release();*size=length;return 1;
    }catch(const std::exception& e){last_error=e.what();return 0;}
}

extern "C" const void* asset_pak_russian_font(void){
    try{auto& r=optional_russian::reader();if(!r.ready)return nullptr;std::lock_guard guard(r.lock);
        if(r.font.empty())for(unsigned i=0;i<r.assets.size();++i){const auto& path=r.assets[i].entry;if(path.size()>=8&&path.substr(path.size()-8)==".ttf.zst"){r.font=optional_russian::asset(r,i);break;}}
        return r.font.empty()?nullptr:r.font.data();
    }catch(const std::exception& e){last_error=e.what();return nullptr;}
}

extern "C" int asset_pak_russian_inner_path(const char* path){
    const auto& r=optional_russian::reader();if(!r.ready||!path)return 0;std::string name(path);
    for(char& c:name)if(c>='A'&&c<='Z')c+=32;
    return std::binary_search(r.inner_paths.begin(),r.inner_paths.end(),name);
}
