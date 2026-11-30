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
struct BarkPart {unsigned clip;uint64_t begin,end;};
struct BarkChain {
    std::vector<BarkPart> parts;
    uint64_t target=0,nominal=0;
};
inline uint64_t voice_frame_count(const uint8_t* header) {
    // HCA fmt: 1024 samples/block, minus encoder delay and end padding.
    const uint64_t blocks=(uint64_t(header[16])<<24)|(uint64_t(header[17])<<16)|(uint64_t(header[18])<<8)|header[19];
    const unsigned trim=(unsigned(header[20])<<8)|header[21];
    const unsigned padding=(unsigned(header[22])<<8)|header[23];
    return blocks*1024>trim+padding?blocks*1024-trim-padding:0;
}
inline BarkChain plan_barks(const BarkBank& bank,uint64_t target,std::mt19937& random) {
    BarkChain plan;plan.target=target;
    if(bank.empty()||bank.size()>10||!target||target>48000ull*600)return plan;
    // Find the closest combination that fits, on a 1 ms grid. Each coin
    // includes a nominal 40 ms breath; the final breath is excluded.
    constexpr unsigned quantum=48,gap=40;
    const unsigned goal=unsigned(target/quantum)+gap;
    std::vector<unsigned> coins;for(const auto& bark:bank) {
        if(bark.empty()||bark.size()>144000)return plan;
        coins.push_back(unsigned((bark.size()+quantum-1)/quantum)+gap);
    }
    std::vector<uint16_t> reachable(goal+1);reachable[0]=0x8000;
    for(unsigned at=1;at<=goal;++at)for(unsigned clip=0;clip<coins.size();++clip)
        if(at>=coins[clip]&&reachable[at-coins[clip]])reachable[at]|=uint16_t(1u<<clip);
    unsigned best=goal;while(best&&!reachable[best])--best;
    std::vector<unsigned> clips;
    for(unsigned at=best;at;) {
        std::array<unsigned,10> options{};unsigned count=0;
        for(unsigned clip=0;clip<coins.size();++clip)if(reachable[at]&(1u<<clip))options[count++]=clip;
        const unsigned clip=options[std::uniform_int_distribution<unsigned>(0,count-1)(random)];
        clips.push_back(clip);at-=coins[clip];
    }
    if(clips.empty()) {
        // A very short interjection can be shorter than every recording.
        const auto shortest=std::min_element(bank.begin(),bank.end(),[](auto& a,auto& b){return a.size()<b.size();});
        clips.push_back(unsigned(shortest-bank.begin()));
    }
    std::shuffle(clips.begin(),clips.end(),random);
    uint64_t samples=0;for(unsigned clip:clips)samples+=bank[clip].size();
    plan.nominal=samples+uint64_t(clips.size()-1)*gap*quantum;
    // Distribute the small fitting remainder between barks, preserving their
    // natural pitch and allowing the last bark to finish with the voice line.
    const uint64_t silence=target>samples?target-samples:0;
    uint64_t at=0;
    for(size_t i=0;i<clips.size();++i) {
        const uint64_t end=std::min(target,at+bank[clips[i]].size());
        plan.parts.push_back({clips[i],at,end});at=end;
        if(i+1<clips.size())at+=silence/(clips.size()-1)+(i<silence%(clips.size()-1));
    }
    return plan;
}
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
    struct Decoder {
        uintptr_t handle=0;unsigned rate=0,channels=0;size_t part=0;
        uint64_t frame=0,consumed=0,total=0,age=0;bool barking=false;
        BarkChain chain;
    };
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
    void start(uintptr_t handle,unsigned rate,unsigned channels,bool voice,uint64_t duration=0) {
        if(!handle)return;
        std::lock_guard lock(mutex);Decoder* slot=nullptr;
        for(auto& entry:decoders) {
            if(entry.handle==handle){slot=&entry;break;}
            if(!slot&&!entry.handle)slot=&entry;
        }
        if(!slot)slot=&*std::min_element(decoders.begin(),decoders.end(),[](auto& a,auto& b){return a.age<b.age;});
        *slot={};
        if(voice&&rate>=8000&&rate<=192000&&channels&&channels<=8&&duration&&duration<=uint64_t(rate)*600) {
            slot->handle=handle;slot->rate=rate;slot->channels=channels;slot->total=duration;slot->age=++generation;
        }
    }
    void header(uintptr_t handle,const void* a,unsigned na,const void* b,unsigned nb) {
        if((na&&!a)||(nb&&!b)||na>INT32_MAX||nb>INT32_MAX||uint64_t(na)+nb<4)return;
        uint8_t magic[4];const unsigned first_magic=std::min(na,4u);
        if(first_magic)std::memcpy(magic,a,first_magic);
        if(first_magic<4)std::memcpy(magic+first_magic,b,4-first_magic);
        if((magic[0]&127)!='H'||(magic[1]&127)!='C'||(magic[2]&127)!='A'||(magic[3]&127))return;
        // Calls for subsequent compressed blocks must retain the current clip.
        bool voice=false;unsigned rate=0,channels=0;uint64_t duration=0;
        if(uint64_t(na)+nb>=96) {
            uint8_t bytes[96];const unsigned first=std::min(na,96u);
            if(first)std::memcpy(bytes,a,first);if(first<96)std::memcpy(bytes+first,b,96-first);
            uint64_t hash=14695981039346656037ull;for(auto c:bytes)hash=(hash^c)*1099511628211ull;
            voice=std::binary_search(std::begin(catherine_inu_voice_headers),std::end(catherine_inu_voice_headers),hash);
            channels=bytes[12];rate=(unsigned(bytes[13])<<16)|(unsigned(bytes[14])<<8)|bytes[15];
            duration=voice_frame_count(bytes);
        }
        start(handle,rate,channels,voice,duration);
    }
    // Keep CRI's sample count, voice gain, spatial routing and completion timing.
    // Fit complete barks and breaths to the original line's remaining duration.
    bool pcm(uintptr_t handle,const void* planes,unsigned frames,bool enabled) {
        if(!planes||!frames||frames>128)return false;
        std::lock_guard lock(mutex);
        for(auto& entry:decoders)if(entry.handle==handle&&handle) {
            if(!enabled){entry.barking=false;entry.consumed+=frames;return false;}
            if(!loaded){loaded=true;bank=read_barks(path);}
            if(bank.empty())return false;
            if(!entry.barking) {
                const uint64_t remaining=entry.total>entry.consumed?entry.total-entry.consumed:0;
                entry.chain=plan_barks(bank,(remaining*48000)/entry.rate,random);
                entry.frame=0;entry.part=0;entry.barking=true;
                if(std::getenv("CATHERINE_INU_AUDIO_TRACE")) {
                    std::fprintf(stderr,"Inu voice chain: barks=%zu line_ms=%.2f fit_ms=%.2f rate=%u clips=",entry.chain.parts.size(),entry.chain.target/48.,entry.chain.parts.empty()?0.:entry.chain.parts.back().end/48.,entry.rate);
                    for(const auto& part:entry.chain.parts)std::fprintf(stderr,"%u,",part.clip+1);
                    std::fprintf(stderr,"\n");
                }
            }
            std::array<float*,8> output{};std::memcpy(output.data(),planes,sizeof(float*)*entry.channels);
            for(unsigned channel=0;channel<entry.channels;++channel)if(!output[channel])return false;
            for(unsigned i=0;i<frames;++i) {
                const uint64_t position=(entry.frame+i)*48000;
                const uint64_t at=position/entry.rate;float value=0;
                const auto& parts=entry.chain.parts;
                while(entry.part+1<parts.size()&&at>=parts[entry.part+1].begin)++entry.part;
                if(!parts.empty()&&at>=parts[entry.part].begin&&at<parts[entry.part].end) {
                    const auto& part=parts[entry.part];const auto& clip=bank[part.clip];
                    const size_t index=size_t(at-part.begin);
                    if(index<clip.size()) {
                        const float fraction=float(position%entry.rate)/entry.rate;
                        const float next=index+1<clip.size()?clip[index+1]:0;
                        value=(clip[index]*(1-fraction)+next*fraction)/32768.f;
                        // Five millisecond edge ramps also soften the exceptional
                        // short line that must end before its shortest bark does.
                        const float fade=std::min(1.f,float(std::min(at-part.begin,part.end-at-1))/240.f);
                        value*=fade;
                    }
                }
                for(unsigned channel=0;channel<entry.channels;++channel)output[channel][i]=value;
            }
            entry.frame+=frames;entry.consumed+=frames;return true;
        }
        return false;
    }
};
}
