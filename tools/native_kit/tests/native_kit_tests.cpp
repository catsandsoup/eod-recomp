#include "native_kit/eodcol_bvh.hpp"
#include "native_kit/otsr_index.hpp"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace eod::native_kit;

namespace {

int g_pass = 0;
int g_fail = 0;

void check(bool cond, const char* expr, const char* test_name, int line) {
    if (cond) {
        ++g_pass;
    } else {
        ++g_fail;
        std::cerr << "FAIL [" << test_name << ":" << line << "] " << expr << '\n';
    }
}

#define EXPECT(cond) check((cond), #cond, __func__, __LINE__)

void push_u32_le(std::vector<uint8_t>& buf, uint32_t v) {
    buf.push_back(static_cast<uint8_t>(v & 0xFFu));
    buf.push_back(static_cast<uint8_t>((v >> 8) & 0xFFu));
    buf.push_back(static_cast<uint8_t>((v >> 16) & 0xFFu));
    buf.push_back(static_cast<uint8_t>((v >> 24) & 0xFFu));
}

struct SynthMember {
    std::string name;
    std::string fourcc;
    uint32_t version;
    uint32_t size;
    uint32_t offset;
    uint32_t crc;
};

std::vector<uint8_t> build_synthetic_otsr_v6(const std::vector<SynthMember>& members) {
    const uint32_t dir_offset = 0x28;
    const uint32_t dir_size = static_cast<uint32_t>(members.size() * 0x44);
    const uint32_t total_size = dir_offset + dir_size + 64;

    std::vector<uint8_t> buf;
    buf.reserve(total_size);
    buf.insert(buf.end(), {'0', 'T', 'S', 'R'});
    push_u32_le(buf, 0x28);                                  // hdr_size
    push_u32_le(buf, 6);                                     // version
    push_u32_le(buf, total_size);                            // total_size
    push_u32_le(buf, 0x40ABCDEFu);                           // build_time
    push_u32_le(buf, dir_offset);                            // dir_offset
    push_u32_le(buf, static_cast<uint32_t>(members.size())); // entry_count
    push_u32_le(buf, dir_size);                              // extract_block
    push_u32_le(buf, 0);                                     // unk
    push_u32_le(buf, 0x12345678u);                           // hdr_crc

    for (const auto& m : members) {
        uint8_t entry[0x44]{};
        std::memcpy(entry, m.name.data(), std::min<size_t>(m.name.size(), 31));
        // 0TSR stores 4CC reversed
        entry[0x20] = static_cast<uint8_t>(m.fourcc[3]);
        entry[0x21] = static_cast<uint8_t>(m.fourcc[2]);
        entry[0x22] = static_cast<uint8_t>(m.fourcc[1]);
        entry[0x23] = static_cast<uint8_t>(m.fourcc[0]);
        auto put_u32 = [&](size_t off, uint32_t v) {
            entry[off] = static_cast<uint8_t>(v & 0xFFu);
            entry[off + 1] = static_cast<uint8_t>((v >> 8) & 0xFFu);
            entry[off + 2] = static_cast<uint8_t>((v >> 16) & 0xFFu);
            entry[off + 3] = static_cast<uint8_t>((v >> 24) & 0xFFu);
        };
        put_u32(0x24, m.version);
        put_u32(0x28, m.size);
        put_u32(0x2C, m.offset);
        put_u32(0x30, m.crc);
        buf.insert(buf.end(), entry, entry + sizeof(entry));
    }
    buf.resize(total_size, 0u);
    return buf;
}

std::vector<uint8_t> build_synthetic_otsr_v2(const std::vector<SynthMember>& members) {
    const uint32_t dir_offset = 0x18;
    const uint32_t dir_size = static_cast<uint32_t>(members.size() * 0x38);
    const uint32_t total_size = dir_offset + dir_size + 32;

    std::vector<uint8_t> buf;
    buf.reserve(total_size);
    buf.insert(buf.end(), {'0', 'T', 'S', 'R'});
    push_u32_le(buf, 2);                                     // v2 marker
    push_u32_le(buf, 0);                                     // reserved
    push_u32_le(buf, total_size);                            // total_size
    push_u32_le(buf, 0x3D112233u);                           // build_time
    push_u32_le(buf, static_cast<uint32_t>(members.size())); // entry_count

    for (const auto& m : members) {
        uint8_t entry[0x38]{};
        std::memcpy(entry, m.name.data(), std::min<size_t>(m.name.size(), 35));
        entry[0x24] = static_cast<uint8_t>(m.fourcc[3]);
        entry[0x25] = static_cast<uint8_t>(m.fourcc[2]);
        entry[0x26] = static_cast<uint8_t>(m.fourcc[1]);
        entry[0x27] = static_cast<uint8_t>(m.fourcc[0]);
        entry[0x28] = static_cast<uint8_t>(m.version & 0xFFu);
        entry[0x2C] = static_cast<uint8_t>(m.size & 0xFFu);
        entry[0x2D] = static_cast<uint8_t>((m.size >> 8) & 0xFFu);
        entry[0x2E] = static_cast<uint8_t>((m.size >> 16) & 0xFFu);
        entry[0x2F] = static_cast<uint8_t>((m.size >> 24) & 0xFFu);
        buf.insert(buf.end(), entry, entry + sizeof(entry));
    }
    buf.resize(total_size, 0u);
    return buf;
}

void test_otsr_v6_and_v2() {
    const std::vector<SynthMember> members = {
        {"arena.grf", "GRAF", 1, 1024, 0x200, 0x11111111u},
        {"arena.sol", "SCOL", 2, 2048, 0x600, 0x22222222u},
        {"race.ild", "ILIN", 1, 512, 0xE00, 0x33333333u},
        {"arena.lay", "LAYT", 3, 256, 0x1000, 0x44444444u},
        {"grandstand.mdl", "MODL", 4, 4096, 0x1100, 0x55555555u},
        {"dirt.tex", "TXTR", 5, 8192, 0x2100, 0x66666666u},
        {"events.evs", "EVSE", 1, 128, 0x4100, 0x77777777u},
    };
    const auto v6 = build_synthetic_otsr_v6(members);
    OtsrCatalogEntry out;
    std::string err;
    EXPECT(parse_otsr_bytes(v6.data(), v6.size(), out, err));
    EXPECT(out.archive_version == 6);
    EXPECT(out.members.size() == 7);
    EXPECT(out.members[0].name == "arena.grf" && out.members[0].type == "GRAF" &&
           out.members[0].size == 1024);
    EXPECT(out.members[1].type == "SCOL" && out.members[1].size == 2048);
    EXPECT(out.members[2].type == "ILIN" && out.members[2].size == 512);
    EXPECT(out.members[3].type == "LAYT" && out.members[3].size == 256);
    EXPECT(out.members[4].type == "MODL" && out.members[4].size == 4096);
    EXPECT(out.members[5].type == "TXTR" && out.members[5].size == 8192);
    EXPECT(out.members[6].type == "EVSE" && out.members[6].size == 128);

    const auto v2 = build_synthetic_otsr_v2({{"track.grf", "GRAF", 1, 777, 0, 0}});
    OtsrCatalogEntry out_v2;
    EXPECT(parse_otsr_bytes(v2.data(), v2.size(), out_v2, err));
    EXPECT(out_v2.archive_version == 2);
    EXPECT(out_v2.members.size() == 1);
    EXPECT(out_v2.members[0].name == "track.grf" && out_v2.members[0].type == "GRAF" &&
           out_v2.members[0].size == 777);

    // Invalid magic rejected
    uint8_t bad[16] = {'B', 'A', 'D', '!'};
    EXPECT(!parse_otsr_bytes(bad, sizeof(bad), out, err));
}

void test_otsr_directory_scan_and_json() {
    const auto tmp = std::filesystem::temp_directory_path() / "eod_native_kit_test_trk";
    std::error_code ec;
    std::filesystem::remove_all(tmp, ec);
    std::filesystem::create_directories(tmp, ec);

    const auto a = build_synthetic_otsr_v6({{"alpha.grf", "GRAF", 1, 300, 0x100, 0}});
    const auto b = build_synthetic_otsr_v6({{"beta.sol", "SCOL", 2, 600, 0x100, 0},
                                            {"beta.ild", "ILIN", 1, 900, 0x400, 0}});
    {
        std::ofstream fa(tmp / "ALPHA.TRK", std::ios::binary);
        fa.write(reinterpret_cast<const char*>(a.data()), static_cast<std::streamsize>(a.size()));
        std::ofstream fb(tmp / "beta.trk", std::ios::binary);
        fb.write(reinterpret_cast<const char*>(b.data()), static_cast<std::streamsize>(b.size()));
        std::ofstream fn(tmp / "ignore.txt", std::ios::binary);
        fn << "not a trk";
    }

    std::vector<std::string> errors;
    const auto catalog = scan_trk_directory(tmp, &errors);
    EXPECT(errors.empty());
    EXPECT(catalog.size() == 2);

    const std::string json = catalog_to_json(catalog, 1.25);
    EXPECT(json.find("\"track_count\":2") != std::string::npos);
    EXPECT(json.find("\"type\":\"GRAF\"") != std::string::npos);
    EXPECT(json.find("\"type\":\"SCOL\"") != std::string::npos);
    EXPECT(json.find("\"type\":\"ILIN\"") != std::string::npos);

    std::filesystem::remove_all(tmp, ec);
}

void test_bvh_ray_and_ground_queries() {
    // Build a multi-surface mesh:
    // 1) Lower flat floor at y = 0, x in [-10, 10], z in [-10, 10]
    // 2) Upper platform at y = 5, x in [0, 4], z in [0, 4]
    // 3) Sloped ramp from (x=-6, y=0) to (x=-2, y=4), z in [-2, 2]
    // 4) Extra subdivided grid (10x10 quads = 200 tris) at y = -5 to exercise deep BVH splitting
    EodColMesh mesh;
    auto add_quad = [&](Vec3 a, Vec3 b, Vec3 c, Vec3 d) {
        const uint32_t base = static_cast<uint32_t>(mesh.vertices.size());
        mesh.vertices.push_back(a);
        mesh.vertices.push_back(b);
        mesh.vertices.push_back(c);
        mesh.vertices.push_back(d);
        mesh.indices.insert(mesh.indices.end(), {base, base + 1, base + 2, base, base + 2, base + 3});
    };

    add_quad({-10, 0, -10}, {-10, 0, 10}, {10, 0, 10}, {10, 0, -10});
    add_quad({0, 5, 0}, {0, 5, 4}, {4, 5, 4}, {4, 5, 0});
    add_quad({-6, 0, -2}, {-6, 0, 2}, {-2, 4, 2}, {-2, 4, -2});

    for (int gx = 0; gx < 10; ++gx) {
        for (int gz = 0; gz < 10; ++gz) {
            float x0 = -10.0f + gx * 2.0f;
            float z0 = -10.0f + gz * 2.0f;
            add_quad({x0, -5, z0}, {x0, -5, z0 + 2}, {x0 + 2, -5, z0 + 2}, {x0 + 2, -5, z0});
        }
    }

    TriangleBvh bvh;
    EXPECT(bvh.build(mesh));
    EXPECT(bvh.triangle_count() == 206);
    EXPECT(bvh.node_count() > 10);

    // Ray straight down onto upper platform (y=5)
    RayHit rhit;
    EXPECT(bvh.raycast({2.0f, 10.0f, 2.0f}, {0.0f, -1.0f, 0.0f}, 50.0f, rhit));
    EXPECT(std::fabs(rhit.t - 5.0f) < 1e-4f);
    EXPECT(std::fabs(rhit.point.y - 5.0f) < 1e-4f);

    // Ray straight down onto sloped ramp at x = -4 (midpoint -> y = 2)
    EXPECT(bvh.raycast({-4.0f, 10.0f, 0.0f}, {0.0f, -1.0f, 0.0f}, 50.0f, rhit));
    EXPECT(std::fabs(rhit.point.y - 2.0f) < 1e-4f);

    // Ray outside bounds misses
    EXPECT(!bvh.raycast({50.0f, 10.0f, 50.0f}, {0.0f, -1.0f, 0.0f}, 50.0f, rhit));

    // Ground query above upper platform picks y=5 (highest beneath top=8)
    GroundHit ghit;
    EXPECT(bvh.ground({2.0f, 8.0f, 2.0f}, -10.0f, ghit));
    EXPECT(std::fabs(ghit.y - 5.0f) < 1e-4f);
    EXPECT(ghit.normal.y > 0.99f);

    // Ground query below upper platform (top=4) picks y=0 floor (not y=5, not y=-5)
    EXPECT(bvh.ground({2.0f, 4.0f, 2.0f}, -10.0f, ghit));
    EXPECT(std::fabs(ghit.y - 0.0f) < 1e-4f);

    // Ground query clamped by bottom=1.0 misses y=0 floor
    EXPECT(!bvh.ground({2.0f, 4.0f, 2.0f}, 1.0f, ghit));

    // Ground query on ramp at x=-3 -> y=3
    EXPECT(bvh.ground({-3.0f, 10.0f, 0.0f}, -1.0f, ghit));
    EXPECT(std::fabs(ghit.y - 3.0f) < 1e-4f);
    EXPECT(std::fabs(ghit.normal.y - std::sqrt(0.5f)) < 1e-3f);
}

void test_eodcol_roundtrip() {
    EodColMesh mesh;
    mesh.vertices = {{0.0f, 0.0f, 0.0f}, {1.5f, 2.25f, -3.5f}, {4.0f, 0.0f, 1.0f}};
    mesh.indices = {0, 1, 2};

    const auto raw = write_eodcol(mesh);
    EXPECT(raw.size() == 16 + 3 * 12 + 3 * 4);
    EXPECT(std::memcmp(raw.data(), "EODCOL1\0", 8) == 0);

    EodColMesh decoded;
    std::string err;
    EXPECT(read_eodcol(raw.data(), raw.size(), decoded, err));
    EXPECT(decoded.vertices.size() == 3);
    EXPECT(decoded.indices.size() == 3);
    EXPECT(decoded.vertices[1].x == 1.5f && decoded.vertices[1].y == 2.25f &&
           decoded.vertices[1].z == -3.5f);
    EXPECT(decoded.indices[2] == 2);

    // Truncation rejected
    EXPECT(!read_eodcol(raw.data(), raw.size() - 4, decoded, err));
    // Bad magic rejected
    auto bad = raw;
    bad[0] = 'X';
    EXPECT(!read_eodcol(bad.data(), bad.size(), decoded, err));
}

void test_sha256_known_vectors() {
    // NIST FIPS 180-4 test vectors
    EXPECT(sha256_hex("") ==
           "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    EXPECT(sha256_hex("abc") ==
           "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    EXPECT(sha256_hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
           "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    std::string million_a(1000000, 'a');
    EXPECT(sha256_hex(million_a) ==
           "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
}

void test_eodmap_roundtrip_and_tamper() {
    EodColMesh mesh;
    mesh.vertices = {{-5, 0, -5}, {-5, 0, 5}, {5, 0, 5}, {5, 0, -5}};
    mesh.indices = {0, 1, 2, 0, 2, 3};

    EodMapPackage pkg;
    pkg.manifest.version = 1;
    pkg.manifest.title = "Scrapyard Bowl";
    pkg.manifest.author = "Creator";
    pkg.manifest.base_arena = "SCRAPYARD";
    pkg.manifest.replace_retail_spawns = true;
    pkg.manifest.validated = false;

    const std::string spawns_str =
        "{\"ai_waypoints\":[],\"battle_respawns\":[],\"checkpoints\":[],\"finish_gates\":[],"
        "\"grid_starts\":[{\"heading_deg\":0,\"normal\":[0,1,0],\"position\":[0,0.5,0]}]}";
    pkg.spawns_json.assign(spawns_str.begin(), spawns_str.end());
    pkg.scene_glb = {'g', 'l', 'T', 'F', 2, 0, 0, 0, 12, 0, 0, 0};
    pkg.collision_eodcol = write_eodcol(mesh);

    // Check canonical manifest JSON matches Python json.dumps(..., sort_keys=True, separators=(",",":"))
    const std::string expected_meta =
        "{\"author\":\"Creator\",\"base_arena\":\"SCRAPYARD\",\"replace_retail_spawns\":true,"
        "\"title\":\"Scrapyard Bowl\",\"validated\":false,\"version\":1}";
    EXPECT(serialize_manifest_json(pkg.manifest, false) == expected_meta);

    std::vector<uint8_t> tar_bytes;
    std::string sha, err;
    EXPECT(pack_eodmap(pkg, tar_bytes, sha, err));
    EXPECT(sha.size() == 64);

    // Verify round-trip
    EodMapPackage unpacked;
    EXPECT(verify_eodmap(tar_bytes.data(), tar_bytes.size(), unpacked, err));
    EXPECT(unpacked.manifest.title == "Scrapyard Bowl");
    EXPECT(unpacked.manifest.base_arena == "SCRAPYARD");
    EXPECT(unpacked.manifest.sha256 == sha);
    EXPECT(unpacked.collision_eodcol == pkg.collision_eodcol);

    // Verify tampered payload fails SHA-256 verification
    auto tampered = tar_bytes;
    // Flip a byte in spawns.json payload (block 0 = manifest hdr, block 1 = manifest data,
    // block 2 = spawns hdr, block 3 = spawns data)
    tampered[512 * 3 + 5] ^= 0x01u;
    EXPECT(!verify_eodmap(tampered.data(), tampered.size(), unpacked, err));
    EXPECT(err.find("SHA-256 mismatch") != std::string::npos);
}

}  // namespace

int main() {
    test_otsr_v6_and_v2();
    test_otsr_directory_scan_and_json();
    test_bvh_ray_and_ground_queries();
    test_eodcol_roundtrip();
    test_sha256_known_vectors();
    test_eodmap_roundtrip_and_tamper();

    std::cout << "native_kit_tests: PASS=" << g_pass << " FAIL=" << g_fail << '\n';
    return g_fail == 0 ? 0 : 1;
}
