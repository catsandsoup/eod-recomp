#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace eod::native_kit {

// Self-contained FIPS 180-4 SHA-256 implementation.
class Sha256 {
  public:
    Sha256();
    void update(const void* data, size_t len);
    void update(const std::string& s);
    void update(const std::vector<uint8_t>& bytes);
    std::array<uint8_t, 32> digest();
    std::string hexdigest();

  private:
    void transform(const uint8_t block[64]);
    uint32_t state_[8];
    uint64_t bit_count_ = 0;
    uint8_t buffer_[64]{};
    size_t buffer_len_ = 0;
};

std::string sha256_hex(const void* data, size_t len);
std::string sha256_hex(const std::string& s);

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct EodColMesh {
    std::vector<Vec3> vertices;
    std::vector<uint32_t> indices;
};

struct RayHit {
    Vec3 point{};
    Vec3 normal{};
    float t = 0.0f;
    uint32_t triangle_index = 0;
};

struct GroundHit {
    Vec3 point{};
    Vec3 normal{};
    float y = 0.0f;
    uint32_t triangle_index = 0;
};

class TriangleBvh {
  public:
    bool build(const std::vector<Vec3>& vertices, const std::vector<uint32_t>& indices);
    bool build(const EodColMesh& mesh);

    bool empty() const { return nodes_.empty(); }
    size_t triangle_count() const { return triangles_.size(); }
    size_t node_count() const { return nodes_.size(); }

    // Closest ray hit in [t_min, t_max]. Double-sided triangle intersection.
    bool raycast(const Vec3& origin, const Vec3& dir, float t_max, RayHit& hit,
                 float t_min = 1e-5f) const;

    // Highest triangle beneath `top` within vertical interval [bottom, top.y] (Y-up).
    bool ground(const Vec3& top, float bottom, GroundHit& hit) const;

  private:
    struct Triangle {
        Vec3 v0, v1, v2;
        Vec3 normal;
        Vec3 bmin, bmax, centroid;
        uint32_t ordinal = 0;
    };
    struct Node {
        Vec3 bmin, bmax;
        uint32_t first = 0;
        uint32_t count = 0;
        uint32_t right = 0;
    };

    uint32_t build_node(uint32_t first, uint32_t count);

    std::vector<Triangle> triangles_;
    std::vector<Node> nodes_;
};

// Binary .eodcol ("EODCOL1\0" + u32 vcount + u32 icount + float3*vcount + u32*icount).
std::vector<uint8_t> write_eodcol(const EodColMesh& mesh);
bool read_eodcol(const uint8_t* data, size_t len, EodColMesh& out, std::string& error);
bool write_eodcol_file(const std::filesystem::path& path, const EodColMesh& mesh, std::string& error);
bool read_eodcol_file(const std::filesystem::path& path, EodColMesh& out, std::string& error);

// Portable creator map v1 (.eodmap USTAR archive) compatible with tools/world_editor/eodmap.py.
struct EodMapManifest {
    int version = 1;
    std::string title;
    std::string author;
    std::string base_arena;
    bool replace_retail_spawns = true;
    bool validated = false;
    std::string sha256;
};

struct EodMapPackage {
    EodMapManifest manifest;
    std::vector<uint8_t> spawns_json;
    std::vector<uint8_t> scene_glb;
    std::vector<uint8_t> collision_eodcol;
};

// Canonical sorted-key compact JSON matching Python json.dumps(..., sort_keys=True, separators=(",",":")).
std::string serialize_manifest_json(const EodMapManifest& m, bool include_sha256);

// Compute eodmap.py-compatible length-framed SHA-256 digest.
std::string compute_eodmap_sha256(const EodMapManifest& manifest,
                                  const std::vector<uint8_t>& spawns_json,
                                  const std::vector<uint8_t>& scene_glb,
                                  const std::vector<uint8_t>& collision_eodcol);

// Pack an EodMapPackage into a deterministic USTAR .eodmap archive (populates out_sha256).
bool pack_eodmap(const EodMapPackage& pkg, std::vector<uint8_t>& out_tar, std::string& out_sha256,
                 std::string& error);
bool pack_eodmap_file(const std::filesystem::path& path, const EodMapPackage& pkg,
                      std::string& out_sha256, std::string& error);

// Unpack and verify a .eodmap USTAR archive (checks manifest SHA-256 and collision.eodcol).
bool verify_eodmap(const uint8_t* data, size_t len, EodMapPackage& out_pkg, std::string& error);
bool verify_eodmap_file(const std::filesystem::path& path, EodMapPackage& out_pkg,
                        std::string& error);

}  // namespace eod::native_kit
