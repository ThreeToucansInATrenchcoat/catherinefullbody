#pragma once

// The desktop renderer must retain CPU character fallback even when native GPU
// skinning is initially selected: a live health check can fail later. Alternate
// compute ownership/submission experiments are incompatible with that guarantee.
inline constexpr bool desktop_cpu_fallback_required() {
#if defined(__x86_64__) && (defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__)))
    return true;
#else
    return false;
#endif
}
