// pad_script.h - scripted controller input for automated testing.
//
//   EOD_PAD_SCRIPT  = port 0 (player 1)
//   EOD_PAD_SCRIPT1 = port 1 (player 2)
//   EOD_PAD_SCRIPT_SLOT1/2/3 = slots 1/2/3 on a scripted multitap in port 0
// In multitap mode the retail lobby uses port 0 slots 0–3. Port 1 keeps
// its standalone pad identity, which the multitap lobby does not list.
//
// Each is "frame:buttons_hex[:lx:ly[:cross:square]],..." with
// active-high PadButton bits and optional left stick bytes (0..255, 128 =
// centre); each entry holds from its vblank on. Optional Cross/Square pressures
// are independent of the digital mask and must be 0..255. Omitted fields retain digital 0/255.
// Invalid pressure fields reject that entry rather than wrapping the value.
// Sequenced entries play in order after the previous one: "+N:buttons" starts N frames after it,
// "@cond+N:buttons" N frames after `cond` (pad_script_condition: hub, race, results) is first true after it.
// A port whose script has any "@" entry drives the Unified UI from boot (pad_script_drives_hub()).
#pragma once
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "platform.h"

extern uint64_t kernel_vblank_count();
extern uint64_t kernel_menu_hold_frames();  // advances while the in-game menu holds the game

struct PadScriptEntry {
    uint64_t frame;      // absolute start, or the delay of a sequenced entry
    uint16_t buttons;
    uint8_t lx, ly;
    int cross = -1, square = -1; // -1: derive pressure from the digital mask
    bool seq = false;    // "+N" / "@cond+N": starts relative to the previous entry
    std::string cond;    // "@cond": wait for it first
};

inline constexpr int kPadScriptCount = 5;
// Game/menu state a sequenced entry waits for (set by the overlay); null = never true.
inline bool (*pad_script_condition)(const char *cond) = nullptr;
inline const char *pad_script_spec(int port) {
    constexpr const char *names[kPadScriptCount] = {
        "EOD_PAD_SCRIPT", "EOD_PAD_SCRIPT1", "EOD_PAD_SCRIPT_SLOT1",
        "EOD_PAD_SCRIPT_SLOT2", "EOD_PAD_SCRIPT_SLOT3",
    };
    return port >= 0 && port < kPadScriptCount ? getenv(names[port]) : nullptr;
}

// Fills out (buttons, left stick, pressure) from the port's script; false
// when no script is set for that port.
inline bool pad_script_state(int port, HostPadState *out) {
    static std::vector<PadScriptEntry> script[kPadScriptCount];
    static bool parsed, active[kPadScriptCount];
    if (!parsed) {
        parsed = true;
        for (int p = 0; p < kPadScriptCount; p++) {
            const char *s = pad_script_spec(p);
            if (!s) continue;
            active[p] = true;
            std::string str(s);
            size_t pos = 0;
            while (pos < str.size()) {
                size_t comma = str.find(',', pos);
                std::string tok = str.substr(pos, comma == std::string::npos ? std::string::npos : comma - pos);
                PadScriptEntry e = {0, 0, 128, 128};
                char *end = nullptr;
                const char *t = tok.c_str();
                if (*t == '@') {
                    const char *c = t + 1;
                    while (*c && *c != '+' && *c != ':') ++c;
                    e.cond.assign(t + 1, c);
                    t = c;
                    e.seq = true;
                }
                if (*t == '+') { e.seq = true; ++t; }
                e.frame = strtoull(t, &end, 10);
                if (end && *end == ':') {
                    e.buttons = (uint16_t)strtoul(end + 1, &end, 16);
                    if (end && *end == ':') {
                        e.lx = (uint8_t)strtoul(end + 1, &end, 10);
                        if (end && *end == ':') e.ly = (uint8_t)strtoul(end + 1, &end, 10);
                    }
                    bool valid = true;
                    auto pressure = [&](int &value) {
                        const char *start = end + 1;
                        long n = strtol(start, &end, 10);
                        if (end == start || n < 0 || n > 255 || (*end && *end != ':')) return false;
                        value = (int)n;
                        return true;
                    };
                    if (end && *end == ':') valid = pressure(e.cross);
                    if (valid && end && *end == ':') valid = pressure(e.square);
                    if (end && *end == ':') valid = false; // no additional pressure fields
                    if (valid) script[p].push_back(e);
                }
                if (comma == std::string::npos) break;
                pos = comma + 1;
            }
        }
    }
    if (port < 0 || port >= kPadScriptCount || !active[port]) return false;
    // Script frames are presented frames: game vblanks plus menu frames drawn while the menu holds the game,
    // so a script can drive the pausing menu.
    uint64_t f = kernel_vblank_count() + kernel_menu_hold_frames();
    PadScriptEntry cur = {0, 0, 128, 128};
    static size_t next[kPadScriptCount];          // sequenced: first entry not started yet
    static uint64_t prev_start[kPadScriptCount], cond_at[kPadScriptCount], last_f[kPadScriptCount];
    static bool started[kPadScriptCount];
    auto &sc = script[port];
    if (!started[port]) { started[port] = true; prev_start[port] = f; cond_at[port] = 0; last_f[port] = f - 1; }
    while (f != last_f[port] && next[port] < sc.size()) {  // advance once per frame
        const PadScriptEntry &e = sc[next[port]];
        uint64_t at = e.frame;
        if (e.seq && !e.cond.empty()) {
            if (!cond_at[port] && pad_script_condition && pad_script_condition(e.cond.c_str())) cond_at[port] = f;
            if (!cond_at[port]) break;
            at = cond_at[port] + e.frame;
        } else if (e.seq) {
            at = prev_start[port] + e.frame;
        }
        if (f < at) break;
        if (e.seq || !e.cond.empty()) std::fprintf(stderr, "[pad] port %d frame %llu entry %zu buttons %04x\n", port,
                                                  (unsigned long long)f, next[port], (unsigned)e.buttons);
        prev_start[port] = f;
        cond_at[port] = 0;
        ++next[port];
    }
    last_f[port] = f;
    for (size_t i = 0; i < next[port] && i < sc.size(); ++i) cur = sc[i];
    *out = HostPadState();
    out->connected = true;
    out->buttons = cur.buttons;
    out->lx = cur.lx;
    out->ly = cur.ly;
    static const uint16_t order[12] = {PAD_RIGHT, PAD_LEFT, PAD_UP, PAD_DOWN, PAD_TRIANGLE, PAD_CIRCLE,
                                       PAD_CROSS, PAD_SQUARE, PAD_L1, PAD_R1, PAD_L2, PAD_R2};
    for (int i = 0; i < 12; i++)
        if (out->buttons & order[i]) out->pressure[i] = 255;
    if (cur.cross >= 0) out->pressure[6] = (uint8_t)cur.cross;
    if (cur.square >= 0) out->pressure[7] = (uint8_t)cur.square;
    return true;
}

// Some port's script is sequenced on game state ("@cond"): it drives the Unified UI from boot like a player.
inline bool pad_script_drives_hub() {
    for (int p = 0; p < kPadScriptCount; ++p)
        if (const char *s = pad_script_spec(p); s && std::strchr(s, '@')) return true;
    return false;
}

// A frame-exact (absolute) pad script: boot keeps retail timing (movies, title, load cards) so its frames line up.
inline bool pad_script_frame_exact() {
    const char *s = pad_script_spec(0);
    return s && s[0] && !pad_script_drives_hub();
}

// Port 0's buttons only (the Win32 backend's original interface).
inline bool pad_script_buttons(uint16_t &buttons) {
    HostPadState s;
    if (!pad_script_state(0, &s)) return false;
    buttons = s.buttons;
    return true;
}
