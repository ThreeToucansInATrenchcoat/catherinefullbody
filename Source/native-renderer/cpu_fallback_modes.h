#pragma once

// The desktop renderer owns CPU-skinned character results. Alternate compute
// ownership/submission experiments are incompatible with that requirement.
inline constexpr bool desktop_cpu_fallback_required() {
#if defined(__x86_64__) && (defined(_WIN32) || (defined(__linux__) && !defined(__ANDROID__)))
    return true;
#else
    return false;
#endif
}
