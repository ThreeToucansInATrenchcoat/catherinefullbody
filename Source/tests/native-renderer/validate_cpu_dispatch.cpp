#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "cpu_dispatch.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <immintrin.h>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif
#define DECL(P)                                                                \
  extern "C" bool P##_bytes(const void *, const void *, size_t);               \
  extern "C" bool P##_shapes(const void *, const void *, const void *,         \
                             const void *);                                    \
  extern "C" void P##_preserved(const uint8_t *, uint32_t *, uint32_t, bool,   \
                                bool);                                         \
  extern "C" bool P##_palette(const uint8_t *, uint32_t);                      \
  extern "C" uint64_t P##_diff(uint8_t *, const uint8_t *, const uint8_t *,    \
                               uint64_t);
DECL(cpu_avx) DECL(cpu_avx2) static unsigned checks;
static uint32_t seed = 0x546712ab;
static uint32_t next() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return seed;
}
#define CHECK(x)                                                               \
  do {                                                                         \
    ++checks;                                                                  \
    if (!(x)) {                                                                \
      printf("FAIL line %d check %u\n", __LINE__, checks);                     \
      abort();                                                                 \
    }                                                                          \
  } while (0)
struct Guard {
  uint8_t *p;
#ifndef _WIN32
  const size_t page=size_t(sysconf(_SC_PAGESIZE));
#endif
  Guard() {
#ifdef _WIN32
    p=(uint8_t*)VirtualAlloc(nullptr,131072+4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);
    CHECK(p);
    DWORD old;
    CHECK(VirtualProtect(p + 131072, 4096, PAGE_NOACCESS, &old));
#else
    p=(uint8_t*)mmap(nullptr,131072+page,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);
    CHECK(p!=MAP_FAILED);
    CHECK(mprotect(p+131072,page,PROT_NONE)==0);
#endif
  }
  ~Guard() {
#ifdef _WIN32
    VirtualFree(p,0,MEM_RELEASE);
#else
    munmap(p,131072+page);
#endif
  }
  uint8_t *end(size_t n) {
    CHECK(n <= 131072);
    return p + 131072 - n;
  }
};
struct Range {
  uint64_t address, size;
};
void test(const CpuKernels &k) {
  Guard a, b, d;
  unsigned saved = _mm_getcsr();
  for (unsigned n = 0; n < 4096; ++n) {
    auto *x = a.end(n);
    auto *y = b.end(n);
    for (unsigned j = 0; j < n; ++j)
      x[j] = y[j] = uint8_t(next());
    CHECK(k.bytes(x, y, n));
    if (n) {
      y[n / 2] ^= 1;
      CHECK(!k.bytes(x, y, n));
    }
    CHECK(_mm_getcsr() == saved);
  }
  for (unsigned repeat = 0; repeat < 20000; ++repeat) {
    Range a0[18], b0[18], a1[18], b1[18];
    for (unsigned j = 0; j < 18; ++j) {
      a0[j] = {next() & 1 ? next() : 0, next()};
      b0[j] = a0[j];
      a1[j] = {next() & 1 ? next() : 0, next()};
      b1[j] = a1[j];
      if (b0[j].address)
        b0[j].address = 1;
      if (b1[j].address)
        b1[j].address = 3;
    }
    CHECK(k.shapes(a0, b0, a1, b1));
    auto &edit = (repeat & 1 ? b0 : b1)[(repeat / 2) % 18];
    if (repeat & 2)
      edit.size ^= 1;
    else
      edit.address = edit.address ? 0 : 1;
    CHECK(!k.shapes(a0, b0, a1, b1));
  }
  for (unsigned n = 0; n <= 513; ++n)
    for (bool t : {false, true})
      for (bool pre : {false, true}) {
        unsigned stride = t ? 48 : 32;
        auto *x = a.end(n * stride);
        auto *y = d.end(n * (t ? 8 : 4));
        for (unsigned j = 0; j < n * stride; ++j)
          x[j] = uint8_t(next());
        std::vector<uint8_t> expected(n * (t ? 8 : 4));
        for (unsigned j = 0; j < n; ++j) {
          memcpy(expected.data() + j * (t ? 8 : 4), x + j * stride + 28, 4);
          if (t)
            memcpy(expected.data() + j * 8 + 4, x + j * stride + 44, 4);
        }
        k.preserved(x, (uint32_t *)y, n, t, pre);
        CHECK(!memcmp(y, expected.data(), expected.size()));
        CHECK(_mm_getcsr() == saved);
      }
  for (unsigned n = 0; n <= 128; ++n) {
    auto *x = a.end(n * 64);
    memset(x, 0, n * 64);
    CHECK(k.palette(x, n));
    if (n) {
      uint32_t bad = 0x7fc12345;
      memcpy(x + (n - 1) * 64 + 48, &bad, 4);
      CHECK(k.palette(x, n));
      memcpy(x + (n - 1) * 64 + 44, &bad, 4);
      CHECK(!k.palette(x, n));
    }
  }
  for (unsigned n = 0; n <= 1024; ++n) {
    auto *f = a.end(n);
    auto *w = b.end(n);
    auto *out = d.end(n);
    for (unsigned j = 0; j < n; ++j) {
      w[j] = uint8_t(next());
      f[j] = (next() & 3) ? w[j] : uint8_t(next());
      out[j] = uint8_t(next());
    }
    std::vector<uint8_t> expected(out, out + n);
    unsigned bulk = n & ~31u;
    for (unsigned j = 0; j < bulk; j += 4)
      if (memcmp(f + j, w + j, 4))
        memcpy(expected.data() + j, f + j, 4);
    CHECK(k.diff(out, f, w, n) == bulk);
    CHECK(!memcmp(out, expected.data(), n));
    CHECK(_mm_getcsr() == saved);
  }
}
int main() {
  for (unsigned f = 0; f < 8; ++f) {
    CHECK(catherine_cpu_choose(f, "avx") == 1);
    CHECK(catherine_cpu_choose(f, nullptr) == ((f & 3) == 3 ? 2 : 1));
    CHECK(catherine_cpu_choose(f, "avx2") == ((f & 3) == 3 ? 2 : 1));
  }
  const auto *k = catherine_cpu_kernels();
  test(*k);
  CpuKernels avx = {cpu_avx_bytes, cpu_avx_shapes, cpu_avx_preserved,
                    cpu_avx_palette, cpu_avx_diff};
  test(avx);
  if ((catherine_cpu_detected & 3) == 3) {
    CpuKernels avx2 = {cpu_avx2_bytes, cpu_avx2_shapes, cpu_avx2_preserved,
                       cpu_avx2_palette, cpu_avx2_diff};
    test(avx2);
  }
  printf("PASS checks=%u detected=%u selected=%u; guard pages, random bit "
         "payloads, tails, nullness, selective writes and MXCSR\n",
         checks, catherine_cpu_detected, catherine_cpu_selected);
}
