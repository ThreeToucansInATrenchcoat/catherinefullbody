#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <vector>
#include "launcher_paths.h"
#ifdef _WIN32
#include <windows.h>
#include <wincodec.h>
#pragma comment(lib,"windowscodecs.lib")
#else
#include <cairo/cairo.h>
#include <SDL2/SDL.h>
#endif

namespace catherine::screenshot {
inline bool write_png(const std::filesystem::path& path,unsigned width,unsigned height,const std::vector<uint8_t>& rgba){
#ifdef _WIN32
    const HRESULT initialized=CoInitializeEx(nullptr,COINIT_MULTITHREADED);
    IWICImagingFactory* factory=nullptr;IWICStream* stream=nullptr;IWICBitmapEncoder* encoder=nullptr;
    IWICBitmapFrameEncode* frame=nullptr;IPropertyBag2* properties=nullptr;
    HRESULT hr=CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory));
    if(SUCCEEDED(hr))hr=factory->CreateStream(&stream);
    if(SUCCEEDED(hr))hr=stream->InitializeFromFilename(path.c_str(),GENERIC_WRITE);
    if(SUCCEEDED(hr))hr=factory->CreateEncoder(GUID_ContainerFormatPng,nullptr,&encoder);
    if(SUCCEEDED(hr))hr=encoder->Initialize(stream,WICBitmapEncoderNoCache);
    if(SUCCEEDED(hr))hr=encoder->CreateNewFrame(&frame,&properties);
    if(SUCCEEDED(hr))hr=frame->Initialize(properties);
    if(SUCCEEDED(hr))hr=frame->SetSize(width,height);
    WICPixelFormatGUID format=GUID_WICPixelFormat24bppBGR;
    if(SUCCEEDED(hr))hr=frame->SetPixelFormat(&format);
    if(SUCCEEDED(hr)&&!IsEqualGUID(format,GUID_WICPixelFormat24bppBGR))hr=E_FAIL;
    std::vector<uint8_t> bgr;
    if(SUCCEEDED(hr)){
        bgr.resize(size_t(width)*height*3);
        for(size_t i=0;i<size_t(width)*height;++i){bgr[i*3]=rgba[i*4+2];bgr[i*3+1]=rgba[i*4+1];bgr[i*3+2]=rgba[i*4];}
        hr=frame->WritePixels(height,width*3,UINT(bgr.size()),bgr.data());
    }
    if(SUCCEEDED(hr))hr=frame->Commit();
    if(SUCCEEDED(hr))hr=encoder->Commit();
    if(properties)properties->Release();if(frame)frame->Release();if(encoder)encoder->Release();
    if(stream)stream->Release();if(factory)factory->Release();if(SUCCEEDED(initialized))CoUninitialize();
    return SUCCEEDED(hr);
#else
    std::vector<uint8_t> argb(rgba.size());
    for(size_t i=0;i<rgba.size();i+=4){argb[i]=rgba[i+2];argb[i+1]=rgba[i+1];argb[i+2]=rgba[i];argb[i+3]=255;}
    auto* surface=cairo_image_surface_create_for_data(argb.data(),CAIRO_FORMAT_ARGB32,int(width),int(height),int(width*4));
    const auto status=cairo_surface_write_to_png(surface,path.string().c_str());cairo_surface_destroy(surface);return status==CAIRO_STATUS_SUCCESS;
#endif
}
inline const std::vector<uint8_t>& shutter_wav(){
    static const auto wav=[] {
        constexpr unsigned count=4800,rate=48000;std::vector<uint8_t> result(44+count*2);
        auto put=[&](unsigned at,unsigned value,unsigned bytes){for(unsigned n=0;n<bytes;++n)result[at+n]=uint8_t(value>>(n*8));};
        std::memcpy(result.data(),"RIFF",4);put(4,unsigned(result.size()-8),4);std::memcpy(result.data()+8,"WAVEfmt ",8);
        put(16,16,4);put(20,1,2);put(22,1,2);put(24,rate,4);put(28,rate*2,4);put(32,2,2);put(34,16,2);
        std::memcpy(result.data()+36,"data",4);put(40,count*2,4);uint32_t noise=0x21da91;
        for(unsigned n=0;n<count;++n){
            noise^=noise<<13;noise^=noise>>17;noise^=noise<<5;
            const float t=float(n)/rate,second=std::max(0.f,t-.045f);
            const float envelope=std::exp(-110.f*t)+(t>=.045f?.65f*std::exp(-150.f*second):0.f);
            const float sample=std::clamp((float(int(noise&65535)-32768)/32768.f*.7f+std::sin(t*21000.f)*.3f)*envelope,-1.f,1.f);
            put(44+n*2,uint16_t(int16_t(sample*18000.f)),2);
        }return result;
    }();return wav;
}
inline void shutter_sound(){
    if(std::getenv("NX_MUTE"))return;
    const auto& wav=shutter_wav();
#ifdef _WIN32
    using Play=BOOL(WINAPI*)(LPCWSTR,HMODULE,DWORD);
    static auto play=[] {const auto module=LoadLibraryW(L"winmm.dll");return module?reinterpret_cast<Play>(GetProcAddress(module,"PlaySoundW")):nullptr;}();
    if(play)play(reinterpret_cast<LPCWSTR>(wav.data()),nullptr,0x00000007u); // MEMORY | ASYNC | NODEFAULT
#else
    static SDL_AudioDeviceID device=0;
    if(!device){SDL_AudioSpec requested{};requested.freq=48000;requested.format=AUDIO_S16LSB;requested.channels=1;requested.samples=512;device=SDL_OpenAudioDevice(nullptr,0,&requested,nullptr,0);}
    if(device){SDL_ClearQueuedAudio(device);SDL_QueueAudio(device,wav.data()+44,Uint32(wav.size()-44));SDL_PauseAudioDevice(device,0);}
#endif
}
}
