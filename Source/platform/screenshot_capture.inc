// Capture the active post-AA game image before host overlays. No settings,
// native render resolution, camera or visible window state are changed.
void screenshot_prepare_frame(){
    unsigned requested=1;catherine::screenshot::phase.compare_exchange_strong(requested,2);
}
bool screenshot_capture_due(const GpuImage&){
    unsigned ready=2;return catherine::screenshot::phase.compare_exchange_strong(ready,3);
}
void screenshot_capture_failed(){catherine::screenshot::phase.store(0);log("Screenshot: frame readback failed");}
void screenshot_write(const GpuImage& img){
    void* mapped=nullptr;
    if(p_vkMapMemory(vk_device(),g_readback.memory,0,VK_WHOLE_SIZE,0,&mapped)!=VK_SUCCESS){screenshot_capture_failed();return;}
    std::vector<uint8_t> rgba(size_t(img.width)*img.height*4);
    std::memcpy(rgba.data(),mapped,rgba.size());p_vkUnmapMemory(vk_device(),g_readback.memory);
    if(img.format==VK_FORMAT_B8G8R8A8_UNORM)for(size_t n=0;n<rgba.size();n+=4)std::swap(rgba[n],rgba[n+2]);
    const unsigned width=img.width,height=img.height;
    catherine::screenshot::phase.store(4);
    try{
        std::thread([pixels=std::move(rgba),width,height] {
            try{
                const auto dir=catherine_data_root()/"screenshots";std::filesystem::create_directories(dir);
                const auto stamp=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
                const auto file=dir/("Catherine-"+std::to_string(stamp)+".png");
                if(catherine::screenshot::write_png(file,width,height,pixels))catherine::screenshot::shutter_sound();
                else {std::error_code error;std::filesystem::remove(file,error);std::fprintf(stderr,"Screenshot PNG encoding failed\n");}
            }catch(const std::exception& error){std::fprintf(stderr,"Screenshot failed: %s\n",error.what());}
            catherine::screenshot::phase.store(0);
        }).detach();
    }catch(...){catherine::screenshot::phase.store(0);log("Screenshot: encoder worker could not start");}
}
