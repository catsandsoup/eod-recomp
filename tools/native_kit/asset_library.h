#pragma once
#include "cooker/retail_formats.h"
#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace nk {
using namespace eod::cooker;  // retail-format readers live in src/cooker


struct CatalogEntry {
    std::string key;          // Canonical unique key (e.g., "univ/TRK/AFTON/graf_0x12340" or "univ/CAR/MUSC01/car.mod")
    std::string name;         // Human-friendly name
    std::string category;     // Track Props | Foliage | Barriers & Walls | Structures & Stands | Signs & Banners | Ramps & Stunts | Vehicles & Wrecks
    std::string archive_rel;  // e.g. DATA/TRACKS/AFTON.TRK
    std::string archive_kind; // TRK | CAR | RES
    std::string member;       // e.g. track.grf or car.mod
    uint32_t model_offset = 0; // non-zero for a model embedded in the scene graph
    uint32_t subtype = 0;
    uint32_t tri_count = 0;
    uint64_t geometry_hash = 0;
    std::array<float, 3> bbox_min{0.f, 0.f, 0.f};
    std::array<float, 3> bbox_max{0.f, 0.f, 0.f};
    std::array<float, 3> center{0.f, 0.f, 0.f};
    float radius = 0.0f;
    std::vector<std::string> textures;
};

struct LibraryScanResult {
    bool ok = false;
    uint32_t archives_scanned = 0;
    uint32_t raw_models_found = 0;
    uint32_t unique_models = 0;
    uint32_t textures_indexed = 0;
    double elapsed_ms = 0.0;
    std::string catalog_json_path;
    std::string error;
    std::vector<CatalogEntry> entries;
};

// Multi-threaded indexer across ALL .TRK, .CAR, .RES under <disc_dir>/DATA.
// Deduplicates identical models by geometry_hash and writes <cache_dir>/universal_catalog.json.
LibraryScanResult scan_universal_library(const std::filesystem::path &disc_dir,
                                         const std::filesystem::path &cache_dir,
                                         int num_threads = 0);

// Classify a model cleanly into WF2-style Asset Library categories.
std::string classify_asset_category(const std::string &archive_kind, const std::string &name,
                                    const std::vector<std::string> &textures, uint32_t subtype);

} // namespace nk
