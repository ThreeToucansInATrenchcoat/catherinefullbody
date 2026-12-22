#pragma once
#include "nvn_vk.h"
#include <cstddef>
#include <cstdint>
namespace nx::nvn {
// Full, linear BC3 base-level uploads only. Calls never read guest memory.
void controller_art_identify(GpuImage &image, uint8_t *blocks, size_t size);
// Original-resolution prompt cells share a companion atlas with unchanged game art.
GpuImage* controller_art_hd_image(const GpuImage &image);
void controller_art_hd_draw(bool enabled);
bool controller_art_has_regions(const GpuImage &image);
GpuImage* controller_art_hd_sampled_image(const GpuImage &image);
int controller_art_hd_region(const GpuImage &image,float u0,float v0,float u1,float v1,unsigned target_height=2160);
bool controller_art_hd_uv(const GpuImage &image, float &u, float &v,int region=-2);
bool controller_art_changed(const GpuImage &image);
void controller_art_refresh(VkCommandBuffer cb, GpuImage &image);
} // namespace nx::nvn
