// Catherine's NV12 adapter for the separately distributed open-svpflow backend.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cwchar>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "../third_party/open-svpflow/include/open_svpflow.h"

#define EXPORT extern "C" __declspec(dllexport)
namespace {
struct Api {
    HMODULE module=nullptr;
#define API(name) decltype(&osvp_##name) name=nullptr
    API(create);API(destroy);API(set_threads);API(source);API(smooth_fps);
    API(clip_free);API(get_frame);API(frame_data);API(frame_stride);API(frame_free);
#undef API
    ~Api(){if(module)FreeLibrary(module);}
    bool load(const std::wstring& directory) {
        module=LoadLibraryExW((directory+L"open_svpflow.dll").c_str(),nullptr,
            LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR|LOAD_LIBRARY_SEARCH_SYSTEM32);
        if(!module)return false;
#define LOAD(name) name=reinterpret_cast<decltype(name)>(GetProcAddress(module,"osvp_" #name));if(!name)return false
        LOAD(create);LOAD(destroy);LOAD(set_threads);LOAD(source);LOAD(smooth_fps);
        LOAD(clip_free);LOAD(get_frame);LOAD(frame_data);LOAD(frame_stride);LOAD(frame_free);
#undef LOAD
        return true;
    }
};
struct Context {
    Api api;
    osvp_context* host=nullptr;
    osvp_clip *source=nullptr,*smooth=nullptr;
    std::mutex mutex;
    uint32_t width=0,height=0;
    unsigned intervals=0;
    bool gpu=true;
    void clear() {
        // Release dependent clips before their source and its callback storage.
        if(smooth)api.clip_free(smooth);
        if(source)api.clip_free(source);
        smooth=source=nullptr;intervals=0;
    }
    ~Context(){clear();if(host)api.destroy(host);}
};
struct Pair {
    std::vector<uint8_t> left,right;
    uint32_t width,height;
};
std::wstring directory() {
    HMODULE self=nullptr;
    if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
        reinterpret_cast<LPCWSTR>(&directory),&self))return {};
    wchar_t path[32768];const DWORD n=GetModuleFileNameW(self,path,32768);
    if(!n||n>=32768)return {};
    const auto slash=std::wcsrchr(path,L'\\');
    return slash?std::wstring(path,slash+1):std::wstring{};
}
std::string utf8(const std::wstring& path) {
    const int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),int(path.size()),nullptr,0,nullptr,nullptr);
    if(n<=0)return {};
    std::string result(size_t(n),'\0');
    if(WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,path.data(),int(path.size()),result.data(),n,nullptr,nullptr)!=n)return {};
    return result;
}
int32_t read_pair(void* user,int32_t n,uint8_t* const planes[3],const ptrdiff_t strides[3]) {
    const auto& c=*static_cast<const Pair*>(user);
    if(n<0||n>1||!planes||!strides)return 1;
    for(unsigned p=0;p<3;++p)if(!planes[p]||strides[p]<ptrdiff_t(p?c.width/2:c.width))return 1;
    const auto* pixels=(n?c.right:c.left).data();
    for(unsigned y=0;y<c.height;++y)std::memcpy(planes[0]+y*strides[0],pixels+size_t(y)*c.width,c.width);
    const auto* uv=pixels+size_t(c.width)*c.height;
    for(unsigned y=0;y<c.height/2;++y)for(unsigned x=0;x<c.width/2;++x) {
        planes[1][y*strides[1]+x]=uv[size_t(y)*c.width+2*x];
        planes[2][y*strides[2]+x]=uv[size_t(y)*c.width+2*x+1];
    }
    return 0; // open-svpflow callbacks return zero on success.
}
void release_pair(void* user){delete static_cast<Pair*>(user);}
}

EXPORT void* catherine_interpolation_open() {
    try {
        auto c=std::make_unique<Context>();const auto folder=directory();
        if(folder.empty()||!c->api.load(folder))return nullptr;
        const auto path=utf8(folder);if(path.empty())return nullptr;
        c->api.set_threads(2);
        c->host=c->api.create(path.c_str());
        return c->host?c.release():nullptr;
    } catch(...) {return nullptr;}
}
EXPORT int catherine_interpolation_begin_nv12(void* handle,const uint8_t* left,const uint8_t* right,
        uint32_t width,uint32_t height,unsigned intervals) {
    if(!handle)return 0;
    auto& c=*static_cast<Context*>(handle);std::lock_guard guard(c.mutex);
    c.clear();
    if(!left||!right||width<2||height<2||width>4096||height>2304||((width|height)&1)||intervals<2||intervals>16)return 0;
    try {
        const size_t bytes=size_t(width)*height*3/2;
        auto pair=std::make_unique<Pair>();pair->width=width;pair->height=height;
        pair->left.assign(left,left+bytes);pair->right.assign(right,right+bytes);
        c.width=width;c.height=height;
        const osvp_video_info info{OSVP_YUV420P8,int32_t(width),int32_t(height),30,1,2};
        // The backend may retain work after a clip is freed. Its release
        // callback owns this immutable pair, independently of the context.
        c.source=c.api.source(c.host,&info,read_pair,release_pair,pair.get());
        if(!c.source)return 0;
        pair.release();
        char options[128];std::snprintf(options,sizeof options,
            "{rate:{num:%u,den:1},algo:13,scene:{mode:0,limits:{zero:0,blocks:15}}}",intervals);
        if(c.gpu)c.smooth=c.api.smooth_fps(c.host,c.source,"{gpu:1,pel:1,lean:true}","{gpu:1,exact:false}",options,1);
        if(!c.smooth){c.gpu=false;c.smooth=c.api.smooth_fps(c.host,c.source,"{gpu:0,pel:1}","{}",options,1);}
        if(!c.smooth){c.clear();return 0;}
        c.intervals=intervals;
        return 1;
    } catch(...) {c.clear();return 0;}
}
EXPORT int catherine_interpolation_frame_nv12(void* handle,unsigned phase,uint8_t* output) {
    if(!handle||!output)return 0;
    auto& c=*static_cast<Context*>(handle);std::lock_guard guard(c.mutex);
    if(!c.smooth||!phase||phase>=c.intervals)return 0;
    const auto* frame=c.api.get_frame(c.smooth,int32_t(phase));if(!frame)return 0;
    const auto release=[&c](const osvp_frame* p){c.api.frame_free(p);};
    std::unique_ptr<const osvp_frame,decltype(release)> owner(frame,release);
    const uint8_t* planes[3];ptrdiff_t strides[3];
    for(unsigned p=0;p<3;++p) {
        planes[p]=c.api.frame_data(frame,int32_t(p));strides[p]=c.api.frame_stride(frame,int32_t(p));
        if(!planes[p]||strides[p]<ptrdiff_t(p?c.width/2:c.width))return 0;
    }
    for(unsigned y=0;y<c.height;++y)std::memcpy(output+size_t(y)*c.width,planes[0]+y*strides[0],c.width);
    auto* uv=output+size_t(c.width)*c.height;
    for(unsigned y=0;y<c.height/2;++y)for(unsigned x=0;x<c.width/2;++x) {
        uv[size_t(y)*c.width+2*x]=planes[1][y*strides[1]+x];
        uv[size_t(y)*c.width+2*x+1]=planes[2][y*strides[2]+x];
    }
    return 1;
}
EXPORT void catherine_interpolation_close(void* handle) {delete static_cast<Context*>(handle);}
