#pragma once
#include "layered_vfs.h"
#include "../../src/custom_map_collision.h"
#include <array>
#include <filesystem>
#include <vector>

namespace eod::vfs {
using MapPoint = std::array<float, 3>;
struct MapSpawn {
    MapPoint position, normal;
    float heading;
};
struct CustomMap {
    virtual ~CustomMap() = default;
    std::string title, author, base_arena, sha256;
    std::string visual_track;  // optional cooked world (cooked_mods/<stem>-world-<schema>.eodtrack) drawn instead of the vertex-colour scene
    bool replace_retail_spawns = true, validated = false;
    std::vector<MapSpawn> grid_starts, battle_respawns, checkpoints, finish_gates, ai_waypoints;
    std::vector<MapPoint> navigation_route, vertices, colors;
    std::vector<uint32_t> indices;
    physics::CustomMapCollision collision;
};
std::shared_ptr<const CustomMap> inspect_map(const std::filesystem::path &archive, std::string &error);
std::string map_archive_sha256(const std::filesystem::path &archive, std::string &error);
enum class MapHashPolicy { ArchiveOnly, ContentOrArchive };
std::shared_ptr<const CustomMap> prepare_map(const std::filesystem::path &archive, std::string &error,
                                             const std::string &expected_hash = {},
                                             MapHashPolicy hash_policy = MapHashPolicy::ArchiveOnly);
bool mount_prebuilt(std::shared_ptr<const CustomMap> map, Layer layer, std::string &error);
bool mount_map(const std::filesystem::path &archive, Layer layer, std::string &error,
               const std::string &expected_hash = {});
inline std::shared_ptr<const CustomMap> active_map() { return global_vfs().current_map(); }
}
