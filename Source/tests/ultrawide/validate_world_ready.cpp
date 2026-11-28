#include <cassert>
#include <cstdint>
#include <unordered_map>
static std::unordered_map<uint64_t,uint64_t> memory;
#define LD64(address) (memory[uint64_t(address)])
#define LD32(address) (uint32_t(memory[uint64_t(address)]))
#include "dev_world_guest.h"
static int kind=CATHERINE_DEV_LANDING;
extern "C" int catherine_dev_loader_target_kind(uint32_t){return kind;}
extern "C" int catherine_dev_movie_active(){return 0;}
extern "C" int catherine_dev_movie_playing(uint32_t){return 0;}
int main(){
 const uint64_t holder=0x1000,field=0x2000,actor=field+0x30,first=0x3000;
 memory[0x7000cca408ull]=holder;memory[holder]=field;
 memory[actor+0x860]=first;memory[actor+0x868]=first+4;memory[first]=3;
 memory[actor+0x878]=actor+0x258;memory[actor+0x258]=0x70009f7ce8ull;
 assert(catherine_dev_world_ready(5001,22)); // no bar singleton exists
 kind=CATHERINE_DEV_BAR;assert(!catherine_dev_world_ready(5100,22));
 kind=CATHERINE_DEV_LANDING;memory[actor+0x878]=0;assert(!catherine_dev_world_ready(5001,22));
 memory[actor+0x878]=actor+0x258;memory[actor+0x868]=first;assert(!catherine_dev_world_ready(5001,22));
 memory[actor+0x868]=first+4;memory[first]=5;assert(!catherine_dev_world_ready(5001,22));
}
