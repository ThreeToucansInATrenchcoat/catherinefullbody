#include "../platform/error_context.h"
#include <cassert>
#include <map>
#include <vector>
#include <thread>
#include <cstring>
#include <cstdio>

using namespace catherine;
struct Memory {
    std::map<uint64_t,std::vector<uint8_t>> bytes;
    template<class T> void put(uint64_t at,T value){auto& out=bytes[at];out.resize(sizeof value);std::memcpy(out.data(),&value,sizeof value);}
    bool operator()(uint64_t at,void* out,size_t count){auto i=bytes.find(at);if(i==bytes.end()||count>i->second.size())return false;std::memcpy(out,i->second.data(),count);return true;}
    void puzzle(unsigned stage,unsigned floor,uint8_t mode=0){
        put(0x7000ccadf0ull,uint64_t(0x100000));put(0x100000,uint64_t(0x110000));put(0x110000,uint64_t(0x7000ab0000));
        put(0x7000ab0060ull,uint64_t(0x70001bf390));put(0x7000ab0140ull,uint64_t(0x7000151fb0));
        put(0x7000cca5d8ull,uint64_t(0x120000));put(0x120000,uint64_t(0x130000));put(0x130668,uint64_t(0x140000));
        put(0x140000,uint64_t(0x7000ab1000));put(0x140018,uint32_t(stage));put(0x14001c,uint32_t(floor));put(0x140028,mode);
        put(0x7000d02610ull,uint64_t(0x150000));put(0x150010,uint64_t(0x160000));put(0x160004,uint32_t(3));
    }
    void pub(unsigned day){
        bytes.clear();put(0x7000cca2c8ull,uint64_t(0x200000));put(0x200000,uint64_t(0x210000));
        put(0x210080,uint64_t(0x70009f74b0));put(0x210270,uint64_t(0x70009f7090));put(0x210290,uint64_t(0x70009f70d8));
        put(0x7000cc9f60ull,uint64_t(0x220000));put(0x220000,uint64_t(0x230000));put(0x239b60,uint32_t(day));
    }
};
int main(){
    using namespace error_context;
    Memory memory;char text[3072]{};format(text,sizeof text,memory);
    assert(strstr(text,"Not initialized")&&strstr(text,"snapshot unavailable"));
    Graphics settings{};settings[Fps]=60;settings[Cap]=60;settings[WindowMode]=2;settings[AntiAliasing]=6;
    settings[InternalResolution]=3;settings[InternalHeight]=1440;settings[Anisotropic]=2;settings[AnisotropicLevel]=8;
    settings[Distortion]=1;settings[VSync]=1;settings[ShadowResolution]=4096;settings[Language]=5;
    publish(settings);render_status::initialized=true;
    render_status::render_extent=extent(2560,1440);render_status::window_extent=extent(1920,1080);
    memory.puzzle(2,3);format(text,sizeof text,memory);
    assert(strstr(text,"Stage 2 / Floor 3")&&strstr(text,"native stage=2 floor=3 mode=0"));
    assert(strstr(text,"Skinning: CPU Skinning")&&strstr(text,"AntiAliasing=MSAA 8x + SMAA"));
    assert(strstr(text,"Render extent: 2560x1440; swapchain extent: 1920x1080")&&strstr(text,"TextLanguage=Japanese"));
    settings[GraphicsPending]=1;publish(settings);format(text,sizeof text,memory);
    assert(strstr(text,"Skinning: CPU Skinning")&&strstr(text,"unapplied graphics changes=yes"));
    memory.puzzle(10,4);format(text,sizeof text,memory);assert(strstr(text,"Stage 10 / Floor 4"));
    memory.puzzle(301,1,1);format(text,sizeof text,memory);assert(strstr(text,"Babel stage 1 / native floor 1"));
    memory.puzzle(999,999);format(text,sizeof text,memory);assert(strstr(text,"Unavailable")&&!strstr(text,"Stage 999"));
    memory.pub(4);format(text,sizeof text,memory);assert(strstr(text,"Stray Sheep / Day 4"));
    char bounded[32];memset(bounded,0xa5,sizeof bounded);format(bounded,16,memory);assert(bounded[15]==0&&uint8_t(bounded[16])==0xa5);
    settings.fill(7);publish(settings);
    // A writer that faults before publishing must leave the previous complete version readable.
    const auto inactive=(generation.load()+1)&1;graphics[inactive][0]=1234;
    Graphics read{};assert(snapshot(read));for(int value:read)assert(value==7);
    std::atomic<bool> done=false;std::atomic<unsigned> accepted=0;
    std::thread writer([&]{for(unsigned i=1;i<=30000;++i){Graphics values;values.fill(int(i));publish(values);}done=true;});
    do{if(snapshot(read)){for(int value:read)assert(value==read[0]);++accepted;}}while(!done.load());writer.join();
    assert(accepted>0);printf("Stage/floor, Babel, bar day, CPU-only status, active graphics, bounds and %u coherent concurrent snapshots passed\n",accepted.load());
}
