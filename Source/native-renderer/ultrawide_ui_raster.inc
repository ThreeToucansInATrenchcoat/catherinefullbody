// These six vertex shaders use Catherine's pixel-space C3[1] projection.
// World matrices and fullscreen postprocessing have separate shader identities.
bool pixel_space_ui(const ShaderInfo& shader) {
    const auto& h = shader.hash;
    return h == "093a5ab71a472c34" || h == "52421ce0a854d776" ||
           h == "547f47aa1b8f8b25" || h == "819bbd71bc75ab0f" ||
           h == "81aee33294d6263a" || h == "f772736a5b6f7087";
}

__attribute__((always_inline)) inline void ultrawide_ui_raster(DrawInputs& in, const Cmd& cmd, uint32_t mode, bool indexed,
                         const ShaderInfo& shader, VkViewport& vp, VkRect2D& sc,
                         const ShaderInfo* fragment = nullptr) {
    const float height = std::fabs(vp.height), width = vp.width;
    if (width * 9 <= height * 16 + 4 || !pixel_space_ui(shader) || g_state.attribs.empty()) return;
    const bool movie_active = catherine_fullscreen_movie_active() != 0;
    const bool centered_ui = movie_active || catherine_ui_canvas_centered() != 0;
    const bool preserve_hud = !movie_active && catherine_ui_canvas_preserve_hud() != 0;
    const bool field_hud = !movie_active && catherine_ui_canvas_field_hud() != 0;
    const bool bar_hud = !movie_active && catherine_ui_canvas_bar_hud() != 0;
    const bool stage_world_hud = !movie_active && catherine_ui_canvas_stage_world_hud() != 0;
    const bool puzzle_hud = !movie_active && catherine_ui_canvas_puzzle_hud() != 0;
    // The decoded movie frame uses this fragment shader. Other fullscreen
    // gradients remain full width; movie pictures and captions use the centre.
    const bool movie_frame = movie_active && fragment && fragment->hash == "eaf335c3d6a05d48";
    const auto& position = g_state.attribs[0];
    const unsigned stream = position.stream;
    if (stream >= 15 || stream >= g_state.streams.size() || !(in.used & (1u << stream)) ||
        (position.format != 22 && position.format != 34 && position.format != 46)) return;
    const auto& range = g_state.vertex_buffers[stream];
    const unsigned stride = g_state.streams[stream].stride;
    if (!stride || g_state.streams[stream].divisor) return;
    const auto* vertices = in.vertex[stream].ptr ? in.vertex[stream].ptr : guest_bytes(range.address);
    const auto* indices = in.index.ptr ? in.index.ptr : indexed ? guest_bytes(cmd.a[0]) : nullptr;
    const unsigned count = unsigned(std::max(0, cmd.i[indexed ? 0 : 1]));
    if (!vertices || !count || count > 16384 || (indexed && !indices)) return;
    const unsigned index_bytes = indexed ? (in.index_type == VK_INDEX_TYPE_UINT32 ? 4 :
        in.index_type == VK_INDEX_TYPE_UINT16 ? 2 : 1) : 0;
    std::vector<uint32_t> referenced;
    referenced.reserve(count);
    float left = INFINITY, right = -INFINITY, top = INFINITY, bottom = -INFINITY;
    for (unsigned i = 0; i < count; ++i) {
        uint32_t index = i;
        if (indexed) { index = 0; std::memcpy(&index, indices + size_t(i) * index_bytes, index_bytes); }
        const int64_t vertex = int64_t(index) + cmd.i[indexed ? 1 : 0];
        if (vertex < 0) return;
        referenced.push_back(uint32_t(vertex));
        const uint64_t offset = uint64_t(vertex) * stride + position.offset;
        if (offset > range.size || range.size - offset < 8) return;
        float xy[2]; std::memcpy(xy, vertices + offset, sizeof xy);
        if (!std::isfinite(xy[0]) || !std::isfinite(xy[1])) return;
        left = std::min(left, xy[0]); right = std::max(right, xy[0]);
        top = std::min(top, xy[1]); bottom = std::max(bottom, xy[1]);
    }
    // This shader also draws clip-space quads for postprocessing. Those positions
    // are not pixel coordinates and must retain the original full viewport.
    if (shader.hash == "52421ce0a854d776" &&
        std::max({std::fabs(left),std::fabs(right),std::fabs(top),std::fabs(bottom)}) <= 4.0f) return;
    // The story depth-of-field composite (e009_010) shares a UI shader,
    // but its four corners are scaled by the target dimensions twice.
    // Keep the composite aligned with the scene behind it.
    if (shader.hash == "093a5ab71a472c34" && count == 4 &&
        left == 0 && top == 0 && right == width * width && bottom == height * height) return;
    // Fullscreen fades and lighting gradients must still cover the whole world.
    if (shader.hash == "52421ce0a854d776" && right - left >= width * 0.8f) return;
    bool sprite_atlas=false, tutorial_image=false;
    bool screen_shade=false, subtitle_shade=false;
    if(g_state.textures[1][0]) {
        uint64_t texture=0; SamplerInfo sampler{};
        texture_for(g_state.textures[1][0],texture,sampler);
        if(const auto* source=get<Texture>(texture)) {
            uint32_t block_width=1,block_height=1,bytes=0;
            format_block(source->format,block_width,block_height,bytes);
            sprite_atlas=block_width>1 || block_height>1;
            screen_shade=sprite_atlas && source->width==64 && source->height==32;
            subtitle_shade=sprite_atlas && source->width==32 && source->height==512;
            // The four controller tutorial pictures have exact content identities.
            tutorial_image=source->image && source->image->controller_art_id>=1 && source->image->controller_art_id<=4;
        }
    }
    // The cinematic shade combines a screen-sized layer and a lower
    // gradient that overscans the authored 1280x720 canvas. Both cover
    // the scene even when dialogue or pause controls are centred.
    if (!movie_active && !tutorial_image && shader.hash == "f772736a5b6f7087" && count == 6) {
        if (screen_shade && left == 0 && top == 0 && right == width && bottom == height) return;
        if (subtitle_shade && std::fabs(left + width / 128.f) <= 1.f &&
            std::fabs(right - width * (1300.f / 1280.f)) <= 1.f &&
            std::fabs(top - height * (440.f / 720.f)) <= 1.f &&
            std::fabs(bottom - height * (740.f / 720.f)) <= 1.f) return;
    }
    // Native tutorial backdrops include a full-width lower shade and a pair
    // of full-height gradient quads. Both cover the expanded world, separate
    // from the centred illustration and its text.
    if (!tutorial_image && !movie_frame && !centered_ui &&
        ((count <= 6 && left <= width * 0.01f && right >= width * 0.99f) ||
         (count <= 12 && right-left >= width * 0.8f &&
          top <= height * 0.01f && bottom >= height * 0.99f))) return;
    const auto group_layout = [&](float lo,float hi,float y0,float y1) {
        // The field's currency group remains at the outer right even while
        // a centred dialogue, save panel or pause menu is drawn over the world.
        const bool currency_hud=preserve_hud && lo>=width*.65f &&
            y0>=0 && y1<=height*.16f;
        // The bar controls form one right-edge panel, including its lower row.
        const bool bar_controls=bar_hud && lo>=width*.65f && y0>=0 && y1<=height*.23f;
        const bool field_menu_hud=field_hud && hi<=width*.20f && y0>=height*.90f;
        // The pre-play world already draws its minimap, prompts, currency and
        // combo groups during the fade. The stage title occupies the middle
        // band and retains the same authored canvas as the preceding map.
        const bool stage_hud=stage_world_hud &&
            (hi<=width*.30f || (lo>=width*.65f &&
             (y1<=height*.36f || y0>=height*.70f)));
        // The tutorial advance icon belongs beside its caption, below the
        // right-side score groups. Keep it on the same authored canvas.
        const bool tutorial_hud=puzzle_hud &&
            (hi<=width*.30f || (lo>=width*.65f && y1<=height*.36f));
        return (tutorial_image || (centered_ui && !currency_hud && !field_menu_hud && !stage_hud && !bar_controls && !tutorial_hud))
            ? catherine::ultrawide::HorizontalLayout{(width-height*16.0f/9.0f)*0.5f,height*16.0f/9.0f}
            : catherine::ultrawide::hud_layout(width,height,lo,hi);
    };
    const auto layout=group_layout(left,right,top,bottom);
    // Catherine batches unrelated atlas sprites, for example the centred mail
    // icon and the left Esc prompt. Their shared draw cannot share one viewport.
    // Font strings stay together so their glyphs retain their native spacing.
    if(sprite_atlas && !tutorial_image && (!centered_ui || preserve_hud) && indexed && mode==4 && count%6==0 && count>6 &&
       sc.offset.x<=vp.x && int64_t(sc.offset.x)+sc.extent.width>=vp.x+vp.width) {
        std::map<uint32_t,float> offsets;
        bool valid=true, mixed=false;
        float first_offset=0;
        for(unsigned first=0;first<count && valid;first+=6) {
            float lo=INFINITY,hi=-INFINITY,y0=INFINITY,y1=-INFINITY;
            std::set<uint32_t> quad;
            for(unsigned i=0;i<6;++i) {
                const uint32_t vertex=referenced[first+i];quad.insert(vertex);
                float xy[2];std::memcpy(xy,vertices+uint64_t(vertex)*stride+position.offset,8);
                lo=std::min(lo,xy[0]);hi=std::max(hi,xy[0]);
                y0=std::min(y0,xy[1]);y1=std::max(y1,xy[1]);
            }
            if(quad.size()!=4) { valid=false;break; }
            const float offset=group_layout(lo,hi,y0,y1).x;
            if(!first)first_offset=offset;
            mixed|=offset!=first_offset;
            for(uint32_t vertex:quad) {
                const auto [it,inserted]=offsets.emplace(vertex,offset);
                if(!inserted && it->second!=offset)valid=false;
            }
        }
        const uint64_t copy_bytes=offsets.empty()?0:(uint64_t(offsets.rbegin()->first)+1)*stride;
        if(valid && mixed && copy_bytes && copy_bytes<=range.size && copy_bytes<=1024*1024) {
            Upload patched=upload(vertices,copy_bytes,16);
            const float scale=height*16.0f/(width*9.0f);
            for(const auto& [vertex,offset]:offsets) {
                const uint64_t at=uint64_t(vertex)*stride+position.offset;
                float x;std::memcpy(&x,vertices+at,4);x=x*scale+offset;
                std::memcpy(patched.ptr+at,&x,4);
            }
            in.vertex[stream]=patched;
            return;
        }
    }
    static const uint64_t trace_from=[] { const char* e=std::getenv("CATHERINE_TRACE_ULTRAWIDE_UI"); return e?std::strtoull(e,nullptr,10):UINT64_MAX; }();
    static unsigned traced=0;
    if(g_stats.done>=trace_from && traced++<160)
        log("UltraUI draw=%llu shader=%s count=%u bounds=%g,%g,%g,%g viewport=%g,%g offset=%g new_width=%g",
            (unsigned long long)g_stats.done,shader.hash.c_str(),count,left,top,right,bottom,width,height,layout.x,layout.width);
    const float scale = layout.width / width;
    const float original_x = vp.x;
    vp.x += layout.x; vp.width = layout.width;
    const int32_t x0 = std::max(0, int32_t(std::floor(vp.x + (sc.offset.x - original_x) * scale)));
    const int32_t x1 = std::max(x0, int32_t(std::ceil(vp.x + (int64_t(sc.offset.x) + sc.extent.width - original_x) * scale)));
    sc.offset.x = x0; sc.extent.width = uint32_t(x1 - x0);
}
