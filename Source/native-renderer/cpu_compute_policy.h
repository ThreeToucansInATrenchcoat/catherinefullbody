#pragma once
#include <cstdint>
#ifdef _WIN32
#include <intrin.h>
#else
#include <cpuid.h>
#endif

// These compute kernels use AVX/FMA, independently of the selected GPU.
inline constexpr bool catherine_cpu_compute_capable(uint32_t ecx, uint64_t xcr0) {
    constexpr uint32_t required = (1u << 12) | (1u << 26) | (1u << 27) | (1u << 28);
    return (ecx & required) == required && (xcr0 & 6u) == 6u;
}

inline bool catherine_cpu_compute_host_supported() {
    uint32_t ecx;
#ifdef _WIN32
    int cpu[4];
    __cpuid(cpu, 0);
    if (cpu[0] < 1) return false;
    __cpuid(cpu, 1);
    ecx = uint32_t(cpu[2]);
#else
    unsigned a, b, c, d;
    if (!__get_cpuid(1, &a, &b, &c, &d)) return false;
    ecx = c;
#endif
    // Do not execute XGETBV unless the CPU and OS advertise XSAVE support.
    if (!catherine_cpu_compute_capable(ecx, 6u)) return false;
    unsigned lo, hi;
    __asm__("xgetbv" : "=a"(lo), "=d"(hi) : "c"(0));
    return catherine_cpu_compute_capable(ecx, (uint64_t(hi) << 32) | lo);
}
