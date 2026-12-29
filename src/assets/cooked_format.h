// Cooked asset contract shared by eod_cooker (writer) and eod_core (reader).
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "Cooker + native format". Any layout change bumps
// kAssetSchemaVersion; the game then re-cooks into staging and swaps cooked/ atomically.
//
// Files: cooked/manifest.bin, cooked/tracks/<NAME>.eodtrack, cooked/cars/<NAME>.eodcar,
// cooked/shared.eodpak. Every file = FileHeader, SectionEntry[section_count], then section
// payloads. Payload offsets are absolute, kSectionAlign-aligned, and every payload is a flat
// array of `count` elements of `stride` bytes, readable in place from an mmap (zero decode).
// Little-endian only. All strings live in Section::Strings (NUL-terminated, referenced by
// byte offset; 0 = empty string, the table starts with one NUL byte).
#pragma once
#include <cstddef>
#include <cstdint>

namespace eod::assets {

inline constexpr uint32_t kAssetSchemaVersion = 10;  // EOD_ASSET_SCHEMA_VERSION (v7: coplanar surface layers, v8: feet of leaning walls, v9: subtype 33 Facing Test signs, v10: grouped obstacles, and obstacles at their resting height)
inline constexpr uint32_t kSectionAlign = 128;      // arm64 cache-line pair; x86 64 divides it
inline constexpr char kFileMagic[8] = {'E', 'O', 'D', 'C', 'O', 'O', 'K', '\0'};
inline constexpr char kManifestMagic[8] = {'E', 'O', 'D', 'M', 'A', 'N', 'I', '\0'};
inline constexpr uint32_t kInvalid = 0xFFFFFFFFu;

constexpr uint32_t fourcc(char a, char b, char c, char d) {
    return uint32_t(uint8_t(a)) | uint32_t(uint8_t(b)) << 8 | uint32_t(uint8_t(c)) << 16 | uint32_t(uint8_t(d)) << 24;
}

enum class FileKind : uint32_t {
    Track = fourcc('T', 'R', 'C', 'K'),
    Car = fourcc('C', 'A', 'R', ' '),
    SharedPak = fourcc('P', 'A', 'K', ' '),
};

// GPU texture payload format tag (manifest + per-texture). Retail cook writes RGBA8 everywhere
// today; BC7/ASTC are reserved tags for a later compressor pass (bump schema when enabled).
enum class TexFormat : uint32_t { RGBA8 = 1, BC7 = 2, ASTC4x4 = 3 };

struct alignas(kSectionAlign) FileHeader {
    char magic[8];                 // kFileMagic
    uint32_t schema_version;       // kAssetSchemaVersion
    FileKind kind;
    uint32_t section_count;
    uint32_t header_bytes;         // sizeof(FileHeader) + section_count * sizeof(SectionEntry), aligned
    uint64_t file_bytes;           // total file size (truncation check)
    uint8_t source_sha256[32];     // SHA-256 of the retail source file(s) this was cooked from
    char name[32];                 // e.g. "ANOKA" (NUL-padded)
    uint32_t flags;                // reserved, 0
    uint32_t reserved[3];
};
static_assert(sizeof(FileHeader) == 128);

enum class Section : uint32_t {
    Strings = 1,         // char[]
    Vertices,            // Vertex[]           Plume stride (native::scene::Vertex, 28 B)
    Indices,             // uint32_t[]         relative to MeshPart::base_vertex
    MeshParts,           // MeshPart[]         opaque/cutout first, blend last within each model
    Models,              // Model[]
    Materials,           // Material[]
    Textures,            // TextureDesc[]
    TexelData,           // uint8_t[]          mip chains, each level kSectionAlign-aligned
    ObjWorldMatrices,    // float[16][]        hot SoA, column-major, one per object
    ObjPositions,        // float[3][]         hot
    ObjRotHpr,           // float[3][]         hot, degrees (heading, pitch, roll)
    ObjScales,           // float[3][]         hot
    ObjWorldAabbs,       // Aabb[]             hot
    ObjModelIds,         // uint32_t[]         hot, index into Models
    ObjVisibilityMasks,  // uint32_t[]         hot, bit i = visible in EventTemplate i (all-ones = always)
    ObjGroupIds,         // uint32_t[]         hot, index into CompoundGroups or kInvalid
    ObjCold,             // ObjectCold[]       cold
    CompoundGroups,      // CompoundGroup[]    precomputed ramp+cap, fence/LOD twins, building+shadow
    GroupMembers,        // uint32_t[]         object indices, ranges owned by CompoundGroup
    EventTemplates,      // EventTemplate[]
    CollisionTris,       // CollisionTri[]     SCOL ground/wall triangles, world space
    Barriers,            // Barrier[]          SOBL segments
    BpptPlanes,          // BpptPlane[]
    SpatialGrid,         // GridHeader then uint32_t cell_start[cells_x*cells_z+1]
    GridItems,           // GridItem[]         ranges referenced by SpatialGrid cell_start
    BvhNodes,            // BvhNode[]          over CollisionTris, root at 0
    BvhTriIndices,       // uint32_t[]         leaf ranges into CollisionTris
    RouteLines,          // RouteLine[]        ILIN lines (track.ild, side lines, battle lines)
    RouteNodes,          // RouteNode[]
    RouteLinks,          // uint32_t[]         next-node adjacency ranges owned by RouteNode
    Markers,             // Marker[]           spawns, race grid, respawns, practice starts
    CarParams,           // raw DATA/CAR tuning bytes (eodcar only), copied verbatim
};

struct SectionEntry {
    Section id;
    uint32_t stride;   // bytes per element (1 for byte blobs)
    uint64_t offset;   // absolute, multiple of kSectionAlign
    uint64_t count;    // elements
};
static_assert(sizeof(SectionEntry) == 24);

struct Aabb {
    float min[3];
    float max[3];
};
static_assert(sizeof(Aabb) == 24);

// Identical to native::scene::Vertex (runtime/render/native_scene_types.h) byte for byte.
struct Vertex {
    float p[3];
    float uv[2];
    int8_t n[4];   // smooth normal * 127, [3] = 1
    uint8_t c[4];  // vertex colour (0x80 = 1.0)
};
static_assert(sizeof(Vertex) == 28);

enum class AlphaKind : uint8_t { Opaque = 0, Cutout = 1, Blend = 2 };

struct MeshPart {
    uint32_t first_index;   // into Indices
    uint32_t index_count;
    uint32_t base_vertex;   // into Vertices
    uint32_t vertex_count;
    uint32_t material;      // into Materials
    uint32_t reserved;      // tracks: how many coplanar surfaces cover this part (cooker/surface_check.h)
};
static_assert(sizeof(MeshPart) == 24);

struct Model {
    uint32_t name;          // Strings offset
    uint32_t category;      // Strings offset
    uint32_t first_part;    // into MeshParts
    uint32_t part_count;
    uint32_t first_blend_part;  // first_part + n: parts before it are opaque/cutout
    uint32_t tri_count;
    uint32_t subtype;       // GRAF subtype code
    uint32_t source_offset; // retail model offset inside GRAF/MODL (provenance)
    Aabb local_bounds;
    float pivot[3];
    float radius;
    uint64_t geometry_hash;
};
static_assert(sizeof(Model) == 80);

enum MaterialFlags : uint32_t { MAT_WATER = 1u << 0, MAT_ROAD_WEAR = 1u << 1, MAT_DOUBLE_SIDED = 1u << 2 };

struct Material {
    uint32_t texture;       // into Textures or kInvalid
    AlphaKind alpha;
    uint8_t pad[3];
    uint32_t flags;         // MaterialFlags (treatments already baked into texels)
    uint32_t name;          // Strings offset (retail texture name)
};
static_assert(sizeof(Material) == 16);

struct TextureDesc {
    uint32_t name;          // Strings offset
    uint32_t width, height, mip_levels;
    TexFormat format;
    AlphaKind alpha;
    uint8_t average_rgb[3];
    uint64_t texel_offset;  // into TexelData, level 0; level n follows level n-1 aligned
    uint64_t texel_bytes;   // all levels
    uint64_t index_key;     // FNV-1a 64 runtime identity (HOSTTEX)
    uint64_t palette_key;
};
static_assert(sizeof(TextureDesc) == 56);

enum ObjectFlags : uint32_t {
    OBJ_HAS_COLLISION = 1u << 0,
    OBJ_LOD_TWIN = 1u << 1,
    OBJ_EVENT_MEMBER = 1u << 2,
    OBJ_DYNO = 1u << 3,       // has GRAF dyno matrix
};

struct ObjectCold {
    uint32_t name;           // Strings
    uint32_t obj_id;         // Strings (stable editor id)
    uint32_t section_mlist;  // Strings
    uint32_t event_section;  // Strings
    uint32_t record_offset;  // retail GRAF record offset (provenance / mod write-back)
    uint32_t model_offset;   // retail model offset
    uint32_t flags;          // ObjectFlags
    int32_t lod_level;       // -1 none
    int32_t cond_mode;       // -1 none (terrain/dyno mode)
    uint32_t physics_mode;   // 0 Fixed, 1 Normal, 2 Phased
};
static_assert(sizeof(ObjectCold) == 40);

enum class GroupKind : uint32_t { RampCap = 1, LodTwin = 2, FenceTwin = 3, BuildingShadow = 4 };

struct CompoundGroup {
    GroupKind kind;
    uint32_t label;          // Strings
    uint32_t first_member;   // into GroupMembers
    uint32_t member_count;
};
static_assert(sizeof(CompoundGroup) == 16);

struct EventTemplate {
    uint32_t name;           // Strings (e.g. "RACE", "DERBY")
    uint32_t ild_name;       // Strings, route line file for this event or 0
    uint32_t route_line;     // into RouteLines or kInvalid
    uint32_t bit;            // bit index in ObjVisibilityMasks
};
static_assert(sizeof(EventTemplate) == 16);

struct CollisionTri {
    float v[3][3];
    float normal[3];
    uint32_t surface;        // retail surface / material id
};
static_assert(sizeof(CollisionTri) == 52);

struct Barrier {
    float a[3], b[3];        // segment endpoints (ground)
    float height;            // top above ground
    uint32_t record_index;   // retail SOBL record (for mod write-back)
};
static_assert(sizeof(Barrier) == 32);

struct BpptPlane {
    float normal[3];
    float d;
    uint32_t slot;
    uint32_t reserved;
};
static_assert(sizeof(BpptPlane) == 24);

// XZ uniform grid over object AABBs, collision tris and barriers.
struct GridHeader {
    float origin_x, origin_z;  // min corner
    float cell_size;
    uint32_t cells_x, cells_z;
    uint32_t reserved[3];
};
static_assert(sizeof(GridHeader) == 32);

enum class GridItemKind : uint32_t { Object = 0, CollisionTri = 1, Barrier = 2 };
struct GridItem {
    GridItemKind kind;
    uint32_t index;
};
static_assert(sizeof(GridItem) == 8);

struct BvhNode {
    Aabb bounds;
    uint32_t left_or_first;  // interior: left child index (right = left + 1); leaf: first BvhTriIndices
    uint32_t count;          // 0 = interior, else leaf tri count
};
static_assert(sizeof(BvhNode) == 32);

struct RouteLine {
    uint32_t name;           // Strings (e.g. "track.ild")
    uint32_t first_node;     // into RouteNodes
    uint32_t node_count;
    uint32_t flags;          // 1 = side line, 2 = battle line, 4 = closed loop
    float lap_length;
    uint32_t reserved;
};
static_assert(sizeof(RouteLine) == 24);

struct RouteNode {
    float pos[3];
    float tangent[3];
    float segment_length;
    float cumulative_length;
    float width;
    uint32_t lanes;
    uint32_t retail_index;   // node index in the retail ILIN file
    uint32_t first_link;     // into RouteLinks
    uint32_t link_count;
    uint32_t flags;          // 1 = two-way
};
static_assert(sizeof(RouteNode) == 56);

enum class MarkerKind : uint32_t { BattleRespawn = 1, RaceGrid = 2, EventStart = 3, PracticeStart = 4 };
struct Marker {
    MarkerKind kind;
    uint32_t name;           // Strings
    uint32_t event_template; // into EventTemplates or kInvalid
    uint32_t index;          // slot / grid position
    float pos[3];
    float rot_hpr[3];
};
static_assert(sizeof(Marker) == 40);

// cooked/manifest.bin. Fixed size; the saved disc path is UTF-8, NUL-padded.
struct alignas(kSectionAlign) Manifest {
    char magic[8];             // kManifestMagic
    uint32_t asset_schema_version;
    TexFormat texture_format;
    uint8_t disc_sha256[32];   // hash over the sorted retail input files (path + bytes)
    uint64_t cooked_unix_time;
    uint32_t track_count, car_count;
    uint32_t reserved[10];
    char disc_path[1024];
};
static_assert(sizeof(Manifest) % kSectionAlign == 0);

constexpr uint64_t align_up(uint64_t v, uint64_t a = kSectionAlign) { return (v + a - 1) / a * a; }

}  // namespace eod::assets
