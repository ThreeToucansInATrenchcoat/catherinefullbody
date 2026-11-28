void fit_screen_gradient(DrawInputs& in, const Cmd& cmd, uint32_t mode, bool indexed,
                         const ShaderInfo& vs, const ShaderInfo* fs, VkExtent2D extent) {
    constexpr float width = 1920.0f, height = 1080.0f;
    const bool ultrawide = uint64_t(extent.width) * 9 > uint64_t(extent.height) * 16 + 4;
    if ((!ultrawide && (extent.width <= width || extent.height <= height)) || !indexed || mode != 5 ||
        cmd.i[0] != 126 || cmd.i[1] != 0 || cmd.i[3] != 1 || !fs ||
        vs.hash != "52421ce0a854d776" || fs->hash != "8b7d1022ca3c42ff")
        return;
    const BlendTarget& blend = g_state.blend[0];
    if (!g_state.color.blend_enable[0] || blend.src_rgb != 5 || blend.dst_rgb != 2 ||
        (blend.eq_rgb != 1 && blend.eq_rgb != 3) ||
        !g_state.has_viewport || g_state.viewport[0] || g_state.viewport[1] ||
        g_state.viewport[2] != int32_t(extent.width) || g_state.viewport[3] != int32_t(extent.height) ||
        g_state.attribs.size() < 2)
        return;
    const auto& position = g_state.attribs[0];
    const auto& color = g_state.attribs[1];
    const uint32_t stream = position.stream;
    struct Vertex { float x, y, z; uint32_t color; };
    std::array<Vertex, 72> grid;
    if (stream >= 15 || stream >= g_state.streams.size() || !(in.used & (1u << stream)) ||
        position.format != 34 || position.offset || color.stream != stream || color.format != 37 ||
        color.offset != 12 || g_state.streams[stream].stride != sizeof(Vertex) || g_state.streams[stream].divisor ||
        g_state.vertex_buffers[stream].size < sizeof grid)
        return;
    const auto* indices = in.index.ptr ? in.index.ptr : guest_bytes(cmd.a[0]);
    if (!indices) return;
    const size_t index_bytes = in.index.ptr ? (in.index_type == VK_INDEX_TYPE_UINT16 ? 2 : 4) : index_size(cmd.mask);
    for (int i = 0; i < cmd.i[0]; ++i) {
        uint32_t index = 0;
        std::memcpy(&index, indices + i * index_bytes, index_bytes);
        if (index >= grid.size()) return;
    }
    const auto* source = in.vertex[stream].ptr;
    if (!source) source = guest_bytes(g_state.vertex_buffers[stream].address);
    if (!source) return;
    std::memcpy(grid.data(), source, sizeof grid);
    auto at = [](const Vertex& v, float x, float y) {
        return std::abs(v.x - x) <= 0.01f && std::abs(v.y - y) <= 0.01f;
    };
    if (!at(grid[0], 0, 0) || !at(grid[8], width, 0) ||
        !at(grid[63], 0, height) || !at(grid.back(), width, height))
        return;
    // Additive lighting and subtractive vignette meshes are authored at 1080p.
    // Fit their geometry to the current pixel-space projection, preserving the gradient.
    const float sx = extent.width / grid.back().x, sy = extent.height / grid.back().y;
    for (auto& vertex : grid) {
        vertex.x *= sx;
        vertex.y *= sy;
    }
    in.vertex[stream] = upload(grid.data(), sizeof grid, 16);
}
