#include "../../runtime/core/host_file.h"
#include "cooker/cooker.h"
#include "cooker/nascar_car.h"
#include "cooker/nascar_track.h"
#include "cooker/retail_formats.h"
#include "core/jobs.h"
#include "asset_library.h"
#include "eodmap_compiler.h"
#include "open_world.h"
#include "mods/mod_package.h"
#include "workshop_catalog.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace {
namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;

Bytes read_all(const fs::path &p) {
    std::ifstream f(p, std::ios::binary);
    return Bytes(std::istreambuf_iterator<char>(f), {});
}
bool write_all(const fs::path &p, const Bytes &b) {
    fs::create_directories(p.parent_path());
    std::ofstream f(p, std::ios::binary);
    f.write(reinterpret_cast<const char *>(b.data()), std::streamsize(b.size()));
    return bool(f.flush());
}
}  // namespace

// Every track of a NASCAR: Dirt to Daytona disc (mounted or unpacked) -> one .eodmod each.
static int nascar_tracks(const fs::path &nascar, const fs::path &retail, const fs::path &out_dir, std::string &report) {
    using namespace eod::cooker;
    const auto t0 = std::chrono::steady_clock::now();
    std::string err;
    Archive donor;
    if (!donor.open(retail / "DATA/TRACKS/WELCH.TRK", err)) { report = err; return 1; }
    std::vector<Bytes> archives;
    std::map<std::string, std::span<const uint8_t>> textures, res;
    std::map<std::string, size_t> by_stem;
    for (const char *dir : {"DATA/TRACKS", "DATA/TRACKS2"})
        for (const auto &e : fs::directory_iterator(nascar / dir))
            if (e.path().extension() == ".TRK") { by_stem[e.path().stem().string()] = archives.size(); archives.push_back(read_all(e.path())); }
    auto lower = [](std::string s) { for (char &c : s) c = char(std::tolower((unsigned char)c)); return s; };
    std::vector<SourceMember> members;
    for (const auto &a : archives)
        if (read_source_archive(a, members, err)) for (const auto &m : members) if (m.fourcc == "TEX ") textures.emplace(lower(m.name), m.data);
    const Bytes common = read_all(nascar / "DATA/RES/COMMON.RES"), ui = read_all(nascar / "DATA/RES/UIBIG.RES"), laps = read_all(nascar / "DATA/RES/GHOSTCAR.RES");
    for (const Bytes *b : {&common, &ui, &laps}) {
        if (!read_source_archive(*b, members, err)) { report = err; return 1; }
        for (const auto &m : members) res.emplace(lower(m.name), m.data);
    }
    const auto names = source_track_names(res["tracks.val"]);
    std::vector<std::string> lines(names.size());
    std::vector<char> ok(names.size(), 0);
    eod::core::JobSystem jobs;
    jobs.parallel_for(names.size(), 1, [&](std::size_t b, std::size_t e) {
        for (std::size_t i = b; i < e; ++i) {
            const SourceTrackName &n = names[i];
            TrackConvertReport r;
            std::string why;
            const auto it = by_stem.find(n.disc_stem);
            Bytes trk;
            TrackConvertInput in;
            in.donor = &donor;
            in.name = n;
            in.find_texture = [&](std::string_view t) { auto f = textures.find(lower(std::string(t))); return f == textures.end() ? std::span<const uint8_t>{} : f->second; };
            // The fastest class that raced there: stock cars, then modifieds, hobby stocks and trucks.
            for (const char *kind : {"", "m_", "d_", "t_"})
                if (auto l = res.find(kind + lower(n.slug) + ".gcf"); in.recorded_lap.empty() && l != res.end()) in.recorded_lap = l->second;
            const fs::path work = out_dir / ".work" / n.mod_stem, cooked = out_dir / ".work" / (n.mod_stem + ".eodtrack");
            const std::string file = "DATA/TRACKS/" + n.mod_stem + ".TRK";
            bool good = it != by_stem.end();
            if (!good) why = "not on the disc";
            if (good) { in.source = archives[it->second]; good = convert_source_track(in, trk, r, why); }
            if (good) good = write_all(work / file, trk) && cook_added_track(retail, work / file, cooked, why);
            if (good) {
                std::span<const uint8_t> pic;
                for (const char *tail : {".img", "n.img"}) if (auto p = res.find("l-" + lower(n.slug) + tail); pic.empty() && p != res.end()) pic = p->second;
                const Bytes png = menu_picture_png(pic);
                if (png.empty()) { good = false; why = "no menu picture"; } else good = write_all(work / "preview.png", png);
            }
            const fs::path pkg = out_dir / (n.slug + " (NASCAR).eodmod");
            if (good) {
                eod::mods::Manifest m;
                m.id = eod::mods::sha256_hex("nascar-dirt-to-daytona/track/" + lower(n.slug)).substr(0, 32);
                m.kind = eod::mods::Kind::Track;
                m.version = 3;  // raise with every change to the converted tracks, so installed copies update
                m.title = n.name + " " + n.longname + " (NASCAR)";
                m.author = "Monty";
                m.description = (n.place.empty() ? "" : n.place + ". ") + "The full track from NASCAR: Dirt to Daytona, with its racing line and scenery.";
                m.tags = {"track", "nascar"};
                good = eod::mods::write_package(work, m, pkg, why);
            }
            ok[i] = good;
            char t[1200];
            std::string blank;
            size_t boards = 0;
            for (const auto &x : r.blank_textures) if (x.starts_with("#pit")) ++boards; else blank += (blank.empty() ? "" : ",") + x;
            std::snprintf(t, sizeof t,
                          "%s %-14s %-8s leaves=%u static=%u display=%u placed=%u night=%u lowdetail=%u marker=%u parts=%u tex=%u tris=%u walls=%u gates=%u "
                          "line=%u lap=%.0f raceline=%.0fm/%.1fs/%.0f..%.0fm/s dirt=%d oval=%d nightrace=%d shift=%.0f,%.0f x=%.0f..%.0f z=%.0f..%.0f arena=%.0f,%.0f,r%.0f rover=%.0fx%.0f borrowed=%zu pitboards=%zu blank=%s size=%.2fMB %s",
                          good ? "OK  " : "FAIL", n.slug.c_str(), n.mod_stem.c_str(), r.leaves, r.statics, r.display_objects, r.baked, r.night_only,
                          r.lower_detail, r.markers, r.parts, r.textures, r.ground_triangles, r.solids, r.gate_solids, r.line_nodes, r.lap_length, r.race_line_length, r.race_line_lap, r.race_line_speed[0], r.race_line_speed[1],
                          r.dirt, r.oval, r.night, r.shift[0], r.shift[1], r.extent[0], r.extent[1], r.extent[2], r.extent[3], r.arena[0], r.arena[1], r.arena[2], r.rover[0], r.rover[1], r.borrowed_textures.size(), boards,
                          blank.c_str(), good ? double(fs::file_size(pkg)) / 1e6 : 0.0, why.c_str());
            lines[i] = t;
        }
    });
    for (const auto &l : lines) report += l + "\n";
    const auto good = std::count(ok.begin(), ok.end(), 1);
    char tail[96];
    std::snprintf(tail, sizeof tail, "%zd of %zu tracks in %.2f s", std::ptrdiff_t(good), names.size(), std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
    report += tail;
    return good == std::ptrdiff_t(names.size()) ? 0 : 1;
}

// Every car of a NASCAR: Dirt to Daytona disc (mounted or unpacked) -> one .eodmod per racing series.
static int nascar_cars(const fs::path &nascar, const fs::path &retail, const fs::path &out_dir, std::string &report) {
    const auto t0 = std::chrono::steady_clock::now();
    eod::core::JobSystem jobs;
    const auto each = [&jobs](std::size_t n, const std::function<void(std::size_t)> &body) {
        jobs.parallel_for(n, 1, [&body](std::size_t b, std::size_t e) { for (std::size_t i = b; i < e; ++i) body(i); });
    };
    std::vector<eod::cooker::CarPack> packs;
    std::string why;
    if (!eod::cooker::convert_source_cars(nascar, retail, each, packs, why)) { report = "FAIL " + why; return 1; }
    for (const auto &p : packs) {
        const fs::path work = out_dir / ".work" / p.slug, file = out_dir / (p.slug + ".eodmod");
        std::error_code ec;
        fs::remove_all(work, ec);
        for (const auto &f : p.files) if (!write_all(work / f.path, f.data)) { report += "FAIL cannot write " + f.path; return 1; }
        write_all(work / "preview.png", p.preview_png);
        eod::mods::Manifest m;
        m.id = eod::mods::sha256_hex("nascar-dirt-to-daytona/cars/" + p.slug).substr(0, 32);
        m.kind = eod::mods::Kind::Car;
        m.version = 2;  // raise with every change to the converted cars, so installed copies update
        m.title = p.title;
        m.author = "Monty";
        m.description = p.description;
        m.tags = {"car", "nascar"};
        if (!eod::mods::write_package(work, m, file, why)) { report += "FAIL " + p.slug + ": " + why; return 1; }
        char t[160];
        std::snprintf(t, sizeof t, "OK %s  %.2f MB\n", p.slug.c_str(), double(fs::file_size(file)) / 1e6);
        report += t + p.report;
    }
    char tail[64];
    std::snprintf(tail, sizeof tail, "%zu series in %.2f s", packs.size(), std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
    report += tail;
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr,
                     "usage:\n"
                     "  %s list-archive <archive>\n"
                     "  %s scan-library <disc_dir> <cache_dir> [threads]\n"
                     "  %s decode-modl <archive> <member>\n"
                     "  %s decode-tex <archive> <member>\n"
                     "  %s build-blank-eodmap <out.eodmap> [half_extent_m]\n"
                     "  %s build-open-world <cooked/tracks dir> <world_layout.json> <out.eodmap> [out.eodtrack]\n"
                     "  %s cook <disc_root> <cooked_dir>\n"
                     "  %s nascar-tracks <nascar_disc_root> <disc_root> <out_dir>\n"
                     "  %s nascar-cars <nascar_disc_root> <disc_root> <out_dir>\n"
                     "  %s workshop <eod-mods_folder> <yyyy-mm-dd> <note_for_players> <file.eodmod>...\n",
                     argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0], argv[0]);
        return 2;
    }

    const std::string cmd = argv[1];
    if (cmd == "nascar-tracks" && argc >= 5) {
        std::string report;
        const int rc = nascar_tracks(host_path(argv[2]), host_path(argv[3]), host_path(argv[4]), report);
        std::printf("%s\n", report.c_str());
        return rc;
    }
    if (cmd == "nascar-cars" && argc >= 5) {
        std::string report;
        const int rc = nascar_cars(host_path(argv[2]), host_path(argv[3]), host_path(argv[4]), report);
        std::printf("%s\n", report.c_str());
        return rc;
    }
    if (cmd == "workshop" && argc >= 6) {  // publishing: docs/PUBLISH_MODS.md
        std::string report;
        const bool ok = eod::mods::update_workshop(host_path(argv[2]), {argv + 5, argv + argc}, argv[4], argv[3], report);
        std::printf("%s", report.c_str());
        return ok ? 0 : 1;
    }
    if (cmd == "cook" && argc >= 4) {
        eod::cooker::CookOptions opt;
        opt.disc_root = host_path(argv[2]);
        opt.cooked_dir = host_path(argv[3]);
        eod::core::JobSystem jobs;
        opt.parallel_for = [&jobs](std::size_t count, const std::function<void(std::size_t)> &body) {
            jobs.parallel_for(count, 1, [&body](std::size_t b, std::size_t e) {
                for (std::size_t i = b; i < e; ++i) body(i);
            });
        };
        const auto rep = eod::cooker::cook_disc(opt);
        if (!rep.ok) {
            std::fprintf(stderr, "error: %s\n", rep.error.c_str());
            return 1;
        }
        eod::assets::Manifest man{};
        const bool current = eod::cooker::manifest_is_current(opt.cooked_dir, &man);
        std::printf("ok=1 tracks=%u cars=%u textures=%u bytes=%llu seconds=%.3f manifest_current=%d disc_sha256=",
                    rep.tracks, rep.cars, rep.textures, (unsigned long long)rep.bytes_written, rep.seconds, current ? 1 : 0);
        for (uint8_t b : man.disc_sha256) std::printf("%02x", b);
        std::printf("\n");
        return 0;
    }
    if (cmd == "list-archive" && argc >= 3) {
        nk::Archive arc;
        std::string err;
        if (!arc.open(host_path(argv[2]), err, false)) {
            std::fprintf(stderr, "error: %s\n", err.c_str());
            return 1;
        }
        for (const auto &e : arc.entries()) {
            std::printf("%-32s  %4s  v%u  %10u bytes\n", e.name.c_str(), e.fourcc.c_str(), e.version, e.size);
        }
        return 0;
    }

    if (cmd == "scan-library" && argc >= 4) {
        const int threads = argc >= 5 ? std::atoi(argv[4]) : 0;
        const auto res = nk::scan_universal_library(
            host_path(argv[2]),
            host_path(argv[3]),
            threads);
        if (!res.ok) {
            std::fprintf(stderr, "error: %s\n", res.error.c_str());
            return 1;
        }
        std::printf("ok=1 archives=%u raw_models=%u unique_models=%u textures=%u elapsed_ms=%.2f catalog=%s\n",
                    res.archives_scanned, res.raw_models_found, res.unique_models,
                    res.textures_indexed, res.elapsed_ms, res.catalog_json_path.c_str());
        return 0;
    }

    if (cmd == "decode-modl" && argc >= 4) {
        nk::Archive arc;
        std::string err;
        if (!arc.open(host_path(argv[2]), err, false)) {
            std::fprintf(stderr, "error: %s\n", err.c_str());
            return 1;
        }
        const auto *e = arc.find(argv[3]);
        if (!e) {
            std::fprintf(stderr, "member not found: %s\n", argv[3]);
            return 1;
        }
        nk::DecodedModel m;
        if (!nk::decode_model_file(arc.member_ptr(*e), e->size, m, err)) {
            std::fprintf(stderr, "error: %s\n", err.c_str());
            return 1;
        }
        std::printf("parts=%zu tris=%u markers=%zu bbox=(%.2f,%.2f,%.2f)..(%.2f,%.2f,%.2f)\n",
                    m.parts.size(), m.tri_count, m.markers.size(),
                    m.bbox_min[0], m.bbox_min[1], m.bbox_min[2],
                    m.bbox_max[0], m.bbox_max[1], m.bbox_max[2]);
        return 0;
    }

    if (cmd == "decode-tex" && argc >= 4) {
        nk::Archive arc;
        std::string err;
        if (!arc.open(host_path(argv[2]), err, false)) {
            std::fprintf(stderr, "error: %s\n", err.c_str());
            return 1;
        }
        const auto *e = arc.find(argv[3]);
        if (!e) {
            std::fprintf(stderr, "member not found: %s\n", argv[3]);
            return 1;
        }
        nk::DecodedTexture t;
        if (!nk::decode_texture(arc.member_ptr(*e), e->size, t, err)) {
            std::fprintf(stderr, "error: %s\n", err.c_str());
            return 1;
        }
        std::printf("w=%u h=%u bpp=%u alpha=%s avg=(%u,%u,%u)\n",
                    t.width, t.height, t.bits_per_pixel, t.alpha_kind.c_str(),
                    t.average_rgb[0], t.average_rgb[1], t.average_rgb[2]);
        return 0;
    }

    if (cmd == "build-blank-eodmap" && argc >= 3) {
        const float half = argc >= 4 ? static_cast<float>(std::atof(argv[3])) : 500.0f;
        const auto res = nk::compile_blank_test_track(host_path(argv[2]), half);
        if (!res.ok) {
            std::fprintf(stderr, "error: %s\n", res.error.c_str());
            return 1;
        }
        std::printf("ok=1 verts=%u tris=%u sha256=%s elapsed_ms=%.2f path=%s\n",
                    res.vertex_count, res.triangle_count, res.sha256.c_str(),
                    res.elapsed_ms, res.output_path.c_str());
        return 0;
    }

    if (cmd == "build-open-world" && argc >= 5) {
        const auto res = nk::build_open_world(host_path(argv[2]), host_path(argv[3]), host_path(argv[4]),
                                              argc >= 6 ? host_path(argv[5]) : std::filesystem::path{},
                                              argc >= 7 ? host_path(argv[6]) : std::filesystem::path{});
        if (!res.ok) {
            std::fprintf(stderr, "error: %s\n", res.error.c_str());
            return 1;
        }
        std::printf("ok=1 objects=%u tris=%u spawns=%u missed=%u stripped_walls=%u hwy_walls=%u guardrails=%u pillars=%u lamps=%u signs=%u sky_tris=%u portal_snaps=%u void_gaps=%u terrain_clips=%u worst_step=%.3f x=[%.0f,%.0f] z=[%.0f,%.0f] sha256=%s\n",
                    res.objects, res.triangles, res.spawns, res.spawns_missed, res.stripped_walls,
                    res.highway_walls, res.guardrails, res.pillars, res.lamps, res.signs, res.sky_tris,
                    res.portal_snaps, res.void_gaps, res.terrain_clips, res.worst_seam_step_m,
                    res.min_x, res.max_x, res.min_z, res.max_z, res.sha256.c_str());
        return 0;
    }

    std::fprintf(stderr, "Unknown or incomplete command: %s\n", cmd.c_str());
    return 2;
}
