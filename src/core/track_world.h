// eod_core cooked-asset reader + TrackWorld SoA + TrackCache.
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "eod_core memory/CPU"; format: src/assets/cooked_format.h.
// Invariants:
//  - CookedFile validates everything it exposes on open (magic, schema, kind, file size, section
//    bounds/alignment/stride/overlap, cross-references); accessors never re-check.
//  - Hot object arrays are copied into the TrackArena (mutable by the editor); cold arrays,
//    geometry and texels are read in place from the mapping (zero copy, GPU upload source).
//  - Every hot-array mutation goes through set_transform()/set_world_matrix(), which keep
//    world_matrices, world_aabbs and the object grid consistent.
//  - Matrices are column-major float[16]: element (row r, col c) = m[c * 4 + r]; p_world = M * p_local.
#pragma once
#include <array>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <memory>
#include <mutex>
#include <span>
#include <string>
#include <string_view>
#include <vector>

#include "assets/cooked_format.h"
#include "core/arena.h"
#include "core/spatial.h"
#include "platform/file_io.h"

namespace eod::core {

struct Mat4 {
    float m[16];
    float at(int r, int c) const { return m[c * 4 + r]; }
    float& at(int r, int c) { return m[c * 4 + r]; }
};
static_assert(sizeof(Mat4) == 64);

// Ry(h) * Rx(p) * Rz(r) with columns scaled by `scale`, translation `pos`; degrees.
// Left-handed: +X right, +Y up, +Z forward. Port of world_loader.py compose_transform.
Mat4 compose_transform(Vec3 pos, Vec3 rot_hpr_deg, Vec3 scale);
struct Decomposed {
    Vec3 pos, rot_hpr, scale;
};
// Port of world_loader.py decompose_matrix_hpr (scales within 1e-4 of 1 snap to 1).
Decomposed decompose_matrix_hpr(const Mat4& m);
// World AABB of the 8 transformed corners of `local` (port of WorldObject.world_aabb).
assets::Aabb transform_aabb(const assets::Aabb& local, const Mat4& m);

// Trees, lamp posts and lamps are flat pictures that always show their front: Axis-Facing (2) turns
// about its upright axis, Point-Facing (1) every way. Moving and sizing one works as for any object.
inline bool turns_to_camera(std::uint32_t subtype) { return subtype == 1 || subtype == 2; }
inline Mat4 facing_matrix(std::uint32_t subtype, const Mat4& world, const float forward[3]) {
    const float flat = std::hypot(forward[0], forward[2]);
    const float right[3] = {flat > 1e-5f ? forward[2] / flat : 1.f, 0.f, flat > 1e-5f ? -forward[0] / flat : 0.f};
    float up[3] = {0.f, 1.f, 0.f};
    if (subtype == 1) {
        const float n = std::hypot(flat, forward[1]);
        const float f[3] = {forward[0] / n, forward[1] / n, forward[2] / n};
        up[0] = f[1] * right[2], up[1] = f[2] * right[0] - f[0] * right[2], up[2] = -f[1] * right[0];
    }
    const float away[3] = {right[1] * up[2] - right[2] * up[1], right[2] * up[0] - right[0] * up[2], right[0] * up[1] - right[1] * up[0]};
    const float* axis[3] = {right, up, away};
    Mat4 out = world;
    for (int c = 0; c < 3; ++c) {
        const float size = std::sqrt(world.m[c * 4] * world.m[c * 4] + world.m[c * 4 + 1] * world.m[c * 4 + 1] + world.m[c * 4 + 2] * world.m[c * 4 + 2]);
        for (int k = 0; k < 3; ++k) out.m[c * 4 + k] = axis[c][k] * size;
    }
    return out;
}
// Room for the picture whichever way it is turned.
inline assets::Aabb facing_bounds(const assets::Aabb& b) {
    float middle[3], reach = 0;
    for (int k = 0; k < 3; ++k) middle[k] = .5f * (b.min[k] + b.max[k]), reach += (b.max[k] - middle[k]) * (b.max[k] - middle[k]);
    reach = std::sqrt(reach);
    assets::Aabb out{};
    for (int k = 0; k < 3; ++k) out.min[k] = middle[k] - reach, out.max[k] = middle[k] + reach;
    return out;
}


class CookedFile {
public:
    static constexpr std::size_t kSectionSlots = std::size_t(assets::Section::CarParams) + 1;

    // Maps and validates `path`. On failure returns false with a one-line reason in `error`.
    bool open(const char* path, assets::FileKind kind, std::string& error);
    void close();
    bool is_open() const { return !bytes_.empty(); }
    // Validation only (no mapping); used by open() and by tools checking in-memory buffers.
    static bool validate(std::span<const std::byte> bytes, assets::FileKind kind, std::string& error);

    const assets::FileHeader& header() const { return *reinterpret_cast<const assets::FileHeader*>(bytes_.data()); }
    std::span<const std::byte> bytes() const { return bytes_; }
    bool has(assets::Section s) const { return entry(s) != nullptr; }
    const assets::SectionEntry* entry(assets::Section s) const { return table_[std::size_t(s)]; }
    std::span<const std::byte> raw(assets::Section s) const;
    template <class T>
    std::span<const T> get(assets::Section s) const {
        const assets::SectionEntry* e = entry(s);
        if (!e) return {};
        return {reinterpret_cast<const T*>(bytes_.data() + e->offset), std::size_t(e->count)};
    }
    // Strings-section lookup; out-of-range offsets were rejected at validate time for known
    // fields, so this only guards against caller misuse (returns "").
    std::string_view str(std::uint32_t offset) const;
    void prefetch(assets::Section s) const;

private:
    platform::MappedFile map_;
    std::span<const std::byte> bytes_;
    std::array<const assets::SectionEntry*, kSectionSlots> table_{};
    std::span<const char> strings_;
};

enum EditFlags : std::uint8_t { EDIT_DELETED = 1u << 0, EDIT_HIDDEN = 1u << 1, EDIT_TRANSFORMED = 1u << 2,
                                 EDIT_DRAW_STATIC = 1u << 3 };  // draw a breakable as scenery, although physics owns it

// Immutable snapshot of TrackWorld's mutable hot SoA arrays for instant in-process PIE restore
// and background autosave serialization.
struct HotSnapshot {
    std::vector<Mat4> world_matrices;
    std::vector<Vec3> positions;
    std::vector<Vec3> rot_hpr;
    std::vector<Vec3> scales;
    std::vector<assets::Aabb> world_aabbs;
    std::vector<std::uint32_t> visibility_event_masks;
    std::vector<std::uint8_t> edit_flags;
    bool valid() const { return !positions.empty(); }
};

class TrackWorld {
public:
    TrackWorld() = default;
    TrackWorld(const TrackWorld&) = delete;
    TrackWorld& operator=(const TrackWorld&) = delete;

    // Opens + validates `path`, copies hot arrays into `arena`, builds spatial indices.
    bool load(const char* path, TrackArena& arena, std::string& error);
    // Closes the mapping. The caller resets the arena (O(1)).
    void unload();
    bool loaded() const { return file_.is_open(); }

    const CookedFile& file() const { return file_; }
    std::string_view name() const;
    std::uint32_t object_count() const { return std::uint32_t(model_ids.size()); }

    // ---- hot SoA (TrackArena, mutable)
    std::span<Mat4> world_matrices;
    std::span<Vec3> positions;
    std::span<Vec3> rot_hpr;
    std::span<Vec3> scales;
    std::span<assets::Aabb> world_aabbs;
    std::span<std::uint32_t> model_ids;
    std::span<std::uint32_t> visibility_event_masks;
    std::span<std::uint32_t> group_ids;
    std::span<std::uint8_t> edit_flags;  // EditFlags, editor runtime state (not cooked)

    // ---- cold + static (in the mapping, zero copy)
    std::span<const assets::ObjectCold> cold;
    std::span<const Vec3> initial_positions;  // as cooked; static_overlap_counts(use_initial)
    std::span<const assets::Model> models;
    std::span<const assets::MeshPart> mesh_parts;
    std::span<const assets::Material> materials;
    std::span<const assets::TextureDesc> textures;
    std::span<const assets::CompoundGroup> compound_groups;
    std::span<const std::uint32_t> group_members;
    std::span<const assets::EventTemplate> event_templates;
    std::span<const assets::CollisionTri> collision_tris;
    std::span<const assets::Barrier> barriers;
    std::span<const assets::BvhNode> bvh_nodes;        // cooked, or built at load if absent
    std::span<const std::uint32_t> bvh_tri_indices;

    std::string_view str(std::uint32_t offset) const { return file_.str(offset); }
    std::string_view object_name(std::uint32_t obj) const { return str(cold[obj].name); }
    std::string_view model_category(std::uint32_t model) const;
    // Name of the material on the model's first mesh part ("" if none).
    std::string_view model_primary_texture(std::uint32_t model) const;
    bool object_alive(std::uint32_t obj) const { return (edit_flags[obj] & (EDIT_DELETED | EDIT_HIDDEN)) == 0; }

    // ---- mutation (single writer thread; spatial index rebuilt lazily on next query)
    void set_transform(std::uint32_t obj, Vec3 pos, Vec3 hpr_deg, Vec3 scale);
    void set_world_matrix(std::uint32_t obj, const Mat4& m);
    void set_deleted(std::uint32_t obj, bool deleted);
    void set_hidden(std::uint32_t obj, bool hidden);
    void set_visibility_mask(std::uint32_t obj, std::uint32_t mask);
    HotSnapshot snapshot_hot() const;
    bool restore_hot(const HotSnapshot& snap);
    std::uint64_t edit_epoch() const { return edit_epoch_.load(std::memory_order_acquire); }

    // ---- spatial (see spatial.h)
    const XzGrid& object_grid() const;  // syncs lazily after edits
    const XzGrid& static_grid() const { return static_grid_; }

private:
    void mark_spatial_dirty();
    bool build_bvh(TrackArena& arena);

    CookedFile file_;
    TrackArena* arena_ = nullptr;
    XzGrid static_grid_;                 // collision tris + barriers (cooked or built)
    mutable XzGrid object_grid_;         // objects, rebuilt from hot AABBs after edits
    std::span<XzRect> obj_rects_;        // rebuild scratch (capacity = object count)
    std::span<assets::GridItem> obj_payload_;
    mutable std::atomic<bool> object_grid_dirty_{true};
    mutable std::mutex object_grid_mu_;
    std::atomic<std::uint64_t> edit_epoch_{0};
};

// LRU of decoded tracks, one TrackArena per slot; eviction = unload + O(1) arena reset.
class TrackCache {
public:
    static constexpr std::size_t kSlots = 3;
    explicit TrackCache(std::size_t arena_reserve_bytes = std::size_t(1) << 30);

    // Returns the loaded world for `path` (most recently used), loading/evicting as needed.
    // Pointers stay valid until that slot is evicted; compare slot_generation() to detect it.
    TrackWorld* acquire(const char* path, std::string& error);
    TrackWorld* find(const char* path);
    void evict_all();
    std::uint64_t slot_generation(const TrackWorld* w) const;

private:
    struct Slot {
        TrackArena arena;
        TrackWorld world;
        char path[1024] = {};
        std::uint64_t last_use = 0;
        std::uint64_t generation = 0;
        explicit Slot(std::size_t reserve) : arena(reserve) {}
    };
    std::array<std::unique_ptr<Slot>, kSlots> slots_;
    std::uint64_t clock_ = 0;
};

}  // namespace eod::core
