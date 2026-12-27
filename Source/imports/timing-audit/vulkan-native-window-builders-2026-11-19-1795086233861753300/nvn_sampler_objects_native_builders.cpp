// NVN samplers (docs/NVN.md, N4; restored in docs/nvn/DEBUG.md #50: commit c41b534 replaced this file with the
// sampler cache, and every texture sampled with SamplerInfo{} since: nearest, clamp, mip 0, shadow compare ALWAYS).
// Sampler objects and sampler-pool entries, decoded into SamplerInfo from the
// builder through the SDK driver's getters. The sampler objects' own getters (nvnSamplerGetMinMagFilter, ... the
// game reads them back) answer from the decoded state. Getter shapes from the game's call sites:
//   GetMinMagFilter(s, &min, &mag)   GetWrapMode(s, &s, &t, &r)   GetLodClamp(s, &min, &max)   GetLodBias(s) -> float
//   GetCompare(s, &mode, &func)      GetBorderColor(s, float[4])  GetMaxAnisotropy(s) -> float
//   GetReductionFilter(s) -> enum
#include <cstdlib>
#include <cstring>

#include "nvn.h"
#include "native_pool_publisher.h"

namespace nx::nvn {
#include "native_sampler_builder_policy.inc"

namespace {

struct Sampler : Object {
    SamplerInfo info;
};

SamplerInfo decode_builder(CPU& c, uint64_t b) {
    SamplerInfo s;
    uint64_t tmp = scratch(c, 32);
    native_sampler_get(c,0,b,tmp);
    s.min_filter = ld<uint32_t>(tmp), s.mag_filter = ld<uint32_t>(tmp + 4);
    native_sampler_get(c,1,b,tmp);
    for (int k = 0; k < 3; k++) s.wrap[k] = ld<uint32_t>(tmp + 4 * k);
    native_sampler_get(c,2,b,tmp);
    s.lod_min = ld<float>(tmp), s.lod_max = ld<float>(tmp + 4);
    s.lod_bias = native_sampler_float(c,3,b);
    native_sampler_get(c,4,b,tmp);
    s.compare_mode = ld<uint32_t>(tmp), s.compare_func = ld<uint32_t>(tmp + 4);
    native_sampler_get(c,5,b,tmp);
    std::memcpy(s.border, reinterpret_cast<const void*>(tmp), 16);
    s.max_anisotropy = native_sampler_float(c,6,b);
    s.reduction = uint32_t(native_sampler_get(c,7,b,tmp));
    return s;
}

void log_sampler(const SamplerInfo& s) {
    static const bool on = std::getenv("NX_NVN_STATES") != nullptr;
    if (on)
        log("nvn state sampler: filter %u/%u wrap %u %u %u lod %g..%g bias %g compare %u/%u aniso %g reduction %u",
            s.min_filter, s.mag_filter, s.wrap[0], s.wrap[1], s.wrap[2], double(s.lod_min), double(s.lod_max),
            double(s.lod_bias), s.compare_mode, s.compare_func, double(s.max_anisotropy), s.reduction);
}

void SamplerInitialize(CPU& c) {  // NVNboolean (NVNsampler*, const NVNsamplerBuilder*)
    uint64_t guest = c.x[0], builder = c.x[1];
    SamplerInfo info = decode_builder(c, builder);
    auto sampler = std::make_unique<Sampler>();
    sampler->info = info;
    {
        std::lock_guard lk(objects_lock());
        publish_locked(guest, std::move(sampler));
    }
    log_sampler(info);
    c.x[0] = 1;
}

void SamplerFinalize(CPU& c) { destroy(c.x[0]); }

void register_info(uint64_t pool, uint32_t id, SamplerInfo info, uint64_t source = 0) {
    // Source, destination and history must all refer to the same registry state.
    std::lock_guard lk(objects_lock());
    if (source) {
        auto* sampler = dynamic_cast<Sampler*>(find_object(source, 0));
        if (!sampler) return;
        info = sampler->info;
    }
    if (auto* d = dynamic_cast<DescriptorPool*>(find_object(pool, 0))) {
        // A replay in flight resolves the slot as of its mark (nvn_incarnation.cpp): a changed sampler keeps the
        // one it replaces (re-registering the same sampler every frame records nothing).
        SamplerSlot before;
        if (auto it = d->samplers.find(id); it != d->samplers.end()) before.has = true, before.info = it->second;
        const bool changed=!before.has||std::memcmp(&before.info,&info,sizeof info)!=0;
        if(changed)note_sampler_change(pool,id,before);
        const uint64_t native_slot_epoch=current_epoch();d->samplers[id]=info;
        native_pools::sampler(pool,d,id,native_slot_epoch,changed,before,info);
    }
}

void RegisterSampler(CPU& c) {  // (NVNsamplerPool*, int id, const NVNsampler*)
    if (c.x[2]) register_info(c.x[0], uint32_t(c.x[1]), {}, c.x[2]);
}

void RegisterSamplerBuilder(CPU& c) {  // (NVNsamplerPool*, int id, const NVNsamplerBuilder*)
    SamplerInfo info = decode_builder(c, c.x[2]);
    register_info(c.x[0], uint32_t(c.x[1]), info);
}

const SamplerInfo& info_of(uint64_t guest) {
    static const SamplerInfo none;
    auto* s = get<Sampler>(guest);
    return s ? s->info : none;
}

void GetMinMagFilter(CPU& c) {
    const SamplerInfo& s = info_of(c.x[0]);
    if (c.x[1]) st<uint32_t>(c.x[1], s.min_filter);
    if (c.x[2]) st<uint32_t>(c.x[2], s.mag_filter);
}

void GetWrapMode(CPU& c) {
    const SamplerInfo& s = info_of(c.x[0]);
    for (int k = 0; k < 3; k++)
        if (c.x[1 + k]) st<uint32_t>(c.x[1 + k], s.wrap[k]);
}

void GetLodClamp(CPU& c) {
    const SamplerInfo& s = info_of(c.x[0]);
    if (c.x[1]) st<float>(c.x[1], s.lod_min);
    if (c.x[2]) st<float>(c.x[2], s.lod_max);
}

void GetLodBias(CPU& c) { c.v[0].f32[0] = info_of(c.x[0]).lod_bias; }
void GetMaxAnisotropy(CPU& c) { c.v[0].f32[0] = info_of(c.x[0]).max_anisotropy; }
void GetReductionFilter(CPU& c) { c.x[0] = info_of(c.x[0]).reduction; }

void GetCompare(CPU& c) {
    const SamplerInfo& s = info_of(c.x[0]);
    if (c.x[1]) st<uint32_t>(c.x[1], s.compare_mode);
    if (c.x[2]) st<uint32_t>(c.x[2], s.compare_func);
}

void GetBorderColor(CPU& c) {
    if (c.x[1]) std::memcpy(reinterpret_cast<void*>(c.x[1]), info_of(c.x[0]).border, 16);
}

}  // namespace

NX_HLE("nvnSamplerInitialize", SamplerInitialize);
NX_HLE("nvnSamplerFinalize", SamplerFinalize);
NX_HLE("nvnSamplerPoolRegisterSampler", RegisterSampler);
NX_HLE("nvnSamplerPoolRegisterSamplerBuilder", RegisterSamplerBuilder);
NX_HLE("nvnSamplerGetMinMagFilter", GetMinMagFilter);
NX_HLE("nvnSamplerGetWrapMode", GetWrapMode);
NX_HLE("nvnSamplerGetLodClamp", GetLodClamp);
NX_HLE("nvnSamplerGetLodBias", GetLodBias);
NX_HLE("nvnSamplerGetMaxAnisotropy", GetMaxAnisotropy);
NX_HLE("nvnSamplerGetReductionFilter", GetReductionFilter);
NX_HLE("nvnSamplerGetCompare", GetCompare);
NX_HLE("nvnSamplerGetBorderColor", GetBorderColor);

}  // namespace nx::nvn
