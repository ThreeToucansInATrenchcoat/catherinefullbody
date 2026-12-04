#pragma once
#include <atomic>
namespace catherine::screenshot {
// Requests cross from the window thread to the render thread. Only one capture
// owns a readback or an encoder job at a time.
inline std::atomic<unsigned> phase{0};
inline bool request(){unsigned idle=0;return phase.compare_exchange_strong(idle,1);}
}
