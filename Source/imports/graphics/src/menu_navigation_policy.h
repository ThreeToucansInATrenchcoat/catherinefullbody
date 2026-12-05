#pragma once
#include "player_input_policy.h"
#include <map>

namespace catherine {
struct MenuControllerInput { std::string identity; nx::plat::PadState state; };
struct MenuInputSample { nx::plat::PadState controllers{}, combined{}; };

// Menu axes require a neutral observation before accepting a deliberate tilt.
// Gameplay continues to use the original axes, dead zones and source ownership.
class MenuNavigationFilter {
    struct Stick {
        bool armed=false; int x=0,y=0;
        void clear(){armed=false;x=y=0;}
        void sample(int raw_x,int raw_y) {
            constexpr int neutral=nx::plat::kStickMax/4;
            constexpr int activate=nx::plat::kStickMax/2;
            constexpr int release=nx::plat::kStickMax*35/100;
            if(!armed) {
                if(std::abs(raw_x)<=neutral && std::abs(raw_y)<=neutral)armed=true;
                x=y=0;return;
            }
            const auto axis=[](int raw,int held){
                if(raw>=activate)return 1;
                if(raw<=-activate)return -1;
                return held && raw*held>=release ? held : 0;
            };
            x=axis(raw_x,x);y=axis(raw_y,y);
        }
    };
    struct Device { Stick left,right; };
    std::map<std::string,Device> devices;
    std::string active;
    uint64_t mapping=0;
    bool was_active=false,swapped=false;
public:
    template<class Controllers> MenuInputSample sample(bool enabled,nx::plat::PadState keyboard,
            const Controllers& controllers,uint64_t bindings,bool swap_sticks,bool keep_keyboard_look=false) {
        using namespace nx::plat;
        if(!enabled){devices.clear();active.clear();was_active=false;return {};}
        if(!was_active || mapping!=bindings || swapped!=swap_sticks){devices.clear();active.clear();}
        was_active=true;mapping=bindings;swapped=swap_sticks;
        constexpr uint64_t directions=kLeft|kUp|kRight|kDown;
        constexpr uint64_t analog_bits=0xffull<<16;
        MenuInputSample result;
        for(const auto& device:controllers)
            result.controllers.buttons|=remap_input_buttons(device.state.buttons,bindings)&~analog_bits;
        keyboard.buttons&=~analog_bits;
        const bool digital=((keyboard.buttons|result.controllers.buttons)&directions)!=0;
        for(auto it=devices.begin();it!=devices.end();) {
            if(std::none_of(controllers.begin(),controllers.end(),[&](const auto&d){return d.identity==it->first;})) {
                if(active==it->first)active.clear();
                it=devices.erase(it);
            }else ++it;
        }
        for(const auto& device:controllers) {
            auto pad=device.state;
            if(swap_sticks){std::swap(pad.lx,pad.rx);std::swap(pad.ly,pad.ry);}
            auto& state=devices[device.identity];
            const auto previous=std::array<int,4>{state.left.x,state.left.y,state.right.x,state.right.y};
            if(digital){state.left.clear();state.right.clear();continue;}
            state.left.sample(pad.lx,pad.ly);state.right.sample(pad.rx,pad.ry);
            const auto now=std::array<int,4>{state.left.x,state.left.y,state.right.x,state.right.y};
            // A fresh direction takes ownership; a previously held ghost never
            // resumes merely because another device returns to neutral.
            if(now!=previous && std::any_of(now.begin(),now.end(),[](int v){return v!=0;}))active=device.identity;
        }
        if(digital)active.clear();
        if(auto it=devices.find(active);it!=devices.end()) {
            result.controllers.lx=it->second.left.x*kStickMax;result.controllers.ly=it->second.left.y*kStickMax;
            result.controllers.rx=it->second.right.x*kStickMax;result.controllers.ry=it->second.right.y*kStickMax;
        }
        // The overlay receives controller-only input; its keyboard events are
        // handled separately, so suppress competing controller directions too.
        if(keyboard.buttons&directions)result.controllers.buttons&=~directions;
        result.combined=result.controllers;
        result.combined.buttons|=keyboard.buttons;
        if(keyboard.buttons&directions) {
            result.combined.buttons=(result.combined.buttons&~directions)|(keyboard.buttons&directions);
        }
        if(digital) {
            const auto bits=result.combined.buttons;
            result.combined.lx=(int(bool(bits&kRight))-int(bool(bits&kLeft)))*kStickMax;
            result.combined.ly=(int(bool(bits&kUp))-int(bool(bits&kDown)))*kStickMax;
            result.combined.rx=result.combined.ry=0;
        }
        // Gameplay cameras can share native menu/input scopes (bar, landing, booth).
        // Preserve owned keyboard camera axes while no menu cursor is visible.
        // Controller-only overlay/navigation samples remain unchanged.
        if(keep_keyboard_look){result.combined.rx=keyboard.rx;result.combined.ry=keyboard.ry;}
        return result;
    }
};
}
