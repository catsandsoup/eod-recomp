#pragma once

#include "paint_studio.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace native_garage::preview {
namespace detail {
struct ScreenPoint {
    float x, y, inverse_depth;
    float u, v, light, highlight;
};

inline float dot3(const float* lhs, const float* rhs) {
    return lhs[0] * rhs[0] + lhs[1] * rhs[1] + lhs[2] * rhs[2];
}

inline float edge(const ScreenPoint& a, const ScreenPoint& b, float x, float y) {
    return (x - a.x) * (b.y - a.y) - (y - a.y) * (b.x - a.x);
}

inline uint32_t pack_pixel(float r, float g, float b) {
    const auto clamp = [](float c) { return static_cast<uint32_t>(std::clamp(c, 0.0f, 255.0f) + 0.5f); };
    return clamp(r) | (clamp(g) << 8) | (clamp(b) << 16) | 0xFF000000u;
}
} // namespace detail

inline bool render_body(const std::vector<paint_studio::MeshTriangle>& mesh, const paint_studio::CameraBasis& camera,
                        const std::vector<uint8_t>& canvas, uint32_t tw, uint32_t th,
                        int width, int height, std::vector<uint32_t>& rgba,
                        const paint_studio::PaintMaterial* material = nullptr) {
    using namespace detail;
    if (mesh.empty() || width <= 0 || height <= 0 || width > 2048 || height > 2048) return false;
    if (!tw || !th || canvas.size() != static_cast<size_t>(tw) * th * 4u) return false;
    const size_t total = static_cast<size_t>(width) * height;
    rgba.resize(total);
    std::vector<float> z_buffer(total, 0.0f);
    for (int y = 0; y < height; ++y) {
        const float v = static_cast<float>(y) / height;
        const float illumination = 20.0f + 15.0f * v;
        for (int x = 0; x < width; ++x) {
            const float dx = (static_cast<float>(x) / width - 0.5f) * 2.0f;
            const float edge_dim = 1.0f - 0.28f * dx * dx;
            rgba[static_cast<size_t>(y) * width + x] = pack_pixel(illumination * edge_dim,
                (illumination + 2.0f) * edge_dim, (illumination + 4.0f) * edge_dim);
        }
    }
    constexpr float degrees_to_rad = 0.01745329251994329577f;
    const float half_vertical = std::tan(camera.fov_deg * 0.5f * degrees_to_rad);
    const float half_horizontal = half_vertical * static_cast<float>(width) / height;
    if (!(half_horizontal > 0.0f && half_vertical > 0.0f)) return false;
    const float key_light[3] = {-0.31f, 0.86f, 0.405f};
    const float roughness = material && std::isfinite(material->roughness) ? std::clamp(material->roughness, 0.04f, 1.0f) : 0.5f;
    const float metallic = material && std::isfinite(material->metallic) ? std::clamp(material->metallic, 0.0f, 1.0f) : 0.0f;
    const float clearcoat = material && std::isfinite(material->clearcoat) ? std::clamp(material->clearcoat, 0.0f, 1.0f) : 0.0f;
    for (const auto& tri : mesh) {
        std::array<ScreenPoint, 3> p{};
        bool visible = true;
        for (int i = 0; i < 3; ++i) {
            const float relative[3] = {tri.v[i][0] - camera.eye[0], tri.v[i][1] - camera.eye[1], tri.v[i][2] - camera.eye[2]};
            const float depth = dot3(relative, camera.forward);
            if (!std::isfinite(depth) || depth <= 0.001f) { visible = false; break; }
            const float q = 1.0f / depth;
            p[i].x = width * (0.5f + dot3(relative, camera.right) * q / (2.0f * half_horizontal));
            p[i].y = height * (0.5f - dot3(relative, camera.up) * q / (2.0f * half_vertical));
            p[i].inverse_depth = q;
            p[i].u = tri.uv[i][0];
            p[i].v = tri.uv[i][1];
            const float normal_length = std::sqrt(dot3(tri.n[i], tri.n[i]));
            p[i].light = normal_length > 0.001f ? 0.52f + 0.48f * std::max(0.0f, dot3(tri.n[i], key_light) / normal_length) : 0.75f;
            // This body-only fallback has no scene environment map. A roughness
            // dependent key-light lobe and clearcoat still convey the authored
            // finish while the actual race renderer uses its paint shader.
            if (material && tri.paintable && normal_length > 0.001f) {
                const float distance = std::sqrt(dot3(relative, relative));
                const float half_vector[3] = {key_light[0] - relative[0] / distance,
                                             key_light[1] - relative[1] / distance,
                                             key_light[2] - relative[2] / distance};
                const float half_length = std::sqrt(dot3(half_vector, half_vector));
                if (half_length > 0.001f) {
                    const float facing = std::clamp(dot3(tri.n[i], half_vector) / (normal_length * half_length), 0.0f, 1.0f);
                    p[i].highlight = std::pow(facing, std::clamp(2.0f / (roughness * roughness), 2.0f, 256.0f)) * 0.7f;
                    p[i].highlight += clearcoat * 0.2f * std::pow(facing, 96.0f);
                }
                p[i].light *= 1.0f - metallic * 0.30f;
            }
            if (!std::isfinite(p[i].x) || !std::isfinite(p[i].y) || !std::isfinite(p[i].u) || !std::isfinite(p[i].v) || !std::isfinite(p[i].light)) { visible = false; break; }
        }
        if (!visible) continue;
        const float area = edge(p[0], p[1], p[2].x, p[2].y);
        if (std::abs(area) < 0.0001f || !std::isfinite(area)) continue;
        const int xmin = static_cast<int>(std::clamp(std::floor(std::min({p[0].x, p[1].x, p[2].x})), 0.0f, static_cast<float>(width - 1)));
        const int xmax = static_cast<int>(std::clamp(std::ceil(std::max({p[0].x, p[1].x, p[2].x})), 0.0f, static_cast<float>(width - 1)));
        const int ymin = static_cast<int>(std::clamp(std::floor(std::min({p[0].y, p[1].y, p[2].y})), 0.0f, static_cast<float>(height - 1)));
        const int ymax = static_cast<int>(std::clamp(std::ceil(std::max({p[0].y, p[1].y, p[2].y})), 0.0f, static_cast<float>(height - 1)));
        for (int y = ymin; y <= ymax; ++y) {
            for (int x = xmin; x <= xmax; ++x) {
                const float a = edge(p[1], p[2], x + 0.5f, y + 0.5f) / area;
                const float b = edge(p[2], p[0], x + 0.5f, y + 0.5f) / area;
                const float c = 1.0f - a - b;
                if (a < 0 || b < 0 || c < 0) continue;
                const float q0 = a * p[0].inverse_depth, q1 = b * p[1].inverse_depth, q2 = c * p[2].inverse_depth;
                const float z = q0 + q1 + q2;
                const size_t dst = static_cast<size_t>(y) * width + x;
                if (z <= z_buffer[dst]) continue;
                const float u = (q0 * p[0].u + q1 * p[1].u + q2 * p[2].u) / z;
                const float v = (q0 * p[0].v + q1 * p[1].v + q2 * p[2].v) / z;
                const uint32_t sx = static_cast<uint32_t>(std::clamp(u, 0.0f, 1.0f) * (tw - 1));
                const uint32_t sy = static_cast<uint32_t>(std::clamp(v, 0.0f, 1.0f) * (th - 1));
                const float light = (q0 * p[0].light + q1 * p[1].light + q2 * p[2].light) / z;
                const size_t src = (static_cast<size_t>(sy) * tw + sx) * 4u;
                const float highlight = (q0 * p[0].highlight + q1 * p[1].highlight + q2 * p[2].highlight) / z;
                const auto shade = [&](size_t channel) {
                    if (!tri.paintable) return 145.0f * light;
                    return canvas[src + channel] * (light + highlight * metallic) + 255.0f * highlight * (1.0f - metallic);
                };
                rgba[dst] = pack_pixel(shade(0), shade(1), shade(2));
                z_buffer[dst] = z;
            }
        }
    }
    return true;
}
} // namespace native_garage::preview
