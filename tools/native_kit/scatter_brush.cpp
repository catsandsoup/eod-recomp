#include "native_kit_api.h"

#include <algorithm>
#include <cmath>
#include <random>

size_t nk_sample_scatter_brush(double x, double z, const double *spacing_m, size_t species_count,
                              double radius_m, uint32_t density, uint64_t seed, int random_yaw,
                              double yaw, double jitter, NkScatterSample *samples, size_t *next_species) {
    if (!spacing_m || !species_count || !samples || !next_species) {
        return 0;
    }
    *next_species = 0;
    std::mt19937_64 random(seed);
    const auto unit_random = [&] { return static_cast<double>(random() >> 11) * 0x1p-53; };
    const size_t attempts = std::max<size_t>(static_cast<size_t>(density) * 6, 12);
    size_t placed = 0;
    for (size_t attempt = 0; attempt < attempts && placed < density; ++attempt) {
        constexpr double full_circle_radians = 6.2831853071795864769;
        const double angle = full_circle_radians * unit_random();
        const double distance = radius_m * std::sqrt(unit_random());
        const double px = x + std::cos(angle) * distance;
        const double pz = z + std::sin(angle) * distance;
        size_t species = *next_species;
        for (size_t offset = 0; offset < species_count; ++offset) {
            const bool fits = std::none_of(samples, samples + placed, [&](const NkScatterSample &other) {
                const double dx = px - other.x;
                const double dz = pz - other.z;
                const double spacing = std::max(spacing_m[species], spacing_m[other.species]);
                return dx * dx + dz * dz < spacing * spacing;
            });
            const size_t following = (species + 1) % species_count;
            if (fits) {
                const double sample_yaw = random_yaw ? 360.0 * unit_random() : yaw;
                const double scale = jitter > 0.0 ? std::max(0.35, 1.0 + jitter * (2.0 * unit_random() - 1.0)) : 1.0;
                samples[placed++] = {species, px, pz, sample_yaw, scale};
                *next_species = following;
                break;
            }
            species = following;
        }
    }
    return placed;
}

size_t nk_swept_scatter_indices(const double *points_xz, size_t point_count, double start_x,
                               double start_z, double end_x, double end_z, double radius_m,
                               size_t *indices) {
    if (!points_xz || !indices) {
        return 0;
    }
    const double direction_x = end_x - start_x;
    const double direction_z = end_z - start_z;
    const double length_squared = direction_x * direction_x + direction_z * direction_z;
    const double radius_squared = radius_m * radius_m;
    const double min_x = std::min(start_x, end_x) - radius_m;
    const double max_x = std::max(start_x, end_x) + radius_m;
    const double min_z = std::min(start_z, end_z) - radius_m;
    const double max_z = std::max(start_z, end_z) + radius_m;
    size_t touched = 0;
    for (size_t i = 0; i < point_count; ++i) {
        const double x = points_xz[2 * i];
        const double z = points_xz[2 * i + 1];
        if (x < min_x || x > max_x || z < min_z || z > max_z) {
            continue;
        }
        double dx = x - start_x;
        double dz = z - start_z;
        if (length_squared > 0.0) {
            const double along = std::clamp((dx * direction_x + dz * direction_z) / length_squared, 0.0, 1.0);
            dx -= along * direction_x;
            dz -= along * direction_z;
        }
        if (dx * dx + dz * dz <= radius_squared) {
            indices[touched++] = i;
        }
    }
    return touched;
}
