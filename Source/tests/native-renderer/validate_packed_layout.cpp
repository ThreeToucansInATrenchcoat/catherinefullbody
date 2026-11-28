#include "native_layout_memo.h"
#include "C:/catherine/recomp/Source/imports/graphics/src/nvn/nvn.h"
#include <array>
#include <cstdio>
#include <cstdlib>
#include <random>
using namespace nx::nvn;
#define CHECK(x) do{if(!(x)){std::fprintf(stderr,"Packed layout check failed line %d: %s\n",__LINE__,#x);std::abort();}}while(0)
int main(){
    std::mt19937 rng(0x271147);
    experimental_record::RawLayoutMemo<Cmd> reference,optimized;
    experimental_record::PackedLayoutMemo packed;
    std::array<std::array<uint32_t,64>,2> previous{};
    uint32_t previous_count[2]={};
    uint64_t skips=0,logical=0;
    for(unsigned turn=0;turn<250000;++turn){
        const unsigned kind=rng()%2,choice=rng()%20;
        if(choice==0){reference.invalidate();optimized.invalidate();}
        Cmd command{kind?Cmd::BindVertexStreams:Cmd::BindVertexAttribs};
        if(choice<4){
            command.op=choice==0?Cmd::CallList:choice==1?Cmd::SetRenderTargets:choice==2?Cmd::ClearColor:Cmd::CopyTextureToTexture;
            CHECK(!reference.observe(command,nullptr,0,0,true));CHECK(!optimized.observe(command,nullptr,0,0,true));++logical;continue;
        }
        const bool native=choice<17;
        const uint32_t count=rng()%41;
        std::array<uint32_t,64> input{};
        for(auto& value:input)value=rng();
        command.n=count;
        if(native&&turn%3&&previous_count[kind]){input=previous[kind];command.n=previous_count[kind];}
        if(command.n>32)command.n=32; // authenticated guest wrapper's clamp
        if(!native&&turn%13==0)command.a[5]=7;
        if(!native&&turn%29==0)command.a[7]=9;
        std::array<uint8_t,384> decoded{};
        const size_t stride=kind?sizeof(VertexStream):sizeof(VertexAttrib);
        if(kind)std::memcpy(decoded.data(),input.data(),command.n*stride);
        else for(uint32_t k=0;k<command.n;++k){
            const uint32_t bits=input[k];const VertexAttrib value{(bits>>21)&1023,(bits>>7)&16383,bits&31};
            std::memcpy(decoded.data()+k*stride,&value,stride);
        }
        const auto before=optimized.revision(kind);
        const bool shortcut=native&&packed.matches(kind,command.n,input.data(),before);
        const bool duplicate=reference.observe(command,decoded.data(),command.n*stride,stride,true);
        if(shortcut){CHECK(duplicate);CHECK(before);++skips;}
        else{
            CHECK(optimized.observe(command,decoded.data(),command.n*stride,stride,true)==duplicate);
            if(native)packed.learn(kind,command.n,input.data(),optimized.revision(kind));
        }
        for(unsigned type=0;type<2;++type)CHECK(reference.revision(type)==optimized.revision(type));
        if(native){previous[kind]=input;previous_count[kind]=command.n;}
        ++logical;
    }
    CHECK(skips>10000);CHECK(logical==250000);
    // Same packed bytes cannot survive authoritative invalidation and reuse.
    reference.invalidate();optimized.invalidate();
    CHECK(!packed.matches(0,previous_count[0],previous[0].data(),optimized.revision(0)));
    CHECK(!packed.matches(2,32,previous[0].data(),1));
    CHECK(!packed.matches(0,0,previous[0].data(),1));
    CHECK(!packed.matches(0,33,previous[0].data(),1));
    CHECK(!packed.matches(0,32,nullptr,1));
    CHECK(!packed.matches(0,32,previous[0].data(),0));
    std::printf("Packed native layouts: %llu logical commands, %llu exact duplicate skips; generic/HLE changes, barriers, storage reuse and bounds passed\n",(unsigned long long)logical,(unsigned long long)skips);
}
