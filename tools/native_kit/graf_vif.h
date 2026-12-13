#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <vector>

namespace nk {

struct VifVertex {
    float pos[3];
    float normal[3];
    float uv[2];
};

struct DecodedPart {
    std::string texture;
    uint32_t group = 0;
    std::vector<VifVertex> vertices;
    std::vector<uint32_t> indices;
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
    std::array<float, 3> bbox_min{0.f, 0.f, 0.f};
    std::array<float, 3> bbox_max{0.f, 0.f, 0.f};
    std::array<float, 3> center{0.f, 0.f, 0.f};
    float radius = 0.0f;
    uint64_t geometry_hash = 0;
    uint32_t tri_count = 0;
    std::vector<DecodedPart> parts;
    std::vector<DecodedMarker> markers;
};

struct GrafLeafRef {
    uint32_t node_offset = 0;
    uint32_t record_offset = 0;
    uint32_t model_offset = 0;
    uint32_t kind = 0;
    uint32_t subtype = 0;
    std::string subtype_name;
    int32_t lod_level = -1; // innermost multi-child LOD index (-1 if none)
    int32_t cond_mode = -1; // optional terrain / dyno mode if present
    bool has_dyno_matrix = false;
    std::array<float, 12> dyno_matrix{};
};

struct DecodedGraf {
    std::vector<GrafLeafRef> leaves;
    std::vector<DecodedModel> unique_models;
    std::vector<std::string> mlist_textures;
};

// Decode a single 4SPS chunk at file offset `part_offset` within `data[0..size)`.
bool decode_4sps_part(const uint8_t *data, size_t size, uint32_t part_offset, DecodedPart &out);

// Decode a standalone MODL v9 (.mod file buffer, e.g. DATA/CAR/*.CAR or .TRK .mod member).
bool decode_modl(const uint8_t *data, size_t size, DecodedModel &out, std::string &error);

// Decode an embedded mrModel header inside a GRAF blob at `model_offset`.
bool decode_embedded_mrmodel(const uint8_t *data, size_t size, uint32_t model_offset,
                             uint32_t subtype, const std::string &subtype_name,
                             DecodedModel &out, std::string &error);

// Walk a GRAF v18 display list blob (`track.grf`) and decode all reachable models once each.
bool parse_graf(const uint8_t *data, size_t size, DecodedGraf &out, std::string &error,
                bool include_lod_siblings = true);

// Translate all vertices so bbox base sits at (0, 0, 0) (used for placeable Universal Library props).
void recenter_model_to_base_origin(DecodedModel &model);

const char *graf_subtype_name(uint32_t subtype);

} // namespace nk
