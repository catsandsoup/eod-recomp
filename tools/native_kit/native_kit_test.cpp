#include "0tsr.h"
#include "asset_library.h"
#include "eodmap_compiler.h"
#include "graf_vif.h"
#include "native_kit_api.h"
#include "tex_decode.h"
#include "../../runtime/vfs/custom_map.h"
#include "../../tools/editor/third_party/nlohmann/json.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <vector>

namespace {

namespace fs = std::filesystem;
int g_failures = 0;

#define CHECK(expr)                                                                       \
    do {                                                                                  \
        if (!(expr)) {                                                                    \
            std::fprintf(stderr, "native_kit_test line %d CHECK FAILED: %s\n", __LINE__,  \
                         #expr);                                                          \
            ++g_failures;                                                                 \
        }                                                                                 \
    } while (0)

void push_u32(std::vector<uint8_t> &b, uint32_t v) {
    b.push_back(uint8_t(v & 0xFF));
    b.push_back(uint8_t((v >> 8) & 0xFF));
    b.push_back(uint8_t((v >> 16) & 0xFF));
    b.push_back(uint8_t((v >> 24) & 0xFF));
}

void push_u16(std::vector<uint8_t> &b, uint16_t v) {
    b.push_back(uint8_t(v & 0xFF));
    b.push_back(uint8_t((v >> 8) & 0xFF));
}

void push_f32(std::vector<uint8_t> &b, float f) {
    uint32_t v = 0;
    std::memcpy(&v, &f, 4);
    push_u32(b, v);
}

std::vector<uint8_t> make_modl_triangle_fixture() {
    // 0x58 header + 4 slot pointers (1 slot + 3 empty) -> rec_tbl at 0x68, no records
    std::vector<uint8_t> m(0x68, 0u);
    auto set_u32 = [&](size_t o, uint32_t v) { std::memcpy(m.data() + o, &v, 4); };
    set_u32(0x00, 9u);
    set_u32(0x04, 0x58u);
    set_u32(0x08, 1u);
    set_u32(0x10, 0u);
    set_u32(0x14, 0x68u);
    for (int s = 0; s < 4; ++s) set_u32(0x58 + s * 4, 0xE3E3E3E3u);

    const uint32_t part_off = static_cast<uint32_t>(m.size());
    set_u32(0x58, part_off);

    std::vector<uint8_t> vif;
    // STCYCL wl=1, cl=3 -> 0x01000103
    push_u32(vif, 0x01000103u);
    // UNPACK V1-32 @0 (n=1): count = 3 | 0x8000 = 0x8003
    push_u32(vif, 0x60010000u);
    push_u32(vif, 0x8003u);
    // UNPACK V4-32 @2 stride 3 -> write pos directly as floats for vertices 0,1,2:
    // v0=(0,0,0), v1=(0,0,4), v2=(4,0,0) -> (at VU mem 2, 5, 8)
    push_u32(vif, 0x6C034002u);
    push_f32(vif, 0.f); push_f32(vif, 0.f); push_f32(vif, 0.f); push_f32(vif, 1.f);
    push_f32(vif, 0.f); push_f32(vif, 0.f); push_f32(vif, 4.f); push_f32(vif, 1.f);
    push_f32(vif, 4.f); push_f32(vif, 0.f); push_f32(vif, 0.f); push_f32(vif, 1.f);
    // UNPACK V4-8 usn @1 stride 3 -> normals (0,+1,0) => bytes (128, 255, 128, 0)
    push_u32(vif, 0x6A034001u);
    for (int i = 0; i < 3; ++i) {
        vif.push_back(128u); vif.push_back(255u); vif.push_back(128u); vif.push_back(0u);
    }
    // STCYCL wl=1, cl=1 + UNPACK V4-32 @199 offset=(0, 2.5, 0, 0)
    push_u32(vif, 0x01000101u);
    push_u32(vif, 0x6C0100C7u);
    push_f32(vif, 0.f); push_f32(vif, 2.5f); push_f32(vif, 0.f); push_f32(vif, 0.f);
    // MSCAL 0x5C
    push_u32(vif, 0x1400005Cu);

    const uint32_t part_size = 0x38u + static_cast<uint32_t>(vif.size());
    std::vector<uint8_t> part(0x38, 0u);
    std::memcpy(part.data(), "4SPS", 4);
    std::memcpy(part.data() + 4, &part_size, 4);
    std::memcpy(part.data() + 8, "cone_albedo", 11);
    m.insert(m.end(), part.begin(), part.end());
    m.insert(m.end(), vif.begin(), vif.end());
    return m;
}

std::vector<uint8_t> make_tex_rgba32(uint32_t w, uint32_t h) {
    std::vector<uint8_t> blob(128u + size_t(w) * h * 4u, 0u);
    auto set_u32 = [&](size_t o, uint32_t v) { std::memcpy(blob.data() + o, &v, 4); };
    set_u32(0, w);
    set_u32(4, h);
    set_u32(8, 1u);   // levels
    set_u32(12, 3u);  // kind 3 = RGBA32
    set_u32(24, 0u);  // pal
    set_u32(28, 128u);
    for (size_t i = 0; i < size_t(w) * h; ++i) {
        blob[128u + i * 4u + 0u] = 200u;
        blob[128u + i * 4u + 1u] = 100u;
        blob[128u + i * 4u + 2u] = 50u;
        blob[128u + i * 4u + 3u] = 255u;
    }
    return blob;
}

struct ArchiveMember {
    std::string name;
    std::string fourcc_rev; // in-file reversed 4CC ("LDOM", " XET")
    std::vector<uint8_t> data;
};

std::vector<uint8_t> build_0tsr_v6(const std::vector<ArchiveMember> &members) {
    const uint32_t dir_off = 0x28u;
    const uint32_t dir_bytes = static_cast<uint32_t>(members.size() * 0x44u);
    uint32_t rel = dir_bytes;
    std::vector<uint8_t> body;
    std::vector<uint8_t> dir(dir_bytes, 0u);
    for (size_t i = 0; i < members.size(); ++i) {
        const auto &m = members[i];
        uint8_t *e = dir.data() + i * 0x44u;
        std::memcpy(e, m.name.data(), std::min<size_t>(m.name.size(), 31u));
        std::memcpy(e + 0x20, m.fourcc_rev.data(), 4);
        const uint32_t ver = 9u;
        const uint32_t sz = static_cast<uint32_t>(m.data.size());
        const uint32_t crc = nk::eod_crc32(m.data.data(), m.data.size());
        std::memcpy(e + 0x24, &ver, 4);
        std::memcpy(e + 0x28, &sz, 4);
        std::memcpy(e + 0x2C, &rel, 4);
        std::memcpy(e + 0x30, &crc, 4);
        rel += sz;
        body.insert(body.end(), m.data.begin(), m.data.end());
    }
    std::vector<uint8_t> out(0x28u, 0u);
    std::memcpy(out.data(), "0TSR", 4);
    const uint32_t hdr_sz = 0x28u, ver = 6u, total = dir_off + rel, cnt = static_cast<uint32_t>(members.size());
    std::memcpy(out.data() + 4, &hdr_sz, 4);
    std::memcpy(out.data() + 8, &ver, 4);
    std::memcpy(out.data() + 12, &total, 4);
    std::memcpy(out.data() + 20, &dir_off, 4);
    std::memcpy(out.data() + 24, &cnt, 4);
    const uint32_t hcrc = nk::eod_crc32(out.data(), 0x24u);
    std::memcpy(out.data() + 0x24, &hcrc, 4);
    out.insert(out.end(), dir.begin(), dir.end());
    out.insert(out.end(), body.begin(), body.end());
    return out;
}

} // namespace

int main() {
    // 1. Exact SLUS_209.10 eod_crc32 vectors (verified against tools/rst0.py)
    CHECK(nk::eod_crc32(nullptr, 0) == 0x96F31F11u);
    const uint8_t four[4] = {'0', 'T', 'S', 'R'};
    CHECK(::nk_crc32(four, 4) == nk::eod_crc32(four, 4));
    const uint32_t c4 = nk::eod_crc32(four, 4);
    const uint32_t w = (uint32_t('0') << 24) | (uint32_t('T') << 16) | (uint32_t('S') << 8) | uint32_t('R');
    CHECK(c4 == w); // Since loop skips 0 bytes after ~w and returns ~(~w) == w!

    // 2. 4K RGBA32 texture decoding support (PS2 1024px cap removed for direct color!)
    auto tex_4k = make_tex_rgba32(4096u, 16u);
    nk::DecodedTexture dec_4k;
    std::string err;
    CHECK(nk::decode_tex_blob(tex_4k.data(), tex_4k.size(), dec_4k, err));
    CHECK(dec_4k.width == 4096u && dec_4k.height == 16u && dec_4k.average_rgb[0] == 200u);

    // 3. Synthetic 0TSR v6 + MODL + 4SPS VIF + CRC check + DLL C-API check
    const fs::path root = fs::temp_directory_path() / "eod_native_kit_test";
    std::error_code ec;
    fs::remove_all(root, ec);
    fs::create_directories(root / "DATA" / "TRACKS", ec);
    fs::create_directories(root / "DATA" / "CAR", ec);
    fs::create_directories(root / "cache", ec);

    auto modl_bytes = make_modl_triangle_fixture();
    auto tex_bytes = make_tex_rgba32(16u, 16u);
    auto trk_bytes = build_0tsr_v6({
        {"cone.mod", "LDOM", modl_bytes},
        {"cone_albedo.tex", " XET", tex_bytes},
    });
    auto car_bytes = build_0tsr_v6({
        {"car.mod", "LDOM", modl_bytes},
    });
    const fs::path trk_path = root / "DATA" / "TRACKS" / "MOCK.TRK";
    const fs::path car_path = root / "DATA" / "CAR" / "MOCKCAR.CAR";
    {
        std::ofstream f(trk_path, std::ios::binary);
        f.write(reinterpret_cast<const char *>(trk_bytes.data()), trk_bytes.size());
    }
    {
        std::ofstream f(car_path, std::ios::binary);
        f.write(reinterpret_cast<const char *>(car_bytes.data()), car_bytes.size());
    }

    nk::Archive0TSR arc;
    CHECK(arc.open(trk_path, err, true));
    CHECK(arc.entries().size() == 2u);

    // Corrupt last byte -> CRC verify MUST reject
    auto bad_trk = trk_bytes;
    bad_trk.back() ^= 0xFFu;
    const fs::path bad_path = root / "bad.trk";
    {
        std::ofstream f(bad_path, std::ios::binary);
        f.write(reinterpret_cast<const char *>(bad_trk.data()), bad_trk.size());
    }
    nk::Archive0TSR bad_arc;
    CHECK(!bad_arc.open(bad_path, err, true));

    // C-ABI model & texture extraction
    char err_buf[256] = {};
    uint32_t part_cnt = 0;
    float bmin[3]{}, bmax[3]{};
    NkModelHandle *mh = nk_extract_archive_model(trk_path.string().c_str(), "cone.mod", 0u, 1,
                                                 &part_cnt, bmin, bmax, err_buf, sizeof(err_buf));
    CHECK(mh != nullptr && part_cnt == 1u);
    if (mh) {
        NkPartView pv{};
        CHECK(nk_model_part_view(mh, 0u, &pv) == 1);
        CHECK(pv.vertex_count == 3u && pv.index_count == 3u);
        // Offset y = +2.5 applied natively from qword 199
        CHECK(std::fabs(bmin[1] - 2.5f) < 1e-3f && std::fabs(bmax[0] - 4.0f) < 1e-3f);
        nk_free_model(mh);
    }

    uint32_t tw = 0, th = 0;
    uint8_t tavg[3]{};
    NkTextureHandle *thnd = nk_decode_archive_texture(trk_path.string().c_str(), "cone_albedo.tex",
                                                      &tw, &th, tavg, err_buf, sizeof(err_buf));
    CHECK(thnd != nullptr && tw == 16u && th == 16u && tavg[0] == 200u);
    if (thnd) nk_free_texture(thnd);

    // 4. Universal Asset Library scan
    const auto scan = nk::scan_universal_library(root, root / "cache", 2);
    CHECK(scan.ok && scan.archives_scanned == 2u && scan.unique_models >= 1u && scan.textures_indexed == 1u);
    CHECK(fs::is_regular_file(root / "cache" / "universal_catalog.json"));

    // 5. Native Blank Test Track .eodmap compile + VFS runtime verification!
    const fs::path blank_path = root / "blank_test_track.eodmap";
    char sha[80] = {};
    CHECK(nk_compile_blank_test_track(blank_path.string().c_str(), 500.f,
                                      "Blank Test Track", "EMPTYT_1",
                                      sha, sizeof(sha), err_buf, sizeof(err_buf)) == 1);
    auto inspected = eod::vfs::inspect_map(blank_path, err);
    CHECK(inspected != nullptr);
    if (inspected) {
        CHECK(inspected->sha256 == std::string(sha));
        CHECK(inspected->title == "Blank Test Track");
        CHECK(inspected->grid_starts.size() == 4u);
        CHECK(inspected->vertices.size() == 1600u && inspected->indices.size() == 2400u);
        eod::physics::MapContact hit;
        CHECK(inspected->collision.ground({25.f, 5.f, -30.f}, -5.f, hit));
        CHECK(std::fabs(hit.point[1]) < 1e-4f && std::fabs(hit.normal[1] - 1.f) < 1e-4f);
    }

    fs::remove_all(root, ec);
    return g_failures ? 1 : 0;
}
