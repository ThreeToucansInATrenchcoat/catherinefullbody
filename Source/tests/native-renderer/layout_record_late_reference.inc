    if(dedup){
        const bool is_layout=cmd.op==Cmd::BindVertexAttribs||cmd.op==Cmd::BindVertexStreams;
        bool complete=false;
        if(is_layout&&blob&&cmd.n&&cmd.n<=32&&cmd.blob<cb->blob_count){
            const auto& owned_blob=cb->recording->blobs[cmd.blob];
            complete=owned_blob.data()&&owned_blob.size()>=size_t(cmd.n)*(cmd.op==Cmd::BindVertexAttribs?sizeof(VertexAttrib):sizeof(VertexStream));
        }
        const bool duplicate=cb->layouts.observe(cmd,complete)||raw_duplicate;
        if(dedup==2){
            static thread_local uint64_t layouts=0,candidates=0;
            if(is_layout){++layouts;candidates+=duplicate;if(layouts==1||layouts%100000==0)log("Native layout memo: setters %llu duplicate-candidates %llu",(unsigned long long)layouts,(unsigned long long)candidates);}
            // Replay validates the actual live state, while retaining every Cmd.
            if(duplicate)cmd.a[7]=experimental_record::layout_oracle_marker;
        }else if(duplicate)return;
    }
    if (cmd.op == Cmd::CallList || cmd.op == Cmd::BindDeferred)
        cb->recording->deferred_captures.push_back({cmd.op,cmd.n,cmd.mask,cmd.a[0]});
    cb->recording->cmds.push_back(cmd);