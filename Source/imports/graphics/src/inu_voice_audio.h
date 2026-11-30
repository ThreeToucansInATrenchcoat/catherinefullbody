#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "../../../platform/launcher_paths.h"
#include "inu_voice_index.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <random>
#include <vector>

namespace catherine::inu {
using BarkBank=std::vector<std::vector<int16_t>>;
inline BarkBank read_barks(const std::filesystem::path& path) {
    std::ifstream file(path,std::ios::binary);char magic[8];uint32_t rate=0,count=0;
    if(!file.read(magic,8)||std::memcmp(magic,"INUBARK1",8)||
       !file.read(reinterpret_cast<char*>(&rate),4)||rate!=48000||
       !file.read(reinterpret_cast<char*>(&count),4)||count<5||count>10)return {};
    BarkBank result(count);
    for(auto& bark:result) {
        uint32_t frames=0;if(!file.read(reinterpret_cast<char*>(&frames),4)||!frames||frames>144000)return {};
        bark.resize(frames);
        if(!file.read(reinterpret_cast<char*>(bark.data()),frames*2))return {};
    }
    if(file.peek()!=std::char_traits<char>::eof())return {};
    return result;
}
class VoiceAudio {
    struct Decoder {uintptr_t handle=0;unsigned rate=0,channels=0,clip=0;uint64_t frame=0,age=0;bool barking=false;};
    std::array<Decoder,128> decoders{};
    BarkBank bank;
    std::filesystem::path path;
    bool loaded=false;
    uint64_t generation=0;
    std::mt19937 random;
    std::mutex mutex;
public:
    explicit VoiceAudio(std::filesystem::path source):path(std::move(source)),random(std::random_device{}()){}
    VoiceAudio(BarkBank source,unsigned seed):bank(std::move(source)),loaded(true),random(seed){}
    // Register all voice decoders, so changing language during a paused line
    // also takes effect on resume. Unknown/reused music and SFX handles clear it.
    void start(uintptr_t handle,unsigned rate,unsigned channels,bool voice) {
        if(!handle)return;
        std::lock_guard lock(mutex);Decoder* slot=nullptr;
        for(auto& entry:decoders) {
            if(entry.handle==handle){slot=&entry;break;}
            if(!slot&&!entry.handle)slot=&entry;
        }
        if(!slot)slot=&*std::min_element(decoders.begin(),decoders.end(),[](auto& a,auto& b){return a.age<b.age;});
        *slot={};
        if(voice&&rate>=8000&&rate<=192000&&channels&&channels<=8)*slot={handle,rate,channels,0,0,++generation,false};
    }
    void header(uintptr_t handle,const void* a,unsigned na,const void* b,unsigned nb) {
        if((na&&!a)||(nb&&!b)||na>INT32_MAX||nb>INT32_MAX||uint64_t(na)+nb<4)return;
        uint8_t magic[4];const unsigned first_magic=std::min(na,4u);
        if(first_magic)std::memcpy(magic,a,first_magic);
        if(first_magic<4)std::memcpy(magic+first_magic,b,4-first_magic);
        if((magic[0]&127)!='H'||(magic[1]&127)!='C'||(magic[2]&127)!='A'||(magic[3]&127))return;
        // Calls for subsequent compressed blocks must retain the current clip.
        bool voice=false;unsigned rate=0,channels=0;
        if(uint64_t(na)+nb>=96) {
            uint8_t bytes[96];const unsigned first=std::min(na,96u);
            if(first)std::memcpy(bytes,a,first);if(first<96)std::memcpy(bytes+first,b,96-first);
            uint64_t hash=14695981039346656037ull;for(auto c:bytes)hash=(hash^c)*1099511628211ull;
            voice=std::binary_search(std::begin(catherine_inu_voice_headers),std::end(catherine_inu_voice_headers),hash);
            channels=bytes[12];rate=(unsigned(bytes[13])<<16)|(unsigned(bytes[14])<<8)|bytes[15];
        }
        start(handle,rate,channels,voice);
    }
    // Keep CRI's sample count, voice gain, spatial routing and completion timing.
    // Play one bark, then silence the remainder of the original spoken line.
    bool pcm(uintptr_t handle,const void* planes,unsigned frames,bool enabled) {
        if(!planes||frames>128)return false;
        std::lock_guard lock(mutex);
        for(auto& entry:decoders)if(entry.handle==handle&&handle) {
            if(!enabled){entry.barking=false;return false;}
            if(!loaded){loaded=true;bank=read_barks(path);}
            if(bank.empty())return false;
            if(!entry.barking) {
                entry.clip=std::uniform_int_distribution<unsigned>(0,unsigned(bank.size()-1))(random);
                entry.frame=0;entry.barking=true;
                if(std::getenv("CATHERINE_INU_AUDIO_TRACE"))std::fprintf(stderr,"Inu voice: bark=%u rate=%u channels=%u\n",entry.clip+1,entry.rate,entry.channels);
            }
            std::array<float*,8> output{};std::memcpy(output.data(),planes,sizeof(float*)*entry.channels);
            for(unsigned channel=0;channel<entry.channels;++channel)if(!output[channel])return false;
            const auto& clip=bank[entry.clip];
            for(unsigned i=0;i<frames;++i) {
                const uint64_t position=(entry.frame+i)*48000;
                const uint64_t at=position/entry.rate;float value=0;
                if(at<clip.size()) {
                    const float fraction=float(position%entry.rate)/entry.rate;
                    const float next=at+1<clip.size()?clip[size_t(at+1)]:0;
                    value=(clip[size_t(at)]*(1-fraction)+next*fraction)/32768.f;
                }
                for(unsigned channel=0;channel<entry.channels;++channel)output[channel][i]=value;
            }
            entry.frame+=frames;return true;
        }
        return false;
    }
};
}
