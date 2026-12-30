// live_link_test.cpp - Integration test for src/live_link.cpp loopback TCP JSON protocol,
// sim pause/step determinism, off-thread map.load + mount_prebuilt hot-swap, 128-car pose/reset,
// camera/freecam/ctl sync, and bounds-checked peek/poke.
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#elif defined(__APPLE__)
#include <CommonCrypto/CommonDigest.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#else
#include <openssl/sha.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "../src/battle_driver.h"
#include "../src/battle_layout.h"
#include "../src/editor/editor_mcp_bridge.h"
#include "../src/live_link.h"
#include "../src/live_track.h"
#include "../src/netplay_car.h"
#include "../src/netplay_trace.h"
#include "core/memory.h"
#include "vfs/custom_map.h"
#include "terrain_shape.h"

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

const float *camera_chase_eye() { static const float eye[3]{}; return eye; }  // src/hle_camera.cpp

EEState g_ee{};
uint8_t *g_ram = nullptr;
namespace netplay_car { bool is_human(uint32_t car) { return ee_r32(car + kType) == 0x50; } }
namespace motion_watch {
const Car &car(uint32_t) { static const Car none; return none; }
const Clock &clock() { static const Clock none; return none; }
void reset() {}
}
// The running game's side of track editing (src/live_track_game.cpp): no game here, so nothing to find.
namespace eod::live_edit::game {
void set_display_edit(std::uint32_t, const DisplayEdit *, const float[3]) {}
void clear_display_edits() {}
const Drawn *last_drawn(std::uint32_t) { return nullptr; }
std::uint32_t frame() { return 0; }
std::vector<Breakable> breakables() { return {}; }
void place_fixed(std::uint32_t, const core::Mat4 &) {}
void place_breakable(std::uint32_t, const core::Mat4 &) {}
std::vector<core::Mat4> remove_disc_collision(const std::vector<std::vector<float>> &, const std::vector<std::vector<float>> &, const std::vector<core::Mat4> &) { return {}; }
bool disc_collision_intact() { return true; }
RemovedCollision removed_disc_collision() { return {}; }
}
// The editor itself is not linked here: record what live_link hands to the bridge and answer it.
static struct { std::string request; int timeout_ms = 0; std::string reply; } s_editor;
namespace eod::editor {
std::string submit_editor_mcp_json(const std::string &request_json, int timeout_ms) {
    s_editor.request = request_json;
    s_editor.timeout_ms = timeout_ms;
    return s_editor.reply;
}
}
extern "C" uint32_t ee_read32_slow(uint32_t) { std::abort(); }
extern "C" uint8_t ee_read8_slow(uint32_t) { std::abort(); }
extern "C" void ee_write32_slow(uint32_t, uint32_t) { std::abort(); }
extern "C" void ee_write8_slow(uint32_t, uint8_t) { std::abort(); }
extern "C" void *ee_ptr(uint32_t ptr) { return g_ram + ptr; }

namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

int g_failures = 0;
#define CHECK(expr)                                                                     \
    do {                                                                                \
        if (!(expr)) {                                                                  \
            std::fprintf(stderr, "line %d CHECK FAILED: %s\n", __LINE__, #expr);        \
            ++g_failures;                                                               \
        }                                                                               \
    } while (0)

bool nearf(float a, float b, float eps = 1e-3f) {
    return std::fabs(a - b) < eps;
}

void wf(uint32_t addr, float v) {
    uint32_t u = 0;
    std::memcpy(&u, &v, 4);
    ee_w32(addr, u);
}

float rf(uint32_t addr) {
    const uint32_t u = ee_r32(addr);
    float v = 0.0f;
    std::memcpy(&v, &u, 4);
    return v;
}

std::string sha256_hex(const std::string &in) {
    unsigned char out[32] = {};
#ifdef _WIN32
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    if (BCryptOpenAlgorithmProvider(&alg, BCRYPT_SHA256_ALGORITHM, nullptr, 0) != 0) throw std::runtime_error("bcrypt alg");
    NTSTATUS st = BCryptCreateHash(alg, &hash, nullptr, 0, nullptr, 0, 0);
    if (st == 0) st = BCryptHashData(hash, reinterpret_cast<PUCHAR>(const_cast<char *>(in.data())), static_cast<ULONG>(in.size()), 0);
    if (st == 0) st = BCryptFinishHash(hash, out, sizeof(out), 0);
    if (hash) BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (st != 0) throw std::runtime_error("bcrypt hash");
#elif defined(__APPLE__)
    CC_SHA256(in.data(), static_cast<CC_LONG>(in.size()), out);
#else
    SHA256(reinterpret_cast<const unsigned char *>(in.data()), in.size(), out);
#endif
    static constexpr char kHex[] = "0123456789abcdef";
    std::string s;
    s.reserve(64);
    for (unsigned char b : out) {
        s.push_back(kHex[b >> 4]);
        s.push_back(kHex[b & 15]);
    }
    return s;
}

void append_u32(std::string &out, uint32_t v) {
    out.push_back(char(v & 0xFF));
    out.push_back(char((v >> 8) & 0xFF));
    out.push_back(char((v >> 16) & 0xFF));
    out.push_back(char((v >> 24) & 0xFF));
}

void append_f32(std::string &out, float f) {
    uint32_t v = 0;
    std::memcpy(&v, &f, 4);
    append_u32(out, v);
}

std::string make_ustar_header(const std::string &name, size_t size) {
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

std::string write_test_eodmap(const fs::path &path, float deck_y, float route_x = 4.f, bool overlap = false) {
    // 1. Valid GLB (4 vertices, 2 triangles forming a deck quad at y = deck_y) matching collision.eodcol
    constexpr uint32_t kVerts = 4u, kIndices = 6u;
    const float verts[12] = {-30.f, deck_y, -30.f, 30.f, deck_y, -30.f, 30.f, deck_y, 30.f, -30.f, deck_y, 30.f};
    const uint32_t tris[6] = {0u, 1u, 2u, 0u, 2u, 3u};

    std::string bin;
    for (float f : verts) append_f32(bin, f);                // POSITION: 48 bytes
    for (uint32_t i = 0; i < kVerts * 3u; ++i) append_f32(bin, 0.8f); // COLOR_0: 48 bytes
    for (uint32_t idx : tris) append_u32(bin, idx);          // INDICES: 24 bytes

    Json glb_doc = {
        {"asset", {{"version", "2.0"}}},
        {"buffers", {{{"byteLength", bin.size()}}}},
        {"bufferViews", {
            {{"buffer", 0}, {"byteOffset", 0}, {"byteLength", kVerts * 12u}},
            {{"buffer", 0}, {"byteOffset", kVerts * 12u}, {"byteLength", kVerts * 12u}},
            {{"buffer", 0}, {"byteOffset", kVerts * 24u}, {"byteLength", kIndices * 4u}},
        }},
        {"accessors", {
            {{"bufferView", 0}, {"componentType", 5126}, {"count", kVerts}, {"type", "VEC3"}},
            {{"bufferView", 1}, {"componentType", 5126}, {"count", kVerts}, {"type", "VEC3"}},
            {{"bufferView", 2}, {"componentType", 5125}, {"count", kIndices}, {"type", "SCALAR"}},
        }},
        {"meshes", {{
            {"primitives", {{
                {"attributes", {{"POSITION", 0}, {"COLOR_0", 1}}},
                {"indices", 2},
            }}}
        }}},
    };
    std::string glb_json = glb_doc.dump();
    while (glb_json.size() % 4 != 0) glb_json.push_back(' ');
    std::string glb;
    glb += "glTF";
    append_u32(glb, 2u);
    append_u32(glb, static_cast<uint32_t>(20 + glb_json.size() + 8 + bin.size()));
    append_u32(glb, static_cast<uint32_t>(glb_json.size()));
    glb += "JSON";
    glb += glb_json;
    append_u32(glb, static_cast<uint32_t>(bin.size()));
    glb.append("BIN\0", 4);
    glb += bin;

    // 2. Matching collision.eodcol
    std::string col("EODCOL1\0", 8);
    append_u32(col, kVerts);
    append_u32(col, kIndices);
    for (float f : verts) append_f32(col, f);
    for (uint32_t idx : tris) append_u32(col, idx);

    // 3. spawns.json
    Json spawns = {
        {"grid_starts", {{{"position", {0.f, deck_y, 0.f}}, {"normal", {0.f, 1.f, 0.f}}, {"heading_deg", 0.f}}}},
        {"battle_respawns", Json::array()},
        {"checkpoints", Json::array()},
        {"finish_gates", Json::array()},
        {"ai_waypoints", Json::array()},
    };
    for (const auto &p : std::array<eod::vfs::MapPoint, 3>{{
            {route_x, deck_y, 0.f}, {route_x, deck_y, overlap ? 0.f : 10.f}, {2 * route_x, deck_y, 5.f}}}) {
        spawns["navigation_route"].push_back({{"position", p}, {"normal", {0.f, 1.f, 0.f}}, {"heading_deg", 0.f}});
    }
    const std::string spawns_s = spawns.dump(-1, ' ', true);

    // 4. manifest.json + canonical digest
    Json manifest = {
        {"version", 1},
        {"title", "LiveLinkDeck"},
        {"author", "Test"},
        {"base_arena", "AFTON"},
        {"replace_retail_spawns", false},
        {"validated", false},
    };
    const std::string man_canon = manifest.dump(-1, ' ', true);
    std::string digest_in;
    auto push_part = [&](const std::string &s) {
        uint64_t sz = s.size();
        for (int i = 0; i < 8; ++i) digest_in.push_back(char((sz >> (8 * i)) & 0xFF));
        digest_in += s;
    };
    push_part(man_canon);
    push_part(spawns_s);
    push_part(glb);
    push_part(col);
    const std::string content_sha = sha256_hex(digest_in);
    manifest["sha256"] = content_sha;
    const std::string man_s = manifest.dump(-1, ' ', true);

    std::string tar;
    auto add_member = [&](const std::string &name, const std::string &body) {
        tar += make_ustar_header(name, body.size());
        tar += body;
        while (tar.size() % 512 != 0) tar.push_back('\0');
    };
    add_member("manifest.json", man_s);
    add_member("spawns.json", spawns_s);
    add_member("scene.glb", glb);
    add_member("collision.eodcol", col);
    tar.append(1024, '\0');

    std::ofstream out(path, std::ios::binary);
    out.write(tar.data(), static_cast<std::streamsize>(tar.size()));
    out.close();
    return content_sha;
}

#ifdef _WIN32
using ClientSock = SOCKET;
void close_client(ClientSock s) { closesocket(s); }
#else
using ClientSock = int;
void close_client(ClientSock s) { close(s); }
#endif

ClientSock connect_localhost(uint16_t port) {
#ifdef _WIN32
    WSADATA wsa{};
    WSAStartup(MAKEWORD(2, 2), &wsa);
#endif
    ClientSock s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(port);
    if (connect(s, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0) {
        throw std::runtime_error("connect_localhost failed");
    }
    return s;
}

Json rpc(ClientSock s, const Json &req) {
    const std::string body = req.dump();
    uint8_t hdr[4] = {
        uint8_t(body.size() & 0xFF),
        uint8_t((body.size() >> 8) & 0xFF),
        uint8_t((body.size() >> 16) & 0xFF),
        uint8_t((body.size() >> 24) & 0xFF),
    };
    if (send(s, reinterpret_cast<const char *>(hdr), 4, 0) != 4) throw std::runtime_error("send hdr");
    size_t sent = 0;
    while (sent < body.size()) {
        int n = send(s, body.data() + sent, static_cast<int>(body.size() - sent), 0);
        if (n <= 0) throw std::runtime_error("send body");
        sent += static_cast<size_t>(n);
    }
    uint8_t rhdr[4] = {};
    size_t got = 0;
    while (got < 4) {
        int n = recv(s, reinterpret_cast<char *>(rhdr) + got, static_cast<int>(4 - got), 0);
        if (n <= 0) throw std::runtime_error("recv hdr");
        got += static_cast<size_t>(n);
    }
    const uint32_t rlen = uint32_t(rhdr[0]) | (uint32_t(rhdr[1]) << 8) |
                          (uint32_t(rhdr[2]) << 16) | (uint32_t(rhdr[3]) << 24);
    std::string rbody(rlen, '\0');
    got = 0;
    while (got < rlen) {
        int n = recv(s, rbody.data() + got, static_cast<int>(rlen - got), 0);
        if (n <= 0) throw std::runtime_error("recv body");
        got += static_cast<size_t>(n);
    }
    return Json::parse(rbody);
}

} // namespace

int main(int argc, char **argv) {
    bool serve_mode = false;
    uint16_t serve_port = 0;
    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "--serve") == 0) {
            serve_mode = true;
            if (i + 1 < argc) serve_port = static_cast<uint16_t>(std::atoi(argv[++i]));
        }
    }
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) return 1;

    // Populate simulated EE car/body/wheel/driver structures for slots 0..127
    const uint32_t kCarsCount = battle_layout::kMaxCars; // 128
    const uint32_t kBodies = 0x00600000u;
    const uint32_t kWheels = 0x00620000u;
    const uint32_t kCarsBase = 0x00660000u;
    const uint32_t kDriversBase = 0x00800000u;

    ee_w32(0x00494D28u, kCarsCount);
    ee_w32(0x003CE548u, 20u); // first 20 in entity list
    ee_w32(0x00494D30u, kBodies);
    ee_w32(0x00494D34u, kWheels);
    ee_w32(0x0048522Cu, kCarsCount);
    ee_w32(0x003CF19Cu, 0u); // non-battle so car.reset exercises universal in-place repair+upright

    for (uint32_t i = 0; i < kCarsCount; ++i) {
        const uint32_t car = kCarsBase + i * 0x1D00u;
        const uint32_t drv = kDriversBase + i * 0x100u;
        ee_w32(battle_layout::kParticipantTable + i * 4u, car);
        ee_w32(battle_layout::kDriverTable + i * 4u, drv);
        if (i < 20u) ee_w32(0x003CE4F8u + i * 4u, car);
        // Initially flipped upside-down (up.y = -1), damaged (0.85), wrecked (1), moving
        wf(car + 0x64u, 1.f); wf(car + 0x70u, 0.f); wf(car + 0x74u, -1.f); wf(car + 0x84u, -1.f);
        wf(car + 0x88u, float(i)); wf(car + 0x8Cu, 2.0f); wf(car + 0x90u, 0.0f);
        wf(car + 0x104u, 15.f);
        wf(car + 0x1BECu, 0.85f);
        ee_w32(car + 0x1BE8u, 1u);
        ee_w32(car + 0x1A50u, 0x80u);
        ee_w32(car + 0x13E8u + 0x14u, 2u);
        ee_w32(drv + 192u, 1u);
        wf(drv + 196u, 5.0f);
    }

    PieLiveControlUpdate mock_ctl{};
    float mock_fc_pos[3] = {0.f, 0.f, 0.f};
    float mock_fc_yaw = 0.f, mock_fc_pitch = 0.f;
    bool mock_fc_set = false;
    std::atomic<int> audio_pauses{0}, audio_resumes{0};

    eod::live_link::GuestOps ops{};
    static PieLiveControlUpdate *s_ctl = &mock_ctl;
    static float *s_fc_pos = mock_fc_pos;
    static float *s_fc_yaw = &mock_fc_yaw;
    static float *s_fc_pitch = &mock_fc_pitch;
    static bool *s_fc_set = &mock_fc_set;
    static std::atomic<int> *s_ap = &audio_pauses;
    static std::atomic<int> *s_ar = &audio_resumes;
    ops.set_live_ctrl = [](const PieLiveControlUpdate &u) {
        if (u.has_ai_autodrive) s_ctl->ai_autodrive = u.ai_autodrive;
        if (u.has_free_cam) s_ctl->free_cam = u.free_cam;
        if (u.has_camera_view) s_ctl->camera_view = u.camera_view;
        if (u.has_speed_boost) s_ctl->speed_boost = u.speed_boost;
        if (u.has_grip_boost) s_ctl->grip_boost = u.grip_boost;
        if (u.has_ride_height_delta) s_ctl->ride_height_delta = u.ride_height_delta;
        if (u.has_arcade_mode) s_ctl->arcade_mode = u.arcade_mode;
    };
    ops.get_live_ctrl = []() -> PieLiveControlUpdate { return *s_ctl; };
    ops.set_free_cam_pose = [](const float pos[3], const float *yaw, const float *pitch) {
        *s_fc_set = true;
        if (pos) std::memcpy(s_fc_pos, pos, 12);
        if (yaw) *s_fc_yaw = *yaw;
        if (pitch) *s_fc_pitch = *pitch;
    };
    ops.pause_audio = []() { ++(*s_ap); };
    ops.resume_audio = []() { ++(*s_ar); };
    eod::live_link::set_guest_ops(ops);

    struct MockWorldState {
        std::string last_tap_btn;
        int last_tap_frames = 0;
        int last_click_x = -1;
        int last_click_y = -1;
        int last_click_btn = -1;
        int click_count = 0;
    };
    static MockWorldState s_world{};
    s_world = MockWorldState{};

    eod::live_link::WorldBridgeOps wops{};
    wops.get_world_state = [](eod::live_link::WorldStateSnapshot &out) -> bool {
        out.screen = "quick_rail";
        out.map_name = "HomeBase";
        out.career_active = true;
        out.career_money = 1250;
        out.career_garage_count = 2;
        out.career_current_vehicle_id = 65u;
        out.career_in_eve = false;
        out.overlay_open = true;
        out.overlay_active_panel = "unified_hub";
        out.window_w = 1280;
        out.window_h = 720;
        out.fps = 120.0f;
        out.renderer_backend = "plume_vulkan";
        out.tracy_enabled = true;
        out.frame_time_ms = 8.33f;
        return true;
    };
    wops.input_tap = [](const std::string &button, int frames) -> bool {
        if (button == "invalid_btn") return false;
        s_world.last_tap_btn = button;
        s_world.last_tap_frames = frames;
        return true;
    };
    wops.ui_click = [](int x, int y, int button) -> bool {
        s_world.last_click_x = x;
        s_world.last_click_y = y;
        s_world.last_click_btn = button;
        ++s_world.click_count;
        return true;
    };
    wops.get_ui_tree = [](std::string &out_screen, std::vector<eod::live_link::UiWidgetNode> &out_widgets) -> bool {
        out_screen = "paint_studio";
        out_widgets = {
            {"ps_save", "Save", "button", 1100.f, 10.f, 60.f, 30.f, true, false},
            {"ps_cam_0", "Hero 3/4", "pill", 200.f, 10.f, 80.f, 30.f, true, true},
            {"qr_paint_shop", "PAINT SHOP", "button", 40.f, 180.f, 200.f, 40.f, true, false},
            {"ps_layer_up_1", "Layer Up Base", "button", 1000.f, 200.f, 40.f, 20.f, true, false},
            {"ps_layer_up_2", "Layer Up Stripe", "button", 1000.f, 240.f, 40.f, 20.f, true, false},
            {"ps_undo", "Undo", "button", 600.f, 10.f, 60.f, 30.f, false, false},
        };
        return true;
    };
    eod::live_link::set_world_bridge_ops(wops);

    CHECK(eod::live_link::start_on_port(serve_mode ? serve_port : uint16_t{0}));
    const uint16_t port = eod::live_link::bound_port();
    CHECK(port > 0);

    std::atomic<bool> ee_stop{false};
    std::thread ee_thread([&] {
        while (!ee_stop.load()) {
            live_link_pump();
            ee_w32(0x003E579Cu, ee_r32(0x003E579Cu) + 1u);
            if (ee_r32(0x003CDAC4u) == 0u) {
                ee_w32(0x003CDA8Cu, ee_r32(0x003CDA8Cu) + 1u);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(4));
        }
    });

    const fs::path map_path = fs::temp_directory_path() / "live_link_test_deck.eodmap";
    if (serve_mode) {
        std::printf("LIVE_LINK_READY %u\n", static_cast<unsigned>(port));
        std::fflush(stdout);
        std::string line;
        while (std::getline(std::cin, line)) {
            if (line == "quit") break;
        }
        ee_stop.store(true);
        if (ee_thread.joinable()) ee_thread.join();
        eod::live_link::stop();
        std::free(g_ram);
        return 0;
    }
    const std::string content_sha = write_test_eodmap(map_path, 4.0f);
    std::string digest_error;
    const std::string archive_sha = eod::vfs::map_archive_sha256(map_path, digest_error);
    CHECK(!archive_sha.empty() && archive_sha != content_sha);
    // Live edits accept either digest. Regular mounts still require archive hashes.
    CHECK(!eod::vfs::prepare_map(map_path, digest_error, content_sha));
    CHECK(digest_error == "Archive SHA-256 mismatch");
    auto prepared = eod::vfs::prepare_map(map_path, digest_error, content_sha,
                                           eod::vfs::MapHashPolicy::ContentOrArchive);
    CHECK(prepared && prepared->sha256 == content_sha);
    prepared.reset();

    try {
        ClientSock cli = connect_localhost(port);

        // 1. hello + state
        Json r_hello = rpc(cli, {{"id", 1}, {"cmd", "hello"}});
        CHECK(r_hello.value("ok", false));
        CHECK(r_hello.value("id", 0) == 1);
        CHECK(r_hello.value("max_cars", 0) == 128);
        CHECK(r_hello["state"]["car_count"] == 128);

        // 2. sim.pause -> race_tick freezes while vblank advances
        Json r_pause = rpc(cli, {{"id", 2}, {"cmd", "sim"}, {"op", "pause"}});
        CHECK(r_pause.value("ok", false) && r_pause.value("paused", false));
        const uint32_t tick_paused = r_pause.value("race_tick", 0u);
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
        Json r_state2 = rpc(cli, {{"id", 3}, {"cmd", "state"}});
        CHECK(r_state2["state"]["race_tick"] == tick_paused);
        CHECK(r_state2["state"]["vblank"].get<uint32_t>() > r_pause.value("vblank", 0u));

        // 3. sim.step(frames=4) -> advances race_tick by exact 4 ticks and re-pauses
        Json r_step = rpc(cli, {{"id", 4}, {"cmd", "sim"}, {"op", "step"}, {"frames", 4}});
        CHECK(r_step.value("ok", false) && r_step.value("paused", false));
        CHECK(r_step.value("race_tick", 0u) == tick_paused + 4u);
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
        Json r_after_step = rpc(cli, {{"id", 5}, {"cmd", "state"}});
        CHECK(r_after_step["state"]["race_tick"] == tick_paused + 4u);

        // 4. map.load (reject bad expect_sha first, then load valid map)
        Json r_bad_map = rpc(cli, {{"id", 6}, {"cmd", "map.load"}, {"path", map_path.string()}, {"expect_sha", "0000"}});
        CHECK(!r_bad_map.value("ok", true));

        // Live edit: nothing may report success unless the game really holds the object.
        const Json here = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        for (const Json &bad : std::vector<Json>{
                 {{"cmd", "entity.spawn"}},
                 {{"cmd", "entity.spawn"}, {"entity", {{"id", 5}, {"asset_key", "univ/TRK/NOWHERE/graf_0x10"}, {"transform", here}}}},
                 {{"cmd", "entity.spawn"}, {"entity", {{"id", 5}, {"asset_key", "../../etc/passwd"}, {"transform", here}}}},
                 {{"cmd", "entity.spawn"}, {"entity", {{"id", 5}, {"asset_key", "x"}, {"transform", {1, 2, 3}}}}},
                 {{"cmd", "entity.transform"}, {"entity_id", 5}, {"transform", here}},
                 {{"cmd", "entity.delete"}, {"entity_id", 5}},
                 {{"cmd", "entity.meta"}, {"entity_id", 5}, {"visible", false}},
                 {{"cmd", "scene.resync"}},
                 {{"cmd", "scene.marks"}, {"outlines", {{{"entity_id", 0}}}}},
                 {{"cmd", "scene.marks"}, {"lines", {{{"points", {1, 2}}}}}},
                 {{"cmd", "scene.marks"}, {"lines", {{{"points", {1, 2, "x"}}}}}},
                 {{"cmd", "world.view"}},
                 {{"cmd", "world.raycast"}, {"uv", {0.5, 0.5}}},
                 {{"cmd", "world.ground"}, {"points", {0, 0}}}}) {
            const Json r = rpc(cli, bad);
            CHECK(!r.value("ok", true));
            CHECK(!r.value("error", std::string()).empty());
        }
        CHECK(rpc(cli, {{"cmd", "scene.resync"}, {"environment", "ANOKA"}, {"entities", Json::array()}}).value("ok", false));
        CHECK(rpc(cli, {{"cmd", "chaos.clean"}}).value("ok", false));
        CHECK(!eod::vfs::active_map());

        Json r_map = rpc(cli, {{"id", 7}, {"cmd", "map.load"}, {"path", map_path.string()}});
        if (!r_map.value("ok", false)) std::fprintf(stderr, "map.load reply: %s\n", r_map.dump().c_str());
        CHECK(r_map.value("ok", false));
        CHECK(r_map.value("sha256", "") == content_sha);
        CHECK(r_map.value("triangles", 0) == 2);
        CHECK(r_map.value("navigation_nodes", 0) == 3);
        auto active = eod::vfs::active_map();
        CHECK(active && active->sha256 == content_sha);
        eod::physics::MapContact hit;
        CHECK(active && active->collision.ground({0.f, 10.f, 0.f}, -50.f, hit) && nearf(hit.point[1], 4.0f));

        write_test_eodmap(map_path, 4.0f, -4.f, true);
        Json invalid_route = rpc(cli, {{"id", 7}, {"cmd", "map.load"}, {"path", map_path.string()}});
        CHECK(!invalid_route.value("ok", true));
        CHECK(eod::vfs::active_map() == active);
        const auto new_sha = write_test_eodmap(map_path, 4.0f, -4.f);
        Json route_edit = rpc(cli, {{"id", 7}, {"cmd", "map.load"}, {"path", map_path.string()}, {"expect_sha", new_sha}});
        CHECK(route_edit.value("ok", false) && route_edit.value("navigation_nodes", 0) == 3);
        const auto updated = eod::vfs::active_map();
        CHECK(updated && updated->navigation_route.size() == 3 && nearf(updated->navigation_route[0][0], -4.f));
        for (const auto &stale_sha : {content_sha, archive_sha}) {
            Json stale = rpc(cli, {{"id", 7}, {"cmd", "map.load"}, {"path", map_path.string()},
                                   {"expect_sha", stale_sha}});
            CHECK(!stale.value("ok", true));
            CHECK(stale.value("error", "") == "Archive SHA-256 mismatch");
            CHECK(eod::vfs::active_map() == updated);
        }
        const auto new_archive_sha = eod::vfs::map_archive_sha256(map_path, digest_error);
        CHECK(!new_archive_sha.empty() && new_archive_sha != new_sha);
        Json archive_edit = rpc(cli, {{"id", 7}, {"cmd", "map.load"}, {"path", map_path.string()},
                                      {"expect_sha", new_archive_sha}});
        CHECK(archive_edit.value("ok", false) && archive_edit.value("sha256", "") == new_sha);
        Json route_state = rpc(cli, {{"id", 7}, {"cmd", "state"}});
        CHECK(route_state["state"]["map"]["navigation_nodes"] == 3);
        CHECK(route_state["state"]["race_tick"] == tick_paused + 4u);

        // 5. car.pose + car.reset across slot 0 and slot 127 (well past 20!)
        for (uint32_t slot : {0u, 127u}) {
            Json r_pose = rpc(cli, {{"id", 8}, {"cmd", "car.pose"}, {"slot", slot},
                                    {"pos", {5.0f, 1.5f, -2.0f}}, {"yaw", 1.25f}});
            CHECK(r_pose.value("ok", false));
            const uint32_t car = ee_r32(battle_layout::kParticipantTable + slot * 4u);
            CHECK(nearf(rf(car + 0x88u), 5.0f) && nearf(rf(car + 0x8Cu), 1.5f) && nearf(rf(car + 0x90u), -2.0f));
            CHECK(nearf(rf(car + 0x104u), 0.0f));

            // Slot 0 & 127 were damaged + panel-detached + flipped before; car.reset repairs & lifts to deck_y(4.0) + 0.65
            // First flip car upside down again to test uprighting + ground lift from y=1.5 to deck y=4.0:
            wf(car + 0x74u, -1.0f);
            Json r_rst = rpc(cli, {{"id", 9}, {"cmd", "car.reset"}, {"slot", slot}});
            CHECK(r_rst.value("ok", false));
            CHECK(nearf(rf(car + 0x1BECu), 0.0f)); // damage cleared
            CHECK(ee_r32(car + 0x1BE8u) == 0u);    // wreck cleared
            CHECK(ee_r32(car + 0x13E8u + 0x14u) == 0u); // panels reattached
            CHECK((ee_r32(car + 0x1A50u) & 0x80u) == 0u); // wheel-tossed cleared
            CHECK(rf(car + 0x74u) > 0.99f);        // upright (+Y)
            CHECK(rf(car + 0x8Cu) > 4.2f);         // raised safely onto 4.0m deck!
            const uint32_t body = kBodies + slot * 0xB0u;
            CHECK(nearf(rf(body + 4u), rf(car + 0x8Cu)));
        }

        // 6. ctl, freecam, cam, peek, poke
        Json r_ctl = rpc(cli, {{"id", 10}, {"cmd", "ctl"}, {"speed_boost", 1.8f}, {"grip_boost", 1.35f}, {"ai_autodrive", true}});
        CHECK(r_ctl.value("ok", false) && nearf(r_ctl.value("speed_boost", 0.f), 1.8f) && r_ctl.value("ai_autodrive", false));

        Json r_fc = rpc(cli, {{"id", 11}, {"cmd", "freecam"}, {"on", true}, {"pos", {1.f, 22.f, -15.f}}, {"yaw", 0.4f}, {"pitch", -0.15f}});
        CHECK(r_fc.value("ok", false) && r_fc.value("free_cam", false));
        CHECK(mock_ctl.free_cam && mock_fc_set && nearf(mock_fc_pos[1], 22.0f));

        Json r_cam = rpc(cli, {{"id", 12}, {"cmd", "cam"}, {"view", 6}, {"pos", {2.f, 24.f, -10.f}}, {"yaw", 0.2f}, {"pitch", -0.1f}});
        CHECK(r_cam.value("ok", false));
        CHECK(ee_r32(0x003C411Cu) == 6u && nearf(rf(0x003E57CCu + 4u), 24.0f));

        Json r_bad_poke = rpc(cli, {{"id", 13}, {"cmd", "poke"}, {"addr", 0x00010000u}, {"values", {123}}});
        CHECK(!r_bad_poke.value("ok", true));
        Json r_poke = rpc(cli, {{"id", 14}, {"cmd", "poke"}, {"addr", 0x00500000u}, {"values", {0x12345678u}}});
        CHECK(r_poke.value("ok", false));
        Json r_peek = rpc(cli, {{"id", 15}, {"cmd", "peek"}, {"addr", 0x00500000u}, {"count", 1}});
        CHECK(r_peek.value("ok", false) && r_peek["values"][0].get<uint32_t>() == 0x12345678u);

        Json r_unload = rpc(cli, {{"id", 16}, {"cmd", "map.unload"}});
        CHECK(r_unload.value("ok", false) && !eod::vfs::active_map());

        // 7. world.full_state (incl. renderer_backend, tracy_enabled, frame_time_ms)
        Json r_world = rpc(cli, {{"id", 17}, {"cmd", "world.full_state"}});
        CHECK(r_world.value("ok", false));
        CHECK(r_world.value("screen", "") == "quick_rail");
        CHECK(r_world.value("renderer_backend", "") == "plume_vulkan");
        CHECK(r_world.value("tracy_enabled", false) == true);
        CHECK(nearf(r_world.value("frame_time_ms", 0.0f), 8.33f, 0.05f));
        CHECK(r_world["career"]["money"] == 1250);
        CHECK(r_world["window"]["w"] == 1280 && r_world["window"]["h"] == 720);

        // 8. ui.tree
        Json r_tree = rpc(cli, {{"id", 18}, {"cmd", "ui.tree"}});
        CHECK(r_tree.value("ok", false));
        CHECK(r_tree.value("screen", "") == "paint_studio");
        CHECK(r_tree.contains("widgets") && r_tree["widgets"].is_array() && r_tree["widgets"].size() == 6);
        CHECK(r_tree["widgets"][0]["id"] == "ps_save");
        CHECK(r_tree["widgets"][0]["role"] == "button");
        CHECK(r_tree["widgets"][1]["selected"] == true);

        // 9. ui.activate (by id, by label exact/case-insensitive, by substring, ambiguous, disabled, missing)
        Json r_act_id = rpc(cli, {{"id", 19}, {"cmd", "ui.activate"}, {"widget_id", "PS_SAVE"}});
        CHECK(r_act_id.value("ok", false));
        CHECK(r_act_id["activated"]["id"] == "ps_save");
        CHECK(s_world.last_click_x == 1130 && s_world.last_click_y == 25 && s_world.last_click_btn == 0);

        // String "id" field used directly as widget id
        Json r_act_str_id = rpc(cli, {{"t", "ui.activate"}, {"id", "qr_paint_shop"}});
        CHECK(r_act_str_id.value("ok", false));
        CHECK(r_act_str_id["activated"]["id"] == "qr_paint_shop");
        CHECK(s_world.last_click_x == 140 && s_world.last_click_y == 200);

        Json r_act_lbl = rpc(cli, {{"id", 20}, {"cmd", "ui.activate"}, {"label", "hero 3/4"}});
        CHECK(r_act_lbl.value("ok", false));
        CHECK(r_act_lbl["activated"]["id"] == "ps_cam_0");
        CHECK(s_world.last_click_x == 240 && s_world.last_click_y == 25);

        Json r_act_sub = rpc(cli, {{"id", 21}, {"cmd", "ui.activate"}, {"label", "paint sh"}});
        CHECK(r_act_sub.value("ok", false));
        CHECK(r_act_sub["activated"]["id"] == "qr_paint_shop");

        Json r_act_amb = rpc(cli, {{"id", 22}, {"cmd", "ui.activate"}, {"label", "layer up"}});
        CHECK(!r_act_amb.value("ok", true));

        Json r_act_dis = rpc(cli, {{"id", 23}, {"cmd", "ui.activate"}, {"widget_id", "ps_undo"}});
        CHECK(!r_act_dis.value("ok", true));

        const int clicks_before_miss = s_world.click_count;
        Json r_act_miss = rpc(cli, {{"id", 24}, {"cmd", "ui.activate"}, {"label", "nonexistent widget"}});
        CHECK(!r_act_miss.value("ok", true));
        CHECK(r_act_miss.value("error", "") == "widget not found");
        CHECK(s_world.click_count == clicks_before_miss);

        // 10. input.tap
        Json r_tap = rpc(cli, {{"id", 25}, {"cmd", "input.tap"}, {"button", "Escape"}, {"frames", 6}});
        CHECK(r_tap.value("ok", false));
        CHECK(s_world.last_tap_btn == "escape" && s_world.last_tap_frames == 6);
        Json r_tap_bad = rpc(cli, {{"id", 26}, {"cmd", "input.tap"}, {"button", "invalid_btn"}});
        CHECK(!r_tap_bad.value("ok", true));

        // The ground: sculpted, painted and cut out, and nothing at all from a bad request.
        {
            using eod::terrain::current;
            const auto ask = [&](Json j) { j["id"] = 60; return rpc(cli, j); };
            const Json flat = {{"cmd", "terrain.patch"}, {"x", 0}, {"z", 0}, {"w", 1}, {"h", 1}, {"heights", 1.0}};
            CHECK(!ask(flat).value("ok", true));                       // no ground yet
            CHECK(!ask({{"cmd", "terrain.new"}, {"n", 0}, {"extent", 8}}).value("ok", true));
            CHECK(!ask({{"cmd", "terrain.new"}, {"n", 1u << 20}, {"extent", 8}}).value("ok", true));
            CHECK(!ask({{"cmd", "terrain.new"}, {"n", 8}, {"extent", -8}}).value("ok", true));
            CHECK(ask({{"cmd", "terrain.new"}, {"n", 8}, {"extent", 8}}).value("ok", false));
            CHECK(current() && current()->raised(0, 0) == 0 && current()->surface_at(0, 0) == eod::terrain::kUnpainted);
            // Two cells of 2 m: a ramp that rises 4 m along x.
            CHECK(ask({{"cmd", "terrain.patch"}, {"patches", {{{"x", 4}, {"z", 4}, {"w", 2}, {"h", 1}, {"heights", {0, 2, 4, 0, 2, 4}},
                                                               {"surface", 6}, {"strength", {255, 100}}},
                                                              {{"x", 0}, {"z", 0}, {"w", 1}, {"h", 1}, {"holes", 1}}}}}).value("ok", false));
            float slope[2];
            CHECK(nearf(current()->raised(1, 1, slope), 1) && nearf(slope[0], 1) && nearf(slope[1], 0));
            CHECK(nearf(current()->raised(3, 0.5f), 3) && current()->raised(100, 0) == 0);
            CHECK(current()->surface_at(1, 1) == 6 && current()->surface_at(3, 1) == eod::terrain::kUnpainted);   // thin paint
            CHECK(current()->open(-7, -7) && !current()->open(1, 1) && !current()->open(-9, 0));
            float up[3] = {0, 1, 0};
            current()->lean(1, 1, up);
            CHECK(nearf(up[0], -std::sqrt(.5f)) && nearf(up[1], std::sqrt(.5f)));
            const auto before = current();
            const auto refused = [&](const char *key, Json value) {
                Json bad = flat;
                bad[key] = std::move(value);
                CHECK(!ask(bad).value("ok", true));
                CHECK(current() == before);
            };
            refused("x", 8), refused("w", 9), refused("w", 0), refused("z", -1), refused("heights", {1, 2, 3}), refused("heights", nullptr);
            refused("heights", {1, 2, "3", 4}), refused("surface", 256), refused("holes", {1, 1}), refused("strength", -1);
            CHECK(!ask({{"cmd", "terrain.patch"}, {"patches", {flat, {{"x", 99}}}}}).value("ok", true));
            CHECK(current() == before);                                // the good half is not applied either
            CHECK(!ask({{"cmd", "terrain.load"}, {"path", "/nowhere"}}).value("ok", true));
            CHECK(!ask({{"cmd", "terrain.dance"}}).value("ok", true));
            CHECK(ask({{"cmd", "terrain.clear"}}).value("ok", false) && !current());
            // Groups: one bad item is named, the others stay out of the scene list.
            CHECK(ask({{"cmd", "group.set"}, {"group", "foliage"}, {"items", Json::array()}}).value("ok", false));
            CHECK(!ask({{"cmd", "group.set"}, {"group", "foliage"}}).value("ok", true));
            const Json lost = ask({{"cmd", "group.set"}, {"group", "foliage"}, {"items", {{{"asset_key", "univ/TRK/NOWHERE/graf_0x10"}, {"transform", {1, 2}}}, 7}}});
            CHECK(!lost.value("ok", true) && lost.value("failed", 0) == 2 && lost.value("applied", 9) == 0);
            CHECK(ask({{"cmd", "group.clear"}}).value("ok", false));
        }

        // 11. ui.click
        Json r_click = rpc(cli, {{"id", 27}, {"cmd", "ui.click"}, {"x", 640}, {"y", 360}, {"button", "right"}});
        CHECK(r_click.value("ok", false) && r_click.value("button", "") == "right");
        CHECK(s_world.last_click_x == 640 && s_world.last_click_y == 360 && s_world.last_click_btn == 1);
        Json r_click_bad = rpc(cli, {{"id", 28}, {"cmd", "ui.click"}, {"x", 100}});
        CHECK(!r_click_bad.value("ok", true));

        // 12. editor.*: the whole request reaches the editor bridge, and its answer comes back
        s_editor.reply = R"({"ok":true,"id":999,"regions":3})";
        Json r_editor = rpc(cli, {{"id", 29}, {"cmd", "editor.inspect"}, {"depth", 2}});
        CHECK(r_editor.value("ok", false) && r_editor.value("id", 0) == 29 && r_editor.value("regions", 0) == 3);
        const Json forwarded = Json::parse(s_editor.request, nullptr, false);
        CHECK(forwarded.is_object() && forwarded.value("cmd", "") == "editor.inspect" && forwarded.value("depth", 0) == 2);
        CHECK(s_editor.timeout_ms == 5000);
        s_editor.reply = R"({"ok":false,"error":"nothing open"})";
        Json r_cook = rpc(cli, {{"id", 30}, {"cmd", "editor.recook_and_drive"}});
        CHECK(!r_cook.value("ok", true) && r_cook.value("error", "") == "nothing open");
        CHECK(s_editor.timeout_ms == 25000);
        s_editor.reply = "not json";
        Json r_editor_bad = rpc(cli, {{"id", 31}, {"cmd", "editor.inspect"}});
        CHECK(!r_editor_bad.value("ok", true));

        close_client(cli);

        // 13. A client that hangs up before its answers arrive must not take the game down.
        for (int i = 0; i < 4; ++i) {
            ClientSock gone = connect_localhost(port);
            const std::string body = "{\"id\":1,\"cmd\":\"race.cars\"}";
            const std::string ask = std::string{char(body.size()), 0, 0, 0} + body;
            for (int k = 0; k < 20; ++k) send(gone, ask.data(), ask.size(), 0);
            close_client(gone);
        }
        ClientSock back = connect_localhost(port);
        CHECK(rpc(back, {{"id", 29}, {"cmd", "race.cars"}}).value("id", 0) == 29);
        close_client(back);
    } catch (const std::exception &e) {
        std::fprintf(stderr, "Exception in live_link_test: %s\n", e.what());
        ++g_failures;
    }

    ee_stop.store(true);
    if (ee_thread.joinable()) ee_thread.join();
    eod::live_link::stop();
    std::error_code ec;
    fs::remove(map_path, ec);
    std::free(g_ram);
    return g_failures ? 1 : 0;
}
