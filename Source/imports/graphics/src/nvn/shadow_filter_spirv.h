#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <vector>

namespace nx::nvn {
// Replace ordinary 2D depth comparisons with a normalized 3x3 PCF footprint.
// Coordinates, depth reference, cascade selection and bias remain unchanged.
// Other image operations and comparison shapes are deliberately left intact.
inline bool filter_shadow_comparisons(const std::vector<uint32_t>& input,std::vector<uint32_t>& output,unsigned& comparisons) {
    comparisons=0;
    if(input.size()<5 || input[0]!=0x07230203)return false;
    struct Instruction {size_t at;unsigned count,op;};
    std::vector<Instruction> instructions;
    std::set<uint32_t> float32,depth2d;
    std::map<uint32_t,uint32_t> sampled_types,value_types;
    uint32_t integer=0,ivec2=0;
    size_t functions=input.size();
    for(size_t at=5;at<input.size();) {
        const unsigned count=input[at]>>16,op=input[at]&65535;
        if(!count || count>input.size()-at)return false;
        const auto* w=input.data()+at;
        instructions.push_back({at,count,op});
        if(op==21 && count==4 && w[2]==32 && w[3]==1)integer=w[1];
        if(op==22 && count==3 && w[2]==32)float32.insert(w[1]);
        if(op==25 && count>=9 && w[3]==1 && w[4]==1 && !w[6])depth2d.insert(w[1]);
        if(op==27 && count==3)sampled_types[w[1]]=w[2];
        if((op==61 || op==83 || op==86) && count>=4)value_types[w[2]]=w[1];
        if(op==54)functions=std::min(functions,at);
        at+=count;
    }
    if(functions==input.size())return false;
    for(const auto& instruction:instructions) {
        const auto* w=input.data()+instruction.at;
        if(instruction.op==23 && instruction.count==4 && w[2]==integer && w[3]==2)ivec2=w[1];
    }
    const auto eligible=[&](const Instruction& instruction) {
        if(instruction.op!=89 || (instruction.count!=6 && instruction.count!=7))return false;
        const auto* w=input.data()+instruction.at;
        if(instruction.count==7 && w[6]!=0)return false;
        if(!float32.count(w[1]))return false;
        const auto value=value_types.find(w[3]);
        if(value==value_types.end())return false;
        const auto image=sampled_types.find(value->second);
        return image!=sampled_types.end() && depth2d.count(image->second);
    };
    for(const auto& instruction:instructions)comparisons+=eligible(instruction);
    if(!comparisons)return false;
    uint32_t next=input[3];
    std::vector<uint32_t> globals;
    if(!integer){integer=next++;globals.insert(globals.end(),{(4u<<16)|21,integer,32,1});}
    if(!ivec2){ivec2=next++;globals.insert(globals.end(),{(4u<<16)|23,ivec2,integer,2});}
    uint32_t coordinates[3]{},offsets[9]{};
    for(unsigned i=0;i<3;++i) {
        coordinates[i]=next++;
        globals.insert(globals.end(),{(4u<<16)|43,integer,coordinates[i],uint32_t(int(i)-1)});
    }
    for(unsigned y=0;y<3;++y)for(unsigned x=0;x<3;++x) {
        offsets[y*3+x]=next++;
        globals.insert(globals.end(),{(5u<<16)|44,ivec2,offsets[y*3+x],coordinates[x],coordinates[y]});
    }
    std::map<uint32_t,uint32_t> reciprocal;
    for(const auto& instruction:instructions)if(eligible(instruction)) {
        const auto type=input[instruction.at+1];
        if(!reciprocal.count(type)) {
            reciprocal[type]=next++;
            globals.insert(globals.end(),{(4u<<16)|43,type,reciprocal[type],0x3de38e39u}); // 1/9
        }
    }
    output.assign(input.begin(),input.begin()+5);
    for(const auto& instruction:instructions) {
        const auto* w=input.data()+instruction.at;
        if(instruction.at==functions)output.insert(output.end(),globals.begin(),globals.end());
        if(!eligible(instruction)) {output.insert(output.end(),w,w+instruction.count);continue;}
        uint32_t sum=0;
        for(unsigned i=0;i<9;++i) {
            const auto tap=next++;
            output.insert(output.end(),{(8u<<16)|89,w[1],tap,w[3],w[4],w[5],8,offsets[i]});
            if(!i)sum=tap;
            else {
                const auto previous=sum;sum=next++;
                output.insert(output.end(),{(5u<<16)|129,w[1],sum,previous,tap});
            }
        }
        output.insert(output.end(),{(5u<<16)|133,w[1],w[2],sum,reciprocal[w[1]]});
    }
    output[3]=next;
    return true;
}
}
