#include "menu_navigation_policy.h"
#include <cassert>
#include <iostream>
using namespace nx::plat;
using namespace catherine;
constexpr uint64_t identity=0xfedcba9876543210ull;
int main(){
    std::vector<MenuControllerInput> pads{{"a",{}},{"b",{}}};
    PadState key{}; MenuNavigationFilter filter;
    auto sample=[&](bool active=true,uint64_t mapping=identity,bool swap=false){return filter.sample(active,key,pads,mapping,swap);};
    // Drift, full-scale invalid connection and menu-entry held axes.
    pads[0].state.ly=10000;pads[1].state.ly=kStickMax;
    for(int i=0;i<100;++i)assert(!sample().combined.ly);
    pads[0].state.ly=pads[1].state.ly=0;sample();
    pads[0].state.ly=16000;assert(!sample().combined.ly);
    pads[0].state.ly=17000;assert(sample().combined.ly==kStickMax);
    pads[0].state.ly=12000;assert(sample().combined.ly==kStickMax);
    pads[0].state.ly=11000;assert(!sample().combined.ly);
    pads[0].state.ly=12000;assert(!sample().combined.ly);
    pads[0].state.ly=-17000;assert(sample().combined.ly==-kStickMax);
    // Keyboard direction overrides analog and opposing controller D-pad.
    pads[0].state.ly=kStickMax;assert(sample().combined.ly==kStickMax);
    key.buttons=kDown;key.ly=-kStickMax;
    pads[1].state.buttons=kUp;
    auto s=sample();assert(s.combined.ly==-kStickMax);
    assert((s.combined.buttons&(kUp|kDown))==kDown);
    assert(!(s.controllers.buttons&(kUp|kDown)));
    key={};pads[1].state.buttons=0;assert(!sample().combined.ly);
    assert(!sample().combined.ly); // The previous held Up cannot resume.
    pads[0].state.ly=0;sample();pads[0].state.ly=kStickMax;
    assert(sample().combined.ly==kStickMax);
    pads[1].state.buttons=kDown;assert(sample().combined.ly==-kStickMax);
    pads[1].state.buttons=0;assert(!sample().combined.ly);
    pads[0].state.ly=0;sample();
    // Fresh source wins coherently, without merging axes or falling back.
    pads[0].state.ly=kStickMax;assert(sample().combined.ly==kStickMax);
    pads[1].state.lx=-kStickMax;s=sample();assert(s.combined.lx==-kStickMax&&!s.combined.ly);
    std::swap(pads[0],pads[1]);s=sample();assert(s.combined.lx==-kStickMax&&!s.combined.ly);
    pads[0].state.lx=0;s=sample();assert(!s.combined.lx&&!s.combined.ly);
    pads[1].state.ly=0;sample();pads[1].state.ly=-kStickMax;assert(sample().combined.ly==-kStickMax);
    // Disconnect/reconnect invalidates neutral arming, independent of vector order.
    auto disconnected=pads.back();pads.pop_back();assert(!sample().combined.ly);
    pads.push_back(disconnected);assert(!sample().combined.ly);
    pads.back().state.ly=0;sample();pads.back().state.ly=kStickMax;assert(sample().combined.ly==kStickMax);
    sample(false);assert(!sample().combined.ly); // Menu re-entry requires neutral.
    pads.back().state.ly=0;sample();pads.back().state.rx=kStickMax;
    assert(sample().combined.rx==kStickMax);
    assert(!sample(true,identity,true).combined.lx); // Swap change re-arms.
    pads.back().state.rx=0;sample(true,identity,true);
    pads.back().state.rx=-kStickMax;assert(sample(true,identity,true).combined.lx==-kStickMax);
    pads.back().state.rx=0;sample();
    // Physical remapping is applied once; digital and ordinary action buttons survive.
    const uint64_t remapped=(identity&~(15ull<<60))|(1ull<<60); // B -> Down
    pads.back().state.buttons=kB|kA|(1ull<<17);
    s=sample(true,remapped);assert(s.combined.ly==-kStickMax && (s.combined.buttons&kA));
    assert(!(s.combined.buttons&(0xffull<<16)));
    // Keyboard axes are derived from its existing directional bindings, never swapped.
    key.buttons=kRight;s=sample(true,remapped,true);assert(s.combined.lx==kStickMax && !s.combined.ly);
    // The old merge remains available byte-for-byte to gameplay callers, including Linux Auto.
    std::vector<PadState> raw(2);raw[0].ly=10000;raw[1].rx=-12345;
    auto legacy=menu_input_pad({},raw,identity,false);assert(legacy.ly==10000&&legacy.rx==-12345);
    // Fixed activation is sampling-rate independent, including ordinary held repeat input.
    for(int hz:{30,60,240}){
        MenuNavigationFilter f;std::vector<MenuControllerInput> one{{"pad",{}}};f.sample(true,{},one,identity,false);
        one[0].state.ly=kStickMax;
        for(int i=0;i<hz*2;++i)assert(f.sample(true,{},one,identity,false).combined.ly==kStickMax);
    }
    std::cout<<"Menu drift, arming, hysteresis, digital priority, identities, mappings, ownership and rates passed.\n";
}
