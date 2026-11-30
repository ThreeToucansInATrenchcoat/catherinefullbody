#include "inu_voice_audio.h"
#include <cassert>
#include <set>
#include <chrono>
using namespace catherine::inu;
static std::vector<float> render(VoiceAudio& audio,uintptr_t handle,unsigned count,unsigned chunk=128,bool enabled=true) {
    std::vector<float> result;float samples[128];float* planes[]={samples};
    while(count){unsigned n=std::min(count,chunk);std::fill_n(samples,128,.45f);assert(audio.pcm(handle,planes,n,enabled)==enabled);result.insert(result.end(),samples,samples+n);count-=n;}
    return result;
}
int main(int argc,char** argv) {
    assert(argc==2);auto real=read_barks(argv[1]);assert(real.size()==5);
    for(auto& bark:real){assert(bark.size()>4800);assert(*std::max_element(bark.begin(),bark.end())>1000);}
    uint8_t header[96]{};header[19]=3;header[21]=128;header[23]=100;assert(voice_frame_count(header)==2844);header[19]=0;assert(!voice_frame_count(header));
    BarkBank bank;unsigned length[]={4800,7440,12624,19200,26640};
    for(unsigned n=0;n<5;++n)bank.push_back(std::vector<int16_t>(length[n],int16_t((n+1)*1000)));
    std::mt19937 random(173);std::set<std::vector<unsigned>> orders;
    for(unsigned target:{2400u,4800u,16000u,48000u,144000u,1226918u}) {
        auto plan=plan_barks(bank,target,random);assert(!plan.parts.empty()&&plan.target==target);
        uint64_t previous=0;
        for(auto& part:plan.parts){assert(part.clip<bank.size()&&part.begin>=previous&&part.end<=target);assert(part.end-part.begin==bank[part.clip].size()||target<4800);previous=part.end;}
        if(plan.parts.size()>1)assert(previous==target);
        assert(plan.nominal<=target||target<4800);
    }
    // Independently enumerate every fitting mix for short three-clip cases.
    BarkBank three(bank.begin(),bank.begin()+3);
    for(unsigned milliseconds=90;milliseconds<1300;milliseconds+=17) {
        uint64_t nearest=0;
        for(unsigned a=0;a<11;++a)for(unsigned b=0;b<11;++b)for(unsigned c=0;c<11;++c) {
            if(!a&&!b&&!c)continue;
            uint64_t time=uint64_t(a)*4800+uint64_t(b)*7440+uint64_t(c)*12624+uint64_t(a+b+c-1)*1920;
            if(time<=milliseconds*48)nearest=std::max(nearest,time);
        }
        auto plan=plan_barks(three,milliseconds*48,random);
        if(nearest)assert(plan.nominal==nearest);
    }
    for(unsigned n=0;n<30;++n){auto plan=plan_barks(real,144000,random);std::vector<unsigned> order;for(auto& p:plan.parts)order.push_back(p.clip);orders.insert(order);assert(plan.parts.size()>1&&plan.parts.back().end==144000);}
    assert(orders.size()>1);
    assert(plan_barks({},48000,random).parts.empty());assert(plan_barks(real,0,random).parts.empty());assert(plan_barks(real,48000ull*601,random).parts.empty());
    VoiceAudio one(bank,173),two(bank,173);one.start(1,48000,1,true,144000);two.start(1,48000,1,true,144000);
    auto whole=render(one,1,144000);auto chunks=render(two,1,144000,37);assert(whole==chunks);
    assert(std::any_of(whole.begin()+130000,whole.end(),[](float value){return value!=0;}));
    assert(whole.front()==0&&whole.back()==0);
    auto tail=render(one,1,128);for(float v:tail)assert(v==0);
    VoiceAudio audio(bank,173);float left[128],right[128];float* planes[]={left,right};
    audio.start(2,44100,2,true,88200);for(unsigned at=0;at<88200;at+=128){auto n=std::min(128u,88200-at);assert(audio.pcm(2,planes,n,true));for(unsigned i=0;i<n;++i)assert(left[i]==right[i]);}
    audio.start(3,24000,1,true,48000);auto resampled=render(audio,3,48000);assert(std::any_of(resampled.end()-2400,resampled.end(),[](float v){return v!=0;}));
    audio.start(4,48000,1,true,144000);auto normal=render(audio,4,48000,128,false);for(float v:normal)assert(v==.45f);
    auto remainder=render(audio,4,96000);assert(std::any_of(remainder.end()-4800,remainder.end(),[](float v){return v!=0;}));
    audio.start(5,48000,1,true,144000);auto before=render(audio,5,128);unsigned char continuation[96]{};audio.header(5,continuation,48,continuation+48,48);assert(audio.pcm(5,planes,128,true));
    unsigned char music[96]={'H','C','A',0};audio.header(5,music,2,music+2,94);std::fill_n(left,128,.45f);assert(!audio.pcm(5,planes,128,true)&&left[0]==.45f);
    audio.start(6,48000,1,false,144000);assert(!audio.pcm(6,planes,128,true)&&left[0]==.45f);
    assert(!audio.pcm(2,planes,129,true));assert(!audio.pcm(2,nullptr,128,true));
    auto start=std::chrono::steady_clock::now();auto long_line=plan_barks(real,1226918,random);assert(long_line.parts.back().end==1226918);
    auto us=std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now()-start).count();
    std::printf("PASS closest fitting bark mixes, random chains, exact spaced duration, HCA padding, short-line fades, chunk continuity, stereo/resampling, live switching and nonvoice bypass; 25.56s plan %lld us\n",static_cast<long long>(us));
}
