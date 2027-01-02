// vk_texture_guard.h - Portable extent/mip/format validation before vkCreateImage.
// Prevents MoltenVK MVKImagePlane::initSubresources SIGABRT on invalid texture descriptors.
#pragma once
#include <algorithm>
#include <cstdint>
#include <limits>

namespace vkgs {

inline uint32_t max_mip_levels_2d(uint32_t width, uint32_t height) {
    uint32_t dim = std::max(width, height);
    if (dim == 0) return 0;
    uint32_t levels = 1;
    while (dim > 1) {
        dim >>= 1;
        ++levels;
    }
    return levels;
}

inline bool validate_texture2d_params(uint32_t width, uint32_t height, uint32_t mip_levels,
                                      uint32_t max_image_dim_2d, bool format_valid,
                                      bool staging_rgba8 = false) {
    if (max_image_dim_2d == 0) return false;
    if (width == 0 || height == 0) return false;
    if (width > max_image_dim_2d || height > max_image_dim_2d) return false;
    if (!format_valid) return false;
    if (mip_levels == 0 || mip_levels > max_mip_levels_2d(width, height)) return false;
    const uint64_t pixels = static_cast<uint64_t>(width) * static_cast<uint64_t>(height);
    if (pixels > std::numeric_limits<size_t>::max() / 4u) return false;
    if (staging_rgba8 && pixels * 4u > (1ull << 30)) return false;
    return true;
}

}  // namespace vkgs
