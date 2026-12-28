#pragma once
#include <cstdint>
#include <filesystem>
#include <string>

namespace nk {

struct OpenWorldResult {
    bool ok = false;
    std::string error, sha256;
    uint32_t objects = 0, triangles = 0, spawns = 0, spawns_missed = 0, stripped_walls = 0;
    uint32_t highway_walls = 0, guardrails = 0, pillars = 0, lamps = 0, signs = 0, sky_tris = 0;
    uint32_t void_gaps = 0, terrain_clips = 0, portal_snaps = 0;
    float worst_seam_step_m = 0.0f;
    double min_x = 0, max_x = 0, min_z = 0, max_z = 0;
};

// Optional terrain heightfield delta & surface paint file written by the World Editor
// alongside open_world_layout.json (binary magic "EODTDLT1").
struct TerrainDeltaHeader {
    char magic[8];          // "EODTDLT1"
    uint32_t grid_n;        // grid resolution (vertices = (grid_n + 1)^2)
    float extent_m;         // half-extent in meters
    // Followed by:
    //   float height_delta[(grid_n + 1) * (grid_n + 1)]
    //   uint8_t surface_override[grid_n * grid_n]  (0xFF = auto, 5=Grass, 2=Dirt/Sand, 14=Rock, 0=Asphalt)
};

// Stitches every region of `layout_json` (cooked <NAME>.eodtrack files in `cooked_tracks`)
// into one driveable .eodmap + optional textured .eodtrack (with retail 3D highway kit + AFTON sky dome).
OpenWorldResult build_open_world(const std::filesystem::path& cooked_tracks,
                                 const std::filesystem::path& layout_json,
                                 const std::filesystem::path& out_eodmap,
                                 const std::filesystem::path& out_world_track = {},
                                 const std::filesystem::path& disc_root = {});

}  // namespace nk
