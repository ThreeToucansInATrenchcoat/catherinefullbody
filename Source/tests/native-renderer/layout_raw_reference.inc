template<class Command>class ReferenceRawLayoutMemo {
    struct Entry {std::array<uint8_t,384> bytes{};uint32_t n=0;size_t size=0;uint64_t stamp=0;bool valid=false;} entries[2];
    uint64_t clock=0;
public:
    void invalidate(){entries[0].valid=entries[1].valid=false;}
    uint64_t revision(unsigned kind)const{return kind<2&&entries[kind].valid?entries[kind].stamp:0;}
    bool observe(const Command& c,const void* blob,size_t bytes,size_t stride,bool enabled){
        switch(c.op){
          case Command::CallList:case Command::BindDeferred:case Command::ClearColor:case Command::ClearDepthStencil:
          case Command::ClearTexture:case Command::CopyTextureToTexture:case Command::CopyBufferToTexture:case Command::SetRenderTargets:invalidate();return false;
          case Command::BindVertexAttribs:case Command::BindVertexStreams:break;
          default:return false;
        }
        auto& old=entries[c.op==Command::BindVertexStreams?1:0];
        if(!enabled||!blob||!c.n||c.n>32||!stride||bytes!=size_t(c.n)*stride||bytes>old.bytes.size()||c.a[5]||c.a[6]||c.a[7]){old.valid=false;return false;}
        if(old.valid&&old.n==c.n&&old.size==bytes&&experimental_bytes::native(old.bytes.data(),blob,bytes))return true;
        std::memcpy(old.bytes.data(),blob,bytes);old.n=c.n;old.size=bytes;old.valid=true;
        old.stamp=clock==UINT64_MAX?0:++clock;
        return false;
    }
};