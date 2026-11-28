#pragma once
#include <cstdint>

namespace catherine {
struct WindowClientSize { unsigned width,height; };
// Auto is 75% of this display's pixel width, with the display's own aspect.
// Explicit height presets use that same aspect rather than assuming 16:9.
inline WindowClientSize window_client_size(unsigned display_width,unsigned display_height,unsigned requested_height=0,unsigned aspect_mode=0) {
    if(!display_width || !display_height)return {1280,720};
    const unsigned ratio_width=aspect_mode==1?16:aspect_mode==2?21:aspect_mode==3?32:display_width;
    const unsigned ratio_height=aspect_mode>=1 && aspect_mode<=3?9:display_height;
    if(requested_height)
        return {unsigned((uint64_t(requested_height)*ratio_width+ratio_height/2)/ratio_height),requested_height};
    const unsigned width=unsigned(uint64_t(display_width)*3/4);
    return {width,unsigned((uint64_t(width)*ratio_height+ratio_width/2)/ratio_width)};
}
}
