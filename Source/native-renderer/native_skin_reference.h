#pragma once
#include <array>
#include <cfenv>
#include <cmath>
#include <cstdint>
#include <cstring>
#if defined(__x86_64__) || defined(_M_X64)
#include <immintrin.h>
#endif

// Independent, baseline-CPU reference for the native shaders. std::fma supplies
// fused rounding even without hardware FMA. Match the shader's explicit FTZ/DAZ,
// operation order, canonical values and untouched payload bits.
namespace skin_reference {
inline uint32_t bits(float v) { uint32_t b; std::memcpy(&b,&v,4); return b; }
inline float value(uint32_t b) { float v; std::memcpy(&v,&b,4); return v; }
inline float ftz(float v) { auto b=bits(v); return value((b&0x7f800000u)?b:(b&0x80000000u)); }
inline float input(uint32_t b) { return ftz(value(b)); }
struct Rounding {
    int saved_round=std::fegetround();
#if defined(__x86_64__) || defined(_M_X64)
    unsigned saved=_mm_getcsr();
#endif
    Rounding() {
        // Software fma can use the C runtime's rounding state as well as MXCSR.
        std::fesetround(FE_TONEAREST);
#if defined(__x86_64__) || defined(_M_X64)
        _mm_setcsr((saved&~_MM_ROUND_MASK)|_MM_ROUND_NEAREST|_MM_MASK_MASK|_MM_FLUSH_ZERO_ON|_MM_DENORMALS_ZERO_ON);
#endif
    }
    ~Rounding() {
        if(saved_round!=-1)std::fesetround(saved_round);
#if defined(__x86_64__) || defined(_M_X64)
        _mm_setcsr(saved);
#endif
    }
};
inline float transform(const uint32_t* palette,uint32_t joint,const uint32_t* v,unsigned row,bool position) {
    const auto* m=palette+uint64_t(joint)*16+row*4;
    float n=ftz(input(v[0])*input(m[0]));
    n=ftz(std::fma(input(v[1]),input(m[1]),n));
    n=ftz(std::fma(input(v[2]),input(m[2]),n));
    if(position)n=ftz(std::fma(input(v[3]),input(m[3]),n));
    return n;
}
// Source/palette bounds and joints must have been validated by the caller.
inline void run(const uint32_t* source,const uint32_t* palette,uint32_t* output,uint32_t count,bool tangent,
                const std::array<uint32_t,4>* validated_joints=nullptr) {
    Rounding rounding;
    for(uint32_t i=0;i<count;++i) {
        const auto* s=source+uint64_t(i)*(tangent?20:16);
        const auto* w=s+(tangent?12:8);const auto* j=validated_joints?validated_joints[i].data():w+4;
        auto* d=output+uint64_t(i)*(tangent?12:8);
        for(unsigned part=0;part<(tangent?3u:2u);++part) {
            const bool canonical=part==(tangent?2u:0u)&&s[part*4]==0xffc00000u&&
                s[part*4+1]==0xffc00000u&&s[part*4+2]==0xffc00000u&&
                (tangent||s[3]==0x3f800000u);
            for(unsigned row=0;row<3;++row) {
                if(canonical) { d[part*4+row]=0x7fffffffu;continue; }
                float n=ftz(transform(palette,j[1],s+part*4,row,part==0)*input(w[1]));
                for(unsigned b:{0u,2u,3u})n=ftz(std::fma(transform(palette,j[b],s+part*4,row,part==0),input(w[b]),n));
                d[part*4+row]=bits(n);
            }
        }
        d[3]=0x3f800000u;
    }
}
// Morph records preserve every non-xyz word, including arbitrary W payloads.
inline void morph(const float* source, const float* base, float* output, uint32_t count,
                  float weight, uint32_t output_words, uint32_t base_words) {
    Rounding rounding;
    weight = ftz(weight);
    for (uint32_t i=0; i<count; ++i)
        for (unsigned lane=0; lane<3; ++lane)
            output[uint64_t(i)*output_words+lane] = ftz(std::fma(ftz(source[uint64_t(i)*4+lane]),
                weight, ftz(base[uint64_t(i)*base_words+lane])));
}

}
