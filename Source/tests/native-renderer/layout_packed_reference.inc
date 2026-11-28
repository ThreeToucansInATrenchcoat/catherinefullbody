extern "C" void catherine_reference_emit_packed_layout(uint64_t command,uint32_t kind,uint32_t count,const void* packed,int diagnostic){
    using namespace nx::nvn;
    if(kind>=2||count>32)nx::fatal("Packed native layout count/kind out of bounds");
    if(!diagnostic&&catherine_native_packed_layout_skip(command,kind,count,packed))return;
    if(kind==0){
        VertexAttrib values[32];
        for(uint32_t k=0;k<count;++k){uint32_t bits;std::memcpy(&bits,static_cast<const uint8_t*>(packed)+4ull*k,4);values[k]={(bits>>21)&1023,(bits>>7)&16383,bits&31};}
        if(diagnostic){
            for(uint32_t k=0;k<count;++k){uint32_t bits;std::memcpy(&bits,static_cast<const uint8_t*>(packed)+4ull*k,4);CatherineEngineAttrib expected{(bits>>21)&1023,(bits>>7)&16383,bits&31};
                if(std::memcmp(values+k,&expected,sizeof expected))nx::fatal("Direct packed attributes differ from original decoder");}
        }
        Cmd cmd{Cmd::BindVertexAttribs};cmd.n=count;record(command,cmd,values,size_t(count)*sizeof(VertexAttrib));
    }else{
        VertexStream values[32];
        if(count)std::memcpy(values,packed,size_t(count)*sizeof(VertexStream));
        Cmd cmd{Cmd::BindVertexStreams};cmd.n=count;record(command,cmd,values,size_t(count)*sizeof(VertexStream));
    }
    if(!diagnostic)catherine_native_packed_layout_learn(command,kind,count,packed);
}
