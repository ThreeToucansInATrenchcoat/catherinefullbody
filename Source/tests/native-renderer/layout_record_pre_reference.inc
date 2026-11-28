    const int dedup=layout_dedup_mode();
    bool raw_duplicate=false;
    if(dedup){
        const size_t stride=cmd.op==Cmd::BindVertexAttribs?sizeof(VertexAttrib):cmd.op==Cmd::BindVertexStreams?sizeof(VertexStream):0;
        const bool early=early_layout_on()&&record_routing_mode()==1&&producer_pipeline::mode()==0;
        raw_duplicate=cb->raw_layouts.observe(cmd,blob,size,stride,early);
        if(cmd.op==Cmd::BindVertexAttribs||cmd.op==Cmd::BindVertexStreams){
            const unsigned kind=cmd.op==Cmd::BindVertexStreams?1:0;
            const auto revision=cb->raw_layouts.revision(kind);
            last_packed_record={cb,guest,revision,kind};
            if(packed_candidate.state){
                if(packed_candidate.state!=cb||packed_candidate.guest!=guest||packed_candidate.kind!=kind||packed_candidate.revision!=revision||!raw_duplicate)
                    fatal("Native packed layout differs from original raw duplicate decision");
                static thread_local uint64_t checked=0;++checked;
                if(checked==1||checked%100000==0)log("Native packed layout original duplicates verified: %llu",(unsigned long long)checked);
            }
        }else if(packed_candidate.state)fatal("Native packed layout proof used by unrelated command");

        if(dedup==1&&raw_duplicate)return;
    }
