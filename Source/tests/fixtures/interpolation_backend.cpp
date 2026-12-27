// Controlled C API fixture. It deliberately rejects GPU graphs and pads rows.
#include "../../third_party/open-svpflow/include/open_svpflow.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <vector>
#define API extern "C" __declspec(dllexport)
struct osvp_context {};
struct osvp_clip {
    osvp_video_info info{};
    osvp_read read=nullptr;
    osvp_release release=nullptr;
    void* user=nullptr;
    osvp_clip* source=nullptr;
    unsigned intervals=0;
};
struct osvp_frame {
    std::vector<uint8_t> planes[3];
    ptrdiff_t strides[3]{};
};
static std::atomic<int> failure{0},hosts{0},clips{0},frames{0},gpu{0},cpu{0};
static std::vector<osvp_clip*> retired;
API void fixture_fail(int n){failure=n;}
API int fixture_stat(int n){return n==0?int(hosts):n==1?int(clips):n==2?int(frames):n==3?int(gpu):int(cpu);}
API osvp_context* osvp_create(const char* directory){if(!directory||!directory[0])return nullptr;++hosts;return new osvp_context;}
API void osvp_destroy(osvp_context* p){if(p){
    for(auto* source:retired){source->release(source->user);delete source;}retired.clear();
    --hosts;delete p;
}}
API void osvp_set_threads(int){}
API osvp_clip* osvp_source(const osvp_context*,const osvp_video_info* info,osvp_read read,osvp_release release,void* user){
    if(failure==1||info->format!=OSVP_YUV420P8||info->num_frames!=2||info->fps_num!=30||info->fps_den!=1)return nullptr;
    auto* p=new osvp_clip;p->info=*info;p->read=read;p->release=release;p->user=user;++clips;return p;
}
API osvp_clip* osvp_smooth_fps(const osvp_context*,const osvp_clip* source,const char* super,const char* analyse,const char* options,int32_t half){
    if(std::strstr(super,"gpu:1")){++gpu;return nullptr;}
    ++cpu;
    if(failure==2||std::strcmp(super,"{gpu:0,pel:1}")||std::strcmp(analyse,"{}")||half!=1)return nullptr;
    unsigned intervals=0;
    if(std::sscanf(options,"{rate:{num:%u,den:1},algo:13,scene:{mode:0,limits:{zero:0,blocks:15}}}",&intervals)!=1||intervals<2||intervals>16)return nullptr;
    auto* p=new osvp_clip;p->info=source->info;p->source=const_cast<osvp_clip*>(source);p->intervals=intervals;++clips;return p;
}
API void osvp_clip_free(osvp_clip* p){if(p){
    --clips;
    if(p->release&&failure==7){retired.push_back(p);return;}
    if(p->release)p->release(p->user);delete p;
}}
API int fixture_retired_sample(){
    if(retired.empty())return -1;
    auto* p=retired.front();std::vector<uint8_t> data(size_t(p->info.width)*p->info.height*3/2);
    uint8_t* planes[]={data.data(),data.data()+size_t(p->info.width)*p->info.height,data.data()+size_t(p->info.width)*p->info.height*5/4};
    ptrdiff_t strides[]={p->info.width,p->info.width/2,p->info.width/2};
    if(p->read(p->user,0,planes,strides))return -1;
    return planes[0][0]|(planes[1][0]<<8)|(planes[2][0]<<16);
}
API const osvp_frame* osvp_get_frame(const osvp_clip* clip,int32_t n){
    if(failure==3)return nullptr;
    auto* f=new osvp_frame;++frames;
    std::vector<uint8_t> left[3],right[3];uint8_t *a[3],*b[3];
    for(unsigned p=0;p<3;++p){
        const unsigned width=unsigned(clip->info.width)>>(p?1:0),height=unsigned(clip->info.height)>>(p?1:0);
        f->strides[p]=width+8;left[p].resize(f->strides[p]*height,0xee);right[p]=left[p];f->planes[p]=left[p];a[p]=left[p].data();b[p]=right[p].data();
    }
    auto* src=clip->source;ptrdiff_t strides[3];std::memcpy(strides,f->strides,sizeof strides);
    if(failure==6)strides[1]=clip->info.width/2-1;
    if(src->read(src->user,0,a,strides)||src->read(src->user,1,b,strides)){--frames;delete f;return nullptr;}
    for(unsigned p=0;p<3;++p)for(size_t i=0;i<f->planes[p].size();++i)
        f->planes[p][i]=uint8_t((unsigned(left[p][i])*(clip->intervals-n)+unsigned(right[p][i])*n+clip->intervals/2)/clip->intervals);
    if(failure==4)f->strides[2]=0;
    return f;
}
API const uint8_t* osvp_frame_data(const osvp_frame* f,int32_t plane){return failure==5&&plane==2?nullptr:f->planes[plane].data();}
API ptrdiff_t osvp_frame_stride(const osvp_frame* f,int32_t plane){return f->strides[plane];}
#ifndef FAKE_OMIT_FRAME_FREE
API void osvp_frame_free(const osvp_frame* f){if(f){--frames;delete f;}}
#endif
