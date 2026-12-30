// terrain_shape.h - how the Creation Kit changed the ground: height, surface and holes on a square grid.
//
// The grid covers x and z from -extent to +extent. Heights are metres added to the track's own ground
// at the (n + 1)^2 corners; surface, strength and hole belong to the n^2 cells between them.
// Written on the game thread; the wheel sampler may read it from the job threads.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <vector>

namespace eod::terrain {

inline constexpr std::uint8_t kUnpainted = 0xFF;

struct Shape {
    std::uint32_t n = 0;
    float extent = 0;
    std::vector<float> height;
    std::vector<std::uint8_t> surface, strength, hole;

    float cell() const { return 2 * extent / float(n); }
    bool inside(float x, float z) const { return std::fabs(x) < extent && std::fabs(z) < extent; }
    std::size_t cell_at(float x, float z) const {
        const auto at = [&](float v) { return std::min(std::size_t((v + extent) / cell()), std::size_t(n - 1)); };
        return at(z) * n + at(x);
    }
    // Metres added at a point; `slope` gets how fast that changes along x and z.
    float raised(float x, float z, float *slope = nullptr) const {
        if (slope) slope[0] = slope[1] = 0;
        if (!inside(x, z)) return 0;
        const float fx = (x + extent) / cell(), fz = (z + extent) / cell();
        const std::size_t ix = std::min(std::size_t(fx), std::size_t(n - 1)), iz = std::min(std::size_t(fz), std::size_t(n - 1));
        const float tx = fx - float(ix), tz = fz - float(iz);
        const float *a = &height[iz * (n + 1) + ix], *b = a + n + 1;
        if (slope) {
            slope[0] = ((a[1] - a[0]) * (1 - tz) + (b[1] - b[0]) * tz) / cell();
            slope[1] = ((b[0] - a[0]) * (1 - tx) + (b[1] - a[1]) * tx) / cell();
        }
        return (a[0] * (1 - tx) + a[1] * tx) * (1 - tz) + (b[0] * (1 - tx) + b[1] * tx) * tz;
    }
    bool open(float x, float z) const { return inside(x, z) && hole[cell_at(x, z)]; }
    // The surface code that wins at a point, or kUnpainted for the track's own.
    std::uint8_t surface_at(float x, float z) const {
        if (!inside(x, z)) return kUnpainted;
        const auto c = cell_at(x, z);
        return strength[c] >= 128 ? surface[c] : kUnpainted;
    }
    // A normal of the track's own ground, leaned over by the change in height.
    void lean(float x, float z, float normal[3]) const {
        float slope[2];
        raised(x, z, slope);
        if (slope[0] == 0 && slope[1] == 0) return;
        const float was = std::sqrt(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        normal[0] -= slope[0] * normal[1], normal[2] -= slope[1] * normal[1];
        const float len = std::sqrt(normal[0] * normal[0] + normal[1] * normal[1] + normal[2] * normal[2]);
        if (len > 1e-6f) for (int k = 0; k < 3; ++k) normal[k] *= was / len;
    }
};

namespace detail {
inline std::mutex mu;
inline std::shared_ptr<const Shape> now;
}
// Null while the ground is as the track has it.
inline std::shared_ptr<const Shape> current() {
    std::lock_guard lock(detail::mu);
    return detail::now;
}
inline void publish(std::shared_ptr<const Shape> next) {
    std::lock_guard lock(detail::mu);
    detail::now = std::move(next);
}

}  // namespace eod::terrain
