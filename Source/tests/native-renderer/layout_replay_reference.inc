        case Cmd::BindVertexAttribs: {
            auto* p=blob(c.n*sizeof(VertexAttrib));
            if(c.a[7]==experimental_record::layout_oracle_marker){
                if(!p||!c.n||c.n>32||s.attribs.size()!=c.n||std::memcmp(s.attribs.data(),p,c.n*sizeof(VertexAttrib)))fatal("Native layout memo prediction differs from live attribs");
                static uint64_t checked=0;if(++checked==1||checked%100000==0)log("Native layout replay attribs: %llu duplicate values verified",(unsigned long long)checked);
            }
            if(p&&!experimental_replay::duplicate_layout(s.attribs,p,c.n,0))s.attribs.assign(reinterpret_cast<const VertexAttrib*>(p),reinterpret_cast<const VertexAttrib*>(p)+c.n);
            break;
        }
        case Cmd::BindVertexStreams: {
            auto* p=blob(c.n*sizeof(VertexStream));
            if(c.a[7]==experimental_record::layout_oracle_marker){
                if(!p||!c.n||c.n>32||s.streams.size()!=c.n||std::memcmp(s.streams.data(),p,c.n*sizeof(VertexStream)))fatal("Native layout memo prediction differs from live streams");
                static uint64_t checked=0;if(++checked==1||checked%100000==0)log("Native layout replay streams: %llu duplicate values verified",(unsigned long long)checked);
            }
            if(p&&!experimental_replay::duplicate_layout(s.streams,p,c.n,1))s.streams.assign(reinterpret_cast<const VertexStream*>(p),reinterpret_cast<const VertexStream*>(p)+c.n);
            break;
        }
