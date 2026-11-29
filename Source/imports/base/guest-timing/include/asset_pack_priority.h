#pragma once
#include <stdint.h>
// Sizes of the verified regional packages. Content validation still runs before loading.
static unsigned catherine_asset_pack_rank(uint64_t bytes) {
    return bytes==15012369006ull?0:bytes==12351598665ull?1:bytes==13058654924ull?2:3;
}
