#pragma once
#include <atomic>
#include <cstdint>
#include "app_version.h"

namespace catherine::render_status {
// Published by the renderer; the window thread never reads its mutable state.
inline std::atomic<bool> initialized{false};
inline std::atomic<unsigned> fps{0};
inline std::atomic<uint64_t> render_extent{0},window_extent{0};
inline const wchar_t* version_label() {
    return app_version::wide_label();
}
}
