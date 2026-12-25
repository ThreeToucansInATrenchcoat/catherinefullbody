#pragma once
#include "community_language.h"
#include <cstdlib>

// Native-language fixtures run without optional packs. Any attempt to
// translate through the overlay in these tests is a routing error.
namespace catherine::community {
inline int selected() { return -1; }
inline uint64_t movie_table(uint64_t) { std::abort(); }
inline uint64_t message(uint64_t, uint64_t) { std::abort(); }
inline uint64_t confessional_text(uint64_t,unsigned) { std::abort(); }
inline uint64_t raw_text(uint64_t) { std::abort(); }
}
