#pragma once
#include "render_status.h"
#include "catherine_settings_win.h"
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

namespace fps_counter_raster {
constexpr int width=512,height=160;
inline std::vector<unsigned char> pixels;
inline uint64_t version=0;
inline int used_width=0,used_height=0;
inline std::string last_key;
struct Mask {int w=0,h=0;std::vector<unsigned char> bytes;};
inline Mask fraps_digits(const std::string& text,int size){
    // Compact, square block digits. No external font file is required.
    static constexpr const char* digits[]={
        "111111000110001100011000110001100011000111111",
        "001100111000110001100011000110001100011001111",
        "111110000100001000011111110000100001000011111",
        "111110000100001000010111100001000010000111111",
        "100011000110001100011111100001000010000100001",
        "111111000010000100001111100001000010000111111",
        "111111000010000100001111110001100011000111111",
        "111110000100001000010001000010001000010000100",
        "111111000110001100011111110001100011000111111",
        "111111000110001100011111100001000010000111111"
    };
    const int unit=std::max(1,size/9);
    Mask mask{int(text.size())*6*unit-unit,9*unit,{}};
    mask.bytes.resize(size_t(mask.w)*mask.h);
    for(size_t n=0;n<text.size();++n)for(int y=0;y<9;++y)for(int x=0;x<5;++x)
        if(digits[text[n]-'0'][y*5+x]=='1')for(int dy=0;dy<unit;++dy)for(int dx=0;dx<unit;++dx)
            mask.bytes[size_t(y*unit+dy)*mask.w+n*6*unit+x*unit+dx]=255;
    return mask;
}
inline bool refresh(){
    if(!catherine::requested_fps_counter())return false;
    const auto& style=catherine::fps_counter_style();
    char number[16];std::snprintf(number,sizeof number,"%u",std::min(99999u,catherine::render_status::fps.load(std::memory_order_relaxed)));
    const std::string text(number),key=text+":"+std::to_string(style.size)+":"+std::to_string(style.color)+":"+style.font;
    if(key==last_key&&!pixels.empty())return true;
    last_key=key;Mask mask;
    if(style.font=="Fraps"||style.font=="FRAPS"||style.font=="fraps")mask=fraps_digits(text,style.size);
    else {
#if defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__))
        const auto glyph=dev_overlay_raster::make_glyph(text,style.size,style.font.c_str(),true);
        mask={glyph.w,glyph.h,glyph.mask};
#else
        mask=fraps_digits(text,style.size);
#endif
    }
    if(mask.bytes.empty())mask=fraps_digits(text,style.size);
    const int outline=std::max(1,style.size/20);
    used_width=std::min(width,mask.w+2*outline);used_height=std::min(height,mask.h+2*outline);
    pixels.assign(size_t(width)*height*4,0);
    const auto coverage=[&](int x,int y){return x>=0&&y>=0&&x<mask.w&&y<mask.h?mask.bytes[size_t(y)*mask.w+x]:0;};
    for(int y=0;y<used_height;++y)for(int x=0;x<used_width;++x){
        const int px=x-outline,py=y-outline,fill=coverage(px,py);int alpha=fill;
        for(int dy=-outline;dy<=outline;++dy)for(int dx=-outline;dx<=outline;++dx)alpha=std::max(alpha,coverage(px+dx,py+dy));
        auto* pixel=&pixels[(size_t(y)*width+x)*4];
        pixel[0]=((style.color>>24)&255)*fill/255;pixel[1]=((style.color>>16)&255)*fill/255;
        pixel[2]=((style.color>>8)&255)*fill/255;pixel[3]=alpha;
    }
    ++version;return true;
}
}
