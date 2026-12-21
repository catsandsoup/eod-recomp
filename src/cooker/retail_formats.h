// Readers for the retail disc files. The cooker is the only consumer of these on the game
// side; tools/native_kit and the frozen Qt preview reuse them for the asset library.
//   archive.cpp  - track/car/resource archive ("0TSR" tag, v6) + its CRC
//   geometry.cpp - scene graph ("GRAF" member), mesh parts ("4SPS"), model files ("MODL")
//   textures.cpp - indexed (4/8-bit palette) and direct-colour textures (".tex" members)
//   formats.cpp  - collision ("SCOL"/"SOBL"/"BPPT"), route lines ("ILIN"), key/value tables ("VALT")
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eod::cooker {

// ------------------------------------------------------------------ archive
// MSB-first CRC32 (poly 0x04C11DB7) the archive directory stores per member.
uint32_t archive_crc32(const uint8_t *data, size_t len);

struct ArchiveEntry {
    std::string name;
    std::string fourcc;
    uint32_t version = 0;
    uint32_t size = 0;
    uint32_t rel_offset = 0;  // relative to dir_offset
    uint32_t abs_offset = 0;  // dir_offset + rel_offset
    uint32_t crc = 0;
};

class Archive {
public:
    bool open(const std::filesystem::path &path, std::string &error, bool verify_crc = false);

    uint32_t version() const { return version_; }
    const std::vector<ArchiveEntry> &entries() const { return entries_; }
    const std::vector<uint8_t> &bytes() const { return bytes_; }

    const ArchiveEntry *find(const std::string &name) const;  // case-insensitive
    bool read_member(const std::string &name, std::vector<uint8_t> &out) const;
    const uint8_t *member_ptr(const ArchiveEntry &entry) const;

private:
    uint32_t version_ = 0;
    uint32_t dir_offset_ = 0;
    std::vector<uint8_t> bytes_;
    std::vector<ArchiveEntry> entries_;
};

// ----------------------------------------------------------------- geometry
struct MeshVertex {
    float pos[3];
    float normal[3];
    float uv[2];
    uint8_t color[4] = {0x80, 0x80, 0x80, 0x80};
    bool has_color = false;
};

// Parallel runtime dent binding, retained from the exact VIF 0x2E0 input.
struct DentBinding {
    uint16_t bone[2] = {};
    float weight[2] = {};
    bool valid = false;
};

struct DecodedPart {
    std::string texture;
    uint32_t group = 0;
    std::vector<MeshVertex> vertices;
    std::vector<DentBinding> dent_bindings; // same indexing as vertices, not part of the geometry hash
    std::vector<uint32_t> indices;
    std::vector<uint32_t> batch_starts;  // first vertex of each strip batch
    std::vector<uint32_t> strip_indices;  // every strip triangle before degenerate culling
    bool keep_strip_triangles = false;    // set by decode_scene_model when requested
    uint64_t geometry_hash = 0;
};

struct DecodedMarker {
    std::string name;
    std::array<float, 9> rot{};
    std::array<float, 3> pos{};
};

struct DecodedModel {
    uint32_t model_offset = 0;
    uint32_t subtype = 0;
    std::string subtype_name;
    std::array<float, 3> bbox_min{0.f, 0.f, 0.f};  // from decoded vertices
    std::array<float, 3> bbox_max{0.f, 0.f, 0.f};
    std::array<float, 3> center{0.f, 0.f, 0.f};
    float radius = 0.0f;
    std::array<float, 3> header_center{0.f, 0.f, 0.f};  // authored pivot from the model header
    std::array<float, 3> header_bbox_min{0.f, 0.f, 0.f};
    std::array<float, 3> header_bbox_max{0.f, 0.f, 0.f};
    uint64_t geometry_hash = 0;
    uint32_t tri_count = 0;
    std::vector<DecodedPart> parts;
    std::vector<DecodedMarker> markers;
};

struct SceneLeaf {
    uint32_t node_offset = 0;
    uint32_t record_offset = 0;
    uint32_t model_offset = 0;
    uint32_t kind = 0;            // 0 simple model, 1 display object (subtype valid)
    uint32_t subtype = 0;
    std::string subtype_name;
    int32_t lod_level = -1;       // innermost multi-child LOD index (-1 if none)
    int32_t cond_mode = -1;       // optional terrain / dyno mode if present
    bool lod_primary = true;      // every multi-child LOD step on the path picks child 0
    uint32_t last_sphere_node = 0;  // innermost bounding-sphere node on the path (0 = none)
    int32_t dyno_mode = -1;       // subtype Dyno: -1 = never spawned
    bool has_dyno_matrix = false;
    std::array<float, 12> dyno_matrix{};  // rows r0,r1,r2 basis + position
};

struct DecodedScene {
    std::vector<SceneLeaf> leaves;
    std::vector<DecodedModel> unique_models;
    std::vector<std::string> mlist_textures;
};

// Decode one mesh part at `part_offset` within `data[0..size)`.
bool decode_mesh_part(const uint8_t *data, size_t size, uint32_t part_offset, DecodedPart &out);

// Decode a standalone model file (".mod" member of a track/car archive).
bool decode_model_file(const uint8_t *data, size_t size, DecodedModel &out, std::string &error);

// Decode a model embedded in a scene graph blob at `model_offset`.
// keep_strip_triangles: also fill DecodedPart::strip_indices (camera-facing sprites are rebuilt
// from them after their collapsed corners are spread out).
bool decode_scene_model(const uint8_t *data, size_t size, uint32_t model_offset,
                        uint32_t subtype, const std::string &subtype_name,
                        DecodedModel &out, std::string &error, bool keep_strip_triangles = false);

// Walk a scene graph blob (`track.grf`) and decode all reachable models once each.
bool parse_scene_graph(const uint8_t *data, size_t size, DecodedScene &out, std::string &error,
                       bool include_lod_siblings = true);

// Translate all vertices so bbox base sits at (0, 0, 0) (used for placeable library props).
void recenter_model_to_base_origin(DecodedModel &model);

const char *scene_subtype_name(uint32_t subtype);

// ----------------------------------------------------------------- textures
struct DecodedTexture {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t levels = 0;
    uint32_t format = 0;
    uint32_t bits_per_pixel = 0;
    std::string alpha_kind = "opaque";  // "opaque" | "cutout" | "blend"
    std::array<uint8_t, 3> average_rgb{176, 181, 184};
    std::vector<uint8_t> rgba;     // width * height * 4
    std::vector<uint8_t> indices;  // indexed formats: mip-zero palette index per pixel, row-major
};

// Decode a ".tex" blob (4/8-bit indexed, RGB555, RGBA32; direct RGBA32 up to 8192x8192).
// expand_half_alpha: indexed textures whose alpha never exceeds 0x80 get alpha*2 (0x80 = opaque).
bool decode_texture(const uint8_t *data, size_t size, DecodedTexture &out, std::string &error,
                    bool expand_half_alpha = true);

// Box-filter downsample of an RGBA8 image.
std::vector<uint8_t> downsample_rgba_box(const uint8_t *rgba, uint32_t src_w, uint32_t src_h,
                                         uint32_t dst_w, uint32_t dst_h);

// ------------------------------------------------- collision / routes / tables
struct GroundTri {
    float v[3][3];
    float plane[4];       // a x + b y + c z + d = 0
    float edges[3][3];    // (nx, nz, d) per edge, nx/nz already scaled to unit-ish
    uint16_t flags = 0;   // optional-terrain mode mask (0 = always)
    int16_t surface = 0;
};

struct GroundMesh {  // "SCOL" member (track.bsc)
    std::vector<GroundTri> tris;
    // Highest triangle at (x, z) not more than 0.5 above `below` (if given); nearest edge fallback.
    float ground_height(float x, float z, const float *below = nullptr) const;
    void build_lookup(float cell = 32.0f);
private:
    float cell_ = 32.0f;
    int32_t gx0_ = 0, gz0_ = 0, nx_ = 0, nz_ = 0;
    std::vector<uint32_t> cell_start_, cell_items_;
};
bool parse_ground_mesh(const uint8_t *data, size_t size, GroundMesh &out, std::string &error);

struct SolidRecord {  // "SOBL" member (track.sol)
    enum Kind : uint8_t { Box, Tube, Other } kind = Other;
    float rows[3][3]{};
    float centre[3]{};
    float half_extents[3]{};  // box
    float radius = 0, half_length = 0;  // tube
    uint32_t surface_type = 0;
    float bottom_y = 0, top_y = 0;  // vertical span
};
bool parse_solids(const uint8_t *data, size_t size, std::vector<SolidRecord> &out, std::string &error);

struct TerrainBspPlane { float plane[4]; uint32_t slot; };  // "BPPT" member (track.bpp)
// Returns per-slot plane lists; slot = 1-based optional-terrain mode (1..16).
std::vector<TerrainBspPlane> parse_terrain_bsp_planes(const uint8_t *data, size_t size);

struct RouteNodeRaw {
    float x = 0, z = 0, dir_x = 0, dir_z = 0, segment_length = 0, cumulative = 0;
    int32_t next = -1;  // node index or -1
};
struct RouteLineRaw {  // "ILIN" member (*.ild)
    std::vector<RouteNodeRaw> nodes;
    uint32_t primary = 0;   // nodes [0, primary) are the main line; the rest are side lines
    float lap_length = 0;
    std::vector<uint32_t> main_order;  // main line node order from node 0
    bool closed = false;
};
bool parse_route_line(const uint8_t *data, size_t size, RouteLineRaw &out, std::string &error);

struct KeyValueSection {  // "VALT" member (*.val, *.va0)
    std::string name, parent;
    std::vector<std::pair<std::string, std::string>> pairs;
    const std::string *find(std::string_view key) const;
};
bool parse_key_value_table(const uint8_t *data, size_t size, std::vector<KeyValueSection> &out,
                           std::string &error);

// Placement frames inside event tables: 64 symbols -> 12 little-endian floats (big-endian bit order).
bool decode_frame64(std::string_view text, std::array<float, 12> &out);

}  // namespace eod::cooker
