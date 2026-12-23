// Coplanar surface layering and surface health report for cooked tracks.
//
// assign_layers    cook time: where two depth-writing surfaces share a plane, picks which one shows and
//                  stores how many surfaces cover each part in MeshPart::reserved. The renderer moves a
//                  covered part back in depth by that many steps, so no geometry moves and nothing cracks.
// check_track_file reports what is still wrong in a finished .eodtrack: fighting surfaces, missing
//                  textures, smeared or very coarse texture mapping, broken vertices.
#pragma once
#include "assets/cooked_format.h"

#include <span>
#include <string>
#include <vector>

namespace eod::cooker {

struct TrackSurfaces {
    std::span<const assets::Vertex> vertices;
    std::span<const uint32_t> indices;
    std::span<const assets::MeshPart> parts;
    std::span<const assets::Model> models;
    std::span<const assets::Material> materials;
    std::span<const assets::TextureDesc> textures;
    std::span<const float> matrices;       // 16 per object, column-major
    std::span<const uint32_t> model_ids;   // per object
    std::span<const uint32_t> visibility;  // per object
    std::span<const char> strings;
};

inline constexpr uint32_t kMaxSurfaceLayers = 7;

void assign_layers(const TrackSurfaces &, std::span<assets::MeshPart> parts);

struct SurfaceIssue {
    std::string kind;       // fighting, missing_texture, smeared, coarse, broken_vertices
    std::string surface;    // texture name
    std::string against;    // fighting: the other texture
    double area = 0;        // square metres
    uint32_t triangles = 0;
    float at[3] = {};       // centre of the worst spot, world space
    float height_gap = 0;   // fighting: metres between the two
};

struct SurfaceReport {
    uint32_t triangles = 0, layered_parts = 0;
    double layered_area = 0;  // overlaps the layers separate
    std::vector<SurfaceIssue> issues;  // largest first within each kind
};

bool check_track_file(std::span<const uint8_t> file, SurfaceReport &, std::string &error);

}  // namespace eod::cooker
