#include "cpu_dispatch.h"
#ifdef _WIN32
#include <intrin.h>
#define CPU_EXPORT __declspec(dllexport)
#else
#include <cpuid.h>
#define CPU_EXPORT __attribute__((visibility("default")))
static void cpu_cpuid(int r[4], unsigned leaf, unsigned subleaf) {
  unsigned a, b, c, d;
  __cpuid_count(leaf, subleaf, a, b, c, d);
  r[0] = a;
  r[1] = b;
  r[2] = c;
  r[3] = d;
}
#endif
#include <cstdlib>
#include <cstring>
extern "C" {
CPU_EXPORT uint32_t catherine_cpu_selected = 0, catherine_cpu_detected = 0,
                    catherine_cpu_diagnostics = 0;
CPU_EXPORT uint64_t catherine_cpu_calls[2][5]{};
void catherine_cpu_count(unsigned v, unsigned k) {
  __atomic_fetch_add(&catherine_cpu_calls[v][k], 1ull, __ATOMIC_RELAXED);
}
unsigned catherine_cpu_choose(unsigned features, const char *mode) {
  return (features & 3) == 3 && (!mode || std::strcmp(mode, "avx")) ? 2 : 1;
}
}
#define DECLARE(P)                                                             \
  extern "C" bool P##_bytes(const void *, const void *, size_t);               \
  extern "C" bool P##_shapes(const void *, const void *, const void *,         \
                             const void *);                                    \
  extern "C" void P##_preserved(const uint8_t *, uint32_t *, uint32_t, bool,   \
                                bool);                                         \
  extern "C" bool P##_palette(const uint8_t *, uint32_t);                      \
  extern "C" uint64_t P##_diff(uint8_t *, const uint8_t *, const uint8_t *,    \
                               uint64_t);
DECLARE(cpu_avx)
DECLARE(cpu_avx2) static void query_cpu(int r[4], unsigned leaf,
                                        unsigned subleaf) {
#ifdef _WIN32
  __cpuidex(r, leaf, subleaf);
#else
  cpu_cpuid(r, leaf, subleaf);
#endif
}
static unsigned detect() {
  int r[4];
  query_cpu(r, 0, 0);
  unsigned maxleaf = r[0];
  if (maxleaf < 1)
    return 0;
  query_cpu(r, 1, 0);
  unsigned ecx = r[2];
  if ((ecx & ((1u << 26) | (1u << 27) | (1u << 28))) !=
      ((1u << 26) | (1u << 27) | (1u << 28)))
    return 0;
  unsigned lo, hi;
  __asm__("xgetbv" : "=a"(lo), "=d"(hi) : "c"(0));
  if ((lo & 6) != 6)
    return 0;
  unsigned f = 1;
  if (ecx & (1u << 12))
    f |= 4;
  if (maxleaf >= 7) {
    query_cpu(r, 7, 0);
    if (r[1] & (1u << 5))
      f |= 2;
  }
  return f;
}
extern "C" const CpuKernels *catherine_cpu_kernels() {
  static const CpuKernels avx = {cpu_avx_bytes, cpu_avx_shapes,
                                 cpu_avx_preserved, cpu_avx_palette,
                                 cpu_avx_diff};
  static const CpuKernels avx2 = {cpu_avx2_bytes, cpu_avx2_shapes,
                                  cpu_avx2_preserved, cpu_avx2_palette,
                                  cpu_avx2_diff};
  static const CpuKernels *selected = [] {
    unsigned f = detect();
    catherine_cpu_detected = f;
    catherine_cpu_selected =
        catherine_cpu_choose(f, std::getenv("CATHERINE_CPU_MODE"));
    const char *d = std::getenv("CATHERINE_CPU_DIAGNOSTICS");
    catherine_cpu_diagnostics = d && d[0] == '1';
    return catherine_cpu_selected == 2 ? &avx2 : &avx;
  }();
  return selected;
}
