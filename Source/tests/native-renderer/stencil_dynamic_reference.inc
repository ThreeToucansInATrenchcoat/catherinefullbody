namespace reference {
void raster_dynamic_values(VkCommandBuffer cb, const uint32_t* raster) {
    const uint8_t ref[2] = {uint8_t(raster[0]), uint8_t(raster[1])};
    const uint8_t compare[2] = {uint8_t(raster[2]), uint8_t(raster[3])};
    const uint8_t write[2] = {uint8_t(raster[4]), uint8_t(raster[5])};
    float bias_factor, bias_units, bias_clamp;
    std::memcpy(&bias_factor, raster + 6, 4);
    std::memcpy(&bias_units, raster + 7, 4);
    std::memcpy(&bias_clamp, raster + 8, 4);
    const bool slack = raster[9] != 0;
    auto set = [&](PFN_vkCmdSetStencilReference fn, const uint8_t* v) {  // the three setters share the signature
        if (v[0] == v[1]) {
            fn(cb, VK_STENCIL_FACE_FRONT_AND_BACK, v[0]);
        } else {
            fn(cb, VK_STENCIL_FACE_FRONT_BIT, v[0]);
            fn(cb, VK_STENCIL_FACE_BACK_BIT, v[1]);
        }
    };
    static const bool old = std::getenv("NX_OLD_STENCIL") != nullptr;  // bisecting: reference 0, masks 0xFF
    static const uint8_t zero[2] = {0, 0}, all[2] = {0xFF, 0xFF};
    set(p_vkCmdSetStencilReference, old ? zero : ref);
    set(p_vkCmdSetStencilCompareMask, old ? all : compare);
    set(p_vkCmdSetStencilWriteMask, old ? all : write);
    // Depth bias. NVN's call has glPolygonOffsetClamp's meaning, which is Vulkan's: units in minimum resolvable
    // depth differences (r), factor per unit of slope. Ryujinx and yuzu halve the units, but that is of the Maxwell
    // register the driver writes (units * 2); the API value needs no scaling. What does differ: D24 targets are
    // D32 float here (nvn_format.cpp), where r is not 2^-24 but 2^(exponent of the primitive's depth - 23): the
    // same for depths in 0.5..1, smaller below. NX_DEPTH_BIAS_UNITS=<scale> multiplies the units, to tune that if
    // decals or shadows show it (yuzu rescales them when it emulates D24 the same way).
    static const char* scale_env = std::getenv("NX_DEPTH_BIAS_UNITS");
    static const float units_scale = scale_env ? float(std::atof(scale_env)) : 1.0f;
    // A non-zero clamp needs the depthBiasClamp feature (MoltenVK has it: Metal's setDepthBias clamp).
    float clamp = vk_features().depthBiasClamp ? bias_clamp : 0.0f;
    float units = bias_units * units_scale, factor = bias_factor;
    if (slack) units -= equal_slack_units(), factor -= equal_slack_units() / 4.0f, clamp = 0.0f;
    p_vkCmdSetDepthBias(cb, units, clamp, factor);
}

}