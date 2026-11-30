#include "inu_voice_audio.h"
#include <cassert>
#include <set>
using namespace catherine::inu;
int main(int argc,char** argv) {
    assert(argc==2);auto real=read_barks(argv[1]);assert(real.size()==5);
    for(auto& bark:real){assert(bark.size()>4800);assert(*std::max_element(bark.begin(),bark.end())>1000);}
    BarkBank bank;for(int n=1;n<=5;++n)bank.push_back(std::vector<int16_t>(96,int16_t(n*1000)));
    VoiceAudio audio(bank,173);float left[128],right[128];float* planes[]={left,right};std::set<int> choices;
    for(int n=0;n<100;++n) {
        audio.start(1,48000,2,true);std::fill_n(left,128,.91f);std::fill_n(right,128,.82f);
        assert(audio.pcm(1,planes,128,false)==false&&left[0]==.91f&&right[0]==.82f);
        assert(audio.pcm(1,planes,64,true));choices.insert(int(left[0]*32768));
        assert(left[0]==right[0]&&left[63]==right[63]);
        unsigned char continuation[96]{};audio.header(1,continuation,48,continuation+48,48);
        assert(audio.pcm(1,planes,64,true));assert(left[0]!=0&&left[63]==0&&right[63]==0);
        assert(audio.pcm(1,planes,128,true));for(auto value:left)assert(value==0);
    }
    assert(choices.size()==5);
    audio.start(2,24000,1,true);assert(audio.pcm(2,planes,64,true));assert(left[47]!=0&&left[48]==0);
    audio.start(3,48000,1,false);std::fill_n(left,128,.45f);assert(!audio.pcm(3,planes,128,true));assert(left[0]==.45f);
    audio.start(1,48000,2,true);unsigned char music[96]={'H','C','A',0};audio.header(1,music,2,music+2,94);
    assert(!audio.pcm(1,planes,128,true)&&left[0]==.45f);
    assert(!audio.pcm(2,planes,129,true));assert(!audio.pcm(2,nullptr,128,true));
    puts("PASS five real bark samples, random per-line selection, stereo/mono, resampling, silent remainder, stream continuation, music/SFX and normal-language bypass");
}
