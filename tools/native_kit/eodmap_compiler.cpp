#include "eodmap_compiler.h"
#include "../../src/custom_map_collision.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <bcrypt.h>
#elif defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#else
#include <openssl/sha.h>
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <random>

namespace nk {
namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

std::string sha256_hex(const std::string &in, std::string &error) {
    unsigned char out[32] = {};
#ifdef __APPLE__
    CC_SHA256(in.data(), static_cast<CC_LONG>(in.size()), out);
#elif defined(_WIN32)
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) {
        error = "BCryptOpenAlgorithmProvider failed";
        return {};
    }
    NTSTATUS st = BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0);
    if (st == 0 && !in.empty()) {
        st = BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char *>(in.data())),
                            static_cast<ULONG>(in.size()), 0);
    }
    if (st == 0) st = BCryptFinishHash(hash, out, sizeof(out), 0);
    if (hash) BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (st != 0) {
        error = "BCrypt SHA-256 hash failed";
        return {};
    }
#else
    SHA256(reinterpret_cast<const unsigned char *>(in.data()), in.size(), out);
#endif
    static constexpr char kHex[] = "0123456789abcdef";
    std::string hex;
    hex.reserve(64);
    for (unsigned char b : out) {
        hex.push_back(kHex[b >> 4]);
        hex.push_back(kHex[b & 15]);
    }
    return hex;
}

void append_u32(std::string &out, uint32_t v) {
    out.push_back(char(v & 0xFFu));
    out.push_back(char((v >> 8) & 0xFFu));
    out.push_back(char((v >> 16) & 0xFFu));
    out.push_back(char((v >> 24) & 0xFFu));
}

void append_f32(std::string &out, float f) {
    uint32_t u = 0;
    std::memcpy(&u, &f, 4);
    append_u32(out, u);
}

std::string ustar_header(const std::string &name, size_t size) {
    std::string h(512, '\0');
    std::memcpy(h.data(), name.data(), std::min<size_t>(name.size(), 99));
    std::snprintf(h.data() + 100, 8, "%07o", 0644);
    std::snprintf(h.data() + 108, 8, "%07o", 0);
    std::snprintf(h.data() + 116, 8, "%07o", 0);
    std::snprintf(h.data() + 124, 12, "%011llo", static_cast<unsigned long long>(size));
    std::snprintf(h.data() + 136, 12, "%011o", 0);
    std::memset(h.data() + 148, ' ', 8);
    h[156] = '0';
    std::memcpy(h.data() + 257, "ustar", 6);
    std::memcpy(h.data() + 263, "00", 2);
    unsigned sum = 0;
    for (unsigned char c : h) sum += c;
    std::snprintf(h.data() + 148, 7, "%06o", sum);
    h[154] = '\0';
    h[155] = ' ';
    return h;
}

std::string build_glb(const std::vector<eod::physics::MapPoint> &verts,
                      const std::vector<eod::physics::MapPoint> &cols,
                      const std::vector<uint32_t> &indices) {
    if (verts.empty()) {
        Json doc = {{"asset", {{"version", "2.0"}}}, {"scene", 0}, {"scenes", {Json::object()}}};
        std::string j = doc.dump(-1, ' ', true);
        while (j.size() % 4 != 0) j.push_back(' ');
        std::string glb = "glTF";
        append_u32(glb, 2u);
        append_u32(glb, static_cast<uint32_t>(20 + j.size()));
        append_u32(glb, static_cast<uint32_t>(j.size()));
        glb += "JSON";
        glb += j;
        return glb;
    }

    const size_t pos_bytes = verts.size() * 12u;
    const size_t col_bytes = cols.size() * 12u;
    const size_t idx_bytes = indices.size() * 4u;
    std::string bin;
    bin.reserve(pos_bytes + col_bytes + idx_bytes);

    eod::physics::MapPoint pmin = verts[0], pmax = verts[0];
    for (const auto &v : verts) {
        for (int k = 0; k < 3; ++k) {
            pmin[k] = std::min(pmin[k], v[k]);
            pmax[k] = std::max(pmax[k], v[k]);
            append_f32(bin, v[k]);
        }
    }
    for (const auto &c : cols) {
        for (int k = 0; k < 3; ++k) append_f32(bin, std::clamp(c[k], 0.0f, 1.0f));
    }
    for (uint32_t idx : indices) append_u32(bin, idx);

    Json doc = {
        {"asset", {{"version", "2.0"}}},
        {"scene", 0},
        {"scenes", {{{"nodes", {0}}}}},
        {"nodes", {{{"mesh", 0}}}},
        {"meshes", {{{"primitives", {{{"attributes", {{"POSITION", 0}, {"COLOR_0", 1}}}, {"indices", 2}, {"material", 0}}}}}}},
        {"materials", {{{"doubleSided", true}, {"pbrMetallicRoughness", {{"metallicFactor", 0}}}}}},
        {"buffers", {{{"byteLength", bin.size()}}}},
        {"bufferViews", {
            {{"buffer", 0}, {"byteOffset", 0}, {"byteLength", pos_bytes}},
            {{"buffer", 0}, {"byteOffset", pos_bytes}, {"byteLength", col_bytes}},
            {{"buffer", 0}, {"byteOffset", pos_bytes + col_bytes}, {"byteLength", idx_bytes}},
        }},
        {"accessors", {
            {{"bufferView", 0}, {"componentType", 5126}, {"count", verts.size()}, {"type", "VEC3"},
             {"min", {pmin[0], pmin[1], pmin[2]}}, {"max", {pmax[0], pmax[1], pmax[2]}}},
            {{"bufferView", 1}, {"componentType", 5126}, {"count", cols.size()}, {"type", "VEC3"}},
            {{"bufferView", 2}, {"componentType", 5125}, {"count", indices.size()}, {"type", "SCALAR"}},
        }},
    };
    std::string j = doc.dump(-1, ' ', true);
    while (j.size() % 4 != 0) j.push_back(' ');

    std::string glb = "glTF";
    append_u32(glb, 2u);
    append_u32(glb, static_cast<uint32_t>(12u + 8u + j.size() + 8u + bin.size()));
    append_u32(glb, static_cast<uint32_t>(j.size()));
    glb += "JSON";
    glb += j;
    append_u32(glb, static_cast<uint32_t>(bin.size()));
    glb.append("BIN\0", 4);
    glb += bin;
    return glb;
}

} // namespace

CompileResult compile_eodmap(const CompileInput &in, const std::filesystem::path &output_path) {
    const auto t0 = std::chrono::steady_clock::now();
    CompileResult res;
    res.output_path = output_path.string();

    if (in.index_count % 3u != 0u) {
        res.error = "Index count must be a multiple of 3";
        return res;
    }
    if (in.vertex_count > 0u && (!in.positions_xyz || !in.colors_rgb)) {
        res.error = "Missing vertex positions or colors buffer";
        return res;
    }
    if (in.index_count > 0u && !in.indices) {
        res.error = "Missing index buffer";
        return res;
    }

    std::vector<eod::physics::MapPoint> verts(in.vertex_count);
    std::vector<eod::physics::MapPoint> cols(in.vertex_count);
    for (uint32_t i = 0; i < in.vertex_count; ++i) {
        for (int k = 0; k < 3; ++k) {
            const float p = in.positions_xyz[size_t(i) * 3u + k];
            const float c = in.colors_rgb[size_t(i) * 3u + k];
            if (!std::isfinite(p) || !std::isfinite(c)) {
                res.error = "Non-finite vertex attribute";
                return res;
            }
            verts[i][k] = p;
            cols[i][k] = std::clamp(c, 0.0f, 1.0f);
        }
    }

    std::vector<uint32_t> indices(in.indices, in.indices + in.index_count);
    for (uint32_t idx : indices) {
        if (idx >= in.vertex_count) {
            res.error = "Out-of-range triangle index";
            return res;
        }
    }

    eod::physics::CustomMapCollision bvh;
    if (!bvh.build(verts, indices)) {
        res.error = "CustomMapCollision BVH build failed (degenerate/invalid mesh)";
        return res;
    }

    Json spawns = {
        {"grid_starts", Json::array()},
        {"battle_respawns", Json::array()},
        {"checkpoints", Json::array()},
        {"finish_gates", Json::array()},
        {"ai_waypoints", Json::array()},
    };
    for (const auto &sp : in.spawns) {
        if (sp.role == "navigation_route" && !spawns.contains(sp.role)) {
            spawns[sp.role] = Json::array();
        }
        if (!spawns.contains(sp.role)) continue;
        double len = std::hypot(sp.normal[0], sp.normal[1], sp.normal[2]);
        std::array<double, 3> n = sp.normal;
        if (!(len > 0.999 && len < 1.001)) n = {0.0, 1.0, 0.0};
        spawns[sp.role].push_back({
            {"position", {sp.position[0], sp.position[1], sp.position[2]}},
            {"normal", {n[0], n[1], n[2]}},
            {"heading_deg", std::isfinite(sp.heading_deg) ? sp.heading_deg : 0.0},
        });
    }
    if (in.replace_retail_spawns &&
        spawns["grid_starts"].empty() && spawns["battle_respawns"].empty()) {
        res.error = "Place a start gate or respawn before compiling a replacement .eodmap";
        return res;
    }

    if (spawns.contains("navigation_route")) {
        const auto &route = spawns["navigation_route"];
        if (route.size() < 3 || route.size() > 4096) {
            res.error = "A navigation route needs 3 to 4096 waypoints";
            return res;
        }
        for (size_t i = 0; i < route.size(); ++i) {
            const auto a = route[i]["position"].get<std::array<double, 3>>();
            const auto b = route[(i + 1) % route.size()]["position"].get<std::array<double, 3>>();
            if (!std::isfinite(a[1]) || !std::isfinite(a[0]) || !std::isfinite(a[2]) ||
                std::hypot(a[0] - b[0], a[2] - b[2]) < 0.01) {
                res.error = "Invalid waypoint in the navigation route";
                return res;
            }
        }
    }

    const std::string spawns_s = spawns.dump(-1, ' ', true);
    const std::string glb_s = build_glb(verts, cols, indices);

    const bool has_surfaces = (in.tri_surfaces != nullptr && !indices.empty());
    std::string col_s(has_surfaces ? "EODCOL2\0" : "EODCOL1\0", 8);
    col_s.reserve(16u + verts.size() * 12u + indices.size() * 4u + (has_surfaces ? indices.size() / 3u : 0u));
    append_u32(col_s, static_cast<uint32_t>(verts.size()));
    append_u32(col_s, static_cast<uint32_t>(indices.size()));
    for (const auto &v : verts) {
        for (float f : v) append_f32(col_s, f);
    }
    for (uint32_t idx : indices) append_u32(col_s, idx);
    if (has_surfaces) {
        col_s.append(reinterpret_cast<const char *>(in.tri_surfaces), indices.size() / 3u);
    }

    Json manifest = {
        {"version", 1},
        {"title", in.title.empty() ? "Untitled Track" : in.title},
        {"author", in.author},
        {"base_arena", in.base_arena.empty() ? "AFTON" : in.base_arena},
        {"replace_retail_spawns", in.replace_retail_spawns},
        {"validated", false},
    };
    if (!in.visual_track.empty()) manifest["visual_track"] = in.visual_track;
    const std::string manifest_canon = manifest.dump(-1, ' ', true);

    std::string digest_in;
    auto push_part = [&](const std::string &s) {
        uint64_t len = s.size();
        for (int b = 0; b < 8; ++b) digest_in.push_back(char((len >> (8 * b)) & 0xFFu));
        digest_in.append(s.data(), s.size());
    };
    push_part(manifest_canon);
    push_part(spawns_s);
    push_part(glb_s);
    push_part(col_s);

    std::string sha_err;
    const std::string content_sha = sha256_hex(digest_in, sha_err);
    if (content_sha.empty()) {
        res.error = sha_err;
        return res;
    }
    manifest["sha256"] = content_sha;
    const std::string manifest_s = manifest.dump(-1, ' ', true);

    std::string tar;
    tar.reserve(4096 + spawns_s.size() + glb_s.size() + col_s.size() + manifest_s.size());
    auto push_tar = [&](const std::string &name, const std::string &body) {
        tar += ustar_header(name, body.size());
        tar += body;
        while (tar.size() % 512u != 0u) tar.push_back('\0');
    };
    push_tar("manifest.json", manifest_s);
    push_tar("spawns.json", spawns_s);
    push_tar("scene.glb", glb_s);
    push_tar("collision.eodcol", col_s);
    tar.append(1024, '\0');

    constexpr size_t kLimit = 256u << 20;
    if (tar.size() > kLimit) {
        res.error = "Compiled .eodmap exceeds 256 MiB package limit";
        return res;
    }

    std::error_code ec;
    fs::create_directories(output_path.parent_path(), ec);
    const fs::path tmp_path = output_path.string() + ".tmp." + std::to_string(std::random_device{}());
    {
        std::ofstream out(tmp_path, std::ios::binary);
        out.write(tar.data(), static_cast<std::streamsize>(tar.size()));
        out.close();
        if (!out) {
            fs::remove(tmp_path, ec);
            res.error = "Failed writing temporary .eodmap file";
            return res;
        }
    }
    fs::rename(tmp_path, output_path, ec);
    if (ec) {
        fs::remove(output_path, ec);
        ec.clear();
        fs::rename(tmp_path, output_path, ec);
        if (ec) {
            fs::remove(tmp_path, ec);
            res.error = "Failed atomic rename of .eodmap: " + ec.message();
            return res;
        }
    }

    const auto t1 = std::chrono::steady_clock::now();
    res.ok = true;
    res.sha256 = content_sha;
    res.vertex_count = in.vertex_count;
    res.triangle_count = in.index_count / 3u;
    res.elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    return res;
}

CompileResult compile_blank_test_track(const std::filesystem::path &output_path,
                                       float half_extent_m,
                                       const std::string &title,
                                       const std::string &base_arena) {
    const float H = std::clamp(half_extent_m, 100.0f, 4000.0f);
    constexpr int kCells = 20; // 20x20 coarse cells (e.g. 50m tiles on 1000x1000m arena -> zero tri bloat, crisp grid)
    const float step = (2.0f * H) / float(kCells);

    std::vector<float> pos;
    std::vector<float> col;
    std::vector<uint32_t> idx;
    pos.reserve(size_t(kCells) * kCells * 4u * 3u);
    col.reserve(size_t(kCells) * kCells * 4u * 3u);
    idx.reserve(size_t(kCells) * kCells * 6u);

    uint32_t vbase = 0;
    for (int z = 0; z < kCells; ++z) {
        const float z0 = -H + z * step;
        const float z1 = z0 + step;
        for (int x = 0; x < kCells; ++x) {
            const float x0 = -H + x * step;
            const float x1 = x0 + step;
            const bool light = ((x + z) & 1) == 0;
            const float c = light ? 0.72f : 0.46f;
            const float quad[12] = {x0, 0.f, z0, x1, 0.f, z0, x1, 0.f, z1, x0, 0.f, z1};
            for (float f : quad) pos.push_back(f);
            for (int k = 0; k < 12; ++k) col.push_back(c);
            idx.push_back(vbase + 0); idx.push_back(vbase + 2); idx.push_back(vbase + 1);
            idx.push_back(vbase + 0); idx.push_back(vbase + 3); idx.push_back(vbase + 2);
            vbase += 4u;
        }
    }

    CompileInput in{};
    in.title = title;
    in.author = "EOD Native Kit";
    in.base_arena = base_arena;
    in.replace_retail_spawns = true;
    in.positions_xyz = pos.data();
    in.colors_rgb = col.data();
    in.vertex_count = vbase;
    in.indices = idx.data();
    in.index_count = static_cast<uint32_t>(idx.size());

    // 4 clean grid starts facing +Z
    for (int s = 0; s < 4; ++s) {
        CompileSpawn sp{};
        sp.role = "grid_starts";
        sp.position = {(s % 2 == 0 ? -3.5 : 3.5), 0.1, -20.0 - (s / 2) * 10.0};
        sp.normal = {0.0, 1.0, 0.0};
        sp.heading_deg = 0.0;
        in.spawns.push_back(sp);
    }
    return compile_eodmap(in, output_path);
}

} // namespace nk
