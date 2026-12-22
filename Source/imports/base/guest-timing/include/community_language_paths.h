#pragma once
#include "community_language.h"
#include "../../../../platform/launcher_paths.h"
#include <filesystem>
#include <string>

namespace catherine::community {
// Discover files once per run. Live language changes use this verified list.
// An isolated asset reader
// does not link the presentation layer and cannot select a community pack.
#ifdef CATHERINE_PAK_TESTING
inline std::filesystem::path locate(int) { return {}; }
#else
std::filesystem::path locate(int language);
#endif
inline const auto& installed() {
    static const auto available=[] {
        std::vector<int> result;
        for(int id=first;id<end;++id)if(!locate(id).empty())result.push_back(id);
        return result;
    }();
    return available;
}

inline bool fresh_russian_available() {
    static const bool available=!locate(russian).empty();
    return available;
}

} // namespace catherine::community
