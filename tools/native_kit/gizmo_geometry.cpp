#include "native_kit_api.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace {

using Vec3 = std::array<float, 3>;

Vec3 load_vec3(const float *xyz) {
    return {xyz[0], xyz[1], xyz[2]};
}

Vec3 operator+(const Vec3 &a, const Vec3 &b) {
    return {a[0] + b[0], a[1] + b[1], a[2] + b[2]};
}

Vec3 operator-(const Vec3 &a, const Vec3 &b) {
    return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

Vec3 operator*(const Vec3 &v, float factor) {
    return {v[0] * factor, v[1] * factor, v[2] * factor};
}

float dot(const Vec3 &a, const Vec3 &b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

float length(const Vec3 &v) {
    return std::sqrt(dot(v, v));
}

Vec3 cross(const Vec3 &a, const Vec3 &b) {
    return {a[1] * b[2] - a[2] * b[1],
            a[2] * b[0] - a[0] * b[2],
            a[0] * b[1] - a[1] * b[0]};
}

Vec3 normalized(const Vec3 &v) {
    const float norm = length(v);
    return norm > 1e-7f ? Vec3{v[0] / norm, v[1] / norm, v[2] / norm} : v;
}

bool intersect_plane(const Vec3 &eye, const Vec3 &direction, const Vec3 &origin,
                     const Vec3 &normal, Vec3 &hit) {
    const float denominator = dot(direction, normal);
    if (std::abs(static_cast<double>(denominator)) < 1e-6) {
        return false;
    }
    const double depth = static_cast<double>(dot(origin - eye, normal)) / denominator;
    if (depth < 0.0) {
        return false;
    }
    hit = eye + direction * static_cast<float>(depth);
    return true;
}

double sample_axis(const Vec3 &eye, const Vec3 &direction, const Vec3 &origin, const Vec3 &axis) {
    const auto offset = eye - origin;
    const double ray_length_sq = dot(direction, direction);
    const double axis_length_sq = dot(axis, axis);
    const double directions_dot = dot(direction, axis);
    const double denominator = ray_length_sq * axis_length_sq - directions_dot * directions_dot;
    if (std::abs(denominator) < 1e-7) {
        return 0.0;
    }
    return (ray_length_sq * dot(axis, offset) - directions_dot * dot(direction, offset)) / denominator;
}

int pick_ring(const Vec3 &eye, const Vec3 &direction, const Vec3 &origin,
              const std::array<Vec3, 3> &axes, Vec3 to_camera, float size) {
    const float camera_distance = length(to_camera);
    if (camera_distance > 1e-7f) {
        to_camera = to_camera * (1.0f / camera_distance);
    }
    float best_distance = size * 0.16f;
    int best = -1;
    for (int i = 0; i < 3; ++i) {
        Vec3 hit;
        if (!intersect_plane(eye, direction, origin, axes[i], hit)) {
            continue;
        }
        const auto offset = hit - origin;
        const float radius = length(offset);
        const float error = std::abs(radius - size);
        if (error < best_distance && (radius < 1e-4f || dot(offset, to_camera) / radius >= -0.15f)) {
            best_distance = error;
            best = i;
        }
    }
    return best;
}

int pick_plane(const Vec3 &eye, const Vec3 &direction, const Vec3 &origin,
               const std::array<Vec3, 3> &axes, float size) {
    constexpr int planes[3][3] = {{0, 1, 2}, {0, 2, 1}, {1, 2, 0}};
    const float lo = size * 0.18f;
    const float hi = size * 0.46f;
    for (int i = 0; i < 3; ++i) {
        const auto &plane = planes[i];
        Vec3 hit;
        if (!intersect_plane(eye, direction, origin, axes[plane[2]], hit)) {
            continue;
        }
        const auto offset = hit - origin;
        const float u = dot(offset, axes[plane[0]]);
        const float v = dot(offset, axes[plane[1]]);
        if (lo <= u && u <= hi && lo <= v && v <= hi) {
            return 3 + i;
        }
    }
    return -1;
}

int pick_axis(const Vec3 &eye, const Vec3 &direction, const Vec3 &origin,
              const std::array<Vec3, 3> &axes, float size) {
    const Vec3 offset = eye - origin;
    const double ray_length_sq = dot(direction, direction);
    const double ray_offset = dot(direction, offset);
    float best_distance = size * 0.16f;
    int best = -1;
    for (int i = 0; i < 3; ++i) {
        const auto &axis = axes[i];
        const double axis_length_sq = dot(axis, axis);
        const double directions_dot = dot(direction, axis);
        const double denominator = ray_length_sq * axis_length_sq - directions_dot * directions_dot;
        if (std::abs(denominator) < 1e-7) {
            continue;
        }
        const double axis_offset = dot(axis, offset);
        const double along_axis = (ray_length_sq * axis_offset - directions_dot * ray_offset) / denominator;
        if (along_axis < 0.16 * size || along_axis > 1.3 * size) {
            continue;
        }
        const double along_ray = (directions_dot * axis_offset - axis_length_sq * ray_offset) / denominator;
        const Vec3 ray_point = eye + direction * static_cast<float>(std::max(0.0, along_ray));
        const Vec3 axis_point = origin + axis * static_cast<float>(along_axis);
        const float distance = length(ray_point - axis_point);
        if (distance < best_distance) {
            best_distance = distance;
            best = i;
        }
    }
    return best;
}

}  // namespace

extern "C" NK_EXPORT int nk_sample_gizmo_drag(int mode, const float *ray_origin, const float *ray_direction,
                                              const float *pivot, const float *axis, double *result) {
    if (mode < 0 || mode > 3 || !ray_origin || !ray_direction || !pivot || !axis || !result) {
        return -1;
    }
    const auto eye = load_vec3(ray_origin);
    const auto direction = load_vec3(ray_direction);
    const auto origin = load_vec3(pivot);
    const auto normal = load_vec3(axis);
    if (mode == 0) {
        result[0] = sample_axis(eye, direction, origin, normal);
        return 1;
    }

    Vec3 hit;
    if (!intersect_plane(eye, direction, origin, normal, hit)) {
        return 0;
    }
    if (mode == 1) {
        std::copy(hit.begin(), hit.end(), result);
    } else if (mode == 2) {
        const Vec3 reference = std::abs(static_cast<double>(normal[1])) < 0.9
            ? Vec3{0, 1, 0} : Vec3{1, 0, 0};
        const auto u = normalized(cross(normal, reference));
        const auto v = normalized(cross(normal, u));
        const auto offset = hit - origin;
        result[0] = std::atan2(static_cast<double>(dot(offset, v)), static_cast<double>(dot(offset, u)));
    } else {
        const auto offset = hit - origin;
        result[0] = std::atan2(static_cast<double>(offset[0]), static_cast<double>(offset[2]));
    }
    return 1;
}

// Mode is 0 for move/select, 1 for rotate, and 2 for scale. The ray direction and
// rows of axes are unit vectors. Returns -1 for a miss, 0–2 for the axes,
// 3–5 for the move planes (XY/XZ/YZ) and 6 for the center move/scale handle.
extern "C" NK_EXPORT int nk_pick_gizmo_handle(int mode, const float *ray_origin, const float *ray_direction,
                                               const float *pivot, const float *row_major_axes,
                                               const float *camera_position, float size) {
    if (mode < 0 || mode > 2 || !ray_origin || !ray_direction || !pivot ||
        !row_major_axes || !camera_position || !std::isfinite(size) || size <= 0.0f) {
        return -1;
    }
    const auto eye = load_vec3(ray_origin);
    const auto direction = load_vec3(ray_direction);
    const auto origin = load_vec3(pivot);
    const std::array<Vec3, 3> axes = {
        load_vec3(row_major_axes), load_vec3(row_major_axes + 3), load_vec3(row_major_axes + 6),
    };
    if (mode == 1) {
        return pick_ring(eye, direction, origin, axes, load_vec3(camera_position) - origin, size);
    }
    const Vec3 ray_center = eye + direction * dot(origin - eye, direction);
    if (length(ray_center - origin) <= size * 0.14f) {
        return 6;
    }
    if (mode == 0) {
        const int plane = pick_plane(eye, direction, origin, axes, size);
        if (plane >= 0) {
            return plane;
        }
    }
    return pick_axis(eye, direction, origin, axes, size);
}
