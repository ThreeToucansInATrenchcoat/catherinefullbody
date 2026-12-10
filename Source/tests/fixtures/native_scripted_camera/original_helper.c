static uint32_t catherine_campaign_view_filter_weight(uint64_t owner, uint32_t bits, float multiplier) {
    if (!catherine_high_refresh_active() || (LD8(0x7000d06360ull) & 1u) ||
        (catherine_config_setting(PC_CAMERA_INPUT_LAYOUT, 0) != 0 && !catherine_native_camera_active()) ||
        (LD32(owner + 16) & 32u)) return bits;
    float base, dt;
    memcpy(&base, &bits, 4);
    uint32_t delta_bits = LD32(0x70031cc1e8ull);
    memcpy(&dt, &delta_bits, 4);
    const float gain = base * multiplier;
    const float step = dt * 30.f;
    if (!isfinite(base) || !isfinite(multiplier) || !(multiplier > 0.f) ||
        !isfinite(gain) || !(gain > 0.f && gain < 1.f) ||
        !isfinite(dt) || dt < 0.f || dt > .1f || step == 1.f) return bits;
    base = -expm1f(log1pf(-gain) * step) / multiplier;
    memcpy(&bits, &base, 4);
    return bits;
}