#pragma once
#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include "render_status.h"
#include "../imports/timing-audit/window-area-title-2026-11-18/window_area_title.h"

namespace catherine::error_context {
enum Field { Fps, Cap, WindowMode, WindowHeight, AntiAliasing, Movie, MovieCap, VSync, TripleBuffering,
    InternalResolution, InternalHeight, Anisotropic, AnisotropicLevel, Dof, Distortion, ShadowFiltering,
    Supersampling, ShadowResolution, Aspect, Language, GraphicsPending, Count };
using Graphics=std::array<int,Count>;
static_assert(std::atomic<int>::is_always_lock_free && std::atomic<uint64_t>::is_always_lock_free);
// Published by the settings owner under its existing mutex. Atomic fields and
// a generation check make reads bounded and race-free even during a crash.
inline std::array<std::array<std::atomic<int>,Count>,2> graphics{};
inline std::atomic<uint64_t> generation{0};
inline void publish(const Graphics& values) {
    const auto next=generation.load(std::memory_order_seq_cst)+1;
    for(unsigned i=0;i<Count;++i)graphics[next&1][i].store(values[i],std::memory_order_seq_cst);
    generation.store(next,std::memory_order_seq_cst);
}
inline bool snapshot(Graphics& values) {
    for(unsigned attempt=0;attempt<3;++attempt) {
        const auto before=generation.load(std::memory_order_seq_cst);if(!before)return false;
        for(unsigned i=0;i<Count;++i)values[i]=graphics[before&1][i].load(std::memory_order_seq_cst);
        if(generation.load(std::memory_order_seq_cst)==before)return true;
    }
    return false;
}
inline uint64_t extent(unsigned width,unsigned height){return (uint64_t(width)<<32)|height;}
inline const char* yes(int value){return value?"On":"Off";}
template<size_t N> const char* choice(int value,const char* const (&names)[N]) {
    return value>=0&&unsigned(value)<N?names[value]:"Unknown";
}
template<class Reader> void format(char* text,size_t capacity,Reader& read) {
    const auto area=window_area::current(read);
    char location[128]="Unavailable (startup, transition or unreadable scene)";
    switch(area.kind) {
    case window_area::Area::Puzzle:std::snprintf(location,sizeof location,"Stage %u / Floor %u",area.stage,area.floor);break;
    case window_area::Area::Pub:std::snprintf(location,sizeof location,"Stray Sheep / Day %u",area.day);break;
    case window_area::Area::Landing:std::snprintf(location,sizeof location,"Landing / Day %u",area.day);break;
    default:break;
    }
    // Preserve native identity for modes (such as Babel) outside the caption's
    // campaign decoder. Mark it separately instead of guessing a campaign floor.
    unsigned native_stage=0,native_floor=0,native_mode=0;
    window_area::Probe<Reader> probe{read};
    const auto root_holder=probe.pointer(0x7000d02610ull);
    const auto root=window_area::address(root_holder)?probe.pointer(root_holder+16):0;
    if(window_area::address(root)&&probe.number(root+4)==3) {
        const auto holder=probe.pointer(0x7000cca5d8ull);
        const auto manager=window_area::address(holder)?probe.pointer(holder):0;
        const auto stage=window_area::address(manager)?probe.pointer(manager+0x668):0;
        if(window_area::address(stage)&&window_area::guest_code(probe.pointer(stage))) {
            const auto id=probe.number(stage+0x18),floor=probe.number(stage+0x1c);
            uint8_t mode=0;probe.value(stage+0x28,mode);
            if(((id>=1&&id<=10)||(id>=301&&id<=304))&&floor<=16&&probe.stable()&&
               probe.number(stage+0x18)==id&&probe.number(stage+0x1c)==floor&&probe.valid) {
                native_stage=id;native_floor=floor;native_mode=mode;
                if(area.kind==window_area::Area::Unknown&&id>=301&&mode==1)
                    std::snprintf(location,sizeof location,"Babel stage %u / native floor %u",id-300,floor);
            }
        }
    }
    const char* skinning=!render_status::initialized.load(std::memory_order_seq_cst)?"Not initialized":
        "CPU Skinning";
    Graphics g{};
    if(!snapshot(g)) {
        std::snprintf(text,capacity,"Location: %s; native stage=%u floor=%u mode=%u (stage/floor 0 = unavailable)\nSkinning: %s\nGraphics: snapshot unavailable (startup or concurrent settings update)\n",location,native_stage,native_floor,native_mode,skinning);
        return;
    }
    const char* const aa[]={"Off","FXAA","SMAA","MSAA 2x","MSAA 4x","MSAA 8x","MSAA 8x + SMAA"};
    const char* const windows[]={"Windowed","Borderless","Exclusive Fullscreen"};
    const char* const internal[]={"Off","Auto","1080p","1440p","2160p"};
    const char* const anisotropic[]={"Off","Auto","Manual"};
    const char* const aspects[]={"Auto","16:9","21:9","32:9"};
    const char* const languages[]={"English","French","German","Italian","Spanish","Japanese","Traditional Chinese","Korean"};
    const auto render=render_status::render_extent.load(std::memory_order_seq_cst),window=render_status::window_extent.load(std::memory_order_seq_cst);
    std::snprintf(text,capacity,
        "Location: %s; native stage=%u floor=%u mode=%u (stage/floor 0 = unavailable)\n"
        "Skinning: %s\n"
        "Display selection: %s; WindowHeight=%d; AspectRatio=%s; Fps=%d (0 Unlimited, -1 Auto); effective cap=%d\n"
        "Render extent: %ux%u; swapchain extent: %ux%u (0 = not yet initialized)\n"
        "Active graphics: AntiAliasing=%s; VSync=%s; TripleBuffering=%s; InternalResolution=%s (base height %d)\n"
        "AnisotropicFiltering=%s (level %d); DepthOfFieldScale=%d (0 Auto); DistortionFilter=%s\n"
        "ShadowFiltering=%s; ShadowResolution=%d (0 Auto); Supersampling=%s; MovieInterpolation=%d (-1 Match Gameplay, 0 Off; effective %d)\n"
        "TextLanguage=%s; unapplied graphics changes=%s\n",
        location,native_stage,native_floor,native_mode,skinning,
        choice(g[WindowMode],windows),g[WindowHeight],choice(g[Aspect],aspects),g[Fps],g[Cap],
        unsigned(render>>32),unsigned(render),unsigned(window>>32),unsigned(window),choice(g[AntiAliasing],aa),yes(g[VSync]),yes(g[TripleBuffering]),choice(g[InternalResolution],internal),g[InternalHeight],
        choice(g[Anisotropic],anisotropic),g[AnisotropicLevel],g[Dof],yes(g[Distortion]),yes(g[ShadowFiltering]),g[ShadowResolution],yes(g[Supersampling]),g[Movie],g[MovieCap],choice(g[Language],languages),g[GraphicsPending]?"yes":"no");
}
}
