#include "../imports/timing-audit/window-area-title-2026-11-18/window_area_title.h"
#include <cassert>
#include <map>
#include <iostream>
struct Memory {
 std::map<uint64_t,unsigned char> bytes;
 template<class T> void set(uint64_t address,T value){const auto* p=reinterpret_cast<const unsigned char*>(&value);for(unsigned i=0;i<sizeof value;++i)bytes[address+i]=p[i];}
 bool operator()(uint64_t address,void* out,size_t size){auto* p=static_cast<unsigned char*>(out);for(size_t i=0;i<size;++i){auto at=bytes.find(address+i);if(at==bytes.end())return false;p[i]=at->second;}return true;}
};
int main(){
 using catherine::window_area::voice_label;
 Memory m;assert(voice_label(m).empty());
 m.set<uint64_t>(0x7000cc9f60ull,0x10000);m.set<uint64_t>(0x10000,0x20000);
 m.set<uint8_t>(0x20301,1);
 for(unsigned i=0;i<14;++i){m.set<uint32_t>(0x2c914,i);assert(!voice_label(m).empty());}
 m.set<uint32_t>(0x2c914,9);assert(voice_label(m)==L" [Aoi Yuki]");
 m.set<uint32_t>(0x2c914,0);assert(voice_label(m)==L" [Miyuki Sawashiro]");
 m.set<uint8_t>(0x20301,0);assert(voice_label(m).empty());
 assert(voice_label(m,true)==L" [Miyuki Sawashiro]");
 m.set<uint32_t>(0x2c914,14);assert(voice_label(m,true).empty());
 m.set<uint64_t>(0x10000,0);assert(voice_label(m,true).empty());
 std::cout<<"PASS Japanese/English title suffix, all 14 voices, changes, Japanese-only profiles and missing/invalid state\n";
}
