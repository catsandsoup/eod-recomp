#include "../../runtime/core/host_file.h"
#include "cooker/cooker.h"
#include "cooker/retail_formats.h"
#include "core/jobs.h"
#include "asset_library.h"
#include "eodmap_compiler.h"

#include <cstdio>
#include <filesystem>
#include <functional>
#include <string>

int main(int argc, char **argv) {
    if (argc < 2) {
        std::fprintf(stderr,
                     "usage:\n"
                     "  %s list-archive <archive>\n"
                     "  %s scan-library <disc_dir> <cache_dir> [threads]\n"
                     "  %s decode-modl <archive> <member>\n"
                     "  %s decode-tex <archive> <member>\n"
                     "  %s build-blank-eodmap <out.eodmap> [half_extent_m]\n"
                     "  %s cook <disc_root> <cooked_dir>\n",
                     argv[0], argv[0], argv[0], argv[0], argv[0], argv[0]);
        return 2;
    }

    const std::string cmd = argv[1];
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

    std::fprintf(stderr, "Unknown or incomplete command: %s\n", cmd.c_str());
    return 2;
}
