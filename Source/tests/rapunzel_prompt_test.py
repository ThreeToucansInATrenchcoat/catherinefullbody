"""Check the native Rapunzel start-text hook without game assets or a game build."""
from pathlib import Path
import json
import subprocess

R = Path(__file__).resolve().parents[2]
D = R / "Build/rapunzel-start-text-test"
D.mkdir(exist_ok=True)
header = R / "Source/imports/base/guest-timing/include/rapunzel_title_mouse.h"
text = header.read_text(encoding="utf-8")
hook = text[text.index("/* Keep the authored flashing arcade text"):]
fixture = r'''#include <cassert>
#include <cstdint>
#include <cstring>
#include <string>
#include <cstdio>
struct Cpu { uint64_t x[32]; __uint128_t v[32]; };
static const char* binding;
extern "C" const char* catherine_controller_prompt_label(unsigned button) { assert(!button); return binding; }
HOOK
int main() {
    const uint64_t sites[]={0x70001f915cull,0x70001f9190ull,0x70001f91bcull};
    for(const char* label:{"Space","R","Enter","Wheel Down","Mouse Left","CIRCLE","CROSS","TRIANGLE","SQUARE","A","B","Y"}) {
        binding=label;std::string upper=label;for(char& ch:upper)if(ch>='a'&&ch<='z')ch-=32;
        float positions[3]{};
        for(unsigned i=0;i<3;++i) {
            Cpu cpu{};cpu.x[0]=3;cpu.x[1]=170;cpu.x[30]=sites[i];cpu.v[1]=427;cpu.v[8]=123;
            catherine_rap_start_prompt(&cpu);
            assert(cpu.x[0]==3&&cpu.x[1]==170&&cpu.x[30]==sites[i]&&cpu.v[1]==427&&cpu.v[8]==123);
            assert(!strcmp((const char*)cpu.x[3],i==0?"PRESS":i==1?upper.c_str():"TO START"));
            memcpy(&positions[i],&cpu.v[0],4);
        }
        assert(positions[0]>=300&&positions[0]<positions[1]);
        assert(positions[1]+18*upper.size()<positions[2]);
        assert(positions[2]+8*18<1000);
    }
    Cpu unrelated{};unrelated.x[30]=0x70001f99a0ull;unrelated.x[3]=42;unrelated.v[0]=1;Cpu before=unrelated;
    catherine_rap_start_prompt(&unrelated);assert(!memcmp(&before,&unrelated,sizeof before));
    puts("Twelve live-binding labels, flashing-state preservation, spacing and unrelated arcade text passed.");
}
'''
source = D / "start-text.cpp"
source.write_text(fixture.replace("HOOK", hook), encoding="utf-8")
manifest = json.loads((R / "Source/build-manifest.json").read_text(encoding="utf-8"))
exe = D / "start-text.exe"
subprocess.run([manifest["linker"], "-std=c++20", "-O2", "-UNDEBUG", str(source), "-o", str(exe)], check=True)
subprocess.run([str(exe)], check=True)
