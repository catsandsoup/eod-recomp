#include "core/track_world.h"
#include "trace.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace eod::core {

using namespace eod::assets;

// ------------------------------------------------------------------ transforms
// Built with -ffp-contract=off (src/core/CMakeLists.txt) so results match across compilers/CPUs.
Mat4 compose_transform(Vec3 pos, Vec3 hpr, Vec3 scale) {
    constexpr double kDeg = 3.14159265358979323846 / 180.0;
    const double h = hpr.x * kDeg, p = hpr.y * kDeg, r = hpr.z * kDeg;
    const float ch = float(std::cos(h)), sh = float(std::sin(h));
    const float cp = float(std::cos(p)), sp = float(std::sin(p));
    const float cr = float(std::cos(r)), sr = float(std::sin(r));
    const float ry[3][3] = {{ch, 0.f, sh}, {0.f, 1.f, 0.f}, {-sh, 0.f, ch}};
    const float rx[3][3] = {{1.f, 0.f, 0.f}, {0.f, cp, -sp}, {0.f, sp, cp}};
    const float rz[3][3] = {{cr, -sr, 0.f}, {sr, cr, 0.f}, {0.f, 0.f, 1.f}};
    float a[3][3], rot[3][3];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) a[i][j] = ry[i][0] * rx[0][j] + ry[i][1] * rx[1][j] + ry[i][2] * rx[2][j];
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) rot[i][j] = a[i][0] * rz[0][j] + a[i][1] * rz[1][j] + a[i][2] * rz[2][j];
    const float s[3] = {scale.x, scale.y, scale.z};
    Mat4 m{};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j) m.at(i, j) = rot[i][j] * s[j];
    m.at(0, 3) = pos.x;
    m.at(1, 3) = pos.y;
    m.at(2, 3) = pos.z;
    m.at(3, 3) = 1.f;
    return m;
}

Decomposed decompose_matrix_hpr(const Mat4& m) {
    constexpr double kRad = 180.0 / 3.14159265358979323846;
    Decomposed d;
    d.pos = {m.at(0, 3), m.at(1, 3), m.at(2, 3)};
    float s[3];
    for (int c = 0; c < 3; ++c) {
        const float n = std::sqrt(m.at(0, c) * m.at(0, c) + m.at(1, c) * m.at(1, c) + m.at(2, c) * m.at(2, c));
        s[c] = n != 0.f ? n : 1.f;
    }
    float r[3][3];
    for (int i = 0; i < 3; ++i)
        for (int c = 0; c < 3; ++c) r[i][c] = m.at(i, c) / s[c];
    for (float& v : s)
        if (std::fabs(double(v) - 1.0) < 1e-4) v = 1.f;
    // Ry(h) Rx(p) Rz(r): r[1][2] = -sin(p)
    const double sp = std::clamp(double(-r[1][2]), -1.0, 1.0);
    const double pitch = std::asin(sp);
    double heading, roll;
    if (std::fabs(std::cos(pitch)) > 1e-5) {
        heading = std::atan2(double(r[0][2]), double(r[2][2]));
        roll = std::atan2(double(r[1][0]), double(r[1][1]));
    } else {
        heading = std::atan2(double(-r[2][0]), double(r[0][0]));
        roll = 0.0;
    }
    d.rot_hpr = {float(heading * kRad), float(pitch * kRad), float(roll * kRad)};
    d.scale = {s[0], s[1], s[2]};
    return d;
}

Aabb transform_aabb(const Aabb& local, const Mat4& m) {
    Aabb out{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
    for (int k = 0; k < 8; ++k) {
        const float c[3] = {(k & 1) ? local.max[0] : local.min[0], (k & 2) ? local.max[1] : local.min[1],
                            (k & 4) ? local.max[2] : local.min[2]};
        for (int i = 0; i < 3; ++i) {
            const float w = c[0] * m.at(i, 0) + c[1] * m.at(i, 1) + c[2] * m.at(i, 2) + m.at(i, 3);
            out.min[i] = std::min(out.min[i], w);
            out.max[i] = std::max(out.max[i], w);
        }
    }
    return out;
}

// ------------------------------------------------------------------ CookedFile
namespace {
// Expected element stride per section id; 0 = special-cased.
constexpr std::uint32_t expected_stride(Section s) {
    switch (s) {
        case Section::Strings: return 1;
        case Section::Vertices: return sizeof(Vertex);
        case Section::Indices: return 4;
        case Section::MeshParts: return sizeof(MeshPart);
        case Section::Models: return sizeof(Model);
        case Section::Materials: return sizeof(Material);
        case Section::Textures: return sizeof(TextureDesc);
        case Section::TexelData: return 1;
        case Section::ObjWorldMatrices: return 64;
        case Section::ObjPositions:
        case Section::ObjRotHpr:
        case Section::ObjScales: return 12;
        case Section::ObjWorldAabbs: return sizeof(Aabb);
        case Section::ObjModelIds:
        case Section::ObjVisibilityMasks:
        case Section::ObjGroupIds: return 4;
        case Section::ObjCold: return sizeof(ObjectCold);
        case Section::CompoundGroups: return sizeof(CompoundGroup);
        case Section::GroupMembers: return 4;
        case Section::EventTemplates: return sizeof(EventTemplate);
        case Section::CollisionTris: return sizeof(CollisionTri);
        case Section::Barriers: return sizeof(Barrier);
        case Section::BpptPlanes: return sizeof(BpptPlane);
        case Section::SpatialGrid: return 0;  // GridHeader + uint32 cell_start: byte (1) or word (4) stride
        case Section::GridItems: return sizeof(GridItem);
        case Section::BvhNodes: return sizeof(BvhNode);
        case Section::BvhTriIndices: return 4;
        case Section::RouteLines: return sizeof(RouteLine);
        case Section::RouteNodes: return sizeof(RouteNode);
        case Section::RouteLinks: return 4;
        case Section::Markers: return sizeof(Marker);
        case Section::CarParams: return 1;
    }
    return 0xFFFFFFFFu;
}

bool fail(std::string& err, const char* fmt, unsigned long long a = 0, unsigned long long b = 0) {
    char buf[256];
    std::snprintf(buf, sizeof buf, fmt, a, b);
    err = buf;
    return false;
}
}  // namespace

bool CookedFile::validate(std::span<const std::byte> bytes, FileKind kind, std::string& err) {
    if (bytes.size() < sizeof(FileHeader)) return fail(err, "file too small (%llu bytes)", bytes.size());
    FileHeader h;
    std::memcpy(&h, bytes.data(), sizeof h);
    if (std::memcmp(h.magic, kFileMagic, sizeof kFileMagic) != 0) return fail(err, "bad magic");
    if (h.schema_version != kAssetSchemaVersion)
        return fail(err, "schema version %llu, expected %llu", h.schema_version, kAssetSchemaVersion);
    if (h.kind != kind) return fail(err, "file kind 0x%llx, expected 0x%llx", std::uint32_t(h.kind), std::uint32_t(kind));
    if (h.file_bytes != bytes.size()) return fail(err, "truncated: header says %llu bytes, file has %llu", h.file_bytes, bytes.size());
    if (h.section_count > 64) return fail(err, "section_count %llu > 64", h.section_count);
    const std::uint64_t table_end = sizeof(FileHeader) + std::uint64_t(h.section_count) * sizeof(SectionEntry);
    if (h.header_bytes < table_end || h.header_bytes > bytes.size() || h.header_bytes % kSectionAlign != 0)
        return fail(err, "bad header_bytes %llu (table ends at %llu)", h.header_bytes, table_end);

    std::array<SectionEntry, 64> sorted{};
    bool seen[kSectionSlots] = {};
    for (std::uint32_t i = 0; i < h.section_count; ++i) {
        SectionEntry e;
        std::memcpy(&e, bytes.data() + sizeof(FileHeader) + i * sizeof(SectionEntry), sizeof e);
        const std::uint32_t id = std::uint32_t(e.id);
        if (id == 0 || id >= kSectionSlots) return fail(err, "section %llu: unknown id %llu", i, id);
        if (seen[id]) return fail(err, "duplicate section id %llu", id);
        seen[id] = true;
        const std::uint32_t want = expected_stride(e.id);
        if (want == 0 ? (e.stride != 1 && e.stride != 4) : e.stride != want)
            return fail(err, "section id %llu: stride %llu mismatch", id, e.stride);
        if (e.offset % kSectionAlign != 0) return fail(err, "section id %llu: offset %llu not 128-aligned", id, e.offset);
        if (e.offset < h.header_bytes) return fail(err, "section id %llu: offset %llu inside header", id, e.offset);
        if (e.count > (UINT64_MAX / e.stride)) return fail(err, "section id %llu: count overflow", id);
        const std::uint64_t len = e.count * e.stride;
        if (e.offset > bytes.size() || len > bytes.size() - e.offset)
            return fail(err, "section id %llu: payload [%llu..) past end of file", id, e.offset);
        sorted[i] = e;
    }
    std::sort(sorted.begin(), sorted.begin() + h.section_count,
              [](const SectionEntry& a, const SectionEntry& b) { return a.offset < b.offset; });
    for (std::uint32_t i = 1; i < h.section_count; ++i)
        if (sorted[i - 1].offset + sorted[i - 1].count * sorted[i - 1].stride > sorted[i].offset)
            return fail(err, "sections %llu and %llu overlap", std::uint32_t(sorted[i - 1].id), std::uint32_t(sorted[i].id));
    for (std::uint32_t i = 0; i < h.section_count; ++i) {
        const SectionEntry& e = sorted[i];
        if (e.id == Section::Strings && e.count > 0) {
            const char* s = reinterpret_cast<const char*>(bytes.data() + e.offset);
            if (s[0] != 0 || s[e.count - 1] != 0) return fail(err, "strings table not NUL-delimited");
        }
        if (e.id == Section::SpatialGrid) {
            const std::uint64_t len = e.count * e.stride;
            if (len < sizeof(GridHeader)) return fail(err, "spatial grid section too small");
            GridHeader g;
            std::memcpy(&g, bytes.data() + e.offset, sizeof g);
            const std::uint64_t cells = std::uint64_t(g.cells_x) * g.cells_z;
            if (!(g.cell_size > 0.f) || len < sizeof(GridHeader) + (cells + 1) * 4)
                return fail(err, "spatial grid: %llu cells do not fit %llu bytes", cells, len);
        }
    }
    return true;
}

bool CookedFile::open(const char* path, FileKind kind, std::string& err) {
    close();
    if (!map_.open(path, &err)) return false;
    if (!validate(map_.bytes(), kind, err)) {
        err = std::string(path) + ": " + err;
        map_.close();
        return false;
    }
    bytes_ = map_.bytes();
    const FileHeader& h = header();
    for (std::uint32_t i = 0; i < h.section_count; ++i) {
        const auto* e = reinterpret_cast<const SectionEntry*>(bytes_.data() + sizeof(FileHeader)) + i;
        table_[std::size_t(e->id)] = e;
    }
    strings_ = get<char>(Section::Strings);
    return true;
}

void CookedFile::close() {
    map_.close();
    bytes_ = {};
    table_.fill(nullptr);
    strings_ = {};
}

std::span<const std::byte> CookedFile::raw(Section s) const {
    const SectionEntry* e = entry(s);
    if (!e) return {};
    return bytes_.subspan(std::size_t(e->offset), std::size_t(e->count * e->stride));
}

std::string_view CookedFile::str(std::uint32_t offset) const {
    if (offset >= strings_.size()) return {};
    return std::string_view(strings_.data() + offset);
}

void CookedFile::prefetch(Section s) const {
    if (const SectionEntry* e = entry(s)) map_.prefetch(std::size_t(e->offset), std::size_t(e->count * e->stride));
}

// ------------------------------------------------------------------ TrackWorld
namespace {
template <class T>
std::span<T> copy_section(Arena& a, const CookedFile& f, Section s) {
    auto src = f.get<T>(s);
    return a.copy<T>(src);
}

XzRect tri_rect(const CollisionTri& t) {
    XzRect r{t.v[0][0], t.v[0][2], t.v[0][0], t.v[0][2]};
    for (int k = 1; k < 3; ++k) {
        r.x0 = std::min(r.x0, t.v[k][0]);
        r.x1 = std::max(r.x1, t.v[k][0]);
        r.z0 = std::min(r.z0, t.v[k][2]);
        r.z1 = std::max(r.z1, t.v[k][2]);
    }
    return r;
}

// Object grid footprint: XZ AABB united with the pivot (twin queries match on either).
XzRect object_footprint(const Aabb& b, const Vec3& p) {
    return {std::min(b.min[0], p.x), std::min(b.min[2], p.z), std::max(b.max[0], p.x), std::max(b.max[2], p.z)};
}
}  // namespace

std::string_view TrackWorld::name() const {
    const FileHeader& h = file_.header();
    return std::string_view(h.name, strnlen(h.name, sizeof h.name));
}

std::string_view TrackWorld::model_category(std::uint32_t model) const {
    return model < models.size() ? str(models[model].category) : std::string_view{};
}

std::string_view TrackWorld::model_primary_texture(std::uint32_t model) const {
    if (model >= models.size() || models[model].part_count == 0) return {};
    const MeshPart& p = mesh_parts[models[model].first_part];
    return p.material < materials.size() ? str(materials[p.material].name) : std::string_view{};
}

bool TrackWorld::load(const char* path, TrackArena& arena, std::string& err) {
    EOD_ZONE("eod::core::TrackWorld::load");
    unload();
    if (!file_.open(path, FileKind::Track, err)) return false;
    arena_ = &arena;
    const CookedFile& f = file_;
    auto bad = [&](const char* what, unsigned long long a = 0, unsigned long long b = 0) {
        char buf[200];
        std::snprintf(buf, sizeof buf, what, a, b);
        err = std::string(path) + ": " + buf;
        file_.close();
        return false;
    };

    // Required hot + cold object sections, all the same length.
    const Section obj_sections[] = {Section::ObjWorldMatrices, Section::ObjPositions,       Section::ObjRotHpr,
                                    Section::ObjScales,        Section::ObjWorldAabbs,      Section::ObjModelIds,
                                    Section::ObjVisibilityMasks, Section::ObjGroupIds,      Section::ObjCold};
    const std::uint64_t n = f.has(Section::ObjModelIds) ? f.entry(Section::ObjModelIds)->count : 0;
    for (Section s : obj_sections) {
        if (!f.has(s)) return bad("missing object section id %llu", std::uint32_t(s));
        if (f.entry(s)->count != n) return bad("object section id %llu has %llu rows", std::uint32_t(s), f.entry(s)->count);
    }

    models = f.get<Model>(Section::Models);
    mesh_parts = f.get<MeshPart>(Section::MeshParts);
    materials = f.get<Material>(Section::Materials);
    textures = f.get<TextureDesc>(Section::Textures);
    compound_groups = f.get<CompoundGroup>(Section::CompoundGroups);
    group_members = f.get<std::uint32_t>(Section::GroupMembers);
    event_templates = f.get<EventTemplate>(Section::EventTemplates);
    collision_tris = f.get<CollisionTri>(Section::CollisionTris);
    barriers = f.get<Barrier>(Section::Barriers);
    cold = f.get<ObjectCold>(Section::ObjCold);
    initial_positions = f.get<Vec3>(Section::ObjPositions);
    const std::size_t nstr = f.raw(Section::Strings).size();
    const std::size_t nidx = f.get<std::uint32_t>(Section::Indices).size();
    const std::size_t nvtx = f.get<Vertex>(Section::Vertices).size();

    // Cross-references (O(N), once per load).
    for (std::size_t i = 0; i < models.size(); ++i) {
        const Model& m = models[i];
        if (m.name >= nstr || m.category >= nstr) return bad("model %llu: string offset out of range", i);
        if (std::uint64_t(m.first_part) + m.part_count > mesh_parts.size() || m.first_blend_part < m.first_part ||
            m.first_blend_part > m.first_part + m.part_count)
            return bad("model %llu: mesh part range out of bounds", i);
    }
    for (std::size_t i = 0; i < mesh_parts.size(); ++i) {
        const MeshPart& p = mesh_parts[i];
        if (std::uint64_t(p.first_index) + p.index_count > nidx || std::uint64_t(p.base_vertex) + p.vertex_count > nvtx ||
            p.material >= materials.size())
            return bad("mesh part %llu: range out of bounds", i);
    }
    for (std::size_t i = 0; i < materials.size(); ++i)
        if ((materials[i].texture != kInvalid && materials[i].texture >= textures.size()) || materials[i].name >= nstr)
            return bad("material %llu: bad texture/name reference", i);
    const std::size_t ntexel = f.raw(Section::TexelData).size();
    for (std::size_t i = 0; i < textures.size(); ++i)
        if (textures[i].texel_offset > ntexel || textures[i].texel_bytes > ntexel - textures[i].texel_offset)
            return bad("texture %llu: texel range out of bounds", i);
    for (std::size_t i = 0; i < compound_groups.size(); ++i)
        if (std::uint64_t(compound_groups[i].first_member) + compound_groups[i].member_count > group_members.size())
            return bad("compound group %llu: member range out of bounds", i);
    for (std::uint32_t m : group_members)
        if (m >= n) return bad("group member %llu out of range", m);
    for (std::size_t i = 0; i < cold.size(); ++i) {
        const ObjectCold& c = cold[i];
        if (c.name >= nstr || c.obj_id >= nstr || c.section_mlist >= nstr || c.event_section >= nstr)
            return bad("object %llu: string offset out of range", i);
    }

    // Hot SoA into the track arena.
    world_matrices = copy_section<Mat4>(arena, f, Section::ObjWorldMatrices);
    positions = copy_section<Vec3>(arena, f, Section::ObjPositions);
    rot_hpr = copy_section<Vec3>(arena, f, Section::ObjRotHpr);
    scales = copy_section<Vec3>(arena, f, Section::ObjScales);
    world_aabbs = copy_section<Aabb>(arena, f, Section::ObjWorldAabbs);
    model_ids = copy_section<std::uint32_t>(arena, f, Section::ObjModelIds);
    visibility_event_masks = copy_section<std::uint32_t>(arena, f, Section::ObjVisibilityMasks);
    group_ids = copy_section<std::uint32_t>(arena, f, Section::ObjGroupIds);
    edit_flags = arena.alloc_zeroed<std::uint8_t>(n);
    if (n && (edit_flags.empty() || group_ids.empty())) return bad("track arena exhausted copying %llu objects", n);
    for (std::size_t i = 0; i < n; ++i) {
        if (model_ids[i] >= models.size() && model_ids[i] != kInvalid) return bad("object %llu: model id out of range", i);
        if (group_ids[i] != kInvalid && group_ids[i] >= compound_groups.size()) return bad("object %llu: group id out of range", i);
    }

    // Static grid: cooked when present, else built from tris + barriers.
    const auto cooked_items = f.get<GridItem>(Section::GridItems);
    for (const GridItem& it : cooked_items) {
        const std::size_t lim = it.kind == GridItemKind::Object ? n
                              : it.kind == GridItemKind::CollisionTri ? collision_tris.size()
                              : it.kind == GridItemKind::Barrier ? barriers.size() : 0;
        if (it.index >= lim) return bad("grid item %llu out of range (kind %llu)", it.index, std::uint32_t(it.kind));
    }
    float cell = 16.f;
    if (f.has(Section::SpatialGrid) && view_cooked_grid(static_grid_, f.raw(Section::SpatialGrid), cooked_items)) {
        cell = static_grid_.cell_size;
    } else {
        const std::size_t ns = collision_tris.size() + barriers.size();
        auto rects = arena.alloc<XzRect>(ns);
        auto payload = arena.alloc<GridItem>(ns);
        std::size_t k = 0;
        for (std::uint32_t i = 0; i < collision_tris.size(); ++i, ++k) {
            rects[k] = tri_rect(collision_tris[i]);
            payload[k] = {GridItemKind::CollisionTri, i};
        }
        for (std::uint32_t i = 0; i < barriers.size(); ++i, ++k) {
            const Barrier& b = barriers[i];
            rects[k] = {std::min(b.a[0], b.b[0]), std::min(b.a[2], b.b[2]), std::max(b.a[0], b.b[0]), std::max(b.a[2], b.b[2])};
            payload[k] = {GridItemKind::Barrier, i};
        }
        if (ns && !build_xz_grid(static_grid_, rects, payload, cell, arena)) return bad("track arena exhausted building grid");
    }
    object_grid_.cell_size = cell;
    obj_rects_ = arena.alloc<XzRect>(n);
    obj_payload_ = arena.alloc<GridItem>(n);
    if (n && obj_payload_.empty()) return bad("track arena exhausted (object grid scratch)");

    // BVH: cooked when present (validated), else built.
    bvh_nodes = f.get<BvhNode>(Section::BvhNodes);
    bvh_tri_indices = f.get<std::uint32_t>(Section::BvhTriIndices);
    if (!bvh_nodes.empty()) {
        for (std::size_t i = 0; i < bvh_nodes.size(); ++i) {
            const BvhNode& b = bvh_nodes[i];
            const bool ok = b.count == 0 ? (std::uint64_t(b.left_or_first) + 1 < bvh_nodes.size() && b.left_or_first > i)
                                         : std::uint64_t(b.left_or_first) + b.count <= bvh_tri_indices.size();
            if (!ok) return bad("bvh node %llu out of range", i);
        }
        for (std::uint32_t t : bvh_tri_indices)
            if (t >= collision_tris.size()) return bad("bvh tri index %llu out of range", t);
    } else if (!collision_tris.empty() && !build_bvh(arena)) {
        return bad("track arena exhausted building bvh");
    }

    object_grid_dirty_.store(true, std::memory_order_release);
    (void)object_grid();  // build now so the first frame query is cheap
    return true;
}

void TrackWorld::unload() {
    file_.close();
    world_matrices = {};
    positions = rot_hpr = scales = {};
    world_aabbs = {};
    model_ids = visibility_event_masks = group_ids = {};
    edit_flags = {};
    cold = {};
    initial_positions = {};
    models = {};
    mesh_parts = {};
    materials = {};
    textures = {};
    compound_groups = {};
    group_members = {};
    event_templates = {};
    collision_tris = {};
    barriers = {};
    bvh_nodes = {};
    bvh_tri_indices = {};
    static_grid_ = {};
    object_grid_ = {};
    obj_rects_ = {};
    obj_payload_ = {};
    object_grid_dirty_.store(true);
    arena_ = nullptr;
}

bool TrackWorld::build_bvh(TrackArena& arena) {
    EOD_ZONE("eod::core::TrackWorld::build_bvh");
    const std::uint32_t nt = std::uint32_t(collision_tris.size());
    auto idx = arena.alloc<std::uint32_t>(nt);
    auto cent = arena.alloc<Vec3>(nt);
    auto nodes = arena.alloc<BvhNode>(std::size_t(nt) * 2);
    if (idx.empty() || cent.empty() || nodes.empty()) return false;
    for (std::uint32_t i = 0; i < nt; ++i) {
        idx[i] = i;
        const CollisionTri& t = collision_tris[i];
        cent[i] = {(t.v[0][0] + t.v[1][0] + t.v[2][0]) / 3.f, (t.v[0][1] + t.v[1][1] + t.v[2][1]) / 3.f,
                   (t.v[0][2] + t.v[1][2] + t.v[2][2]) / 3.f};
    }
    struct Task {
        std::uint32_t node, first, count;
    };
    Task stack[64];
    int sp = 0;
    std::uint32_t used = 1;
    stack[sp++] = {0, 0, nt};
    constexpr std::uint32_t kLeaf = 4;
    while (sp) {
        const Task t = stack[--sp];
        BvhNode& nd = nodes[t.node];
        Aabb b{{FLT_MAX, FLT_MAX, FLT_MAX}, {-FLT_MAX, -FLT_MAX, -FLT_MAX}};
        Aabb cb = b;
        for (std::uint32_t i = t.first; i < t.first + t.count; ++i) {
            const CollisionTri& tri = collision_tris[idx[i]];
            for (int v = 0; v < 3; ++v)
                for (int a = 0; a < 3; ++a) {
                    b.min[a] = std::min(b.min[a], tri.v[v][a]);
                    b.max[a] = std::max(b.max[a], tri.v[v][a]);
                }
            const float c[3] = {cent[idx[i]].x, cent[idx[i]].y, cent[idx[i]].z};
            for (int a = 0; a < 3; ++a) {
                cb.min[a] = std::min(cb.min[a], c[a]);
                cb.max[a] = std::max(cb.max[a], c[a]);
            }
        }
        nd.bounds = b;
        int axis = 0;
        for (int a = 1; a < 3; ++a)
            if (cb.max[a] - cb.min[a] > cb.max[axis] - cb.min[axis]) axis = a;
        if (t.count <= kLeaf || cb.max[axis] - cb.min[axis] <= 0.f || sp + 2 > 64) {
            nd.left_or_first = t.first;
            nd.count = t.count;
            continue;
        }
        const std::uint32_t half = t.count / 2;
        auto key = [&](std::uint32_t i) { return axis == 0 ? cent[i].x : axis == 1 ? cent[i].y : cent[i].z; };
        std::nth_element(idx.begin() + t.first, idx.begin() + t.first + half, idx.begin() + t.first + t.count,
                         [&](std::uint32_t a, std::uint32_t c) { return key(a) < key(c); });
        nd.left_or_first = used;
        nd.count = 0;
        stack[sp++] = {used, t.first, half};
        stack[sp++] = {used + 1, t.first + half, t.count - half};
        used += 2;
    }
    bvh_nodes = nodes.first(used);
    bvh_tri_indices = idx;
    return true;
}

const XzGrid& TrackWorld::object_grid() const {
    if (!object_grid_dirty_.load(std::memory_order_acquire)) return object_grid_;
    std::lock_guard lk(object_grid_mu_);
    if (!object_grid_dirty_.load(std::memory_order_relaxed)) return object_grid_;
    EOD_ZONE("eod::core::TrackWorld::object_grid_rebuild");
    // Footprint = XZ AABB united with the pivot position (twin queries match on either).
    std::uint32_t k = 0;
    for (std::uint32_t i = 0; i < std::uint32_t(model_ids.size()); ++i) {
        if (edit_flags[i] & EDIT_DELETED) continue;
        const Aabb& b = world_aabbs[i];
        const Vec3& p = positions[i];
        obj_rects_[k] = object_footprint(b, p);
        obj_payload_[k] = {GridItemKind::Object, i};
        ++k;
    }
    // Reuses the grid's storage; grows (doubling) only if an edit spreads objects over more cells.
    if (!build_xz_grid(object_grid_, obj_rects_.first(k), obj_payload_.first(k), object_grid_.cell_size, *arena_))
        log_error("track '%.*s': object grid rebuild failed (track arena full)", int(name().size()), name().data());
    object_grid_dirty_.store(false, std::memory_order_release);
    return object_grid_;
}

void TrackWorld::mark_spatial_dirty() {
    object_grid_dirty_.store(true, std::memory_order_release);
    edit_epoch_.fetch_add(1, std::memory_order_acq_rel);
}

void TrackWorld::set_transform(std::uint32_t obj, Vec3 pos, Vec3 hpr, Vec3 scale) {
    // A live grid stays valid when the clamped cell range of the footprint is unchanged (the
    // grid invariant is "item listed in the clamped cells of its footprint"; queries test live AABBs).
    const bool grid_live = !object_grid_dirty_.load(std::memory_order_acquire) && !(edit_flags[obj] & EDIT_DELETED);
    std::uint32_t old_r[4] = {};
    if (grid_live) {
        const XzRect r = object_footprint(world_aabbs[obj], positions[obj]);
        object_grid_.clamp_range(r.x0, r.z0, r.x1, r.z1, old_r[0], old_r[1], old_r[2], old_r[3]);
    }
    positions[obj] = pos;
    rot_hpr[obj] = hpr;
    scales[obj] = scale;
    world_matrices[obj] = compose_transform(pos, hpr, scale);
    const std::uint32_t mid = model_ids[obj];
    world_aabbs[obj] = mid < models.size() ? transform_aabb(models[mid].local_bounds, world_matrices[obj])
                                           : Aabb{{pos.x, pos.y, pos.z}, {pos.x, pos.y, pos.z}};
    edit_flags[obj] |= EDIT_TRANSFORMED;
    if (grid_live) {
        const XzRect r = object_footprint(world_aabbs[obj], positions[obj]);
        std::uint32_t new_r[4];
        object_grid_.clamp_range(r.x0, r.z0, r.x1, r.z1, new_r[0], new_r[1], new_r[2], new_r[3]);
        if (std::equal(old_r, old_r + 4, new_r)) {
            edit_epoch_.fetch_add(1, std::memory_order_acq_rel);
            return;
        }
    }
    mark_spatial_dirty();
}

void TrackWorld::set_world_matrix(std::uint32_t obj, const Mat4& m) {
    const Decomposed d = decompose_matrix_hpr(m);
    set_transform(obj, d.pos, d.rot_hpr, d.scale);
}

void TrackWorld::set_deleted(std::uint32_t obj, bool deleted) {
    if (obj >= edit_flags.size()) return;
    if (deleted) edit_flags[obj] |= EDIT_DELETED;
    else edit_flags[obj] &= std::uint8_t(~EDIT_DELETED);
    mark_spatial_dirty();
}

void TrackWorld::set_hidden(std::uint32_t obj, bool hidden) {
    if (obj >= edit_flags.size()) return;
    if (hidden) edit_flags[obj] |= EDIT_HIDDEN;
    else edit_flags[obj] &= std::uint8_t(~EDIT_HIDDEN);
    edit_epoch_.fetch_add(1, std::memory_order_acq_rel);
}

void TrackWorld::set_visibility_mask(std::uint32_t obj, std::uint32_t mask) {
    if (obj >= visibility_event_masks.size()) return;
    visibility_event_masks[obj] = mask;
    edit_epoch_.fetch_add(1, std::memory_order_acq_rel);
}

HotSnapshot TrackWorld::snapshot_hot() const {
    EOD_ZONE("eod::core::TrackWorld::snapshot_hot");
    HotSnapshot snap;
    const std::size_t n = model_ids.size();
    if (n == 0) return snap;
    snap.world_matrices.assign(world_matrices.begin(), world_matrices.end());
    snap.positions.assign(positions.begin(), positions.end());
    snap.rot_hpr.assign(rot_hpr.begin(), rot_hpr.end());
    snap.scales.assign(scales.begin(), scales.end());
    snap.world_aabbs.assign(world_aabbs.begin(), world_aabbs.end());
    snap.visibility_event_masks.assign(visibility_event_masks.begin(), visibility_event_masks.end());
    snap.edit_flags.assign(edit_flags.begin(), edit_flags.end());
    return snap;
}

bool TrackWorld::restore_hot(const HotSnapshot& snap) {
    EOD_ZONE("eod::core::TrackWorld::restore_hot");
    const std::size_t n = model_ids.size();
    if (n == 0) return snap.positions.empty();
    if (snap.world_matrices.size() != n || snap.positions.size() != n || snap.rot_hpr.size() != n ||
        snap.scales.size() != n || snap.world_aabbs.size() != n || snap.visibility_event_masks.size() != n ||
        snap.edit_flags.size() != n) {
        return false;
    }
    std::memcpy(world_matrices.data(), snap.world_matrices.data(), n * sizeof(Mat4));
    std::memcpy(positions.data(), snap.positions.data(), n * sizeof(Vec3));
    std::memcpy(rot_hpr.data(), snap.rot_hpr.data(), n * sizeof(Vec3));
    std::memcpy(scales.data(), snap.scales.data(), n * sizeof(Vec3));
    std::memcpy(world_aabbs.data(), snap.world_aabbs.data(), n * sizeof(Aabb));
    std::memcpy(visibility_event_masks.data(), snap.visibility_event_masks.data(), n * sizeof(std::uint32_t));
    std::memcpy(edit_flags.data(), snap.edit_flags.data(), n * sizeof(std::uint8_t));
    mark_spatial_dirty();
    return true;
}

// ------------------------------------------------------------------ TrackCache
TrackCache::TrackCache(std::size_t reserve) {
    for (auto& s : slots_) s = std::make_unique<Slot>(reserve);
}

TrackWorld* TrackCache::find(const char* path) {
    for (auto& s : slots_)
        if (s->world.loaded() && std::strcmp(s->path, path) == 0) {
            s->last_use = ++clock_;
            return &s->world;
        }
    return nullptr;
}

TrackWorld* TrackCache::acquire(const char* path, std::string& err) {
    EOD_ZONE("eod::core::TrackCache::acquire");
    if (TrackWorld* w = find(path)) return w;
    if (std::strlen(path) >= sizeof(Slot::path)) {
        err = "track path too long";
        return nullptr;
    }
    Slot* victim = slots_[0].get();
    for (auto& s : slots_) {
        if (!s->world.loaded()) {
            victim = s.get();
            break;
        }
        if (s->last_use < victim->last_use) victim = s.get();
    }
    victim->world.unload();
    victim->arena.reset();
    victim->path[0] = 0;
    ++victim->generation;
    if (!victim->world.load(path, victim->arena, err)) {
        victim->arena.reset();
        return nullptr;
    }
    std::strncpy(victim->path, path, sizeof victim->path - 1);
    victim->last_use = ++clock_;
    return &victim->world;
}

void TrackCache::evict_all() {
    for (auto& s : slots_) {
        s->world.unload();
        s->arena.reset();
        s->path[0] = 0;
        ++s->generation;
    }
}

std::uint64_t TrackCache::slot_generation(const TrackWorld* w) const {
    for (const auto& s : slots_)
        if (&s->world == w) return s->generation;
    return 0;
}

}  // namespace eod::core
