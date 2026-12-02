#pragma once
#include <cstddef>
#include <cstdint>
struct CpuKernels {
  bool (*bytes)(const void *, const void *, size_t);
  bool (*shapes)(const void *, const void *, const void *, const void *);
  void (*preserved)(const uint8_t *, uint32_t *, uint32_t, bool, bool);
  bool (*palette)(const uint8_t *, uint32_t);
  uint64_t (*diff)(uint8_t *, const uint8_t *, const uint8_t *, uint64_t);
};
#ifdef _WIN32
#define CATHERINE_CPU_EXPORT __declspec(dllexport)
#else
#define CATHERINE_CPU_EXPORT __attribute__((visibility("default")))
#endif
extern "C" {
extern CATHERINE_CPU_EXPORT uint32_t catherine_cpu_selected,
    catherine_cpu_detected, catherine_cpu_diagnostics;
extern CATHERINE_CPU_EXPORT uint64_t catherine_cpu_calls[2][5];
const CpuKernels *catherine_cpu_kernels();
unsigned catherine_cpu_choose(unsigned features, const char *mode);
void catherine_cpu_count(unsigned variant, unsigned kernel);
}
