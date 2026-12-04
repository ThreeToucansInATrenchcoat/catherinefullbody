uint64_t frame_prep_individual_verified=0,frame_prep_individual_replayed=0;
__attribute__((always_inline)) inline bool native_ready64(const Cmd& draw){
    return native_pipeline::mode()&&producer_pipeline::mode()&&producer_fixed::mode()&&
        producer_pipeline::state.attributes_valid&&producer_pipeline::state.bindings_valid&&
        producer_fixed::state.valid==producer_fixed::AllBits&&draw.a[3]==producer_pipeline::topology_tag;
}
__attribute__((always_inline)) inline bool native_comparing64(){
    return native_pipeline::mode()==2||producer_pipeline::mode()==2||producer_fixed::mode()==2;
}
int individual_template_mode64(){
    static const int mode=[] {
        if(!fast89::mode_setting()||zero_draws_on()||std::getenv("CATHERINE_AA_TRACE")||std::getenv("CATHERINE_POST_SNAP"))return 0;
        const auto* setting=std::getenv("CATHERINE_NATIVE_INDIVIDUAL_TEMPLATE");
        const int value=setting?std::atoi(setting):1; // mode2 keeps the normal-path oracle available
        return value>=0&&value<=2?value:0;
    }();return mode;
}
