#pragma once
#include <stddef.h>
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

typedef struct NkMapMesh {
    const float *vertices;
    const uint32_t *indices;
    uint32_t vertex_count;
    uint32_t vertex_stride;
    uint32_t index_count;
    float transform[12];
    float color[3];
} NkMapMesh;

// Pack authored instances into one mesh. Zero indicates success, otherwise the one-based invalid part.
NK_EXPORT int nk_pack_map_geometry(const NkMapMesh *parts, size_t part_count,
                                   float *positions, float *colors, uint32_t vertex_capacity,
                                   uint32_t *indices, size_t index_capacity);

typedef struct NkScatterSample {
    size_t species;
    double x;
    double z;
    double yaw;
    double scale;
} NkScatterSample;

// Write at most density samples. The species index refers to the supplied palette order.
NK_EXPORT size_t nk_sample_scatter_brush(double x, double z, const double *spacing_m, size_t species_count,
                                         double radius_m, uint32_t density, uint64_t seed, int random_yaw,
                                         double yaw, double jitter, NkScatterSample *samples, size_t *next_species);

// Write the ascending indices of points within radius_m of the segment. Allocate point_count indices.
NK_EXPORT size_t nk_swept_scatter_indices(const double *points_xz, size_t point_count, double start_x,
                                          double start_z, double end_x, double end_z, double radius_m,
                                          size_t *indices);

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

// Sample a gizmo drag. Modes 0 (axis), 2 (rotation), and 3 (heading) return a
// scalar in result[0]; mode 1 (plane) returns the world-space intersection.
// Return 1 for a sample, 0 for a missed plane, and -1 for invalid arguments.
NK_EXPORT int nk_sample_gizmo_drag(int mode, const float *ray_origin, const float *ray_direction,
                                  const float *origin, const float *axis, double *result);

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
