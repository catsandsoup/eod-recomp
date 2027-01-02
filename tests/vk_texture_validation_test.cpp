// vk_texture_validation_test.cpp - AC-03: Validates vkgs::validate_texture2d_params rejects
// invalid extents (0, > maxImageDimension2D, overflow, invalid mips/format) cleanly without aborting.
#include "gs/vulkan/vk_texture_guard.h"

#include <cstdint>
#include <cstdio>
#include <limits>

static int g_pass = 0, g_fail = 0;
#define CHECK_EQ(expr, expected) do { \
    const auto _got = (expr); \
    const auto _exp = (expected); \
    if (_got == _exp) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s == %d, expected %d\n", __FILE__, __LINE__, #expr, (int)_got, (int)_exp); \
        ++g_fail; \
    } \
} while (0)

int main() {
    constexpr uint32_t kMaxDim = 16384;

    // Valid typical overlay / render-target / model textures
    CHECK_EQ(vkgs::validate_texture2d_params(1, 1, 1, kMaxDim, true, false), true);
    CHECK_EQ(vkgs::validate_texture2d_params(768, 384, 1, kMaxDim, true, false), true);
    CHECK_EQ(vkgs::validate_texture2d_params(1920, 1080, 1, kMaxDim, true, false), true);
    CHECK_EQ(vkgs::validate_texture2d_params(2048, 2048, 12, kMaxDim, true, false), true);
    CHECK_EQ(vkgs::validate_texture2d_params(kMaxDim, kMaxDim, 1, kMaxDim, true, false), true);

    // Zero dimensions (MoltenVK MVKImagePlane::initSubresources SIGABRT root cause)
    CHECK_EQ(vkgs::validate_texture2d_params(0, 100, 1, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(100, 0, 1, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(0, 0, 1, kMaxDim, true, false), false);

    // Exceeding maxImageDimension2D
    CHECK_EQ(vkgs::validate_texture2d_params(kMaxDim + 1, 64, 1, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(64, kMaxDim + 1, 1, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(0xFFFFFFFFu, 1, 1, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(1024, 1024, 1, 0, true, false), false);

    // Invalid MipLevels
    CHECK_EQ(vkgs::validate_texture2d_params(256, 256, 0, kMaxDim, true, false), false);
    CHECK_EQ(vkgs::validate_texture2d_params(256, 256, 10, kMaxDim, true, false), false); // max is 9
    CHECK_EQ(vkgs::validate_texture2d_params(256, 256, 9, kMaxDim, true, false), true);
    CHECK_EQ(vkgs::validate_texture2d_params(1, 1, 2, kMaxDim, true, false), false);

    // Undefined format
    CHECK_EQ(vkgs::validate_texture2d_params(128, 128, 1, kMaxDim, false, false), false);

    // Staging overflow / excessive allocation guard
    CHECK_EQ(vkgs::validate_texture2d_params(32768, 32768, 1, 65536, true, true), false); // 4 GB > 1 GB staging cap
    CHECK_EQ(vkgs::validate_texture2d_params(1024, 1024, 1, 65536, true, true), true);

    std::printf("[vk_texture_validation_test] passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
