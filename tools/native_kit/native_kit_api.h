#pragma once
#include <stdint.h>

#ifdef _WIN32
#define NK_EXPORT __declspec(dllexport)
#else
#define NK_EXPORT __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NkPartView {
    const char *texture;
    uint32_t group;
    uint32_t vertex_count;
    uint32_t index_count;
    const float *vertices_xyz_nrm_uv; // 8 floats per vertex
    const uint32_t *indices;
} NkPartView;

typedef struct NkModelHandle NkModelHandle;
typedef struct NkTextureHandle NkTextureHandle;

typedef struct NkSpawnSpec {
    const char *role; // "grid_starts" | "battle_respawns" | "checkpoints" | "finish_gates" | "ai_waypoints"
    double position[3];
    double normal[3];
    double heading_deg;
} NkSpawnSpec;

NK_EXPORT uint32_t nk_version(void);
NK_EXPORT uint32_t nk_crc32(const uint8_t *data, uint64_t len);

// Scan discDATA into cache_dir/universal_catalog.json and write compact JSON summary into out_json.
// Returns 1 on success, 0 on error.
NK_EXPORT int nk_scan_library(const char *disc_dir, const char *cache_dir, int threads,
                              char *out_json, uint32_t out_cap,
                              char *err_buf, uint32_t err_cap);

// Decode a .tex member from any 0TSR archive into an owned RGBA handle (must free with nk_free_texture).
NK_EXPORT NkTextureHandle *nk_decode_archive_texture(const char *archive_path, const char *member_name,
                                                     uint32_t *out_w, uint32_t *out_h,
                                                     uint8_t out_avg_rgb[3], char *err_buf, uint32_t err_cap);
NK_EXPORT const uint8_t *nk_texture_rgba(const NkTextureHandle *h);
NK_EXPORT void nk_free_texture(NkTextureHandle *h);

// Extract a MODL or embedded GRAF mrModel from any 0TSR archive (must free with nk_free_model).
NK_EXPORT NkModelHandle *nk_extract_archive_model(const char *archive_path, const char *member_name,
                                                  uint32_t model_offset, int recenter_static,
                                                  uint32_t *out_part_count,
                                                  float out_bbox_min[3], float out_bbox_max[3],
                                                  char *err_buf, uint32_t err_cap);
NK_EXPORT int nk_model_part_view(const NkModelHandle *h, uint32_t part_idx, NkPartView *out_view);
NK_EXPORT void nk_free_model(NkModelHandle *h);

// Compile .eodmap + .eodcol directly from packed host numpy arrays. Returns 1 on success.
NK_EXPORT int nk_compile_eodmap(const char *output_path, const char *title, const char *author,
                                const char *base_arena, int replace_retail_spawns,
                                const float *positions_xyz, const float *colors_rgb, uint32_t vertex_count,
                                const uint32_t *indices, uint32_t index_count,
                                const NkSpawnSpec *spawns, uint32_t spawn_count,
                                char *out_sha256, uint32_t sha_cap,
                                char *err_buf, uint32_t err_cap);

// Compile a ready-to-drive Blank Test Track .eodmap natively. Returns 1 on success.
NK_EXPORT int nk_compile_blank_test_track(const char *output_path, float half_extent_m,
                                          const char *title, const char *base_arena,
                                          char *out_sha256, uint32_t sha_cap,
                                          char *err_buf, uint32_t err_cap);

#ifdef __cplusplus
}
#endif
