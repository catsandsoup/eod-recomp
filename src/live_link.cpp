// live_link.cpp - Localhost length-prefixed JSON-over-TCP Live Link server for PIE.
// Protocol: [uint32_t LE payload_len][UTF-8 JSON], bound strictly to 127.0.0.1:EOD_LIVE_PORT.
#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <csignal>
#include <cerrno>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include "../runtime/core/host_file.h"
#include "../tools/editor/third_party/nlohmann/json.hpp"
#include "live_car_grab.h"
#include "live_edit.h"
#include "live_share.h"
#include "live_link.h"
#include "editor/editor_mcp_bridge.h"
#include "battle_layout.h"
#include "netplay_car.h"
#include "netplay_puppet.h"
#include "netplay_trace.h"
#include "core/engine.h"
#include "core/memory.h"
#include "vfs/custom_map.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

// Overridden strongly by runtime/ui/overlay_core.cpp when linked into full `eod`.
extern "C" __attribute__((weak)) bool overlay_ui_activate(const char *id) {
    (void)id;
    return false;
}

const float *camera_chase_eye();  // src/hle_camera.cpp

namespace {

using Json = nlohmann::json;
namespace fs = std::filesystem;

#ifdef _WIN32
using Sock = SOCKET;
constexpr Sock kInvalidSock = INVALID_SOCKET;
void close_sock(Sock s) {
    if (s != INVALID_SOCKET) closesocket(s);
}
bool sock_would_block() {
    int e = WSAGetLastError();
    return e == WSAEWOULDBLOCK || e == WSAEINTR;
}
#else
using Sock = int;
constexpr Sock kInvalidSock = -1;
void close_sock(Sock s) {
    if (s >= 0) close(s);
}
bool sock_would_block() {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}
#endif

constexpr size_t kMaxFrameBytes = 16u << 20; // 16 MiB safety limit

// Verified EE RAM addresses
constexpr uint32_t kAddrVblank        = 0x003E579Cu;
constexpr uint32_t kAddrRaceTick      = 0x003CDA8Cu;
constexpr uint32_t kAddrPauseState    = 0x003CDAC4u;
constexpr uint32_t kAddrPauseRequest  = 0x003CDAC8u;
constexpr uint32_t kAddrMode          = 0x003CF19Cu;
constexpr uint32_t kAddrBattleMaster  = 0x003CF194u;
constexpr uint32_t kModeBattle        = 0x18000224u;
constexpr uint32_t kAddrCarCountPhys  = 0x00494D28u;
constexpr uint32_t kAddrBodyArray     = 0x00494D30u;
constexpr uint32_t kAddrWheelArray    = 0x00494D34u;
constexpr uint32_t kAddrEntityList    = battle_layout::kCarObjList;
constexpr uint32_t kAddrEntityCount   = 0x003CE548u;
constexpr uint32_t kAddrDriverCount   = 0x0048522Cu;
constexpr uint32_t kAddrCamRot        = 0x003E57A8u;
constexpr uint32_t kAddrCamPos        = 0x003E57CCu;
constexpr uint32_t kAddrPlayer0View   = 0x003C411Cu;
constexpr uint32_t kAddrReqCamView    = 0x0048CB90u;

// Car offsets (0x1C34 bytes)
constexpr uint32_t kCarSize   = 0x1C34u;
constexpr uint32_t kCarPose   = 0x64u;
constexpr uint32_t kCarVel    = 0x104u;
constexpr uint32_t kCarAngVel = 0x110u;
constexpr uint32_t kCarWreck  = 0x1BE8u;
constexpr uint32_t kCarDamage = 0x1BECu;

bool valid_ram(uint32_t addr, uint32_t bytes) {
    return g_ram && addr && !(addr & 3u) && bytes <= EE_RAM_SIZE && addr <= EE_RAM_SIZE - bytes;
}

float rf(uint32_t addr) {
    if (!valid_ram(addr, 4u)) return 0.0f;
    const uint32_t u = ee_r32(addr);
    float f = 0.0f;
    std::memcpy(&f, &u, sizeof(f));
    return f;
}

void wf(uint32_t addr, float f) {
    if (!valid_ram(addr, 4u) || !std::isfinite(f)) return;
    uint32_t u = 0;
    std::memcpy(&u, &f, sizeof(u));
    ee_w32(addr, u);
}

void matrix_to_quat(const float m[9], float q[4]) {
    const float trace = m[0] + m[4] + m[8];
    if (trace > 0.0f) {
        const float s = std::sqrt(trace + 1.0f) * 2.0f;
        q[0] = (m[5] - m[7]) / s;
        q[1] = (m[6] - m[2]) / s;
        q[2] = (m[1] - m[3]) / s;
        q[3] = 0.25f * s;
    } else if (m[0] > m[4] && m[0] > m[8]) {
        const float s = std::sqrt(1.0f + m[0] - m[4] - m[8]) * 2.0f;
        q[0] = 0.25f * s;
        q[1] = (m[3] + m[1]) / s;
        q[2] = (m[6] + m[2]) / s;
        q[3] = (m[5] - m[7]) / s;
    } else if (m[4] > m[8]) {
        const float s = std::sqrt(1.0f + m[4] - m[0] - m[8]) * 2.0f;
        q[0] = (m[3] + m[1]) / s;
        q[1] = 0.25f * s;
        q[2] = (m[7] + m[5]) / s;
        q[3] = (m[6] - m[2]) / s;
    } else {
        const float s = std::sqrt(1.0f + m[8] - m[0] - m[4]) * 2.0f;
        q[0] = (m[6] + m[2]) / s;
        q[1] = (m[7] + m[5]) / s;
        q[2] = 0.25f * s;
        q[3] = (m[1] - m[3]) / s;
    }
}

uint32_t resolve_car(uint32_t slot) {
    if (slot >= battle_layout::kMaxCars || !g_ram) return 0u;
    uint32_t car = ee_r32(battle_layout::kParticipantTable + slot * 4u);
    if (valid_ram(car, kCarSize)) return car;
    if (slot < 20u) {
        car = ee_r32(kAddrEntityList + slot * 4u);
        if (valid_ram(car, kCarSize)) return car;
        car = ee_r32(0x00447458u + slot * 4u);
        if (valid_ram(car, kCarSize)) return car;
    }
    return 0u;
}

int find_body_index(uint32_t car, uint32_t hint_slot) {
    if (!valid_ram(car, kCarSize)) return -1;
    const uint32_t bcount = ee_r32(kAddrCarCountPhys);
    if (!bcount || bcount > battle_layout::kMaxCars) return -1;
    const uint32_t ecount = std::min<uint32_t>(ee_r32(kAddrEntityCount), 20u);
    for (uint32_t i = 0; i < ecount; ++i) {
        if (ee_r32(kAddrEntityList + i * 4u) == car) return static_cast<int>(i);
    }
    for (uint32_t i = 0; i < bcount; ++i) {
        if (ee_r32(battle_layout::kParticipantTable + i * 4u) == car) return static_cast<int>(i);
    }
    if (hint_slot < bcount) return static_cast<int>(hint_slot);
    return -1;
}

void fallback_repair_car(uint32_t car) {
    if (!valid_ram(car, kCarSize)) return;
    wf(car + kCarDamage, 0.0f);
    ee_w32(car + kCarWreck, 0u);
    wf(car + 0x1BF4u, 0.0f);
    ee_w32(car + 0x1C04u, 0xFFFFFFFFu);
    for (uint32_t off : {0x1A50u, 0x1AA4u, 0x1AF8u, 0x1B4Cu}) {
        ee_w32(car + off, ee_r32(car + off) & ~0x80u);
    }
    for (uint32_t i = 0; i < 8u; ++i) {
        ee_w32(car + 0x13E8u + i * 0x18u + 0x14u, 0u);
    }
}

void zero_wheel_set(uint32_t body_idx) {
    const uint32_t base = ee_r32(kAddrWheelArray);
    if (!base) return;
    const uint32_t w = base + body_idx * 0x1F0u;
    if (!valid_ram(w, 0x1F0u)) return;
    for (uint32_t off : {0x00u, 0x20u, 0x30u, 0x90u, 0xA0u, 0xB0u, 0xC0u}) {
        for (uint32_t lane = 0; lane < 4u; ++lane) wf(w + off + lane * 4u, 0.0f);
    }
}

void clear_recovery_timers(uint32_t slot) {
    const uint32_t count = ee_r32(kAddrDriverCount);
    if (slot >= count || count > battle_layout::kMaxCars) return;
    const uint32_t person = ee_r32(battle_layout::kDriverTable + slot * 4u);
    if (!valid_ram(person, 200u)) return;
    ee_w32(person + 192u, 0u);
    wf(person + 196u, -1.0f);
}

void make_yaw_rot(float yaw, float rot[9]) {
    const float c = std::cos(yaw), s = std::sin(yaw);
    rot[0] = c;    rot[1] = 0.0f; rot[2] = -s;
    rot[3] = 0.0f; rot[4] = 1.0f; rot[5] = 0.0f;
    rot[6] = s;    rot[7] = 0.0f; rot[8] = c;
}

void apply_car_pose(uint32_t slot, uint32_t car, const float pose_4x3[12],
                    const float vel[3], const float angvel[3],
                    const eod::live_link::GuestOps &ops) {
    const int body_idx = find_body_index(car, slot);
    if (body_idx >= 0) {
        const uint32_t bodies = ee_r32(kAddrBodyArray);
        const uint32_t B = bodies + static_cast<uint32_t>(body_idx) * 0xB0u;
        if (valid_ram(B, 0xB0u)) {
            for (int i = 0; i < 3; ++i) wf(B + static_cast<uint32_t>(i) * 4u, pose_4x3[9 + i]);
            for (int r = 0; r < 3; ++r) {
                for (int i = 0; i < 3; ++i) {
                    wf(B + 0x10u + static_cast<uint32_t>(r) * 0x10u + static_cast<uint32_t>(i) * 4u,
                       pose_4x3[r * 3 + i]);
                }
            }
            float q[4] = {};
            matrix_to_quat(pose_4x3, q);
            for (int i = 0; i < 4; ++i) wf(B + 0x40u + static_cast<uint32_t>(i) * 4u, q[i]);
            for (int i = 0; i < 3; ++i) {
                wf(B + 0x50u + static_cast<uint32_t>(i) * 4u, vel[i]);
                wf(B + 0x60u + static_cast<uint32_t>(i) * 4u, angvel[i]);
                wf(B + 0x90u + static_cast<uint32_t>(i) * 4u, 0.0f);
                wf(B + 0xA0u + static_cast<uint32_t>(i) * 4u, 0.0f);
            }
        }
        zero_wheel_set(static_cast<uint32_t>(body_idx));
    }
    for (int i = 0; i < 12; ++i) wf(car + kCarPose + static_cast<uint32_t>(i) * 4u, pose_4x3[i]);
    for (int i = 0; i < 3; ++i) {
        wf(car + kCarVel + static_cast<uint32_t>(i) * 4u, vel[i]);
        wf(car + kCarAngVel + static_cast<uint32_t>(i) * 4u, angvel[i]);
    }
    if (ops.set_car_pose) ops.set_car_pose(car, pose_4x3);
}

eod::live_link::CarGrab g_grab;  // game thread only

double now_s() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }

// Puts the held car under the cursor and stops it. True when it touches the ground.
bool hold_car(const eod::live_link::GuestOps &ops, float pos[3]) {
    const uint32_t car = resolve_car(g_grab.slot);
    eod::live_edit::Aim aim;
    if (!car || !eod::live_edit::aim(g_grab.cursor[0], g_grab.cursor[1], aim)) return false;
    g_grab.place(aim.eye, aim.dir, aim.solid, now_s(), pos);
    const float above[3] = {pos[0], pos[1] + 3.0f, pos[2]};
    float ground = 0.0f;
    const bool low = eod::live_edit::ground_below(above, ground) && pos[1] < ground + eod::live_link::CarGrab::kRideHeight;
    if (low) pos[1] = ground + eod::live_link::CarGrab::kRideHeight;
    float pose[12];
    make_yaw_rot(g_grab.yaw, pose);
    for (int i = 0; i < 3; ++i) pose[9 + i] = pos[i];
    const float zero[3] = {0.0f, 0.0f, 0.0f};
    apply_car_pose(g_grab.slot, car, pose, zero, zero, ops);
    clear_recovery_timers(g_grab.slot);
    return low;
}

// Lets the car go with the speed of the hand, or standing still.
void drop_car(const eod::live_link::GuestOps &ops, bool throw_it, float pos[3], float vel[3]) {
    const bool low = hold_car(ops, pos);
    g_grab.let_go(now_s(), low, vel);
    if (!throw_it) vel[0] = vel[1] = vel[2] = 0.0f;
    const uint32_t car = resolve_car(g_grab.slot);
    if (!car) return;
    float pose[12];
    for (int i = 0; i < 12; ++i) pose[i] = rf(car + kCarPose + static_cast<uint32_t>(i) * 4u);
    const float zero[3] = {0.0f, 0.0f, 0.0f};
    apply_car_pose(g_grab.slot, car, pose, vel, zero, ops);
}

struct PendingReq {
    Json req;
    std::shared_ptr<const eod::vfs::CustomMap> prebuilt_map;
    std::string prepare_error;
    std::mutex mu;
    std::condition_variable cv;
    bool done = false;
    Json reply;
};

struct LiveLinkServer {
    std::mutex ops_mu;
    eod::live_link::GuestOps ops{};
    eod::live_link::PaintBridgeOps paint_ops{};
    eod::live_link::InspectBridgeOps inspect_ops{};
    eod::live_link::WorldBridgeOps world_ops{};
    eod::live_link::UiTreeFn ui_tree_fn = nullptr;
    std::string telemetry_backend;
    bool telemetry_tracy = false;
    float telemetry_frame_ms = 0.0f;
    std::vector<float> frame_ms;  // real time between frames since perf.frames reset (ops_mu)
    std::chrono::steady_clock::time_point last_frame{};

    std::mutex state_mu;
    Sock listen_sock = kInvalidSock;
    uint16_t port = 0;
    std::atomic<bool> running{false};
    std::atomic<bool> stop_flag{false};
    std::thread worker;
    bool init_attempted = false;

    std::mutex queue_mu;
    std::deque<std::shared_ptr<PendingReq>> queue;

    // EE-thread-only simulation stepping state
    bool pause_hold = false;
    int step_remaining = 0;
    std::shared_ptr<PendingReq> step_pending;
};

LiveLinkServer &server() {
    static LiveLinkServer s;
    return s;
}

Json make_base_reply(const Json &req, bool ok) {
    Json r = Json::object();
    r["ok"] = ok;
    if (req.contains("id")) r["id"] = req["id"];
    if (req.contains("t")) r["t"] = req["t"];
    else if (req.contains("cmd")) r["t"] = req["cmd"];
    return r;
}

Json make_err_reply(const Json &req, const std::string &msg) {
    Json r = make_base_reply(req, false);
    r["err"] = msg;
    r["error"] = msg;
    return r;
}

bool read_boolish(const Json &j, const char *key, bool def) {
    if (!j.contains(key)) return def;
    const Json &v = j[key];
    if (v.is_boolean()) return v.get<bool>();
    if (v.is_number_integer()) return v.get<int64_t>() != 0;
    if (v.is_number_float()) return v.get<double>() != 0.0;
    return def;
}

std::string read_string_field(const Json &j, const char *key, const std::string &def = "") {
    if (!j.contains(key)) return def;
    const Json &v = j[key];
    return v.is_string() ? v.get<std::string>() : def;
}

float read_float_field(const Json &j, const char *key, float def) {
    if (!j.contains(key)) return def;
    const Json &v = j[key];
    if (!v.is_number()) return def;
    const float f = v.get<float>();
    return std::isfinite(f) ? f : def;
}

int read_int_field(const Json &j, const char *key, int def) {
    if (!j.contains(key)) return def;
    const Json &v = j[key];
    if (v.is_number_integer()) return v.get<int>();
    if (v.is_number_unsigned()) return static_cast<int>(v.get<uint64_t>());
    return def;
}

uint32_t read_u32_field(const Json &j, const char *key, uint32_t def) {
    if (!j.contains(key)) return def;
    const Json &v = j[key];
    if (v.is_number_unsigned()) return v.get<uint32_t>();
    if (v.is_number_integer()) {
        const int64_t n = v.get<int64_t>();
        return n >= 0 ? static_cast<uint32_t>(n) : def;
    }
    return def;
}

bool try_parse_rgba_value(const Json &v, uint32_t &out) {
    if (v.is_number_unsigned()) {
        out = v.get<uint32_t>();
        return true;
    }
    if (v.is_number_integer()) {
        out = static_cast<uint32_t>(v.get<int64_t>());
        return true;
    }
    if (v.is_string()) {
        std::string s = v.get<std::string>();
        if (!s.empty() && s[0] == '#') s.erase(0, 1);
        else if (s.size() > 2 && s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) s.erase(0, 2);
        if (s.size() == 6 || s.size() == 8) {
            char *end = nullptr;
            const unsigned long val = std::strtoul(s.c_str(), &end, 16);
            if (end == s.c_str() + s.size()) {
                out = (s.size() == 6) ? ((static_cast<uint32_t>(val) << 8) | 0xFFu)
                                      : static_cast<uint32_t>(val);
                return true;
            }
        }
    }
    return false;
}

uint32_t parse_rgba_field(const Json &j, const char *key, uint32_t def) {
    if (!j.contains(key)) return def;
    uint32_t out = def;
    return try_parse_rgba_value(j[key], out) ? out : def;
}

uint32_t resolve_active_paint_rgba(const eod::live_link::PaintBridgeOps &pops, uint32_t fallback) {
    if (pops.paint_state_json) {
        Json parsed = Json::parse(pops.paint_state_json(), nullptr, false);
        if (!parsed.is_discarded() && parsed.is_object() && parsed.contains("color_rgba")) {
            uint32_t active = fallback;
            if (try_parse_rgba_value(parsed["color_rgba"], active)) return active;
        }
    }
    return fallback;
}

int parse_camera_preset(const Json &j) {
    if (!j.contains("preset")) return -1;
    const Json &v = j["preset"];
    if (v.is_number_integer()) return v.get<int>();
    if (v.is_string()) {
        std::string s = v.get<std::string>();
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (s == "hero" || s == "hero34" || s == "3/4" || s == "three_quarter") return 0;
        if (s == "left") return 1;
        if (s == "right") return 2;
        if (s == "front" || s == "front_bumper" || s == "frontbumper") return 3;
        if (s == "rear" || s == "rear_bumper" || s == "rearbumper" || s == "back") return 4;
        if (s == "top" || s == "roof" || s == "top_roof" || s == "toproof") return 5;
        if (s == "hood") return 6;
    }
    return -1;
}

std::string get_cmd_name(const Json &req) {
    if (req.contains("t") && req["t"].is_string()) return req["t"].get<std::string>();
    if (req.contains("cmd") && req["cmd"].is_string()) return req["cmd"].get<std::string>();
    return "";
}

std::string to_lower_ascii(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

bool query_ui_tree(std::string &out_screen, std::vector<eod::live_link::UiWidgetNode> &out_widgets) {
    out_screen.clear();
    out_widgets.clear();
    auto &srv = server();
    eod::live_link::UiTreeFn fn = nullptr;
    {
        std::lock_guard<std::mutex> lk(srv.ops_mu);
        fn = srv.world_ops.get_ui_tree ? srv.world_ops.get_ui_tree : srv.ui_tree_fn;
    }
    if (!fn) return false;
    return fn(out_screen, out_widgets);
}

const char *default_renderer_backend() {
#if defined(EOD_VULKAN) || defined(EOD_PLUME)
    return "plume_vulkan";
#elif defined(_WIN32)
    return "d3d11";
#else
    return "software";
#endif
}

bool default_tracy_enabled() {
#ifdef TRACY_ENABLE
    return true;
#else
    return false;
#endif
}

Json build_state_json(const eod::live_link::GuestOps &ops) {
    Json s = Json::object();
    s["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
    s["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
    s["paused"] = g_ram ? (ee_r32(kAddrPauseState) != 0u || server().pause_hold) : server().pause_hold;
    s["mode"] = g_ram ? ee_r32(kAddrMode) : 0u;
    const uint32_t phys_cnt = g_ram ? ee_r32(kAddrCarCountPhys) : 0u;
    s["car_count"] = std::min<uint32_t>(phys_cnt, battle_layout::kMaxCars);

    if (const uint32_t car = resolve_car(0u)) {
        Json p0 = Json::object();
        p0["ptr"] = car;
        p0["pos"] = {rf(car + kCarPose + 36u), rf(car + kCarPose + 40u), rf(car + kCarPose + 44u)};
        p0["vel"] = {rf(car + kCarVel), rf(car + kCarVel + 4u), rf(car + kCarVel + 8u)};
        p0["right"] = {rf(car + kCarPose), rf(car + kCarPose + 4u), rf(car + kCarPose + 8u)};
        p0["up"] = {rf(car + kCarPose + 12u), rf(car + kCarPose + 16u), rf(car + kCarPose + 20u)};
        p0["fwd"] = {rf(car + kCarPose + 24u), rf(car + kCarPose + 28u), rf(car + kCarPose + 32u)};
        p0["damage"] = rf(car + kCarDamage);
        p0["wrecked"] = (ee_r32(car + kCarWreck) != 0u);
        s["player_car"] = std::move(p0);
    } else {
        s["player_car"] = nullptr;
    }

    if (g_ram) {
        Json cam = Json::object();
        cam["pos"] = {rf(kAddrCamPos), rf(kAddrCamPos + 4u), rf(kAddrCamPos + 8u)};
        Json rot = Json::array();
        for (uint32_t i = 0; i < 9u; ++i) rot.push_back(rf(kAddrCamRot + i * 4u));
        cam["rot"] = std::move(rot);
        cam["view"] = ee_r32(kAddrPlayer0View);
        cam["requested_view"] = ee_r32(kAddrReqCamView);
        s["cam"] = std::move(cam);
    }

    if (ops.get_live_ctrl) {
        const auto c = ops.get_live_ctrl();
        s["ctl"] = {
            {"ai_autodrive", c.ai_autodrive},
            {"free_cam", c.free_cam},
            {"camera_view", c.camera_view},
            {"speed_boost", c.speed_boost},
            {"grip_boost", c.grip_boost},
            {"ride_height_delta", c.ride_height_delta},
            {"arcade_mode", c.arcade_mode},
        };
    }

    if (const auto m = eod::vfs::active_map()) {
        s["map"] = {
            {"loaded", true},
            {"sha256", m->sha256},
            {"title", m->title},
            {"vertices", m->vertices.size()},
            {"triangles", m->indices.size() / 3u},
            {"navigation_nodes", m->navigation_route.size()},
        };
    } else {
        s["map"] = {{"loaded", false}, {"sha256", ""}};
    }
    return s;
}

void finish_req(const std::shared_ptr<PendingReq> &req, Json reply) {
    {
        std::lock_guard<std::mutex> lk(req->mu);
        req->reply = std::move(reply);
        req->done = true;
    }
    req->cv.notify_all();
}

void do_pause_sim(const eod::live_link::GuestOps &ops) {
    auto &srv = server();
    srv.pause_hold = true;
    if (g_ram) {
        ee_w32(kAddrPauseState, 1u);
        ee_w32(kAddrPauseRequest, 0u);
    }
    if (ops.pause_audio) ops.pause_audio();
}

void do_resume_sim(const eod::live_link::GuestOps &ops) {
    auto &srv = server();
    srv.pause_hold = false;
    if (g_ram) {
        ee_w32(kAddrPauseState, 0u);
        ee_w32(kAddrPauseRequest, 2u);
    }
    if (ops.unpause_sim) ops.unpause_sim();
    if (ops.resume_audio) ops.resume_audio();
}

bool read_vec3(const Json &j, const char *key, float out[3]) {
    if (!j.contains(key) || !j[key].is_array() || j[key].size() != 3) return false;
    for (size_t i = 0; i < 3; ++i) {
        if (!j[key][i].is_number()) return false;
        const float v = j[key][i].get<float>();
        if (!std::isfinite(v)) return false;
        out[i] = v;
    }
    return true;
}

void execute_on_ee(const std::shared_ptr<PendingReq> &pr) {
    auto &srv = server();
    eod::live_link::GuestOps ops;
    {
        std::lock_guard<std::mutex> lk(srv.ops_mu);
        ops = srv.ops;
    }

    const Json &req = pr->req;
    const std::string cmd = get_cmd_name(req);

    if (cmd == "hello") {
        Json r = make_base_reply(req, true);
        Json st = build_state_json(ops);
        r["protocol"] = 1;
        r["ver"] = 1;
        r["port"] = srv.port;
        r["max_cars"] = battle_layout::kMaxCars;
        r["vblank"] = st["vblank"];
        r["paused"] = st["paused"].get<bool>() ? 1 : 0;
        r["cars"] = st["car_count"];
        r["state"] = std::move(st);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "state") {
        Json r = make_base_reply(req, true);
        Json st = build_state_json(ops);
        r["vblank"] = st["vblank"];
        r["race_tick"] = st["race_tick"];
        r["paused"] = st["paused"].get<bool>() ? 1 : 0;
        if (!st["player_car"].is_null()) {
            Json car0 = st["player_car"];
            car0["slot"] = 0;
            r["cars"] = Json::array({std::move(car0)});
        } else {
            r["cars"] = Json::array();
        }
        r["state"] = std::move(st);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "sim") {
        std::string op = read_string_field(req, "op", "");
        int step_frames = -1;
        if (op.empty()) {
            if (req.contains("step") && req["step"].is_number_integer()) {
                op = "step";
                step_frames = req["step"].get<int>();
            } else if (req.contains("pause")) {
                op = read_boolish(req, "pause", false) ? "pause" : "resume";
            }
        } else if (op == "step") {
            step_frames = req.contains("frames") ? read_int_field(req, "frames", 1) : read_int_field(req, "step", 1);
        }
        if (op == "pause") {
            if (srv.step_pending) {
                finish_req(srv.step_pending, make_err_reply(srv.step_pending->req, "Interrupted by pause"));
                srv.step_pending.reset();
                srv.step_remaining = 0;
            }
            do_pause_sim(ops);
            Json r = make_base_reply(req, true);
            r["paused"] = true;
            r["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
            r["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
            finish_req(pr, std::move(r));
            return;
        }
        if (op == "resume" || op == "run") {
            if (srv.step_pending) {
                finish_req(srv.step_pending, make_err_reply(srv.step_pending->req, "Interrupted by resume"));
                srv.step_pending.reset();
                srv.step_remaining = 0;
            }
            do_resume_sim(ops);
            Json r = make_base_reply(req, true);
            r["paused"] = false;
            r["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
            r["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
            finish_req(pr, std::move(r));
            return;
        }
        if (op == "step") {
            const int frames = std::clamp(step_frames >= 0 ? step_frames : 1, 0, 240);
            if (srv.step_pending) {
                finish_req(srv.step_pending, make_err_reply(srv.step_pending->req, "Superseded by newer step request"));
                srv.step_pending.reset();
                srv.step_remaining = 0;
            }
            if (frames == 0) {
                do_pause_sim(ops);
                Json r = make_base_reply(req, true);
                r["paused"] = true;
                r["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
                r["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
                finish_req(pr, std::move(r));
                return;
            }
            do_resume_sim(ops);
            srv.pause_hold = true; // Re-pause automatically when step_remaining reaches 0
            srv.step_remaining = frames;
            srv.step_pending = pr;
            return;
        }
        finish_req(pr, make_err_reply(req, "Unknown sim op (expected pause|resume|step)"));
        return;
    }

    if (Json reply; eod::live_edit::handle(cmd, req, reply)) {
        // Everybody in an online match sees what the host's Creation Kit changed.
        if (reply.value("ok", false) || reply.value("applied", 0) > 0) eod::live_share::journal().add(req);
        Json r = make_base_reply(req, reply.value("ok", false));
        r.update(reply);
        if (r.contains("error")) r["err"] = r["error"];
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "map.load") {
        if (!pr->prebuilt_map) {
            finish_req(pr, make_err_reply(req, pr->prepare_error.empty() ? "Map prepare failed" : pr->prepare_error));
            return;
        }
        std::string err;
        const bool mounted = eod::vfs::mount_prebuilt(pr->prebuilt_map, eod::vfs::Layer::EphemeralPie, err);
        if (!mounted) {
            finish_req(pr, make_err_reply(req, err));
            return;
        }
        if (!pr->prebuilt_map->visual_track.empty()) {
            eod::engine::request_world_track(pr->prebuilt_map->visual_track);
        } else if (!pr->prebuilt_map->base_arena.empty()) {
            eod::engine::request_track(pr->prebuilt_map->base_arena);
        }
        Json r = make_base_reply(req, true);
        r["sha256"] = pr->prebuilt_map->sha256;
        r["title"] = pr->prebuilt_map->title;
        r["vertices"] = pr->prebuilt_map->vertices.size();
        r["triangles"] = pr->prebuilt_map->indices.size() / 3u;
        r["navigation_nodes"] = pr->prebuilt_map->navigation_route.size();
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "map.unload") {
        eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
        finish_req(pr, make_base_reply(req, true));
        return;
    }

    if (cmd == "car.pose") {
        const uint32_t slot = read_u32_field(req, "slot", 0u);
        const uint32_t car = resolve_car(slot);
        if (!car) {
            finish_req(pr, make_err_reply(req, "No active car at requested slot"));
            return;
        }
        float pose[12] = {};
        for (int i = 0; i < 12; ++i) pose[i] = rf(car + kCarPose + static_cast<uint32_t>(i) * 4u);

        bool teleported = false;
        float new_pos[3] = {};
        if (read_vec3(req, "pos", new_pos)) {
            pose[9] = new_pos[0]; pose[10] = new_pos[1]; pose[11] = new_pos[2];
            teleported = true;
        }
        if (req.contains("rot") && req["rot"].is_array() && req["rot"].size() == 9) {
            bool rot_ok = true;
            float rot[9] = {};
            for (size_t i = 0; i < 9; ++i) {
                if (!req["rot"][i].is_number() || !std::isfinite(req["rot"][i].get<float>())) rot_ok = false;
                else rot[i] = req["rot"][i].get<float>();
            }
            if (rot_ok) {
                std::memcpy(pose, rot, sizeof(rot));
                teleported = true;
            }
        } else if (req.contains("yaw") && req["yaw"].is_number()) {
            const float yaw = req["yaw"].get<float>();
            if (std::isfinite(yaw)) {
                make_yaw_rot(yaw, pose);
                teleported = true;
            }
        } else if (read_boolish(req, "upright", false)) {
            const float fx = pose[6], fz = pose[8];
            const float yaw = (std::hypot(fx, fz) > 1e-4f) ? std::atan2(fx, fz) : 0.0f;
            make_yaw_rot(yaw, pose);
        }

        float vel[3] = {rf(car + kCarVel), rf(car + kCarVel + 4u), rf(car + kCarVel + 8u)};
        float angvel[3] = {rf(car + kCarAngVel), rf(car + kCarAngVel + 4u), rf(car + kCarAngVel + 8u)};
        if (read_boolish(req, "zero_vel", teleported)) {
            vel[0] = vel[1] = vel[2] = 0.0f;
            angvel[0] = angvel[1] = angvel[2] = 0.0f;
        }
        read_vec3(req, "vel", vel);
        read_vec3(req, "angvel", angvel);

        apply_car_pose(slot, car, pose, vel, angvel, ops);
        Json r = make_base_reply(req, true);
        r["slot"] = slot;
        r["pos"] = {pose[9], pose[10], pose[11]};
        finish_req(pr, std::move(r));
        return;
    }

    // {"uv":[x,y]} takes hold of the nearest car under the cursor.
    if (cmd == "car.grab" || cmd == "car.drag") {
        float uv[2] = {};
        const bool ok = req.contains("uv") && req["uv"].is_array() && req["uv"].size() == 2 && req["uv"][0].is_number() && req["uv"][1].is_number();
        if (ok) uv[0] = req["uv"][0].get<float>(), uv[1] = req["uv"][1].get<float>();
        if (!ok || !std::isfinite(uv[0]) || !std::isfinite(uv[1])) {
            finish_req(pr, make_err_reply(req, cmd + " needs uv"));
            return;
        }
        if (cmd == "car.grab") {
            eod::live_edit::Aim aim;
            if (!eod::live_edit::aim(uv[0], uv[1], aim)) {
                finish_req(pr, make_err_reply(req, "The game has not drawn the track yet"));
                return;
            }
            const float reach = aim.solid > 0.0f ? aim.solid + 1.6f : 20000.0f;
            const uint32_t n = g_ram ? std::min<uint32_t>(ee_r32(kAddrCarCountPhys), battle_layout::kMaxCars) : 0u;
            float best = reach;
            g_grab.active = false;
            for (uint32_t i = 0; i < n; ++i) {
                const uint32_t car = resolve_car(i);
                if (!car || netplay_car::is_puppet(car)) continue;
                float at[3], to[3], along = 0.0f, off = 0.0f;
                for (int k = 0; k < 3; ++k) {
                    at[k] = rf(car + kCarPose + 36u + static_cast<uint32_t>(k) * 4u);
                    to[k] = at[k] + (k == 1 ? 0.3f : 0.0f) - aim.eye[k];
                    along += to[k] * aim.dir[k];
                }
                for (int k = 0; k < 3; ++k) off += (to[k] - along * aim.dir[k]) * (to[k] - along * aim.dir[k]);
                if (!(along > 0.0f) || along >= best || off > 1.5f * 1.5f) continue;
                best = along;
                const float fx = rf(car + kCarPose + 24u), fz = rf(car + kCarPose + 32u);
                g_grab.yaw = std::hypot(fx, fz) > 1e-4f ? std::atan2(fx, fz) : 0.0f;
                g_grab.begin(i, at, aim.eye, aim.dir, along, now_s());
            }
        }
        g_grab.cursor[0] = uv[0], g_grab.cursor[1] = uv[1];
        g_grab.heard = now_s();
        Json r = make_base_reply(req, true);
        r["slot"] = g_grab.active ? Json(g_grab.slot) : Json(nullptr);
        if (float pos[3] = {}; g_grab.active) {
            hold_car(ops, pos);
            r["pos"] = {pos[0], pos[1], pos[2]};
        }
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "car.drop") {  // {"throw":true} keeps the speed of the hand
        Json r = make_base_reply(req, true);
        r["slot"] = nullptr;
        if (g_grab.active) {
            float pos[3] = {}, vel[3] = {};
            const bool paused = server().pause_hold || (g_ram && ee_r32(kAddrPauseState) != 0u);
            r["slot"] = g_grab.slot;
            drop_car(ops, read_boolish(req, "throw", false) && !paused, pos, vel);
            r["pos"] = {pos[0], pos[1], pos[2]};
            r["vel"] = {vel[0], vel[1], vel[2]};
        }
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "car.reset") {
        const uint32_t slot = read_u32_field(req, "slot", 0u);
        const std::string mode = read_string_field(req, "mode", "auto");
        const uint32_t car = resolve_car(slot);
        if (!car) {
            finish_req(pr, make_err_reply(req, "No active car at requested slot"));
            return;
        }

        if (mode == "respawn" && g_ram && ee_r32(kAddrMode) == kModeBattle && ops.battle_respawn) {
            const uint32_t master = ee_r32(kAddrBattleMaster);
            if (valid_ram(master, battle_layout::kMasterSize) &&
                ee_r32(master) == battle_layout::kMasterVtable &&
                slot < ee_r32(master + battle_layout::kCount)) {
                if (ops.battle_respawn(master, slot)) {
                    clear_recovery_timers(slot);
                    Json r = make_base_reply(req, true);
                    r["slot"] = slot;
                    r["method"] = "battle_respawn";
                    r["pos"] = {rf(car + kCarPose + 36u), rf(car + kCarPose + 40u), rf(car + kCarPose + 44u)};
                    finish_req(pr, std::move(r));
                    return;
                }
            }
        }

        if (ops.repair_car) ops.repair_car(car);
        else fallback_repair_car(car);
        if (ops.reset_slot_hud) ops.reset_slot_hud(slot);
        clear_recovery_timers(slot);

        float pose[12] = {};
        for (int i = 0; i < 12; ++i) pose[i] = rf(car + kCarPose + static_cast<uint32_t>(i) * 4u);
        float px = pose[9], py = pose[10], pz = pose[11];
        float fx = pose[6], fz = pose[8];
        float yaw = (std::hypot(fx, fz) > 1e-4f) ? std::atan2(fx, fz) : 0.0f;

        bool explicit_pos = false;
        float req_pos[3] = {};
        if (read_vec3(req, "pos", req_pos)) {
            px = req_pos[0]; py = req_pos[1]; pz = req_pos[2];
            explicit_pos = true;
        } else if (mode == "spawn" || !std::isfinite(py) || py < -400.0f) {
            if (const auto m = eod::vfs::active_map()) {
                const auto &spawns = !m->grid_starts.empty() ? m->grid_starts : m->battle_respawns;
                if (!spawns.empty()) {
                    const auto &sp = spawns[slot % spawns.size()];
                    px = sp.position[0]; py = sp.position[1] + 0.65f; pz = sp.position[2];
                    yaw = sp.heading;
                    explicit_pos = true;
                }
            }
        }
        if (req.contains("yaw") && req["yaw"].is_number() && std::isfinite(req["yaw"].get<float>())) {
            yaw = req["yaw"].get<float>();
        }

        if (!explicit_pos) {
            const float up_y = pose[4];
            float ground_y = py;
            bool has_ground = false;
            if (const auto m = eod::vfs::active_map()) {
                eod::physics::MapContact hit;
                if (m->collision.ground({px, py + 25.0f, pz}, py - 100.0f, hit)) {
                    ground_y = hit.point[1];
                    has_ground = true;
                }
            }
            if (!has_ground && ops.ground_snap_y) {
                float gy = py;
                if (ops.ground_snap_y(px, pz, gy)) {
                    ground_y = gy;
                    has_ground = true;
                }
            }
            if (!std::isfinite(py)) py = has_ground ? ground_y + 0.75f : 1.0f;
            else if (up_y < 0.6f) py = std::max(py + 0.65f, has_ground ? ground_y + 0.75f : py + 0.65f);
            else if (has_ground && py < ground_y + 0.25f) py = ground_y + 0.65f;
        }

        make_yaw_rot(yaw, pose);
        pose[9] = px; pose[10] = py; pose[11] = pz;
        const float zero[3] = {0.0f, 0.0f, 0.0f};
        apply_car_pose(slot, car, pose, zero, zero, ops);

        Json r = make_base_reply(req, true);
        r["slot"] = slot;
        r["method"] = "repair_upright";
        r["pos"] = {px, py, pz};
        r["damage"] = rf(car + kCarDamage);
        r["wrecked"] = (ee_r32(car + kCarWreck) != 0u);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "cam") {
        if (!g_ram) {
            finish_req(pr, make_err_reply(req, "Guest RAM not initialized"));
            return;
        }
        if (req.contains("view") && req["view"].is_number_integer()) {
            const int view = req["view"].get<int>();
            if (view >= 0 && view < 19) {
                ee_w32(kAddrPlayer0View, static_cast<uint32_t>(view));
                ee_w32(kAddrReqCamView, static_cast<uint32_t>(view));
                if (ops.set_live_ctrl) {
                    PieLiveControlUpdate u{};
                    u.has_camera_view = true;
                    u.camera_view = view;
                    ops.set_live_ctrl(u);
                }
            }
        }
        float pos[3] = {rf(kAddrCamPos), rf(kAddrCamPos + 4u), rf(kAddrCamPos + 8u)};
        const bool has_pos = read_vec3(req, "pos", pos);
        if (has_pos) {
            for (int i = 0; i < 3; ++i) wf(kAddrCamPos + static_cast<uint32_t>(i) * 4u, pos[i]);
        }
        float yaw = 0.0f, pitch = 0.0f;
        const bool has_yaw = req.contains("yaw") && req["yaw"].is_number() && std::isfinite(req["yaw"].get<float>());
        const bool has_pitch = req.contains("pitch") && req["pitch"].is_number() && std::isfinite(req["pitch"].get<float>());
        if (has_yaw) yaw = req["yaw"].get<float>();
        if (has_pitch) pitch = std::clamp(req["pitch"].get<float>(), -1.45f, 1.45f);
        if (req.contains("rot") && req["rot"].is_array() && req["rot"].size() == 9) {
            bool ok = true;
            float rot[9] = {};
            for (size_t i = 0; i < 9; ++i) {
                if (!req["rot"][i].is_number() || !std::isfinite(req["rot"][i].get<float>())) ok = false;
                else rot[i] = req["rot"][i].get<float>();
            }
            if (ok) {
                for (uint32_t i = 0; i < 9u; ++i) wf(kAddrCamRot + i * 4u, rot[i]);
            }
        } else if (has_yaw || has_pitch) {
            const float cy = std::cos(yaw), sy = std::sin(yaw);
            const float cp = std::cos(pitch), sp = std::sin(pitch);
            const float rot[9] = {
                cy, 0.0f, -sy,
                -sy * sp, cp, -cy * sp,
                sy * cp, sp, cy * cp,
            };
            for (uint32_t i = 0; i < 9u; ++i) wf(kAddrCamRot + i * 4u, rot[i]);
        }
        if ((has_pos || has_yaw || has_pitch) && ops.set_free_cam_pose) {
            ops.set_free_cam_pose(has_pos ? pos : nullptr, has_yaw ? &yaw : nullptr, has_pitch ? &pitch : nullptr);
        }
        Json r = make_base_reply(req, true);
        r["pos"] = {rf(kAddrCamPos), rf(kAddrCamPos + 4u), rf(kAddrCamPos + 8u)};
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "freecam") {
        const bool on = read_boolish(req, "on", true);
        if (ops.set_live_ctrl) {
            PieLiveControlUpdate u{};
            u.has_free_cam = true;
            u.free_cam = on;
            ops.set_live_ctrl(u);
        }
        float pos[3] = {};
        const bool has_pos = read_vec3(req, "pos", pos);
        float yaw = 0.0f, pitch = 0.0f;
        const bool has_yaw = req.contains("yaw") && req["yaw"].is_number() && std::isfinite(req["yaw"].get<float>());
        const bool has_pitch = req.contains("pitch") && req["pitch"].is_number() && std::isfinite(req["pitch"].get<float>());
        if (has_yaw) yaw = req["yaw"].get<float>();
        if (has_pitch) pitch = std::clamp(req["pitch"].get<float>(), -1.45f, 1.45f);
        if (ops.set_free_cam_pose && (has_pos || has_yaw || has_pitch)) {
            ops.set_free_cam_pose(has_pos ? pos : nullptr, has_yaw ? &yaw : nullptr, has_pitch ? &pitch : nullptr);
        }
        Json r = make_base_reply(req, true);
        r["free_cam"] = on;
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "ctl") {
        PieLiveControlUpdate u{};
        if (req.contains("ai_autodrive")) {
            u.has_ai_autodrive = true;
            u.ai_autodrive = read_boolish(req, "ai_autodrive", false);
        }
        if (req.contains("free_cam")) {
            u.has_free_cam = true;
            u.free_cam = read_boolish(req, "free_cam", false);
        }
        if (req.contains("camera_view") && req["camera_view"].is_number_integer()) {
            u.has_camera_view = true;
            u.camera_view = req["camera_view"].get<int>();
        }
        if (req.contains("speed_boost") && req["speed_boost"].is_number()) {
            u.has_speed_boost = true;
            u.speed_boost = req["speed_boost"].get<float>();
        }
        if (req.contains("grip_boost") && req["grip_boost"].is_number()) {
            u.has_grip_boost = true;
            u.grip_boost = req["grip_boost"].get<float>();
        } else if (req.contains("grip") && req["grip"].is_number()) {
            u.has_grip_boost = true;
            u.grip_boost = req["grip"].get<float>();
        }
        if (req.contains("ride_height_delta") && req["ride_height_delta"].is_number()) {
            u.has_ride_height_delta = true;
            u.ride_height_delta = req["ride_height_delta"].get<float>();
        }
        if (req.contains("arcade_mode") && req["arcade_mode"].is_number_integer()) {
            u.has_arcade_mode = true;
            u.arcade_mode = req["arcade_mode"].get<int>();
        }
        if (ops.set_live_ctrl) ops.set_live_ctrl(u);
        Json r = make_base_reply(req, true);
        if (ops.get_live_ctrl) {
            const auto cur = ops.get_live_ctrl();
            r["ai_autodrive"] = cur.ai_autodrive;
            r["free_cam"] = cur.free_cam;
            r["camera_view"] = cur.camera_view;
            r["speed_boost"] = cur.speed_boost;
            r["grip_boost"] = cur.grip_boost;
            r["ride_height_delta"] = cur.ride_height_delta;
            r["arcade_mode"] = cur.arcade_mode;
        }
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "peek") {
        const uint32_t addr = read_u32_field(req, "addr", 0u);
        const uint32_t count = std::clamp(read_u32_field(req, "count", 1u), 1u, 256u);
        const std::string kind = read_string_field(req, "type", "u32");
        if (!valid_ram(addr, count * 4u)) {
            finish_req(pr, make_err_reply(req, "Address out of aligned EE RAM range"));
            return;
        }
        Json vals = Json::array();
        for (uint32_t i = 0; i < count; ++i) {
            if (kind == "f32") vals.push_back(rf(addr + i * 4u));
            else vals.push_back(ee_r32(addr + i * 4u));
        }
        Json r = make_base_reply(req, true);
        r["addr"] = addr;
        r["values"] = std::move(vals);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "poke") {
        const uint32_t addr = read_u32_field(req, "addr", 0u);
        const std::string kind = read_string_field(req, "type", "u32");
        if (!req.contains("values") || !req["values"].is_array() || req["values"].empty() ||
            req["values"].size() > 256u) {
            finish_req(pr, make_err_reply(req, "Expected non-empty values array (max 256)"));
            return;
        }
        const uint32_t count = static_cast<uint32_t>(req["values"].size());
        // Protect low kernel/vectors [0, 0x100000); allow game data/heap/globals >= 0x100000.
        if (addr < 0x00100000u || !valid_ram(addr, count * 4u)) {
            finish_req(pr, make_err_reply(req, "Poke address must be 4-byte aligned in [0x00100000, EE_RAM_SIZE)"));
            return;
        }
        for (uint32_t i = 0; i < count; ++i) {
            if (!req["values"][i].is_number()) continue;
            if (kind == "f32") wf(addr + i * 4u, req["values"][i].get<float>());
            else ee_w32(addr + i * 4u, req["values"][i].get<uint32_t>());
        }
        Json r = make_base_reply(req, true);
        r["addr"] = addr;
        r["count"] = count;
        finish_req(pr, std::move(r));
        return;
    }

    // ---- Native C++20 World Editor MCP commands --------------------------------------
    if (cmd.rfind("editor.", 0) == 0) {
        const int timeout_ms = (cmd == "editor.recook_and_drive") ? 25000 : 5000;
        const std::string raw = eod::editor::submit_editor_mcp_json(req.dump(), timeout_ms);
        Json parsed = Json::parse(raw, nullptr, false);
        if (parsed.is_object()) {
            Json r = make_base_reply(req, parsed.value("ok", false));
            for (auto it = parsed.begin(); it != parsed.end(); ++it) {
                if (!r.contains(it.key())) r[it.key()] = it.value();
            }
            finish_req(pr, std::move(r));
        } else {
            finish_req(pr, make_err_reply(req, "Invalid JSON from editor MCP bridge"));
        }
        return;
    }

    // ---- Paint Studio commands -------------------------------------------------------
    if (cmd.rfind("paint.", 0) == 0) {
        const auto pops = eod::live_link::paint_bridge_ops();
        if (cmd == "paint.state") {
            if (!pops.paint_state_json) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const std::string raw = pops.paint_state_json();
            Json parsed = Json::parse(raw, nullptr, false);
            Json r = make_base_reply(req, true);
            if (!parsed.is_discarded() && parsed.is_object()) {
                r["state"] = parsed;
                for (auto it = parsed.begin(); it != parsed.end(); ++it) {
                    if (!r.contains(it.key())) r[it.key()] = it.value();
                }
            } else {
                r["audit_json"] = raw;
            }
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.open") {
            if (!pops.paint_open) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const uint32_t vid = read_u32_field(req, "vehicle_id", 0u);
            const int slot = read_int_field(req, "garage_slot", 0);
            const std::string stem = read_string_field(req, "car_stem", "");
            const bool ok = pops.paint_open(vid, slot, stem);
            Json r = make_base_reply(req, ok);
            r["vehicle_id"] = vid;
            r["garage_slot"] = slot;
            r["car_stem"] = stem;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.close") {
            if (!pops.paint_close) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const bool save = read_boolish(req, "save", true);
            const bool ok = pops.paint_close(save);
            Json r = make_base_reply(req, ok);
            r["save"] = save;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.camera") {
            if (!pops.paint_camera) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const int preset = parse_camera_preset(req);
            const bool snap = read_boolish(req, "snap", true);
            const bool has_yaw = req.contains("yaw") && req["yaw"].is_number();
            const bool has_pitch = req.contains("pitch") && req["pitch"].is_number();
            const bool has_dist = req.contains("dist") && req["dist"].is_number();
            const float yaw = has_yaw ? req["yaw"].get<float>() : 0.0f;
            const float pitch = has_pitch ? req["pitch"].get<float>() : 0.0f;
            const float dist = has_dist ? req["dist"].get<float>() : 0.0f;
            const bool ok = pops.paint_camera(preset, snap, has_yaw, yaw, has_pitch, pitch, has_dist, dist);
            Json r = make_base_reply(req, ok);
            if (preset >= 0) r["preset"] = preset;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.fill") {
            if (!pops.paint_fill) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            uint32_t rgba = 0u;
            bool has_explicit = false;
            const char *color_key = nullptr;
            if (req.contains("rgba") && !req["rgba"].is_null()) color_key = "rgba";
            else if (req.contains("color") && !req["color"].is_null()) color_key = "color";
            if (color_key) {
                const Json &cv = req[color_key];
                if (!(cv.is_string() && cv.get<std::string>().empty())) {
                    if (!try_parse_rgba_value(cv, rgba)) {
                        finish_req(pr, make_err_reply(req, std::string("Invalid ") + color_key + " value for paint.fill"));
                        return;
                    }
                    has_explicit = true;
                }
            }
            if (!has_explicit) {
                rgba = resolve_active_paint_rgba(pops, 0xE63946FFu);
            }
            const std::string finish = read_string_field(req, "finish", "solid");
            const bool ok = pops.paint_fill(rgba, finish);
            Json r = make_base_reply(req, ok);
            r["rgba"] = rgba;
            r["finish"] = finish;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.stroke") {
            if (!pops.paint_stroke) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const bool screen_space = req.contains("nx0") || req.contains("ny0") || req.contains("nx1") || req.contains("ny1");
            const float x0 = screen_space ? read_float_field(req, "nx0", 0.5f) : read_float_field(req, "u0", 0.5f);
            const float y0 = screen_space ? read_float_field(req, "ny0", 0.5f) : read_float_field(req, "v0", 0.5f);
            const float x1 = screen_space ? read_float_field(req, "nx1", x0) : read_float_field(req, "u1", x0);
            const float y1 = screen_space ? read_float_field(req, "ny1", y0) : read_float_field(req, "v1", y0);
            const float aspect = read_float_field(req, "aspect", 16.0f / 9.0f);
            const uint32_t rgba = parse_rgba_field(req, "rgba", 0xFFFFFFFFu);
            const float radius = read_float_field(req, "radius", 32.0f);
            const float hardness = read_float_field(req, "hardness", 0.65f);
            const float opacity = read_float_field(req, "opacity", 1.0f);
            const bool symmetry = read_boolish(req, "symmetry", false);
            const bool ok = pops.paint_stroke(screen_space, x0, y0, x1, y1, aspect, rgba, radius, hardness, opacity, symmetry);
            Json r = make_base_reply(req, ok);
            r["screen_space"] = screen_space;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.decal") {
            if (!pops.paint_decal) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const std::string shape = read_string_field(req, "shape", "racing_stripe");
            const float u = read_float_field(req, "u", 0.5f);
            const float v = read_float_field(req, "v", 0.5f);
            const float w = read_float_field(req, "w", 0.25f);
            const float h = read_float_field(req, "h", 0.25f);
            const float rot_deg = read_float_field(req, "rot_deg", 0.0f);
            const uint32_t rgba = parse_rgba_field(req, "rgba", 0xFFFFFFFFu);
            const bool symmetry = read_boolish(req, "symmetry", false);
            const uint32_t layer_id = pops.paint_decal(shape, u, v, w, h, rot_deg, rgba, symmetry);
            Json r = make_base_reply(req, layer_id != 0);
            r["layer_id"] = layer_id;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.undo") {
            if (!pops.paint_undo) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            finish_req(pr, make_base_reply(req, pops.paint_undo()));
            return;
        }
        if (cmd == "paint.redo") {
            if (!pops.paint_redo) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            finish_req(pr, make_base_reply(req, pops.paint_redo()));
            return;
        }
        if (cmd == "paint.save") {
            if (!pops.paint_save) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            std::string design_id;
            const bool ok = pops.paint_save(&design_id);
            Json r = make_base_reply(req, ok);
            r["design_id"] = design_id;
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.verify") {
            if (!pops.paint_verify_json) { finish_req(pr, make_err_reply(req, "paint.verify unavailable")); return; }
            Json r = Json::parse(pops.paint_verify_json(), nullptr, false);
            r.update(make_base_reply(req, r.value("identical", false)));
            finish_req(pr, std::move(r));
            return;
        }
        if (cmd == "paint.export_png") {
            if (!pops.paint_export_png) {
                finish_req(pr, make_err_reply(req, "Paint Studio bridge unavailable"));
                return;
            }
            const std::string path = read_string_field(req, "path", "");
            if (path.empty()) {
                finish_req(pr, make_err_reply(req, "Missing path for paint.export_png"));
                return;
            }
            const bool wireframe = read_boolish(req, "wireframe", false);
            const bool ok = pops.paint_export_png(path, wireframe);
            Json r = make_base_reply(req, ok);
            r["path"] = path;
            r["wireframe"] = wireframe;
            finish_req(pr, std::move(r));
            return;
        }
    }

    if (cmd == "inspect.click") {
        const auto iops = eod::live_link::inspect_bridge_ops();
        if (!iops.inspect_click) {
            finish_req(pr, make_err_reply(req, "Visual Inspector bridge unavailable"));
            return;
        }
        const int x = read_int_field(req, "x", -1);
        const int y = read_int_field(req, "y", -1);
        const bool ok = iops.inspect_click(x, y);
        Json r = make_base_reply(req, ok);
        r["x"] = x;
        r["y"] = y;
        r["output_dir"] = "debug_inspect";
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd.starts_with("match.")) {   // rules, roles and orders of a match: src/match_script.h has the words
        Json r = make_base_reply(req, true);
        if (ops.match_command) r.update(Json::parse(ops.match_command(req.dump())));
        else r["ok"] = false;
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "race.cars") {  // every car's motion in one frame; line progress is worked out by the caller
        Json arr = Json::array();
        const uint32_t n = g_ram ? std::min<uint32_t>(ee_r32(kAddrCarCountPhys), battle_layout::kMaxCars) : 0u;
        for (uint32_t i = 0; i < n; ++i) {
            const uint32_t car = resolve_car(i);
            if (!car) continue;
            arr.push_back({i, rf(car + kCarPose + 36u), rf(car + kCarPose + 40u), rf(car + kCarPose + 44u), rf(car + kCarVel),
                           rf(car + kCarVel + 4u), rf(car + kCarVel + 8u), rf(car + kCarPose + 16u), rf(car + kCarDamage),
                           ee_r32(car + kCarWreck) != 0u, rf(car + kCarPose + 24u), rf(car + kCarPose + 32u),
                           netplay_car::is_human(car), netplay_car::is_puppet(car)});
        }
        Json r = make_base_reply(req, true);
        r["fields"] = {"slot", "x", "y", "z", "vx", "vy", "vz", "up_y", "damage", "wrecked", "nose_x", "nose_z", "human", "remote"};
        r["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
        r["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
        r["mode"] = g_ram ? ee_r32(kAddrMode) : 0u;
        r["cars"] = std::move(arr);
        const float *eye = camera_chase_eye();  // src/hle_camera.cpp; added tracks only
        r["chase_eye"] = {{"placed", {eye[0], eye[1], eye[2]}}, {"drawn", {eye[3], eye[4], eye[5]}}};
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "race.motion") {  // how evenly every car moved on every world step since the last reset
        Json arr = Json::array();
        const uint32_t n = g_ram ? std::min<uint32_t>(ee_r32(kAddrCarCountPhys), battle_layout::kMaxCars) : 0u;
        for (uint32_t i = 0; i < n; ++i) {
            const auto &c = motion_watch::car(i);
            arr.push_back({i, c.human, c.remote, c.steps, c.hops, c.worst_hop * 100.f, c.worst_tick, c.turn_hops, c.worst_turn, c.frozen, c.placed, c.surges, c.worst_surge, c.surge_steps ? c.surge_sum / c.surge_steps : 0.f});
        }
        const auto clock = motion_watch::clock();
        if (read_boolish(req, "reset", false)) motion_watch::reset();
        Json r = make_base_reply(req, true);
        r["fields"] = {"slot", "human", "remote", "steps", "hops", "worst_hop_cm", "worst_tick", "turn_hops", "worst_turn_deg", "times_frozen", "placed", "surges", "worst_surge_pct", "mean_surge_pct"};
        r["cars"] = std::move(arr);
        r["clock"] = {{"steps", clock.steps}, {"late", clock.late}, {"doubled", clock.doubled}, {"skipped", clock.skipped}, {"worst_ms", clock.worst_ms}};
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "race.line") {  // the racing lines the AI is using now: main loop nodes {x, z, metres from the start}
        Json lines = Json::array();
        const uint32_t entries = g_ram ? ee_r32(0x3CD1B4u) : 0u;
        for (uint32_t i = 0; entries <= 8u && i < entries; ++i) {
            const uint32_t line = ee_r32(0x3CD190u + i * 12u);
            if (!valid_ram(line, 48u) || ee_r32(line) != 0x104F128Bu || ee_r32(line + 8u) != 60u) continue;
            const uint32_t root = ee_r32(line + 32u);
            Json nodes = Json::array();
            for (uint32_t at = root, k = 0; k < 4096u && valid_ram(at, 60u); ++k) {
                nodes.push_back({rf(at), rf(at + 4u), rf(at + 28u)});
                at = ee_r32(at + 20u);
                if (at == root) break;
            }
            lines.push_back({{"class", ee_r32(0x3CD194u + i * 12u)}, {"length", rf(line + 12u)}, {"nodes", std::move(nodes)}});
        }
        Json r = make_base_reply(req, true);
        r["lines"] = std::move(lines);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "world.full_state") {
        const auto wops = eod::live_link::world_bridge_ops();
        eod::live_link::WorldStateSnapshot snap{};
        const bool has_bridge = (wops.get_world_state && wops.get_world_state(snap));

        const uint32_t mode_id = g_ram ? ee_r32(kAddrMode) : 0u;
        const bool paused = g_ram ? (ee_r32(kAddrPauseState) != 0u || srv.pause_hold) : srv.pause_hold;

        std::string screen = snap.screen;
        if (screen.empty()) {
            if (snap.paint_open) screen = "paint_studio";
            else if (snap.overlay_open) screen = "play_hub";
            else if (mode_id == 0x08000226u) screen = "career_homebase";
            else if (g_ram && ee_r32(kAddrCarCountPhys) > 0u) screen = paused ? "race_paused" : "race_live";
            else screen = "menu";
        }

        std::string map_name = snap.map_name;
        if (map_name.empty()) {
            if (const auto m = eod::vfs::active_map()) map_name = m->title;
        }

        bool career_active = snap.career_active;
        bool career_in_eve = snap.career_in_eve;
        std::string overlay_panel = snap.overlay_active_panel.empty()
                                        ? (snap.overlay_open ? "unified_hub" : "none")
                                        : snap.overlay_active_panel;

        if (screen == "play_hub" && !snap.paint_open) {
            std::string ui_screen;
            std::vector<eod::live_link::UiWidgetNode> ui_widgets;
            const bool has_ui_tree = query_ui_tree(ui_screen, ui_widgets);
            if (has_ui_tree && ui_screen == "quick_rail") {
                screen = "quick_rail";
                overlay_panel = "quick_rail";
            } else {
                const bool ram_in_career = g_ram && (ee_r32(0x003CDA04u) != 0u || ee_r32(0x003C4C04u) == 0x130u);
                const bool ram_in_race = g_ram && (ee_r32(0x00437BB8u) != 0u);
                if (has_ui_tree && ui_screen == "home_hub") {
                    career_active = false;
                    career_in_eve = false;
                    map_name.clear();
                } else if (g_ram && !ram_in_career && !ram_in_race) {
                    career_active = false;
                    career_in_eve = false;
                    if (!eod::vfs::active_map()) map_name.clear();
                }
            }
        }

        Json car_pos = {0.0f, 0.0f, 0.0f};
        float car_speed = 0.0f;
        float car_hp = 1.0f;
        if (const uint32_t car = resolve_car(0u)) {
            car_pos = {rf(car + kCarPose + 36u), rf(car + kCarPose + 40u), rf(car + kCarPose + 44u)};
            const float vx = rf(car + kCarVel);
            const float vy = rf(car + kCarVel + 4u);
            const float vz = rf(car + kCarVel + 8u);
            car_speed = std::sqrt(vx * vx + vy * vy + vz * vz);
            const float dmg = rf(car + kCarDamage);
            const bool wrecked = (ee_r32(car + kCarWreck) != 0u);
            car_hp = wrecked ? 0.0f : std::clamp(1.0f - dmg, 0.0f, 1.0f);
        }

        Json r = make_base_reply(req, true);
        r["screen"] = screen;
        r["map"] = map_name;
        r["mode_id"] = mode_id;
        r["bridge_connected"] = has_bridge;
        r["career"] = {
            {"active", career_active},
            {"money", snap.career_money},
            {"garage_count", snap.career_garage_count},
            {"current_vehicle_id", snap.career_current_vehicle_id},
            {"in_eve", career_in_eve},
        };
        r["overlay"] = {
            {"open", snap.overlay_open},
            {"active_panel", overlay_panel},
        };
        r["paint_studio"] = {
            {"open", snap.paint_open},
            {"car_stem", snap.paint_car_stem},
            {"livery_id", snap.paint_livery_id},
            {"camera_preset", snap.paint_camera_preset},
            {"layer_count", snap.paint_layer_count},
            {"resolution", snap.paint_resolution},
        };
        r["player_car"] = {
            {"pos", car_pos},
            {"speed", car_speed},
            {"hp", car_hp},
            {"model_handle", snap.player_model_handle},
        };
        r["inspector"] = {
            {"active", snap.inspector_active},
            {"capture_requested", snap.inspector_capture_requested},
        };
        r["window"] = {
            {"w", snap.window_w},
            {"h", snap.window_h},
        };
        std::string tel_backend;
        bool tel_tracy = false;
        float tel_frame_ms = 0.0f;
        {
            std::lock_guard<std::mutex> lk(srv.ops_mu);
            tel_backend = srv.telemetry_backend;
            tel_tracy = srv.telemetry_tracy;
            tel_frame_ms = srv.telemetry_frame_ms;
        }
        const std::string renderer_backend = !snap.renderer_backend.empty() ? snap.renderer_backend
                                           : (!tel_backend.empty() ? tel_backend : default_renderer_backend());
        const bool tracy_enabled = snap.tracy_enabled || tel_tracy || default_tracy_enabled();
        const float frame_time_ms = snap.frame_time_ms > 0.0f ? snap.frame_time_ms
                                  : (tel_frame_ms > 0.0f ? tel_frame_ms
                                  : (snap.fps > 0.0f ? 1000.0f / snap.fps : 0.0f));

        r["fps"] = snap.fps;
        r["renderer_backend"] = renderer_backend;
        r["tracy_enabled"] = tracy_enabled;
        r["frame_time_ms"] = frame_time_ms;
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "online.state") {
        const auto fn = eod::live_link::world_bridge_ops().online_state;
        Json r = make_base_reply(req, true);
        if (fn) r["online"] = Json::parse(fn(), nullptr, false);
        else r = make_err_reply(req, "Online play is not available here");
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "online.do") {
        const auto fn = eod::live_link::world_bridge_ops().online_do;
        const Json done = fn ? Json::parse(fn(req.dump()), nullptr, false) : Json{{"ok", false}, {"error", "Online play is not available here"}};
        Json r = done.value("ok", false) ? make_base_reply(req, true) : make_err_reply(req, done.value("error", "The lobby did not answer"));
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "ui.tree") {
        std::string screen;
        std::vector<eod::live_link::UiWidgetNode> widgets;
        const bool ok = query_ui_tree(screen, widgets);
        if (!ok) {
            finish_req(pr, make_err_reply(req, "UI tree provider unavailable"));
            return;
        }
        Json arr = Json::array();
        for (const auto &w : widgets) {
            arr.push_back({
                {"id", w.id},
                {"label", w.label},
                {"role", w.role},
                {"x", w.x},
                {"y", w.y},
                {"w", w.w},
                {"h", w.h},
                {"enabled", w.enabled},
                {"selected", w.selected},
            });
        }
        Json r = make_base_reply(req, true);
        r["screen"] = screen;
        r["widgets"] = std::move(arr);
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "ui.activate") {
        const auto wops = eod::live_link::world_bridge_ops();
        if (!wops.ui_click) {
            finish_req(pr, make_err_reply(req, "UI click bridge unavailable"));
            return;
        }
        std::string want_id;
        if (req.contains("widget_id") && req["widget_id"].is_string()) {
            want_id = req["widget_id"].get<std::string>();
        } else if (req.contains("id") && req["id"].is_string()) {
            want_id = req["id"].get<std::string>();
        }
        const std::string want_label = (req.contains("label") && req["label"].is_string())
                                           ? req["label"].get<std::string>()
                                           : "";
        if (want_id.empty() && want_label.empty()) {
            finish_req(pr, make_err_reply(req, "Missing id or label for ui.activate"));
            return;
        }
        std::string screen;
        std::vector<eod::live_link::UiWidgetNode> widgets;
        if (!query_ui_tree(screen, widgets)) {
            finish_req(pr, make_err_reply(req, "UI tree provider unavailable"));
            return;
        }
        const std::string id_low = to_lower_ascii(want_id);
        const std::string lbl_low = to_lower_ascii(want_label);
        const eod::live_link::UiWidgetNode *match = nullptr;

        // 1. Exact case-insensitive match on id
        if (!id_low.empty()) {
            for (const auto &w : widgets) {
                if (to_lower_ascii(w.id) == id_low) { match = &w; break; }
            }
        }
        // 2. Exact case-insensitive match on label
        if (!match && !lbl_low.empty()) {
            for (const auto &w : widgets) {
                if (to_lower_ascii(w.label) == lbl_low) { match = &w; break; }
            }
        }
        // 3. Unambiguous substring fallback (prefer label when provided, else id)
        if (!match) {
            std::vector<const eod::live_link::UiWidgetNode *> hits;
            const std::string &needle = !lbl_low.empty() ? lbl_low : id_low;
            const bool search_label = !lbl_low.empty();
            for (const auto &w : widgets) {
                const std::string hay = to_lower_ascii(search_label ? w.label : w.id);
                if (!needle.empty() && hay.find(needle) != std::string::npos) {
                    hits.push_back(&w);
                }
            }
            if (hits.size() == 1) {
                match = hits[0];
            } else if (hits.size() > 1) {
                Json r = make_err_reply(req, "Ambiguous widget match");
                Json matches = Json::array();
                for (const auto *h : hits) matches.push_back({{"id", h->id}, {"label", h->label}});
                r["matches"] = std::move(matches);
                finish_req(pr, std::move(r));
                return;
            }
        }

        if (!match) {
            finish_req(pr, make_err_reply(req, "widget not found"));
            return;
        }
        if (!match->enabled) {
            finish_req(pr, make_err_reply(req, "widget is disabled: " + match->id));
            return;
        }
        const bool offscreen = (match->w <= 0.0f || match->h <= 0.0f);
        int cx = 0;
        int cy = 0;
        bool ok = false;
        if (offscreen) {
            ok = overlay_ui_activate(match->id.c_str());
        } else {
            cx = static_cast<int>(std::lround(match->x + match->w * 0.5f));
            cy = static_cast<int>(std::lround(match->y + match->h * 0.5f));
            ok = wops.ui_click(cx, cy, 0);
        }
        Json r = make_base_reply(req, ok);
        r["screen"] = screen;
        r["activated"] = {
            {"id", match->id},
            {"label", match->label},
            {"role", match->role},
            {"x", cx},
            {"y", cy},
        };
        if (!ok) r["error"] = offscreen ? "overlay_ui_activate failed" : "ui_click dispatch failed";
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "input.tap") {
        const auto wops = eod::live_link::world_bridge_ops();
        if (!wops.input_tap) {
            finish_req(pr, make_err_reply(req, "Input bridge unavailable"));
            return;
        }
        std::string button = read_string_field(req, "button", "");
        std::transform(button.begin(), button.end(), button.begin(), [](unsigned char c) {
            return static_cast<char>(std::tolower(c));
        });
        const int frames = std::clamp(read_int_field(req, "frames", 4), 1, 120);
        if (button.empty()) {
            finish_req(pr, make_err_reply(req, "Missing button name for input.tap"));
            return;
        }
        const bool ok = wops.input_tap(button, frames);
        Json r = make_base_reply(req, ok);
        r["button"] = button;
        r["frames"] = frames;
        if (!ok) r["error"] = "Unknown or unsupported button: " + button;
        finish_req(pr, std::move(r));
        return;
    }

    if (cmd == "input.pad") {
        const auto wops = eod::live_link::world_bridge_ops();
        std::vector<eod::live_link::PadStep> steps;
        const auto axis = [](const Json &j, const char *key, float low) {
            return j.contains(key) && j[key].is_number() ? std::clamp(j[key].get<float>(), low, 1.f) : 0.f;
        };
        if (req.contains("steps") && req["steps"].is_array())
            for (const Json &j : req["steps"]) {
                if (!j.is_object()) continue;
                eod::live_link::PadStep step{{}, axis(j, "lx", -1), axis(j, "ly", -1), axis(j, "rx", -1), axis(j, "ry", -1),
                                             axis(j, "lt", 0), axis(j, "rt", 0), std::clamp(read_int_field(j, "frames", 4), 1, 3600), j.value("unplugged", false)};
                if (j.contains("buttons") && j["buttons"].is_array())
                    for (const Json &b : j["buttons"]) if (b.is_string()) step.buttons.push_back(to_lower_ascii(b.get<std::string>()));
                steps.push_back(std::move(step));
            }
        if (!wops.input_pad || steps.empty() || !wops.input_pad(read_int_field(req, "port", 1) - 1, steps))
            finish_req(pr, make_err_reply(req, "Controller input refused: unknown button, no steps, queue full, or the game was not started for agents"));
        else finish_req(pr, make_base_reply(req, true));
        return;
    }
    if (cmd == "input.key") {
        const auto wops = eod::live_link::world_bridge_ops();
        const std::string key = to_lower_ascii(read_string_field(req, "key", ""));
        if (!wops.input_key || !wops.input_key(key, std::clamp(read_int_field(req, "frames", 4), 1, 3600), read_boolish(req, "ctrl", false),
                                               read_boolish(req, "shift", false), read_boolish(req, "alt", false)))
            finish_req(pr, make_err_reply(req, "Unknown key or keyboard input unavailable: " + key));
        else finish_req(pr, make_base_reply(req, true));
        return;
    }
    if (cmd == "input.status") {
        const auto wops = eod::live_link::world_bridge_ops();
        Json r = make_base_reply(req, true);
        r["idle"] = !wops.input_idle || wops.input_idle();
        finish_req(pr, std::move(r));
        return;
    }
    if (cmd == "ui.wheel") {
        const auto wops = eod::live_link::world_bridge_ops();
        const float dy = req.contains("dy") && req["dy"].is_number() ? req["dy"].get<float>() : 0.f;
        if (!wops.ui_wheel || !std::isfinite(dy) || !wops.ui_wheel(std::clamp(dy, -100.f, 100.f)))
            finish_req(pr, make_err_reply(req, "Mouse wheel unavailable"));
        else finish_req(pr, make_base_reply(req, true));
        return;
    }
    if (cmd == "perf.frames") {
        const bool reset = read_boolish(req, "reset", false);
        std::vector<float> ms;
        {
            auto &srv = server();
            std::lock_guard<std::mutex> lk(srv.ops_mu);
            if (reset) ms.swap(srv.frame_ms);
            else ms = srv.frame_ms;
        }
        Json r = make_base_reply(req, true);
        r["frames"] = ms.size();
        if (!ms.empty()) {
            double sum = 0;
            for (float v : ms) sum += v;
            r["slow_frames"] = std::count_if(ms.begin(), ms.end(), [](float v) { return v > 25.f; });
            std::sort(ms.begin(), ms.end());
            r["mean_ms"] = sum / double(ms.size());
            r["p50_ms"] = ms[ms.size() / 2];
            r["p95_ms"] = ms[ms.size() * 95 / 100];
            r["max_ms"] = ms.back();
        }
        const auto pops = eod::live_link::paint_bridge_ops();
        if (pops.paint_perf_json) r["paint"] = Json::parse(pops.paint_perf_json(reset), nullptr, false);
        finish_req(pr, std::move(r));
        return;
    }

    if(cmd=="ui.text"){
        const auto wops=eod::live_link::world_bridge_ops();
        const auto input=read_string_field(req,"text","");
        if(!wops.ui_text||input.empty()||input.size()>256){finish_req(pr,make_err_reply(req,"Invalid or unavailable headless text input"));return;}
        finish_req(pr,make_base_reply(req,wops.ui_text(input)));return;
    }
    if (cmd == "ui.pointer") {
        const auto wops=eod::live_link::world_bridge_ops();
        const auto action=read_string_field(req,"action","move");
        const int step=action=="move"?0:action=="down"?1:action=="up"?2:-1;
        const int x=read_int_field(req,"x",-1),y=read_int_field(req,"y",-1),button=read_int_field(req,"button",0);
        if(!wops.ui_pointer||step<0||button<0||button>2||x<0||y<0||x>32768||y>32768){
            finish_req(pr,make_err_reply(req,"Invalid or unavailable headless pointer action"));return;
        }
        finish_req(pr,make_base_reply(req,wops.ui_pointer(x,y,step,button)));return;
    }

    if (cmd == "ui.click") {
        const auto wops = eod::live_link::world_bridge_ops();
        if (!wops.ui_click) {
            finish_req(pr, make_err_reply(req, "UI click bridge unavailable"));
            return;
        }
        if (!req.contains("x") || !req.contains("y") || !req["x"].is_number() || !req["y"].is_number()) {
            finish_req(pr, make_err_reply(req, "Missing numeric x/y for ui.click"));
            return;
        }
        const double xd = req["x"].get<double>();
        const double yd = req["y"].get<double>();
        if (!std::isfinite(xd) || !std::isfinite(yd)) {
            finish_req(pr, make_err_reply(req, "Non-finite x/y for ui.click"));
            return;
        }
        const int x = static_cast<int>(std::lround(xd));
        const int y = static_cast<int>(std::lround(yd));
        int btn = 0;
        const char *btn_key = req.contains("button") ? "button" : (req.contains("btn") ? "btn" : nullptr);
        if (btn_key && !req[btn_key].is_null()) {
            const Json &bv = req[btn_key];
            if (bv.is_number_integer() || bv.is_number_unsigned()) {
                const int64_t bi = bv.is_number_unsigned() ? static_cast<int64_t>(bv.get<uint64_t>()) : bv.get<int64_t>();
                if (bi == 0 || bi == 1) {
                    btn = static_cast<int>(bi);
                } else {
                    finish_req(pr, make_err_reply(req, "Unknown mouse button (expected left|right or 0|1)"));
                    return;
                }
            } else if (bv.is_string()) {
                std::string btn_name = to_lower_ascii(bv.get<std::string>());
                if (btn_name == "left" || btn_name == "lmb" || btn_name == "0") btn = 0;
                else if (btn_name == "right" || btn_name == "rmb" || btn_name == "1") btn = 1;
                else {
                    finish_req(pr, make_err_reply(req, "Unknown mouse button (expected left|right or 0|1): " + btn_name));
                    return;
                }
            } else {
                finish_req(pr, make_err_reply(req, "Invalid mouse button type (expected string or 0|1)"));
                return;
            }
        }
        const bool ok = wops.ui_click(x, y, btn);
        Json r = make_base_reply(req, ok);
        r["x"] = x;
        r["y"] = y;
        r["button"] = (btn == 1) ? "right" : "left";
        finish_req(pr, std::move(r));
        return;
    }

    finish_req(pr, make_err_reply(req, "Unknown command: " + cmd));
}

bool send_all(Sock s, const void *buf, size_t len) {
    const char *p = static_cast<const char *>(buf);
    size_t sent = 0;
    while (sent < len && !server().stop_flag.load()) {
#ifdef _WIN32
        const int n = send(s, p + sent, static_cast<int>(len - sent), 0);
#else
        const ssize_t n = send(s, p + sent, len - sent, 0);
#endif
        if (n > 0) {
            sent += static_cast<size_t>(n);
            continue;
        }
        if (n < 0 && sock_would_block()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
            continue;
        }
        return false;
    }
    return sent == len;
}

bool recv_exact(Sock s, void *buf, size_t len) {
    char *p = static_cast<char *>(buf);
    size_t got = 0;
    while (got < len && !server().stop_flag.load()) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(s, &rfds);
        timeval tv{0, 25000};
        const int rc = select(static_cast<int>(s) + 1, &rfds, nullptr, nullptr, &tv);
        if (rc == 0) continue;
        if (rc < 0) {
            if (sock_would_block()) continue;
            return false;
        }
#ifdef _WIN32
        const int n = recv(s, p + got, static_cast<int>(len - got), 0);
#else
        const ssize_t n = recv(s, p + got, len - got, 0);
#endif
        if (n > 0) {
            got += static_cast<size_t>(n);
            continue;
        }
        if (n == 0) return false;
        if (sock_would_block()) continue;
        return false;
    }
    return got == len;
}

bool write_frame(Sock s, const Json &j) {
    const std::string body = j.dump(-1, ' ', false, Json::error_handler_t::replace);
    if (body.size() > kMaxFrameBytes) return false;
    uint8_t hdr[4] = {
        static_cast<uint8_t>(body.size() & 0xFFu),
        static_cast<uint8_t>((body.size() >> 8) & 0xFFu),
        static_cast<uint8_t>((body.size() >> 16) & 0xFFu),
        static_cast<uint8_t>((body.size() >> 24) & 0xFFu),
    };
    return send_all(s, hdr, 4) && send_all(s, body.data(), body.size());
}

void serve_client(Sock client) {
    int yes = 1;
    setsockopt(client, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char *>(&yes), sizeof(yes));

    auto &srv = server();
    while (!srv.stop_flag.load()) {
        // Also peek listen socket so a newer editor reconnect cleanly supersedes an abandoned client.
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(client, &rfds);
        Sock maxfd = client;
        const Sock ls = srv.listen_sock;
        if (ls != kInvalidSock) {
            FD_SET(ls, &rfds);
            if (ls > maxfd) maxfd = ls;
        }
        timeval tv{0, 25000};
        const int rc = select(static_cast<int>(maxfd) + 1, &rfds, nullptr, nullptr, &tv);
        if (rc < 0) {
            if (sock_would_block()) continue;
            break;
        }
        if (rc == 0) continue;
        if (!FD_ISSET(client, &rfds)) {
            if (ls != kInvalidSock && FD_ISSET(ls, &rfds)) {
                break; // Yield cleanly to incoming reconnect
            }
            continue;
        }

        uint8_t hdr[4] = {};
        if (!recv_exact(client, hdr, 4)) break;
        const uint32_t len = uint32_t(hdr[0]) | (uint32_t(hdr[1]) << 8) |
                             (uint32_t(hdr[2]) << 16) | (uint32_t(hdr[3]) << 24);
        if (len == 0 || len > kMaxFrameBytes) break;

        std::string payload(len, '\0');
        if (!recv_exact(client, payload.data(), len)) break;

        Json req = Json::parse(payload, nullptr, false);
        if (req.is_discarded() || !req.is_object()) {
            write_frame(client, {{"ok", false}, {"error", "Invalid JSON payload"}});
            continue;
        }

        auto pr = std::make_shared<PendingReq>();
        pr->req = std::move(req);

        // Heavy archive decode / BVH build / GPU screenshot runs OFF the EE thread.
        const std::string req_cmd = get_cmd_name(pr->req);
        if (req_cmd == "screenshot") {
            const std::string path = read_string_field(pr->req, "path", "");
            if (path.empty()) {
                if (!write_frame(client, make_err_reply(pr->req, "Missing path for screenshot"))) break;
                continue;
            }
            const auto pops = eod::live_link::paint_bridge_ops();
            if (!pops.screenshot) {
                if (!write_frame(client, make_err_reply(pr->req, "Screenshot bridge unavailable"))) break;
                continue;
            }
            std::error_code ec;
            const fs::path hp = host_path(path);
            if (hp.has_parent_path()) fs::create_directories(hp.parent_path(), ec);
            const bool ok = pops.screenshot(path.c_str());
            Json reply = make_base_reply(pr->req, ok);
            reply["path"] = path;
            if (!ok) reply["error"] = "gs_screenshot failed";
            if (!write_frame(client, reply)) break;
            continue;
        }
        eod::live_edit::prepare(pr->req);
        if (req_cmd == "map.load") {
            const std::string path = read_string_field(pr->req, "path", "");
            const std::string expect_sha = read_string_field(pr->req, "expect_sha", "");
            if (path.empty()) {
                if (!write_frame(client, make_err_reply(pr->req, "Missing path for map.load"))) break;
                continue;
            }
            std::string err;
            pr->prebuilt_map = eod::vfs::prepare_map(host_path(path), err, expect_sha,
                                                      eod::vfs::MapHashPolicy::ContentOrArchive);
            if (!pr->prebuilt_map) {
                if (!write_frame(client, make_err_reply(pr->req, err.empty() ? "Failed to prepare custom map" : err))) break;
                continue;
            }
        }

        const bool fire_and_forget = read_boolish(pr->req, "async", false);
        int wait_ms = 3000;
        if (req_cmd == "sim") {
            const std::string op = read_string_field(pr->req, "op", "");
            if (op == "step" || pr->req.contains("step")) {
                const int frames = std::clamp(
                    pr->req.contains("step") ? read_int_field(pr->req, "step", 1) : read_int_field(pr->req, "frames", 1),
                    0, 240);
                wait_ms = std::max(3000, frames * 40 + 2000);
            }
        }

        {
            std::lock_guard<std::mutex> lk(srv.queue_mu);
            srv.queue.push_back(pr);
        }

        if (fire_and_forget) {
            Json ack = make_base_reply(pr->req, true);
            ack["queued"] = true;
            if (!write_frame(client, ack)) break;
            continue;
        }

        std::unique_lock<std::mutex> ulk(pr->mu);
        const bool ok = pr->cv.wait_for(ulk, std::chrono::milliseconds(wait_ms), [&] {
            return pr->done || srv.stop_flag.load();
        });
        Json reply;
        if (ok && pr->done) {
            reply = std::move(pr->reply);
        } else {
            reply = make_base_reply(pr->req, false);
            reply["error"] = srv.stop_flag.load() ? "Live Link shutting down" : "EE thread timeout";
        }
        ulk.unlock();

        if (!write_frame(client, reply)) break;
    }
    close_sock(client);
}

void accept_loop() {
    auto &srv = server();
    while (!srv.stop_flag.load()) {
        const Sock ls = srv.listen_sock;
        if (ls == kInvalidSock) break;
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(ls, &rfds);
        timeval tv{0, 25000};
        const int rc = select(static_cast<int>(ls) + 1, &rfds, nullptr, nullptr, &tv);
        if (rc <= 0) continue;
        sockaddr_in peer{};
        socklen_t peer_len = sizeof(peer);
        Sock client = accept(ls, reinterpret_cast<sockaddr *>(&peer), &peer_len);
        if (client == kInvalidSock) continue;
        serve_client(client);
    }
}

void init_sockets() {
#ifdef _WIN32
    static bool wsa_ok = [] {
        WSADATA wsa{};
        return WSAStartup(MAKEWORD(2, 2), &wsa) == 0;
    }();
    (void)wsa_ok;
#else
    // An editor may hang up before its answer is ready. That must not end the game.
    signal(SIGPIPE, SIG_IGN);
#endif
}

} // namespace

// Overridden strongly by src/mutator_native_bridge.cpp when linked into full `eod`.
extern "C" __attribute__((weak)) void eod_live_link_bind_guest() {}

namespace eod::live_link {

void set_guest_ops(const GuestOps &ops) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.ops = ops;
}

GuestOps guest_ops() {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    return srv.ops;
}

void set_paint_bridge_ops(const PaintBridgeOps &ops) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.paint_ops = ops;
}

PaintBridgeOps paint_bridge_ops() {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    return srv.paint_ops;
}

void set_inspect_bridge_ops(const InspectBridgeOps &ops) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.inspect_ops = ops;
}

InspectBridgeOps inspect_bridge_ops() {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    return srv.inspect_ops;
}

void set_world_bridge_ops(const WorldBridgeOps &ops) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.world_ops = ops;
}

WorldBridgeOps world_bridge_ops() {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    return srv.world_ops;
}

void set_ui_tree_provider(UiTreeFn fn) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.ui_tree_fn = fn;
}

UiTreeFn ui_tree_provider() {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    return srv.ui_tree_fn;
}

void update_runtime_telemetry(const std::string &renderer_backend, bool tracy_enabled, float frame_time_ms) {
    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.ops_mu);
    srv.telemetry_backend = renderer_backend;
    srv.telemetry_tracy = tracy_enabled;
    srv.telemetry_frame_ms = frame_time_ms;
    const auto now = std::chrono::steady_clock::now();
    if (srv.last_frame.time_since_epoch().count() && srv.frame_ms.size() < 200000)
        srv.frame_ms.push_back(std::chrono::duration<float, std::milli>(now - srv.last_frame).count());
    srv.last_frame = now;
}

bool start_on_port(uint16_t port) {
    stop();
    init_sockets();
    eod_live_link_bind_guest();

    Sock ls = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (ls == kInvalidSock) return false;
#ifndef _WIN32
    int reuse = 1;
    setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, reinterpret_cast<const char *>(&reuse), sizeof(reuse));
#endif
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(port);

    if (bind(ls, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0 || listen(ls, 64) != 0) {
        close_sock(ls);
        return false;
    }
    sockaddr_in bound{};
    socklen_t bound_len = sizeof(bound);
    if (getsockname(ls, reinterpret_cast<sockaddr *>(&bound), &bound_len) != 0) {
        close_sock(ls);
        return false;
    }

    auto &srv = server();
    std::lock_guard<std::mutex> lk(srv.state_mu);
    srv.listen_sock = ls;
    srv.port = ntohs(bound.sin_port);
    srv.stop_flag.store(false);
    srv.running.store(true);
    srv.worker = std::thread(accept_loop);
    std::fprintf(stderr, "[live_link] listening on 127.0.0.1:%u\n", unsigned(srv.port));
    return true;
}

void stop() {
    auto &srv = server();
    srv.stop_flag.store(true);
    {
        std::lock_guard<std::mutex> lk(srv.state_mu);
        if (srv.listen_sock != kInvalidSock) {
            close_sock(srv.listen_sock);
            srv.listen_sock = kInvalidSock;
        }
    }
    if (srv.worker.joinable()) srv.worker.join();
    {
        std::lock_guard<std::mutex> lk(srv.queue_mu);
        while (!srv.queue.empty()) {
            auto pr = std::move(srv.queue.front());
            srv.queue.pop_front();
            Json r = make_base_reply(pr->req, false);
            r["error"] = "Live Link stopped";
            finish_req(pr, std::move(r));
        }
    }
    if (srv.step_pending) {
        Json r = make_base_reply(srv.step_pending->req, false);
        r["error"] = "Live Link stopped";
        finish_req(srv.step_pending, std::move(r));
        srv.step_pending.reset();
    }
    srv.step_remaining = 0;
    srv.pause_hold = false;
    srv.port = 0;
    srv.running.store(false);
}

uint16_t bound_port() {
    return server().port;
}

bool is_running() {
    return server().running.load();
}

} // namespace eod::live_link

#ifndef _WIN32
// EOD_EDITOR_PID: the Creation Kit that started this game. Its window is hidden, so when the Kit
// crashes nobody could close it, and it would slow everything down unseen.
static void leave_with_editor() {
    const char *env = std::getenv("EOD_EDITOR_PID");
    const long editor = env ? std::strtol(env, nullptr, 10) : 0;
    if (editor <= 1) return;
    std::thread([editor] {
        while (kill(pid_t(editor), 0) == 0) std::this_thread::sleep_for(std::chrono::milliseconds(500));
        if (const char *picture = std::getenv("EOD_EDITOR_FRAME_STREAM")) unlink(picture);
        std::_Exit(0);
    }).detach();
}
#else
static void leave_with_editor() {}
#endif

extern "C" void live_link_init() {
    auto &srv = server();
    if (srv.running.load() || srv.init_attempted) return;
    srv.init_attempted = true;
    leave_with_editor();
    constexpr uint16_t kDefaultLivePort = 47777u;
    const char *env = std::getenv("EOD_LIVE_PORT");
    uint16_t port = kDefaultLivePort;
    if (env && *env) {
        char *end = nullptr;
        const long val = std::strtol(env, &end, 10);
        if (end == env || val == 0 || val < 0 || val > 65535) return;  // disabled when EOD_LIVE_PORT=0 or invalid
        port = static_cast<uint16_t>(val);
    }
    eod::live_link::start_on_port(port);
}

extern "C" void live_link_pump() {
    auto &srv = server();
    if (!srv.init_attempted) live_link_init();
    if (!srv.running.load()) return;

    eod::live_link::GuestOps ops;
    eod::live_link::WorldBridgeOps wops;
    {
        std::lock_guard<std::mutex> lk(srv.ops_mu);
        ops = srv.ops;
        wops = srv.world_ops;
    }

    if (wops.tick_inputs) {
        wops.tick_inputs();
    }

    // Complete any N-frame single-step window that just finished its Nth simulation tick.
    if (srv.step_remaining > 0) {
        --srv.step_remaining;
        if (srv.step_remaining == 0) {
            do_pause_sim(ops);
            if (srv.step_pending) {
                auto done_req = std::move(srv.step_pending);
                Json r = make_base_reply(done_req->req, true);
                r["paused"] = true;
                r["vblank"] = g_ram ? ee_r32(kAddrVblank) : 0u;
                r["race_tick"] = g_ram ? ee_r32(kAddrRaceTick) : 0u;
                finish_req(done_req, std::move(r));
            }
        }
    } else if (srv.pause_hold && g_ram) {
        if (ee_r32(kAddrPauseState) == 0u) {
            ee_w32(kAddrPauseState, 1u);
            ee_w32(kAddrPauseRequest, 0u);
        }
    }

    std::deque<std::shared_ptr<PendingReq>> local;
    {
        std::lock_guard<std::mutex> lk(srv.queue_mu);
        local.swap(srv.queue);
    }
    while (!local.empty()) {
        auto pr = std::move(local.front());
        local.pop_front();
        try {
            execute_on_ee(pr);
        } catch (const std::exception &e) {
            std::fprintf(stderr, "[live_link] command exception: %s\n", e.what());
            finish_req(pr, make_err_reply(pr->req, std::string("live_link error: ") + e.what()));
        }
    }
    if (g_grab.active) {
        float pos[3] = {}, vel[3] = {};
        if (now_s() - g_grab.heard > eod::live_link::CarGrab::kTimeout) drop_car(ops, false, pos, vel);
        else hold_car(ops, pos);
    }
    eod::live_edit::tick();
}

extern "C" void live_link_shutdown() {
    eod::live_link::stop();
}
