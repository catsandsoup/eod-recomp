// plume_pacing_cull_test.cpp - Unit tests & microbenchmark for Sprint 4P-2:
//   1. FramePacer decoupled 60 Hz simulation accumulator at 60 / 120 / 144 / 240 Hz
//   2. Vectorized NEON/SSE2 6-plane frustum AABB culling 100% parity across 10,000
//      randomized AABBs + throughput benchmark (ns/AABB)
#include "core/frame_pacing.h"
#include "render/world_visibility.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace {

constexpr double kPi = 3.14159265358979323846;

bool test_frame_pacer() {
    using frame_pacing::FramePacer;

    // Default 60 Hz lockstep: interpolation disabled, alpha == 1.0
    FramePacer p60;
    p60.configure(60.0);
    if (p60.interpolation_enabled() || std::fabs(p60.alpha() - 1.0) > 1e-9) {
        std::fprintf(stderr, "FAIL: default 60 Hz must keep interpolation off and alpha=1\n");
        return false;
    }

    const double rates[] = {120.0, 144.0, 240.0};
    for (double hz : rates) {
        FramePacer p;
        p.configure(hz);
        if (!p.interpolation_enabled()) {
            std::fprintf(stderr, "FAIL: %.0f Hz should enable interpolation\n", hz);
            return false;
        }
        const int frames = static_cast<int>(hz);
        const double dt = 1.0 / hz;
        uint64_t steps = 0;
        double min_a = 1e9, max_a = -1e9;
        for (int f = 0; f < frames; ++f) {
            p.advance(dt);
            while (p.should_step_sim()) {
                if (!p.consume_sim_step()) return false;
                ++steps;
            }
            const double a = p.alpha();
            if (a < -1e-9 || a > 1.0 + 1e-9) {
                std::fprintf(stderr, "FAIL: %.0f Hz alpha out of [0,1]: %.6f\n", hz, a);
                return false;
            }
            if (a < min_a) min_a = a;
            if (a > max_a) max_a = a;
            p.note_present();
        }
        if (steps != 60 || p.sim_steps() != 60 || p.present_frames() != static_cast<uint64_t>(frames)) {
            std::fprintf(stderr, "FAIL: %.0f Hz produced %llu sim steps (expected 60)\n",
                         hz, (unsigned long long)steps);
            return false;
        }
        std::printf("[pacing] 60 -> %.0f Hz: %d presents, %llu sim steps, alpha in [%.3f, %.3f] OK\n",
                    hz, frames, (unsigned long long)steps, min_a, max_a);
    }
    return true;
}

uint32_t xorshift32(uint32_t &s) {
    s ^= s << 13;
    s ^= s >> 17;
    s ^= s << 5;
    return s;
}

float randf(uint32_t &s, float lo, float hi) {
    const float u = static_cast<float>(xorshift32(s) & 0x00FFFFFFu) / static_cast<float>(0x01000000u);
    return lo + (hi - lo) * u;
}

bool test_frustum_culling_simd() {
    using namespace world_visibility;

    // Perspective Vulkan reverse-Z clip rows (FOV 75 deg, aspect 16:9, near 0.5, far 400)
    const float f_y = 1.0f / std::tan(static_cast<float>(75.0 * kPi / 360.0));
    const float f_x = f_y / (16.0f / 9.0f);
    const float near_z = 0.5f, far_z = 400.0f;
    const float cx[4] = {f_x, 0.0f, 0.0f, 0.0f};
    const float cy[4] = {0.0f, f_y, 0.0f, 0.0f};
    const float cz[4] = {0.0f, 0.0f, -near_z / (far_z - near_z), (far_z * near_z) / (far_z - near_z)};
    const float cw[4] = {0.0f, 0.0f, 1.0f, 0.0f};
    const Frustum6 frustum = frustum6_from_clip_rows(cx, cy, cz, cw);
    if (!frustum.valid) {
        std::fprintf(stderr, "FAIL: frustum6_from_clip_rows invalid\n");
        return false;
    }

    constexpr size_t kCount = 10000;
    std::vector<float> mins(kCount * 3), maxs(kCount * 3);
    std::vector<uint8_t> vis_batch(kCount, 0);
    uint32_t rng = 0xE0D40201u;
    for (size_t i = 0; i < kCount; ++i) {
        const float px = randf(rng, -350.0f, 350.0f);
        const float py = randf(rng, -250.0f, 250.0f);
        const float pz = randf(rng, -150.0f, 550.0f);
        const float ex = randf(rng, 0.1f, 25.0f);
        const float ey = randf(rng, 0.1f, 25.0f);
        const float ez = randf(rng, 0.1f, 25.0f);
        mins[i * 3 + 0] = px - ex; mins[i * 3 + 1] = py - ey; mins[i * 3 + 2] = pz - ez;
        maxs[i * 3 + 0] = px + ex; maxs[i * 3 + 1] = py + ey; maxs[i * 3 + 2] = pz + ez;
    }

    size_t mismatches = 0;
    size_t scalar_visible = 0;
    for (size_t i = 0; i < kCount; ++i) {
        const bool s_out = aabb_outside_frustum_scalar(frustum, &mins[i * 3], &maxs[i * 3]);
        const bool v_out = aabb_outside_frustum_simd(frustum, &mins[i * 3], &maxs[i * 3]);
        if (s_out != v_out) ++mismatches;
        if (!s_out) ++scalar_visible;
    }
    const size_t batch_visible = cull_aabbs_simd(frustum, mins.data(), maxs.data(), kCount, vis_batch.data());
    if (mismatches != 0 || batch_visible != scalar_visible) {
        std::fprintf(stderr, "FAIL: SIMD/scalar mismatch count=%zu batch_vis=%zu scalar_vis=%zu\n",
                     mismatches, batch_visible, scalar_visible);
        return false;
    }

    // Throughput benchmark: 100,000 AABB tests (10 passes over 10,000 randomized AABBs)
    constexpr int kPasses = 10;
    const auto t0 = std::chrono::steady_clock::now();
    volatile size_t sink = 0;
    for (int p = 0; p < kPasses; ++p) {
        sink += cull_aabbs_simd(frustum, mins.data(), maxs.data(), kCount, vis_batch.data());
    }
    const auto t1 = std::chrono::steady_clock::now();
    const double total_ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
    const double ns_per_aabb = total_ns / static_cast<double>(kCount * kPasses);
    std::printf("[cull] backend=%s parity=%zu/%zu (0 mismatches) visible=%zu/%zu throughput=%.2f ns/AABB (sink=%zu)\n",
                simd_backend_name(), kCount - mismatches, kCount, scalar_visible, kCount, ns_per_aabb,
                static_cast<size_t>(sink));
    return true;
}

}  // namespace

int main() {
    if (!test_frame_pacer()) return 1;
    if (!test_frustum_culling_simd()) return 1;
    std::printf("PlumePacingCull: ALL PASSED\n");
    return 0;
}
