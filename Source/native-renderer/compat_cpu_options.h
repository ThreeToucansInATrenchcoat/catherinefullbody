#pragma once
#include <cstdlib>
#include <cstring>
namespace catherine::compat_cpu {
inline bool simd() {
    static const bool enabled=[] {const auto* e=std::getenv("CATHERINE_COMPAT_SIMD");return !e||std::strcmp(e,"0");}();
    return enabled;
}
}
