// watch_camera.cpp - see watch_camera.h
#include "watch_camera.h"
#include "core/memory.h"
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <iterator>

namespace watch_camera {
namespace {
constexpr uint32_t kRaceView = 0x003C411C, kView = 0x0048CB90;   // player 0: the chosen view, and the one asked for
struct View { const char *name; uint32_t id; };
constexpr View kViews[] = {{"Chase", 5}, {"Far", 6}, {"Trackside", 9}, {"Above", 8}, {"Bumper", 1}, {"Cockpit", 0}};
constexpr int kOwn = -1;
std::atomic<int> g_view{kOwn};
std::atomic<bool> g_allowed{false}, g_free{false};
std::atomic<float> g_yaw{0}, g_pitch{0};
std::atomic<bool> g_held[256];
uint32_t g_before = 0;   // the player's own view, for the next race
bool g_changed = false;

void let_go() { for (auto &k : g_held) k = false; g_yaw = 0; g_pitch = 0; }
}  // namespace

void run(bool allowed, bool spectator) {
    if (!allowed) {
        if (g_changed) { ee_w32(kRaceView, g_before); g_changed = false; }
        if (g_allowed.exchange(false)) { g_view = kOwn; g_free = false; let_go(); }
        return;
    }
    if (!g_allowed.exchange(true) && spectator) g_view = 0;
    const int v = g_view;
    if (v == kOwn) return;
    if (!g_changed) { g_before = ee_r32(kRaceView); g_changed = true; }
    ee_w32(kRaceView, kViews[v].id);
    ee_w32(kView, kViews[v].id);
}
bool on() { return g_allowed && (g_view != kOwn || g_free); }
bool free() { return g_allowed && g_free; }
const char *name() { return free() ? "Free camera" : g_view == kOwn ? "" : kViews[g_view].name; }
void next() {
    if (!g_allowed) return;
    if (g_free) { follow(); return; }
    g_view = (g_view + 1) % int(std::size(kViews));
}
void toggle_free() { if (g_allowed) { let_go(); g_free = !g_free; if (g_view == kOwn) g_view = 0; } }
void follow() { let_go(); g_free = false; }

bool key(int vk, bool down) {
    if (!free() || vk < 0 || vk > 255) return false;
    switch (vk) {
    case 'W': case 'A': case 'S': case 'D': case 'Q': case 'E': case 0x10: case 0xA0: case 0x11: case 0xA2:
    case 0x25: case 0x26: case 0x27: case 0x28: g_held[vk] = down; return true;
    default: return false;
    }
}
void look(float dx, float dy) {
    if (!free()) return;
    g_yaw = g_yaw + std::clamp(dx, -400.f, 400.f) * .0025f;
    g_pitch = g_pitch - std::clamp(dy, -400.f, 400.f) * .0025f;
}
Move move() {
    Move m;
    const auto pair = [](int more, int less) { return float(g_held[more]) - float(g_held[less]); };
    m.forward = pair('W', 'S'); m.right = pair('D', 'A'); m.up = pair('E', 'Q');
    m.turn = pair(0x27, 0x25); m.tilt = pair(0x26, 0x28);
    m.fast = g_held[0x10] || g_held[0xA0]; m.slow = g_held[0x11] || g_held[0xA2];
    m.keyboard = std::any_of(std::begin(g_held), std::end(g_held), [](const auto &k) { return k.load(); });
    return m;
}
float take_yaw() { return g_yaw.exchange(0); }
float take_pitch() { return g_pitch.exchange(0); }
}  // namespace watch_camera
