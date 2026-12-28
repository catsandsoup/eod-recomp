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
    double min_x = 0, max_x = 0, min_z = 0, max_z = 0;
};

// Stitches every region of `layout_json` (cooked <NAME>.eodtrack files in `cooked_tracks`)
// into one driveable .eodmap + optional textured .eodtrack (with retail 3D highway kit + AFTON sky dome).
OpenWorldResult build_open_world(const std::filesystem::path& cooked_tracks,
                                 const std::filesystem::path& layout_json,
                                 const std::filesystem::path& out_eodmap,
                                 const std::filesystem::path& out_world_track = {},
                                 const std::filesystem::path& disc_root = {});

}  // namespace nk
