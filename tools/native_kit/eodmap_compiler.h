#pragma once
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace nk {

struct CompileSpawn {
    std::string role; // "grid_starts" | "battle_respawns" | "checkpoints" | "finish_gates" | "ai_waypoints"
    std::array<double, 3> position{0.0, 0.0, 0.0};
    std::array<double, 3> normal{0.0, 1.0, 0.0};
    double heading_deg = 0.0;
};

struct CompileInput {
    std::string title = "Custom Track";
    std::string author;
    std::string base_arena = "AFTON";
    bool replace_retail_spawns = true;
    std::string visual_track;  // optional: cooked world stem drawn with retail textures (see open_world.cpp)
    // Flat packed buffers: vertex_count * 3 floats, vertex_count * 3 floats (RGB [0..1]), index_count uint32s
    const float *positions_xyz = nullptr;
    const float *colors_rgb = nullptr;
    uint32_t vertex_count = 0;
    const uint32_t *indices = nullptr;
    uint32_t index_count = 0;
    const uint8_t *tri_surfaces = nullptr;  // optional: index_count / 3 retail SCOL surface IDs (emits EODCOL2)
    std::vector<CompileSpawn> spawns;
};

struct CompileResult {
    bool ok = false;
    std::string output_path;
    std::string sha256;
    uint32_t vertex_count = 0;
    uint32_t triangle_count = 0;
    double elapsed_ms = 0.0;
    std::string error;
};

// Compile validated collision.eodcol (BVH-verified via eod::physics::CustomMapCollision) +
// scene.glb + spawns.json + manifest.json into an atomic USTAR .eodmap archive.
CompileResult compile_eodmap(const CompileInput &in, const std::filesystem::path &output_path);

// Generate a ready-to-drive flat grey/white checkerboard Blank Test Track .eodmap (default 1000x1000m).
CompileResult compile_blank_test_track(const std::filesystem::path &output_path,
                                       float half_extent_m = 500.0f,
                                       const std::string &title = "Blank Test Track",
                                       const std::string &base_arena = "EMPTYT_1");

} // namespace nk
