// eod_core spatial queries: XZ uniform grid (objects / collision tris / barriers), BVH ray casts,
// ground height, object picking, and the editor overlap queries ported from
// tools/world_editor/world_loader.py (find_similar_objects, find_overlapping_lod_twins_and_barriers,
// static_overlap_counts). All result spans are allocated from the caller's scratch Arena
// (normally FrameArena::current()); no heap use.
#pragma once
#include <cfloat>
#include <cstdint>
#include <optional>
#include <span>

#include "assets/cooked_format.h"
#include "core/memory.h"

namespace eod::core {

struct Vec3 {
    float x, y, z;
};
static_assert(sizeof(Vec3) == 12);

// CSR uniform grid in XZ. Item i of cell (ix, iz) is items[cell_start[iz * cells_x + ix] + k].
// Items whose footprint exceeds kMaxCellsPerItem cells live in `always` and are tested by every query.
// Cells are clamped at the borders, so out-of-range coordinates map to edge cells (exact tests follow).
struct XzGrid {
    static constexpr std::uint32_t kMaxCellsPerItem = 64;

    float origin_x = 0, origin_z = 0, cell_size = 16.f, inv_cell = 1.f / 16.f;
    std::uint32_t cells_x = 0, cells_z = 0;
    std::span<const std::uint32_t> cell_start;
    std::span<const assets::GridItem> items;
    std::span<const assets::GridItem> always;

    // Owned growable storage (object grid only; static grid may point into the mapping).
    std::span<std::uint32_t> cell_storage;
    std::span<assets::GridItem> item_storage;
    std::span<assets::GridItem> always_storage;

    bool empty() const { return cells_x == 0 || cells_z == 0; }
    void clamp_range(float x0, float z0, float x1, float z1, std::uint32_t& ix0, std::uint32_t& iz0,
                     std::uint32_t& ix1, std::uint32_t& iz1) const;
    // Upper bound on items visited by a rect query (for sizing scratch output).
    std::size_t candidate_bound(float x0, float z0, float x1, float z1) const;
    template <class Fn>
    void for_each_candidate(float x0, float z0, float x1, float z1, Fn&& fn) const {
        for (const auto& it : always) fn(it);
        if (empty()) return;
        std::uint32_t ix0, iz0, ix1, iz1;
        clamp_range(x0, z0, x1, z1, ix0, iz0, ix1, iz1);
        for (std::uint32_t iz = iz0; iz <= iz1; ++iz) {
            const std::uint32_t row = iz * cells_x;
            for (std::uint32_t c = cell_start[row + ix0], e = cell_start[row + ix1 + 1]; c < e; ++c) fn(items[c]);
        }
    }
};

// Footprint item lists. Builds into `arena`, reusing g's owned storage when large enough.
// `boxes` are XZ rects {x0, z0, x1, z1}; `kinds[i]`/`ids[i]` describe item i.
struct XzRect {
    float x0, z0, x1, z1;
};
bool build_xz_grid(XzGrid& g, std::span<const XzRect> rects, std::span<const assets::GridItem> payload,
                   float cell_size, Arena& arena);
// Read-only view over cooked SpatialGrid + GridItems sections. False if malformed.
bool view_cooked_grid(XzGrid& g, std::span<const std::byte> grid_section, std::span<const assets::GridItem> items);

struct RayHit {
    float t = FLT_MAX;
    std::uint32_t index = assets::kInvalid;  // object or collision tri index
    Vec3 normal{0, 0, 0};
};

class TrackWorld;

// ---- object queries (skip deleted/hidden objects)
std::span<std::uint32_t> query_objects_aabb(const TrackWorld& w, const assets::Aabb& box, Arena& out);
std::span<std::uint32_t> query_objects_point(const TrackWorld& w, Vec3 p, Arena& out);
// All objects whose world AABB the ray [0, tmax] crosses, unordered.
std::span<std::uint32_t> query_objects_ray(const TrackWorld& w, Vec3 origin, Vec3 dir, float tmax, Arena& out);
// Nearest object AABB hit among objects visible in `event_bits` (mask & bits != 0; ~0u = any).
bool pick_object(const TrackWorld& w, Vec3 origin, Vec3 dir, float tmax, std::uint32_t event_bits, RayHit& hit);

// ---- collision queries
std::span<std::uint32_t> query_collision_tris(const TrackWorld& w, const assets::Aabb& box, Arena& out);
std::span<std::uint32_t> query_barriers(const TrackWorld& w, const assets::Aabb& box, Arena& out);
bool raycast_collision(const TrackWorld& w, Vec3 origin, Vec3 dir, float tmax, RayHit& hit);
// First collision surface straight down from (x, from_y, z); nullopt if none.
std::optional<float> ground_height(const TrackWorld& w, float x, float z, float from_y = FLT_MAX);

// ---- editor queries (exact ports of world_loader.py semantics; see spatial.cpp for mapping notes)
std::span<std::uint32_t> find_similar_objects(const TrackWorld& w, std::uint32_t seed, std::uint32_t event_bits,
                                              Arena& out);
struct TwinsAndBarriers {
    std::span<std::uint32_t> twins;            // object indices, ascending
    std::span<std::uint32_t> barrier_records;  // Barrier::record_index, barrier order
};
TwinsAndBarriers find_overlapping_lod_twins_and_barriers(const TrackWorld& w, std::span<const std::uint32_t> targets,
                                                         Arena& out);
struct StaticOverlap {
    std::uint32_t collision_tri_count = 0;
    std::span<std::uint32_t> barrier_records;
};
StaticOverlap static_overlap_counts(const TrackWorld& w, std::uint32_t obj, bool use_initial, Arena& out);

}  // namespace eod::core
