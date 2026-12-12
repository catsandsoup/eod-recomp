// hud_trace.cpp - see hud_trace.h
#include "hud_trace.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#include "../core/log.h"
#include "../platform/platform.h"

namespace hud_trace {
namespace {
State g_s;
uint64_t g_last_report_us = 0;
State g_at_report;  // totals at the previous summary
uint64_t g_present_seq = 0;

// pixel evidence
std::vector<uint32_t> g_last_fresh;
int g_last_fresh_w = 0, g_last_fresh_h = 0;
uint64_t g_last_fresh_seq = 0;
int g_dumped = 0;
uint64_t g_px_redraws = 0, g_px_redraw_diff = 0, g_px_fresh = 0;

void write_ppm(const std::string &path, const uint32_t *rgba, int w, int h) {
    FILE *f = std::fopen(path.c_str(), "wb");
    if (!f) return;
    std::fprintf(f, "P6\n%d %d\n255\n", w, h);
    std::vector<uint8_t> row((size_t)w * 3);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            const uint32_t p = rgba[(size_t)y * w + x];
            row[x * 3 + 0] = uint8_t(p);
            row[x * 3 + 1] = uint8_t(p >> 8);
            row[x * 3 + 2] = uint8_t(p >> 16);
        }
        std::fwrite(row.data(), 1, row.size(), f);
    }
    std::fclose(f);
}
}  // namespace

const char *kind_name(int kind) {
    switch (kind) {
    case State::FRESH_OK: return "fresh";
    case State::FRESH_HUDLESS: return "fresh-HUDLESS";
    case State::REDRAW_COMPLETE: return "redraw-complete";
    case State::REDRAW_MIDFRAME_PARTIAL: return "redraw-midframe-HUD-PARTIAL";
    case State::REDRAW_MIDFRAME_HUDLESS: return "redraw-midframe-HUDLESS";
    case State::REDRAW_MIDFRAME_OK: return "redraw-midframe-hud-ok";
    default: return "?";
    }
}

int level() {
    static const int v = [] {
        const char *e = std::getenv("EOD_HUD_TRACE");
        if (e && *e) return std::max(0, std::atoi(e));
        return std::getenv("EOD_HUD_TRACE_SHOTS") ? 1 : 0;
    }();
    return v;
}

const char *shots_dir() {
    static const char *d = [] {
        const char *e = std::getenv("EOD_HUD_TRACE_SHOTS");
        return (e && *e) ? e : nullptr;
    }();
    return d;
}

void on_hud_object() {
    if (!enabled()) return;
    g_s.hud_object();
}

void on_display_copy(bool ok) {
    if (!enabled()) return;
    g_s.display_copy(ok);
}

int on_present(bool fresh, bool history, uint32_t display_fbp, bool native_target_source) {
    if (!enabled()) return -1;
    const uint32_t before = g_s.hud_before_copy, after = g_s.hud_after_copy, prev = g_s.prev_hud_after_copy;
    const bool copied = g_s.copied;
    const int kind = g_s.present(fresh, history);
    ++g_present_seq;
    if (level() >= 2 || (kind == State::REDRAW_MIDFRAME_HUDLESS && g_s.redraw_hudless <= 8) ||
        (kind == State::REDRAW_MIDFRAME_PARTIAL && g_s.redraw_hud_partial <= 8) ||
        (kind == State::FRESH_HUDLESS && g_s.fresh_hudless <= 8))
        log_write(LOG_CORE,
                  "[hudtrace] present seq=%llu frame=%llu kind=%s copied=%d hud_pre=%u hud_post=%u prev_post=%u "
                  "history=%d dispfbp=%x src=%s",
                  (unsigned long long)g_present_seq, (unsigned long long)g_s.frames, kind_name(kind), (int)copied,
                  before, after, prev, (int)history, display_fbp, native_target_source ? "plume-last-3d" : "fbp-surface");
    const uint64_t now = platform_time_us();
    if (!g_last_report_us) g_last_report_us = now;
    if (now - g_last_report_us >= 1000000) {
        const State &a = g_at_report;
        log_write(LOG_CORE,
                  "[hudtrace] 1s: frames=%llu presents=%llu fresh=%llu redraw=%llu redraw_midframe=%llu "
                  "redraw_HUDLESS=%llu redraw_HUD_PARTIAL=%llu fresh_HUDLESS=%llu copies_ok=%llu copy_fallbacks=%llu "
                  "history_off_presents=%llu hud_objs=%llu | px_redraws=%llu px_redraw_diff=%llu",
                  (unsigned long long)(g_s.frames - a.frames), (unsigned long long)(g_s.presents - a.presents),
                  (unsigned long long)(g_s.fresh - a.fresh), (unsigned long long)(g_s.redraws - a.redraws),
                  (unsigned long long)(g_s.redraw_midframe - a.redraw_midframe),
                  (unsigned long long)(g_s.redraw_hudless - a.redraw_hudless),
                  (unsigned long long)(g_s.redraw_hud_partial - a.redraw_hud_partial),
                  (unsigned long long)(g_s.fresh_hudless - a.fresh_hudless),
                  (unsigned long long)(g_s.copies_ok - a.copies_ok),
                  (unsigned long long)(g_s.copy_fallbacks - a.copy_fallbacks),
                  (unsigned long long)(g_s.history_off_presents - a.history_off_presents),
                  (unsigned long long)(g_s.hud_objects - a.hud_objects), (unsigned long long)g_px_redraws,
                  (unsigned long long)g_px_redraw_diff);
        g_at_report = g_s;
        g_last_report_us = now;
    }
    return kind;
}

void on_frame_end(uint64_t) {
    if (!enabled()) return;
    g_s.frame_end();
}

void on_present_pixels(int kind, bool fresh, const uint32_t *rgba, int w, int h) {
    const char *dir = shots_dir();
    if (!dir || !rgba || w <= 0 || h <= 0) return;
    static const int max_pairs = [] {
        const char *e = std::getenv("EOD_HUD_TRACE_SHOTS_MAX");
        return e && *e ? std::max(0, std::atoi(e)) : 24;
    }();
    if (fresh) {
        ++g_px_fresh;
        g_last_fresh.assign(rgba, rgba + (size_t)w * h);
        g_last_fresh_w = w;
        g_last_fresh_h = h;
        g_last_fresh_seq = g_present_seq;
        return;
    }
    if (g_last_fresh.empty() || g_last_fresh_w != w || g_last_fresh_h != h) return;
    ++g_px_redraws;
    // A redraw that re-presents a finished frame is pixel-identical to its fresh present.
    int x0 = w, y0 = h, x1 = -1, y1 = -1;
    uint64_t diff = 0;
    for (int y = 0; y < h; ++y)
        for (int x = 0; x < w; ++x) {
            const uint32_t a = rgba[(size_t)y * w + x], b = g_last_fresh[(size_t)y * w + x];
            if (a == b) continue;
            int d = 0;
            for (int c = 0; c < 24; c += 8) d = std::max(d, std::abs(int((a >> c) & 255) - int((b >> c) & 255)));
            if (d <= 24) continue;
            ++diff;
            x0 = std::min(x0, x);
            y0 = std::min(y0, y);
            x1 = std::max(x1, x);
            y1 = std::max(y1, y);
        }
    if (!diff) return;
    ++g_px_redraw_diff;
    const bool dump = g_dumped < max_pairs;
    log_write(LOG_CORE,
              "[hudtrace] px redraw seq=%llu kind=%s differs from fresh seq=%llu: %llu px (%.2f%%) bbox=%d,%d-%d,%d%s",
              (unsigned long long)g_present_seq, kind_name(kind), (unsigned long long)g_last_fresh_seq,
              (unsigned long long)diff, 100.0 * double(diff) / double((uint64_t)w * h), x0, y0, x1, y1,
              dump ? " (dumped)" : "");
    if (!dump) return;
    ++g_dumped;
    char name[96];
    std::snprintf(name, sizeof name, "/pair%02d_a_fresh_seq%llu.ppm", g_dumped, (unsigned long long)g_last_fresh_seq);
    write_ppm(std::string(dir) + name, g_last_fresh.data(), w, h);
    std::snprintf(name, sizeof name, "/pair%02d_b_%s_seq%llu.ppm", g_dumped, kind_name(kind),
                  (unsigned long long)g_present_seq);
    write_ppm(std::string(dir) + name, rgba, w, h);
}

}  // namespace hud_trace
