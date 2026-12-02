#pragma once
#include <atomic>

namespace catherine::render_status {
// Published by the renderer; the window thread never reads its mutable state.
inline std::atomic<bool> gpu_skinning{false};
inline const wchar_t* skinning_label() {
    return gpu_skinning.load(std::memory_order_relaxed)?L"[GPU Skinning]":L"[CPU Skinning]";
}
}
