#include "distortion_filter_policy.h"
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>
using namespace catherine::distortion_filter;
int main(int argc,char** argv) {
    assert(argc==2);std::ifstream input(argv[1],std::ios::binary);
    std::vector<uint8_t> dds{std::istreambuf_iterator<char>(input),{}};
    assert(dds.size()==87536 && !std::memcmp(dds.data(),"DDS ",4));
    const std::vector<uint8_t> original(dds.begin()+128,dds.end());
    auto bytes=original;bool recognized=false;
    assert(!apply(true,recognized,0x44,256,256,0,true,bytes.data(),bytes.size()));
    assert(bytes==original); // Default must remain byte-for-byte original.
    assert(apply(false,recognized,0x44,256,256,0,true,bytes.data(),bytes.size()));
    assert(recognized && std::all_of(bytes.begin(),bytes.end(),[](uint8_t v){return v==0;}));
    // The native DDS loader may overwrite the mip chain through separate writes.
    for(unsigned level=1;level<9;++level) {
        bytes.assign(64,0x7d);assert(apply(false,recognized,0x44,256,256,level,false,bytes.data(),bytes.size()));
        assert(std::all_of(bytes.begin(),bytes.end(),[](uint8_t v){return v==0;}));
    }
    // Reusing the host image with different base data invalidates the old identity.
    bytes=original;bytes[13]^=1;
    assert(!apply(false,recognized,0x44,256,256,0,true,bytes.data(),bytes.size()));
    assert(!recognized && bytes[13]==(original[13]^1));
    bytes.assign(64,0x7d);assert(!apply(false,recognized,0x44,256,256,1,false,bytes.data(),bytes.size()));
    assert(bytes[0]==0x7d);
    for(unsigned format:{0x44u,0x48u}) {
        bytes=original;recognized=false;
        assert(apply(false,recognized,format,256,256,0,true,bytes.data(),base_bytes));
    }
    for(unsigned format:{0x41u,0x43u,0x49u}) {
        bytes=original;recognized=true;
        assert(!apply(false,recognized,format,256,256,0,true,bytes.data(),bytes.size()));
        assert(bytes==original&&!recognized);
    }
    bytes=original;recognized=false;
    assert(!apply(false,recognized,0x44,128,256,0,true,bytes.data(),bytes.size()));
    assert(!apply(false,recognized,0x44,256,256,0,true,bytes.data(),base_bytes-1));
    assert(bytes==original&&!recognized);
    std::cout<<"Distortion texture identity, original default, neutral BC3 bytes, mip writes and image reuse passed.\n";
}
