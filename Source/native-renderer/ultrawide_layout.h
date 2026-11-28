#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace catherine::ultrawide {
struct HorizontalLayout { float x, width; };
struct PresentationRect { unsigned x,y,width,height; };
// Preserve the rendered picture during live resize, including window ratios
// outside the native target range. Match the shader pass's aspect-preserving fit.
inline PresentationRect fit_picture(unsigned width,unsigned height,unsigned source_width,unsigned source_height) {
    if(!width || !height || !source_width || !source_height)return {0,0,width,height};
    unsigned w=width,h=height;
    if(uint64_t(width)*source_height>=uint64_t(height)*source_width)
        w=std::min(width,unsigned((uint64_t(height)*source_width+source_height/2)/source_height));
    else h=std::min(height,unsigned((uint64_t(width)*source_height+source_width/2)/source_width));
    return {(width-w)/2,(height-h)/2,w,h};
}
// Fallback presentation uses the same centered 16:9 picture as the shader pass.
inline PresentationRect widescreen_picture(unsigned width,unsigned height,bool black_bars) {
    if(!black_bars || !width || !height)return {0,0,width,height};
    unsigned w=width,h=height;
    if(uint64_t(width)*9>=uint64_t(height)*16)w=unsigned(uint64_t(height)*16/9);
    else h=unsigned(uint64_t(width)*9/16);
    return {(width-w)/2,(height-h)/2,w,h};
}

// Keep HUD geometry at the same pixels per unit as the authored 16:9 view.
// Each complete draw anchors to its nearest edge; central panels remain central.
inline HorizontalLayout hud_layout(float width, float height, float left, float right) {
    const float original = height * (16.0f / 9.0f);
    if (!(width > original + 0.5f)) return {0, width};
    const float margin = width - original;
    const float anchor = right <= width * 0.45f ? 0.0f : left >= width * 0.55f ? 1.0f : 0.5f;
    return {margin * anchor, original};
}
}
