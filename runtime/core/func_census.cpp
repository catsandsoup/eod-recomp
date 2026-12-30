// func_census.cpp - opt-in guest function census; see func_census.h.
#include "func_census.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace {
constexpr uint32_t kBase = 0x00100000u;
constexpr uint32_t kSlots = 0x00300000u >> 2;

struct Census {
    std::string path, label;
    uint64_t start_vb = 0, frames = 0;
    uint64_t first_vb = 0, last_vb = 0;  // vblanks seen while counting
    bool started = false, written = false;
    bool races = false;               // EOD_FUNC_CENSUS_RACES: only while a race setup is alive
    std::vector<uint32_t> before;     // the counts when that began; empty between races
    std::vector<uint64_t> in_races;   // what the finished ones added up to
};
Census *g_state = nullptr;

void write_dump() {
    Census &c = *g_state;
    if (c.written || !g_ee_census) return;
    c.written = !c.races && c.frames;
    std::vector<std::pair<uint32_t, uint64_t>> rows;
    for (uint32_t i = 0; i < kSlots; i++) {
        const uint64_t n = c.races ? c.in_races[i] + (c.before.empty() ? 0u : g_ee_census[i] - c.before[i]) : g_ee_census[i];
        if (n) rows.emplace_back(kBase + (i << 2), n);
    }
    std::sort(rows.begin(), rows.end(), [](const auto &a, const auto &b) {
        return a.second != b.second ? a.second > b.second : a.first < b.first;
    });
    FILE *f = std::fopen(c.path.c_str(), "w");
    if (!f) {
        std::fprintf(stderr, "[census] cannot write %s\n", c.path.c_str());
        return;
    }
    const uint64_t measured = c.started && c.last_vb >= c.first_vb ? c.last_vb - c.first_vb : 0;
    std::fprintf(f, "# eod guest function census\n# label %s\n# start_vb %llu\n# end_vb %llu\n"
                    "# measured_vblanks %llu\n# functions %zu\n",
                 c.label.empty() ? "-" : c.label.c_str(), (unsigned long long)c.first_vb,
                 (unsigned long long)c.last_vb, (unsigned long long)measured, rows.size());
    for (const auto &r : rows) std::fprintf(f, "0x%08X %llu\n", r.first, (unsigned long long)r.second);
    std::fclose(f);
    if (c.written) std::fprintf(stderr, "[census] %zu functions over %llu vblanks -> %s\n", rows.size(),
                 (unsigned long long)measured, c.path.c_str());
}

void at_exit() {
    if (g_state->started) func_census_flush();  // the launcher inherits the setting and never runs a race
}

uint64_t env_u64(const char *name) {
    const char *e = std::getenv(name);
    return e && *e ? std::strtoull(e, nullptr, 10) : 0;
}

// Static initialisation: the generated code only ever reads g_ee_census.
struct Init {
    Init() {
        const char *path = std::getenv("EOD_FUNC_CENSUS");
        if (!path || !*path) return;
#ifndef EE_FUNC_CENSUS
        std::fprintf(stderr, "[census] EOD_FUNC_CENSUS ignored: built with -DEOD_FUNC_CENSUS=OFF\n");
        return;
#else
        g_state = new Census;
        g_state->path = path;
        if (const char *l = std::getenv("EOD_FUNC_CENSUS_LABEL")) g_state->label = l;
        g_state->start_vb = env_u64("EOD_FUNC_CENSUS_START_VB");
        g_state->frames = env_u64("EOD_FUNC_CENSUS_FRAMES");
        g_ee_census = static_cast<uint32_t *>(std::calloc(kSlots, sizeof(uint32_t)));
        g_state->races = env_u64("EOD_FUNC_CENSUS_RACES") != 0;
        if (g_state->races) g_state->in_races.assign(kSlots, 0);
        std::atexit(at_exit);
        std::fprintf(stderr, "[census] counting guest functions -> %s (start vb %llu, frames %llu)\n", path,
                     (unsigned long long)g_state->start_vb, (unsigned long long)g_state->frames);
#endif
    }
} g_init;
}  // namespace

extern "C" uint32_t *g_ee_census = nullptr;

void func_census_vblank_slow(uint64_t vb) {
    Census &c = *g_state;
    if (c.written) return;
    if (!c.started) {
        if (vb < c.start_vb) return;
        // Boot/load noise before the start vblank is discarded.
        if (c.start_vb) std::memset(g_ee_census, 0, kSlots * sizeof(uint32_t));
        c.started = true;
        c.first_vb = vb;
    }
    c.last_vb = vb;
    if (c.races) {  // a game that is closed or crashes still leaves its last ten seconds behind
        if (!c.before.empty() && vb % 600 == 0) write_dump();
        return;
    }
    if (c.frames ? vb - c.first_vb >= c.frames : vb % 600 == 0) write_dump();
}

void func_census_race(bool begins) {
    if (!g_state || !g_state->races || !g_ee_census || begins != g_state->before.empty()) return;
    Census &c = *g_state;
    if (begins) {
        c.before.assign(g_ee_census, g_ee_census + kSlots);
        return;
    }
    for (uint32_t i = 0; i < kSlots; i++) c.in_races[i] += g_ee_census[i] - c.before[i];
    c.before.clear();
    write_dump();
}

void func_census_flush() {
    if (g_state) write_dump();
}
