#include "cpu_dispatch.h"
#include <cstdlib>
#include <cstring>
#include <immintrin.h>
struct Range {
  uint64_t address, size;
};
#define CAT2(a, b) a##b
#define CAT(a, b) CAT2(a, b)
#if CPU_VARIANT
#define NAME(s) CAT(cpu_avx2_, s)
#else
#define NAME(s) CAT(cpu_avx_, s)
#endif
static inline void hit(unsigned k) {
  if (catherine_cpu_diagnostics)
    catherine_cpu_count(CPU_VARIANT, k);
}
namespace {
void native_preserved_words_scalar(const uint8_t *source, uint32_t *output,
                                   uint32_t count, bool tangent,
                                   bool prefetch) {
  const uint32_t stride = tangent ? 48 : 32;
  for (uint32_t i = 0; i < count; ++i) {
    if (prefetch && !(i & 15u) && count - i > 144u) {
      const auto *next = source + uint64_t(i + 128) * stride;
      for (uint32_t at = 0; at < stride * 16; at += 64)
        _mm_prefetch(reinterpret_cast<const char *>(next + at), _MM_HINT_T0);
    }
    std::memcpy(output + uint64_t(i) * (tangent ? 2 : 1),
                source + uint64_t(i) * stride + 28, 4);
    if (tangent)
      std::memcpy(output + uint64_t(i) * 2 + 1,
                  source + uint64_t(i) * stride + 44, 4);
  }
}
#if CPU_VARIANT
__attribute__((target("avx2"))) void
native_preserved_words_packed(const uint8_t *source, uint32_t *output,
                              uint32_t count, bool tangent, bool prefetch) {
  const uint32_t stride = tangent ? 48 : 32;
  uint32_t i = 0;
  const __m256i select = _mm256_setr_epi32(3, 7, 3, 7, 3, 7, 3, 7);
  for (; i + 8 <= count; i += 8) {
    if (prefetch && count - i > 136u) {
      const auto *next = source + uint64_t(i + 128) * stride;
      for (uint32_t at = 0; at < stride * 8; at += 64)
        _mm_prefetch(reinterpret_cast<const char *>(next + at), _MM_HINT_T0);
    }
    const auto *base = source + uint64_t(i) * stride;
    if (!tangent) {
      auto four = [&](unsigned offset) {
        const __m128i a = _mm_loadu_si128(reinterpret_cast<const __m128i *>(
            base + uint64_t(offset) * 32 + 16));
        const __m128i b = _mm_loadu_si128(reinterpret_cast<const __m128i *>(
            base + uint64_t(offset + 1) * 32 + 16));
        const __m128i c = _mm_loadu_si128(reinterpret_cast<const __m128i *>(
            base + uint64_t(offset + 2) * 32 + 16));
        const __m128i d = _mm_loadu_si128(reinterpret_cast<const __m128i *>(
            base + uint64_t(offset + 3) * 32 + 16));
        return _mm_unpackhi_epi64(_mm_unpackhi_epi32(a, b),
                                  _mm_unpackhi_epi32(c, d));
      };
      const auto words =
          _mm256_inserti128_si256(_mm256_castsi128_si256(four(0)), four(4), 1);
      _mm256_storeu_si256(reinterpret_cast<__m256i *>(output + i), words);
    } else {
      __m128i pairs[4];
      for (unsigned n = 0; n < 4; ++n) {
        const auto a = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(
            base + uint64_t(n * 2) * 48 + 16));
        const auto b = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(
            base + uint64_t(n * 2 + 1) * 48 + 16));
        pairs[n] = _mm_unpacklo_epi64(
            _mm256_castsi256_si128(_mm256_permutevar8x32_epi32(a, select)),
            _mm256_castsi256_si128(_mm256_permutevar8x32_epi32(b, select)));
      }
      _mm256_storeu_si256(reinterpret_cast<__m256i *>(output + uint64_t(i) * 2),
                          _mm256_inserti128_si256(
                              _mm256_castsi128_si256(pairs[0]), pairs[1], 1));
      _mm256_storeu_si256(
          reinterpret_cast<__m256i *>(output + uint64_t(i) * 2 + 8),
          _mm256_inserti128_si256(_mm256_castsi128_si256(pairs[2]), pairs[3],
                                  1));
    }
  }
  if (i < count)
    native_preserved_words_scalar(source + uint64_t(i) * stride,
                                  output + uint64_t(i) * (tangent ? 2 : 1),
                                  count - i, tangent, false);
}
#else
void native_preserved_words_sse(const uint8_t *source, uint32_t *output,
                                uint32_t count, bool tangent, bool prefetch) {
  const uint32_t stride = tangent ? 48 : 32;
  uint32_t i = 0;
  auto four = [&](const uint8_t *base, unsigned offset) {
    const auto a =
        _mm_loadu_si128(reinterpret_cast<const __m128i *>(base + offset));
    const auto b = _mm_loadu_si128(
        reinterpret_cast<const __m128i *>(base + stride + offset));
    const auto c = _mm_loadu_si128(
        reinterpret_cast<const __m128i *>(base + 2 * stride + offset));
    const auto d = _mm_loadu_si128(
        reinterpret_cast<const __m128i *>(base + 3 * stride + offset));
    return _mm_unpackhi_epi64(_mm_unpackhi_epi32(a, b),
                              _mm_unpackhi_epi32(c, d));
  };
  for (; count - i >= 4; i += 4) {
    const auto *base = source + uint64_t(i) * stride;
    if (prefetch && count - i > 132u)
      for (unsigned k = 0; k < stride * 4; k += 64)
        _mm_prefetch(reinterpret_cast<const char *>(base + 128 * stride + k),
                     _MM_HINT_T0);
    const auto normal = four(base, 16);
    if (tangent) {
      const auto tang = four(base, 32);
      _mm_storeu_si128(reinterpret_cast<__m128i *>(output + uint64_t(i) * 2),
                       _mm_unpacklo_epi32(normal, tang));
      _mm_storeu_si128(
          reinterpret_cast<__m128i *>(output + uint64_t(i) * 2 + 4),
          _mm_unpackhi_epi32(normal, tang));
    } else
      _mm_storeu_si128(reinterpret_cast<__m128i *>(output + i), normal);
  }
  if (i < count)
    native_preserved_words_scalar(source + uint64_t(i) * stride,
                                  output + uint64_t(i) * (tangent ? 2 : 1),
                                  count - i, tangent, false);
}
#endif
bool native_palette_valid(const uint8_t *bytes, uint32_t count) {
#if !CPU_VARIANT
  const auto magnitude = _mm_set1_epi32(0x7fffffff),
             limit = _mm_set1_epi32(0x4e800000);
  auto bad = _mm_setzero_si128();
  for (uint32_t n = 0; n < count; ++n)
    for (unsigned k = 0; k < 3; ++k) {
      const auto value = _mm_loadu_si128(
          reinterpret_cast<const __m128i *>(bytes + uint64_t(n) * 64 + k * 16));
      bad = _mm_or_si128(
          bad, _mm_cmpgt_epi32(_mm_and_si128(value, magnitude), limit));
    }
  return _mm_movemask_epi8(bad) == 0;
#else
  const __m256i magnitude = _mm256_set1_epi32(0x7fffffff),
                limit = _mm256_set1_epi32(0x4e800000);
  __m256i bad = _mm256_setzero_si256();
  for (uint32_t n = 0; n < count; ++n) {
    const auto *matrix = bytes + uint64_t(n) * 64;
    const auto first =
        _mm256_loadu_si256(reinterpret_cast<const __m256i *>(matrix));
    const auto third = _mm256_zextsi128_si256(
        _mm_loadu_si128(reinterpret_cast<const __m128i *>(matrix + 32)));
    bad = _mm256_or_si256(
        bad, _mm256_cmpgt_epi32(_mm256_and_si256(first, magnitude), limit));
    bad = _mm256_or_si256(
        bad, _mm256_cmpgt_epi32(_mm256_and_si256(third, magnitude), limit));
  }
  return _mm256_movemask_epi8(bad) == 0;
#endif
}
} // namespace
extern "C" bool NAME(bytes)(const void *a, const void *b, size_t n) {
  hit(0);
  const auto *x = static_cast<const uint8_t *>(a);
  const auto *y = static_cast<const uint8_t *>(b);
  static const bool unroll=[] {const char*p=std::getenv("CATHERINE_NATIVE_BYTES_UNROLL");return p&&p[0]=='1'&&!p[1];}();
  if(unroll){
#if CPU_VARIANT
    while(n>=128){
      const auto d0=_mm256_xor_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x)),_mm256_loadu_si256(reinterpret_cast<const __m256i*>(y)));
      const auto d1=_mm256_xor_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x+32)),_mm256_loadu_si256(reinterpret_cast<const __m256i*>(y+32)));
      const auto d2=_mm256_xor_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x+64)),_mm256_loadu_si256(reinterpret_cast<const __m256i*>(y+64)));
      const auto d3=_mm256_xor_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(x+96)),_mm256_loadu_si256(reinterpret_cast<const __m256i*>(y+96)));
      const auto d=_mm256_or_si256(_mm256_or_si256(d0,d1),_mm256_or_si256(d2,d3));
      if(!_mm256_testz_si256(d,d))return false;x+=128;y+=128;n-=128;
    }
#else
    while(n>=64){
      const auto d0=_mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(x)),_mm_loadu_si128(reinterpret_cast<const __m128i*>(y)));
      const auto d1=_mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(x+16)),_mm_loadu_si128(reinterpret_cast<const __m128i*>(y+16)));
      const auto d2=_mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(x+32)),_mm_loadu_si128(reinterpret_cast<const __m128i*>(y+32)));
      const auto d3=_mm_xor_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(x+48)),_mm_loadu_si128(reinterpret_cast<const __m128i*>(y+48)));
      const auto d=_mm_or_si128(_mm_or_si128(d0,d1),_mm_or_si128(d2,d3));
      if(!_mm_testz_si128(d,d))return false;x+=64;y+=64;n-=64;
    }
#endif
  }
#if CPU_VARIANT
  while (n >= 32) {
    auto p = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(x));
    auto q = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(y));
    if (_mm256_movemask_epi8(_mm256_cmpeq_epi8(p, q)) != -1)
      return false;
    x += 32;
    y += 32;
    n -= 32;
  }
#else
  while (n >= 16) {
    auto p = _mm_loadu_si128(reinterpret_cast<const __m128i *>(x));
    auto q = _mm_loadu_si128(reinterpret_cast<const __m128i *>(y));
    if (_mm_movemask_epi8(_mm_cmpeq_epi8(p, q)) != 0xffff)
      return false;
    x += 16;
    y += 16;
    n -= 16;
  }
#endif
  return std::memcmp(x, y, n) == 0;
}
extern "C" bool NAME(shapes)(const void *a, const void *b, const void *c,
                             const void *d) {
  hit(1);
  for (unsigned stage = 0; stage < 2; ++stage) {
    auto *x = static_cast<const Range *>(stage ? c : a);
    auto *y = static_cast<const Range *>(stage ? d : b);
#if CPU_VARIANT
    const auto zero = _mm256_setzero_si256();
    for (unsigned i = 0; i < 18; i += 2) {
      auto p = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(x + i));
      auto q = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(y + i));
      auto nulls = _mm256_xor_si256(_mm256_cmpeq_epi64(p, zero),
                                    _mm256_cmpeq_epi64(q, zero));
      auto mismatch = _mm256_blend_epi32(_mm256_xor_si256(p, q), nulls, 0x33);
      if (!_mm256_testz_si256(mismatch, mismatch))
        return false;
    }
#else
    const auto zero = _mm_setzero_si128();
    for (unsigned i = 0; i < 18; ++i) {
      auto p = _mm_loadu_si128(reinterpret_cast<const __m128i *>(x + i));
      auto q = _mm_loadu_si128(reinterpret_cast<const __m128i *>(y + i));
      auto nulls =
          _mm_xor_si128(_mm_cmpeq_epi64(p, zero), _mm_cmpeq_epi64(q, zero));
      auto mismatch = _mm_blend_epi16(nulls, _mm_xor_si128(p, q), 0xf0);
      if (!_mm_testz_si128(mismatch, mismatch))
        return false;
    }
#endif
  }
  return true;
}
extern "C" void NAME(preserved)(const uint8_t *s, uint32_t *d, uint32_t n,
                                bool t, bool p) {
  hit(2);
#if CPU_VARIANT
  native_preserved_words_packed(s, d, n, t, p);
#else
  native_preserved_words_sse(s, d, n, t, p);
#endif
}
extern "C" bool NAME(palette)(const uint8_t *p, uint32_t n) {
  hit(3);
  return native_palette_valid(p, n);
}
extern "C" uint64_t NAME(diff)(uint8_t *to, const uint8_t *from,
                               const uint8_t *was, uint64_t size) {
  hit(4);
  uint64_t k = 0;
  for (; k < (size & ~31ull); k += 32) {
#if CPU_VARIANT
    auto f = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(from + k));
    auto b = _mm256_loadu_si256(reinterpret_cast<const __m256i *>(was + k));
    auto same = _mm256_cmpeq_epi32(f, b);
    auto mask = _mm256_xor_si256(same, _mm256_set1_epi32(-1));
    _mm256_maskstore_epi32(reinterpret_cast<int *>(to + k), mask, f);
#else
    for (unsigned lane = 0; lane < 32; lane += 4)
      if (std::memcmp(from + k + lane, was + k + lane, 4))
        std::memcpy(to + k + lane, from + k + lane, 4);
#endif
  }
  return k;
}
