#version 450
// Catherine presentation and FXAA. FXAA is an edge-directed, single-pass LDR
// filter following Timothy Lottes' algorithm description:
// https://developer.download.nvidia.com/assets/gamedev/files/sdk/11/FXAA_WhitePaper.pdf
// This implementation uses a bounded eight-texel span and contrast rejection.
layout(set = 0, binding = 0) uniform sampler2D src;
layout(set = 0, binding = 2) uniform sampler2D dev_ui;
layout(set = 0, binding = 3) uniform sampler2D fps_ui;
layout(set = 0, binding = 1) uniform Overlay { vec4 shape[32]; } ov;
layout(push_constant) uniform P {
    vec4 rot;     // mat2 columns
    vec4 off;     // rotation offset, overlay count, upright target aspect ratio
    vec4 box;     // upright destination rectangle
    vec4 crop;    // source rectangle in normalized texture coordinates
    vec4 aa;  // source texel width/height, FXAA enabled, DEV overlay visible
    vec4 fps_box;
    vec4 fps_uv;
} p;
layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 color;

vec3 sample_picture(vec2 at) {
    // Filtering must not read pixels outside an NVN window crop.
    vec2 half_texel = 0.5 * p.aa.xy;
    return textureLod(src, clamp(at, p.crop.xy + half_texel,
                                p.crop.xy + p.crop.zw - half_texel), 0.0).rgb;
}
float luma(vec3 rgb) { return dot(rgb, vec3(0.299, 0.587, 0.114)); }
vec3 fxaa(vec2 at) {
    vec2 pixel = p.aa.xy;
    vec3 center = sample_picture(at);
    float nw = luma(sample_picture(at + vec2(-1.0, -1.0) * pixel));
    float ne = luma(sample_picture(at + vec2( 1.0, -1.0) * pixel));
    float sw = luma(sample_picture(at + vec2(-1.0,  1.0) * pixel));
    float se = luma(sample_picture(at + vec2( 1.0,  1.0) * pixel));
    float middle = luma(center);
    float low = min(middle, min(min(nw, ne), min(sw, se)));
    float high = max(middle, max(max(nw, ne), max(sw, se)));
    if (high - low < max(1.0 / 32.0, high * (1.0 / 8.0))) return center;

    vec2 direction = vec2(-((nw + ne) - (sw + se)), (nw + sw) - (ne + se));
    float reduction = max((nw + ne + sw + se) * (1.0 / 32.0), 1.0 / 128.0);
    direction *= 1.0 / (min(abs(direction.x), abs(direction.y)) + reduction);
    direction = clamp(direction, vec2(-8.0), vec2(8.0)) * pixel;
    vec3 inner = 0.5 * (sample_picture(at - direction * (1.0 / 6.0)) +
                        sample_picture(at + direction * (1.0 / 6.0)));
    vec3 outer = inner * 0.5 + 0.25 * (sample_picture(at - direction * 0.5) +
                                      sample_picture(at + direction * 0.5));
    float filtered = luma(outer);
    return filtered < low || filtered > high ? inner : outer;
}
void main() {
    vec2 up = mat2(p.rot.xy, p.rot.zw) * uv + p.off.xy;
    vec2 b = (up - p.box.xy) / p.box.zw;
    vec3 c = vec3(0.0);
    if (all(greaterThanEqual(b, vec2(0.0))) && all(lessThanEqual(b, vec2(1.0)))) {
        vec2 at = p.crop.xy + b * p.crop.zw;
        c = p.aa.z > 0.5 ? fxaa(at) : texture(src, at).rgb;
    }
    // Host controls remain sharp: compose them after filtering the game image.
    for (int i = 0; i < int(p.off.z); i++) {
        vec4 s = ov.shape[i];
        float d = length(vec2((up.x - s.x) * p.off.w, up.y - s.y));
        if (d < s.z) c = mix(c, vec3(1.0), s.w);
        else if (d < s.z + 0.005) c = mix(c, vec3(1.0), min(1.0, s.w * 3.0));
    }
    if (p.aa.w > 0.5) {
        // Match content_pointer's centered 1920x1080 canvas in the upright
        // client area, independently of the game/movie's crop or aspect.
        const float menu_aspect = 1920.0 / 1080.0;
        vec2 menu_scale = max(vec2(p.off.w / menu_aspect, menu_aspect / p.off.w), vec2(1.0));
        vec2 menu_uv = (up - 0.5) * menu_scale + 0.5;
        bool inside_menu = all(greaterThanEqual(menu_uv, vec2(0.0))) &&
                           all(lessThan(menu_uv, vec2(1.0)));
        // Continue the canvas backdrop into the margins without stretching UI.
        vec4 menu = inside_menu ? texture(dev_ui, menu_uv) : vec4(0.0, 0.0, 0.0, 128.0 / 255.0);
        c = menu.rgb + c * (1.0-menu.a);
    }
    if(p.fps_box.z>0.0 && p.fps_box.w>0.0){
        vec2 counter_uv=(up-p.fps_box.xy)/p.fps_box.zw;
        if(all(greaterThanEqual(counter_uv,vec2(0.0)))&&all(lessThan(counter_uv,vec2(1.0)))){
            vec4 counter=texture(fps_ui,counter_uv*p.fps_uv.xy);
            c=counter.rgb+c*(1.0-counter.a);
        }
    }
    color = vec4(c, 1.0);
}
