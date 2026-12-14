#include "native_kit_api.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {

using Point = std::array<double, 3>;
using Pose = std::array<double, 4>;

constexpr int kSamplesPerSegment = 20;
constexpr double kMinSegmentLength = 1e-6;

Point subtract(const Point &a, const Point &b) {
    return {a[0] - b[0], a[1] - b[1], a[2] - b[2]};
}

double length(const Point &v) {
    return std::hypot(v[0], v[1], v[2]);
}

Point blend(const Point &a, const Point &b, double fraction) {
    return {a[0] + (b[0] - a[0]) * fraction,
            a[1] + (b[1] - a[1]) * fraction,
            a[2] + (b[2] - a[2]) * fraction};
}

bool finite_point(const Point &p) {
    return std::all_of(p.begin(), p.end(), [](double axis) { return std::isfinite(axis); });
}

// Same centripetal parameters and endpoint extrapolation as the road mesh sampler.
std::vector<Point> sample_road(const std::vector<Point> &control, bool closed) {
    const size_t segment_count = closed ? control.size() : control.size() - 1;
    std::vector<Point> samples;
    if (segment_count >= (samples.max_size() - 1) / kSamplesPerSegment) {
        throw std::runtime_error("The route has too many waypoints to sample.");
    }
    samples.reserve(segment_count * kSamplesPerSegment + 1);
    for (size_t i = 0; i < segment_count; ++i) {
        const Point &p1 = control[i];
        const Point &p2 = control[(i + 1) % control.size()];
        const Point p0 = i > 0 ? control[i - 1]
                               : closed ? control.back() : blend(p2, p1, 2.0);
        const Point p3 = i + 2 < control.size() ? control[i + 2]
                                               : closed ? control[(i + 2) % control.size()]
                                                        : blend(p1, p2, 2.0);
        const double chord = length(subtract(p2, p1));
        if (!std::isfinite(chord) || chord < kMinSegmentLength) {
            throw std::runtime_error("Adjacent waypoints overlap or are too far apart to sample.");
        }
        const double t1 = std::max(std::sqrt(length(subtract(p1, p0))), 1e-6);
        const double dt = std::sqrt(chord);
        const double t2 = t1 + dt;
        const double t3 = t2 + std::max(std::sqrt(length(subtract(p3, p2))), 1e-6);
        for (int step = 0; step < kSamplesPerSegment; ++step) {
            const double fraction = static_cast<double>(step) / kSamplesPerSegment;
            const double t = t1 + fraction * dt;
            const Point a1 = blend(p0, p1, t / t1);
            const Point a2 = blend(p1, p2, fraction);
            const Point a3 = blend(p2, p3, (t - t2) / (t3 - t2));
            const Point b1 = blend(a1, a2, t / t2);
            const Point b2 = blend(a2, a3, (t - t1) / (t3 - t1));
            const Point sample = blend(b1, b2, fraction);
            if (!finite_point(sample)) {
                throw std::runtime_error("The route contains a position that cannot be sampled.");
            }
            // Ignore collapsed substeps so arc distances are strictly increasing.
            if (samples.empty() || length(subtract(sample, samples.back())) > 0.0) {
                samples.push_back(sample);
            }
        }
    }
    const Point &end = closed ? control.front() : control.back();
    if (length(subtract(end, samples.back())) > 0.0) {
        samples.push_back(end);
    }
    return samples;
}

std::vector<Pose> place_objects(const std::vector<Point> &control, bool closed, double spacing,
                                double offset, uint32_t capacity, uint32_t count) {
    const auto samples = sample_road(control, closed);
    std::vector<double> arc;
    arc.reserve(samples.size());
    arc.push_back(0.0);
    for (size_t i = 1; i < samples.size(); ++i) {
        const double station = arc.back() + length(subtract(samples[i], samples[i - 1]));
        if (!std::isfinite(station) || station <= arc.back()) {
            throw std::runtime_error("The route length cannot be measured at this scale.");
        }
        arc.push_back(station);
    }

    const double total = arc.back();
    if (total < kMinSegmentLength) {
        throw std::runtime_error("The route has no usable length.");
    }

    const double tolerance = total * std::numeric_limits<double>::epsilon() * 32.0;
    const double step = count > 1 ? total / (closed ? count : count - 1) : spacing;
    constexpr double radians_to_degrees = 57.2957795130823208768;
    std::vector<Pose> placements;
    size_t segment = 1;
    for (size_t i = 0; ; ++i) {
        const double station = count == 1 && !closed ? total / 2.0 : static_cast<double>(i) * step;
        const bool finished = count ? i == count : closed ? station >= total - tolerance : station > total + tolerance;
        if (finished) {
            break;
        }
        if (i >= capacity) {
            throw std::runtime_error("Too many objects for one placement. Increase the spacing or shorten the route.");
        }
        while (segment < arc.size() - 1 && arc[segment] <= station) {
            ++segment;
        }
        const Point direction = subtract(samples[segment], samples[segment - 1]);
        const double horizontal = std::hypot(direction[0], direction[2]);
        if (horizontal <= kMinSegmentLength) {
            throw std::runtime_error("An object cannot be aligned to a vertical part of this route.");
        }
        const double fraction = (std::min(station, total) - arc[segment - 1]) / (arc[segment] - arc[segment - 1]);
        const Point position = blend(samples[segment - 1], samples[segment], fraction);
        const double x = position[0] + offset * (direction[2] / horizontal);
        const double z = position[2] - offset * (direction[0] / horizontal);
        if (!std::isfinite(x) || !std::isfinite(z)) {
            throw std::runtime_error("The lateral offset is too large for this route.");
        }
        placements.push_back({x, position[1], z, std::atan2(direction[0], direction[2]) * radians_to_degrees});
    }
    return placements;
}

int write_spline_placements(const double *control_xyz, uint32_t point_count, int closed,
                            double spacing_m, double lateral_offset_m, double *placement_xyzh,
                            uint32_t placement_capacity, uint32_t *out_count,
                            char *err_buf, uint32_t err_cap, uint32_t count) {
    if (out_count) {
        *out_count = 0;
    }
    if (err_buf && err_cap) {
        err_buf[0] = '\0';
    }
    try {
        if (!control_xyz || !placement_xyzh || !out_count || placement_capacity == 0) {
            throw std::runtime_error("Missing route data or placement output.");
        }
        if (point_count < (closed ? 3u : 2u)) {
            throw std::runtime_error(closed ? "A closed route needs at least three waypoints."
                                            : "A route needs at least two waypoints.");
        }
        if (count > placement_capacity) {
            throw std::runtime_error("The specified amount exceeds the placement limit.");
        }
        if ((!count && (!std::isfinite(spacing_m) || spacing_m <= 0.0)) || !std::isfinite(lateral_offset_m)) {
            throw std::runtime_error("Spacing must be positive and the spacing and offset must be finite.");
        }
        std::vector<Point> control;
        control.reserve(point_count);
        for (size_t i = 0; i < point_count; ++i) {
            const Point point{control_xyz[3 * i], control_xyz[3 * i + 1], control_xyz[3 * i + 2]};
            if (!finite_point(point)) {
                throw std::runtime_error("Every waypoint must have a finite position.");
            }
            control.push_back(point);
        }
        const auto placements = place_objects(control, closed != 0, spacing_m, lateral_offset_m, placement_capacity, count);
        for (const Pose &pose : placements) {
            placement_xyzh = std::copy(pose.begin(), pose.end(), placement_xyzh);
        }
        *out_count = static_cast<uint32_t>(placements.size());
        return 1;
    } catch (const std::exception &error) {
        if (err_buf && err_cap) {
            std::snprintf(err_buf, err_cap, "%s", error.what());
        }
        return 0;
    }
}

} // namespace

extern "C" NK_EXPORT int nk_spline_placements(const double *control_xyz, uint32_t point_count, int closed,
                                               double spacing_m, double lateral_offset_m, double *placement_xyzh,
                                               uint32_t placement_capacity, uint32_t *out_count,
                                               char *err_buf, uint32_t err_cap) {
    return write_spline_placements(control_xyz, point_count, closed, spacing_m, lateral_offset_m,
                                   placement_xyzh, placement_capacity, out_count, err_buf, err_cap, 0);
}

extern "C" NK_EXPORT int nk_spline_placements_counted(const double *control_xyz, uint32_t point_count, int closed,
                                                       double spacing_m, double lateral_offset_m, double *placement_xyzh,
                                                       uint32_t placement_capacity, uint32_t *out_count,
                                                       char *err_buf, uint32_t err_cap, uint32_t count) {
    return write_spline_placements(control_xyz, point_count, closed, spacing_m, lateral_offset_m,
                                   placement_xyzh, placement_capacity, out_count, err_buf, err_cap, count);
}
