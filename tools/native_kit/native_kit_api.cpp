#include "native_kit_api.h"
#include "0tsr.h"
#include "asset_library.h"
#include "eodmap_compiler.h"
#include "graf_vif.h"
#include "tex_decode.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

struct NkTextureHandle {
    nk::DecodedTexture tex;
};

struct NkModelHandle {
    nk::DecodedModel model;
};

namespace {
void write_cstr(char *dst, uint32_t cap, const std::string &src) {
    if (!dst || cap == 0u) return;
    const size_t n = std::min<size_t>(src.size(), cap - 1u);
    if (n > 0) std::memcpy(dst, src.data(), n);
    dst[n] = '\0';
}
} // namespace

uint32_t nk_version(void) { return 1u; }

uint32_t nk_crc32(const uint8_t *data, uint64_t len) {
    return nk::eod_crc32(data, static_cast<size_t>(len));
}

int nk_scan_library(const char *disc_dir, const char *cache_dir, int threads,
                    char *out_json, uint32_t out_cap,
                    char *err_buf, uint32_t err_cap) {
    if (!disc_dir || !*disc_dir) {
        write_cstr(err_buf, err_cap, "Missing disc_dir");
        return 0;
    }
    const auto res = nk::scan_universal_library(
        std::filesystem::u8path(disc_dir),
        cache_dir ? std::filesystem::u8path(cache_dir) : std::filesystem::path(),
        threads);
    if (!res.ok) {
        write_cstr(err_buf, err_cap, res.error);
        return 0;
    }
    nlohmann::json summary = {
        {"ok", true},
        {"archives_scanned", res.archives_scanned},
        {"raw_models_found", res.raw_models_found},
        {"unique_models", res.unique_models},
        {"textures_indexed", res.textures_indexed},
        {"elapsed_ms", res.elapsed_ms},
        {"catalog_json_path", res.catalog_json_path},
    };
    write_cstr(out_json, out_cap, summary.dump());
    write_cstr(err_buf, err_cap, "");
    return 1;
}

NkTextureHandle *nk_decode_archive_texture(const char *archive_path, const char *member_name,
                                           uint32_t *out_w, uint32_t *out_h,
                                           uint8_t out_avg_rgb[3], char *err_buf, uint32_t err_cap) {
    if (!archive_path || !member_name) {
        write_cstr(err_buf, err_cap, "Null archive or member");
        return nullptr;
    }
    nk::Archive0TSR arc;
    std::string err;
    if (!arc.open(std::filesystem::u8path(archive_path), err, false)) {
        write_cstr(err_buf, err_cap, err);
        return nullptr;
    }
    const auto *e = arc.find(member_name);
    if (!e) {
        write_cstr(err_buf, err_cap, std::string("Texture member not found: ") + member_name);
        return nullptr;
    }
    const uint8_t *ptr = arc.member_ptr(*e);
    auto *h = new NkTextureHandle();
    if (!ptr || !nk::decode_tex_blob(ptr, e->size, h->tex, err)) {
        delete h;
        write_cstr(err_buf, err_cap, err.empty() ? "Texture decode failed" : err);
        return nullptr;
    }
    if (out_w) *out_w = h->tex.width;
    if (out_h) *out_h = h->tex.height;
    if (out_avg_rgb) {
        out_avg_rgb[0] = h->tex.average_rgb[0];
        out_avg_rgb[1] = h->tex.average_rgb[1];
        out_avg_rgb[2] = h->tex.average_rgb[2];
    }
    write_cstr(err_buf, err_cap, "");
    return h;
}

const uint8_t *nk_texture_rgba(const NkTextureHandle *h) {
    return (h && !h->tex.rgba.empty()) ? h->tex.rgba.data() : nullptr;
}

void nk_free_texture(NkTextureHandle *h) {
    delete h;
}

NkModelHandle *nk_extract_archive_model(const char *archive_path, const char *member_name,
                                        uint32_t model_offset, int recenter_static,
                                        uint32_t *out_part_count,
                                        float out_bbox_min[3], float out_bbox_max[3],
                                        char *err_buf, uint32_t err_cap) {
    if (!archive_path || !member_name) {
        write_cstr(err_buf, err_cap, "Null archive or member");
        return nullptr;
    }
    nk::Archive0TSR arc;
    std::string err;
    if (!arc.open(std::filesystem::u8path(archive_path), err, false)) {
        write_cstr(err_buf, err_cap, err);
        return nullptr;
    }
    const auto *e = arc.find(member_name);
    if (!e) {
        write_cstr(err_buf, err_cap, std::string("Model member not found: ") + member_name);
        return nullptr;
    }
    const uint8_t *ptr = arc.member_ptr(*e);
    if (!ptr) {
        write_cstr(err_buf, err_cap, "Model member OOB");
        return nullptr;
    }
    auto *h = new NkModelHandle();
    bool ok = false;
    if (model_offset > 0u || e->fourcc == "GRAF") {
        if (model_offset > 0u) {
            ok = nk::decode_embedded_mrmodel(ptr, e->size, model_offset, 0u, "Simple Model", h->model, err);
            if (ok && recenter_static != 0) nk::recenter_model_to_base_origin(h->model);
        } else {
            err = "Expected non-zero model_offset for GRAF member";
        }
    } else {
        ok = nk::decode_modl(ptr, e->size, h->model, err);
    }
    if (!ok) {
        delete h;
        write_cstr(err_buf, err_cap, err);
        return nullptr;
    }
    if (out_part_count) *out_part_count = static_cast<uint32_t>(h->model.parts.size());
    if (out_bbox_min) std::memcpy(out_bbox_min, h->model.bbox_min.data(), 12);
    if (out_bbox_max) std::memcpy(out_bbox_max, h->model.bbox_max.data(), 12);
    write_cstr(err_buf, err_cap, "");
    return h;
}

int nk_model_part_view(const NkModelHandle *h, uint32_t part_idx, NkPartView *out_view) {
    if (!h || !out_view || part_idx >= h->model.parts.size()) return 0;
    const auto &p = h->model.parts[part_idx];
    out_view->texture = p.texture.c_str();
    out_view->group = p.group;
    out_view->vertex_count = static_cast<uint32_t>(p.vertices.size());
    out_view->index_count = static_cast<uint32_t>(p.indices.size());
    out_view->vertices_xyz_nrm_uv = p.vertices.empty() ? nullptr : &p.vertices[0].pos[0];
    out_view->indices = p.indices.empty() ? nullptr : p.indices.data();
    return 1;
}

void nk_free_model(NkModelHandle *h) {
    delete h;
}

int nk_compile_eodmap(const char *output_path, const char *title, const char *author,
                      const char *base_arena, int replace_retail_spawns,
                      const float *positions_xyz, const float *colors_rgb, uint32_t vertex_count,
                      const uint32_t *indices, uint32_t index_count,
                      const NkSpawnSpec *spawns, uint32_t spawn_count,
                      char *out_sha256, uint32_t sha_cap,
                      char *err_buf, uint32_t err_cap) {
    if (!output_path || !*output_path) {
        write_cstr(err_buf, err_cap, "Missing output_path");
        return 0;
    }
    nk::CompileInput in{};
    in.title = title ? title : "Custom Track";
    in.author = author ? author : "";
    in.base_arena = base_arena ? base_arena : "AFTON";
    in.replace_retail_spawns = (replace_retail_spawns != 0);
    in.positions_xyz = positions_xyz;
    in.colors_rgb = colors_rgb;
    in.vertex_count = vertex_count;
    in.indices = indices;
    in.index_count = index_count;
    if (spawns && spawn_count > 0u) {
        in.spawns.reserve(spawn_count);
        for (uint32_t i = 0; i < spawn_count; ++i) {
            nk::CompileSpawn sp{};
            sp.role = spawns[i].role ? spawns[i].role : "";
            std::memcpy(sp.position.data(), spawns[i].position, 24);
            std::memcpy(sp.normal.data(), spawns[i].normal, 24);
            sp.heading_deg = spawns[i].heading_deg;
            in.spawns.push_back(std::move(sp));
        }
    }
    const auto res = nk::compile_eodmap(in, std::filesystem::u8path(output_path));
    if (!res.ok) {
        write_cstr(err_buf, err_cap, res.error);
        return 0;
    }
    write_cstr(out_sha256, sha_cap, res.sha256);
    write_cstr(err_buf, err_cap, "");
    return 1;
}

int nk_compile_blank_test_track(const char *output_path, float half_extent_m,
                                const char *title, const char *base_arena,
                                char *out_sha256, uint32_t sha_cap,
                                char *err_buf, uint32_t err_cap) {
    if (!output_path || !*output_path) {
        write_cstr(err_buf, err_cap, "Missing output_path");
        return 0;
    }
    const auto res = nk::compile_blank_test_track(
        std::filesystem::u8path(output_path),
        half_extent_m > 0.f ? half_extent_m : 500.f,
        title ? title : "Blank Test Track",
        base_arena ? base_arena : "EMPTYT_1");
    if (!res.ok) {
        write_cstr(err_buf, err_cap, res.error);
        return 0;
    }
    write_cstr(out_sha256, sha_cap, res.sha256);
    write_cstr(err_buf, err_cap, "");
    return 1;
}
