#version 450
#extension GL_GOOGLE_include_directive : require
layout(push_constant) uniform Metrics { vec4 metrics; } p;
#define SMAA_RT_METRICS p.metrics
#define SMAA_GLSL_4 1
#define SMAA_PRESET_ULTRA 1
#include "smaa/SMAA.hlsl"
layout(set=0,binding=0) uniform sampler2D color_tex;
layout(set=0,binding=1) uniform sampler2D edges_tex;
layout(set=0,binding=2) uniform sampler2D area_tex;
layout(set=0,binding=3) uniform sampler2D search_tex;
layout(location=0) in vec2 uv;
layout(location=0) out vec4 color;
void main() {
 vec2 pixcoord;vec4 offset[3];SMAABlendingWeightCalculationVS(uv,pixcoord,offset);
 color=SMAABlendingWeightCalculationPS(uv,pixcoord,offset,edges_tex,area_tex,search_tex,vec4(0.0));
}
