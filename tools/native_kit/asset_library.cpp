#include "asset_library.h"
#include "cooker/retail_formats.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <mutex>
#include <thread>
#include <unordered_map>

namespace nk {
namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

std::string to_lower(std::string s) {
    for (char &c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string to_upper(std::string s) {
    for (char &c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

bool contains_word(const std::string &hay, std::initializer_list<const char *> needles) {
    for (const char *n : needles) {
        if (hay.find(n) != std::string::npos) return true;
    }
    return false;
}

std::string friendly_name(const std::string &raw, const std::vector<std::string> &textures,
                          const std::string &stem, const std::string &kind) {
    std::string base = raw;
    if (auto dot = base.rfind('.'); dot != std::string::npos) base.resize(dot);
    if (base == "track" || base == "car" || base.empty()) {
        for (const auto &t : textures) {
            std::string tl = to_lower(t);
            if (!tl.empty() && tl != "shadow" && tl != "white") {
                base = t;
                break;
            }
        }
    }
    if (base.empty()) base = stem;
    if (kind == "CAR") return stem + " (" + base + ")";
    return base + " [" + stem + "]";
}

struct ArchiveTask {
    fs::path abs_path;
    std::string rel_path;
    std::string kind; // TRK | CAR | RES
    std::string stem;
};

struct WorkerOutput {
    std::vector<CatalogEntry> entries;
    uint32_t textures = 0;
    uint32_t raw_models = 0;
};

void process_archive(const ArchiveTask &task, WorkerOutput &out) {
    Archive arc;
    std::string err;
    if (!arc.open(task.abs_path, err, false)) return;

    for (const auto &e : arc.entries()) {
        const std::string nl = to_lower(e.name);
        if (e.fourcc == "TEX " || nl.size() > 4 && nl.substr(nl.size() - 4) == ".tex") {
            ++out.textures;
            continue;
        }
        const uint8_t *ptr = arc.member_ptr(e);
        if (!ptr) continue;

        if (e.fourcc == "GRAF" || nl == "track.grf") {
            DecodedScene g;
            std::string gerr;
            if (!parse_scene_graph(ptr, e.size, g, gerr, false)) continue;
            for (auto dm : g.unique_models) {
                if (dm.tri_count == 0u || dm.parts.empty()) continue;
                // Skip Sky domes/planes & full giant terrain tiles (>280m span) so Asset Library stays focused on placeable objects
                if (dm.subtype == 4u) continue;
                const float dx = dm.bbox_max[0] - dm.bbox_min[0];
                const float dz = dm.bbox_max[2] - dm.bbox_min[2];
                if (dx > 280.0f && dz > 280.0f) continue;

                // Recenter world-baked embedded GRAF static models around local base origin before hashing/indexing
                if (dm.subtype != 3u) {
                    recenter_model_to_base_origin(dm);
                }

                ++out.raw_models;
                CatalogEntry ce{};
                char hexbuf[24];
                std::snprintf(hexbuf, sizeof(hexbuf), "0x%x", dm.model_offset);
                ce.key = "univ/" + task.kind + "/" + task.stem + "/graf_" + hexbuf;
                ce.archive_rel = task.rel_path;
                ce.archive_kind = task.kind;
                ce.member = e.name;
                ce.model_offset = dm.model_offset;
                ce.subtype = dm.subtype;
                ce.tri_count = dm.tri_count;
                ce.geometry_hash = dm.geometry_hash;
                ce.bbox_min = dm.bbox_min;
                ce.bbox_max = dm.bbox_max;
                ce.center = dm.center;
                ce.radius = dm.radius;
                for (const auto &p : dm.parts) {
                    if (!p.texture.empty() &&
                        std::find(ce.textures.begin(), ce.textures.end(), p.texture) == ce.textures.end()) {
                        ce.textures.push_back(p.texture);
                    }
                }
                ce.category = classify_asset_category(task.kind, e.name, ce.textures, dm.subtype);
                ce.name = friendly_name(e.name, ce.textures, task.stem, task.kind);
                out.entries.push_back(std::move(ce));
            }
        } else if (e.fourcc == "MODL" || (nl.size() > 4 && nl.substr(nl.size() - 4) == ".mod")) {
            // Skip damage morph overlay / wheel shadow tiny files if tri_count==0
            DecodedModel dm;
            std::string merr;
            if (!decode_model_file(ptr, e.size, dm, merr) || dm.tri_count == 0u) continue;
            ++out.raw_models;
            CatalogEntry ce{};
            ce.key = "univ/" + task.kind + "/" + task.stem + "/" + e.name;
            ce.archive_rel = task.rel_path;
            ce.archive_kind = task.kind;
            ce.member = e.name;
            ce.model_offset = 0u;
            ce.subtype = 0u;
            ce.tri_count = dm.tri_count;
            ce.geometry_hash = dm.geometry_hash;
            ce.bbox_min = dm.bbox_min;
            ce.bbox_max = dm.bbox_max;
            ce.center = dm.center;
            ce.radius = dm.radius;
            for (const auto &p : dm.parts) {
                if (!p.texture.empty() &&
                    std::find(ce.textures.begin(), ce.textures.end(), p.texture) == ce.textures.end()) {
                    ce.textures.push_back(p.texture);
                }
            }
            ce.category = classify_asset_category(task.kind, e.name, ce.textures, 0u);
            ce.name = friendly_name(e.name, ce.textures, task.stem, task.kind);
            out.entries.push_back(std::move(ce));
        }
    }
}

} // namespace

std::string classify_asset_category(const std::string &archive_kind, const std::string &name,
                                    const std::vector<std::string> &textures, uint32_t subtype) {
    if (archive_kind == "CAR") return "Vehicles & Wrecks";
    std::string combined = to_lower(name);
    for (const auto &t : textures) {
        combined.push_back(' ');
        combined += to_lower(t);
    }
    if (contains_word(combined, {"tree", "bush", "pine", "oak", "palm", "foliage", "leaf", "leaves", "shrub", "fern", "grass"})) {
        return "Foliage";
    }
    if (contains_word(combined, {"ramp", "jump", "bridge", "stunt", "bump"})) {
        return "Ramps & Stunts";
    }
    if (contains_word(combined, {"wall", "fence", "guard", "rail", "barrier", "tire", "hay", "bale", "cone", "jersey", "post"})) {
        return "Barriers & Walls";
    }
    if (contains_word(combined, {"sign", "banner", "flag", "billboard", "poster", "board", "logo", "arch"})) {
        return "Signs & Banners";
    }
    if (contains_word(combined, {"barn", "house", "stand", "bleacher", "tower", "shed", "silo", "tent", "building", "booth", "roof", "garage"})) {
        return "Structures & Stands";
    }
    if (subtype == 3u) return "Track Props";
    return "Track Props";
}

LibraryScanResult scan_universal_library(const std::filesystem::path &disc_dir,
                                         const std::filesystem::path &cache_dir,
                                         int num_threads) {
    const auto t0 = std::chrono::steady_clock::now();
    LibraryScanResult res;

    std::error_code ec;
    const fs::path data_dir = disc_dir / "DATA";
    if (!fs::is_directory(data_dir, ec)) {
        res.error = "Missing retail DATA directory under: " + disc_dir.string();
        return res;
    }

    std::vector<ArchiveTask> tasks;
    for (const auto &entry : fs::recursive_directory_iterator(data_dir, ec)) {
        if (!entry.is_regular_file()) continue;
        const std::string ext = to_upper(entry.path().extension().string());
        std::string kind;
        if (ext == ".TRK") kind = "TRK";
        else if (ext == ".CAR") kind = "CAR";
        else if (ext == ".RES") kind = "RES";
        else continue;
        ArchiveTask t{};
        t.abs_path = entry.path();
        t.rel_path = fs::relative(entry.path(), disc_dir, ec).generic_string();
        if (t.rel_path.empty()) t.rel_path = entry.path().filename().string();
        t.kind = kind;
        t.stem = to_upper(entry.path().stem().string());
        tasks.push_back(std::move(t));
    }
    std::sort(tasks.begin(), tasks.end(), [](const ArchiveTask &a, const ArchiveTask &b) {
        return a.rel_path < b.rel_path;
    });

    const unsigned hw = std::thread::hardware_concurrency();
    const unsigned workers = static_cast<unsigned>(
        std::clamp<int>(num_threads > 0 ? num_threads : int(hw ? hw : 4u), 1, 16));
    const unsigned n_threads = std::min<unsigned>(workers, std::max<unsigned>(1u, unsigned(tasks.size())));

    std::vector<WorkerOutput> worker_out(n_threads);
    std::atomic<size_t> next_idx{0};
    std::vector<std::thread> pool;
    pool.reserve(n_threads);
    for (unsigned ti = 0; ti < n_threads; ++ti) {
        pool.emplace_back([&, ti] {
            for (;;) {
                const size_t idx = next_idx.fetch_add(1u);
                if (idx >= tasks.size()) break;
                process_archive(tasks[idx], worker_out[ti]);
            }
        });
    }
    for (auto &th : pool) th.join();

    std::unordered_map<uint64_t, CatalogEntry> dedup;
    uint32_t raw_total = 0;
    uint32_t tex_total = 0;
    for (auto &wo : worker_out) {
        raw_total += wo.raw_models;
        tex_total += wo.textures;
        for (auto &ce : wo.entries) {
            auto it = dedup.find(ce.geometry_hash);
            if (it == dedup.end()) {
                dedup.emplace(ce.geometry_hash, std::move(ce));
            }
        }
    }

    res.entries.reserve(dedup.size());
    for (auto &kv : dedup) res.entries.push_back(std::move(kv.second));
    std::sort(res.entries.begin(), res.entries.end(), [](const CatalogEntry &a, const CatalogEntry &b) {
        if (a.category != b.category) return a.category < b.category;
        return a.name < b.name;
    });

    if (!cache_dir.empty()) {
        fs::create_directories(cache_dir, ec);
        const fs::path json_path = cache_dir / "universal_catalog.json";
        Json j = {
            {"version", 1},
            {"archives_scanned", tasks.size()},
            {"raw_models", raw_total},
            {"unique_models", res.entries.size()},
            {"textures_indexed", tex_total},
            {"entries", Json::array()},
        };
        for (const auto &ce : res.entries) {
            char hbuf[24];
            std::snprintf(hbuf, sizeof(hbuf), "%016llx", static_cast<unsigned long long>(ce.geometry_hash));
            j["entries"].push_back({
                {"key", ce.key},
                {"name", ce.name},
                {"category", ce.category},
                {"archive_rel", ce.archive_rel},
                {"archive_kind", ce.archive_kind},
                {"member", ce.member},
                {"model_offset", ce.model_offset},
                {"subtype", ce.subtype},
                {"tri_count", ce.tri_count},
                {"geometry_hash", hbuf},
                {"bbox_min", {ce.bbox_min[0], ce.bbox_min[1], ce.bbox_min[2]}},
                {"bbox_max", {ce.bbox_max[0], ce.bbox_max[1], ce.bbox_max[2]}},
                {"center", {ce.center[0], ce.center[1], ce.center[2]}},
                {"radius", ce.radius},
                {"textures", ce.textures},
            });
        }
        const std::string dump = j.dump();
        const fs::path tmp = json_path.string() + ".tmp";
        std::ofstream out(tmp, std::ios::binary);
        out.write(dump.data(), static_cast<std::streamsize>(dump.size()));
        out.close();
        if (out) {
            fs::remove(json_path, ec);
            fs::rename(tmp, json_path, ec);
            res.catalog_json_path = json_path.string();
        }
    }

    const auto t1 = std::chrono::steady_clock::now();
    res.ok = true;
    res.archives_scanned = static_cast<uint32_t>(tasks.size());
    res.raw_models_found = raw_total;
    res.unique_models = static_cast<uint32_t>(res.entries.size());
    res.textures_indexed = tex_total;
    res.elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    return res;
}

} // namespace nk
