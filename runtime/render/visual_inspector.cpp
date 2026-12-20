// visual_inspector.cpp - Pure C++20 F9 In-Game Visual & Geometry Inspector.
#include "visual_inspector.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <mutex>
#include <sstream>

namespace visual_inspector {
namespace {

std::atomic<bool> g_active{false};
std::atomic<bool> g_capture_next_frame{false};
std::atomic<bool> g_scene_picked{false};
std::atomic<uint32_t> g_capture_wait_vblanks{0};

constexpr uint32_t kMaxCaptureWaitVblanks = 4u;

std::mutex g_mtx;
HostHooks g_hooks{};
bool (*g_repick_cb)() = nullptr;

int g_click_x = 0;
int g_click_y = 0;
int g_win_w = 1280;
int g_win_h = 720;
float g_ndc_x = 0.0f;
float g_ndc_y = 0.0f;

std::vector<InspectHit> g_pending_hits;
std::string g_toast_msg;
uint64_t g_toast_until_us = 0;

uint64_t now_us_internal() {
    if (g_hooks.time_us) return g_hooks.time_us();
    using namespace std::chrono;
    return static_cast<uint64_t>(
        duration_cast<microseconds>(steady_clock::now().time_since_epoch()).count());
}

bool fallback_write_png(const char *path, const std::vector<uint32_t> &img, int w, int h) {
    if (!path || w <= 0 || h <= 0 || img.size() < static_cast<size_t>(w) * static_cast<size_t>(h))
        return false;
    static uint32_t crc_table[256];
    if (!crc_table[1]) {
        for (uint32_t n = 0; n < 256; ++n) {
            uint32_t c = n;
            for (int k = 0; k < 8; ++k) c = (c & 1u) ? (0xEDB88320u ^ (c >> 1)) : (c >> 1);
            crc_table[n] = c;
        }
    }
    std::vector<uint8_t> raw;
    raw.reserve(static_cast<size_t>(h) * (static_cast<size_t>(w) * 3u + 1u));
    for (int y = 0; y < h; ++y) {
        raw.push_back(0);
        for (int x = 0; x < w; ++x) {
            const uint32_t px = img[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)];
            raw.push_back(static_cast<uint8_t>(px));
            raw.push_back(static_cast<uint8_t>(px >> 8));
            raw.push_back(static_cast<uint8_t>(px >> 16));
        }
    }
    std::vector<uint8_t> z = {0x78, 0x01};
    uint32_t a = 1, b = 0;
    for (uint8_t c : raw) {
        a = (a + c) % 65521u;
        b = (b + a) % 65521u;
    }
    for (size_t off = 0; off < raw.size() || off == 0;) {
        const size_t n = std::min<size_t>(65535u, raw.size() - off);
        const bool last = (off + n >= raw.size());
        z.push_back(last ? 1u : 0u);
        z.push_back(static_cast<uint8_t>(n));
        z.push_back(static_cast<uint8_t>(n >> 8));
        z.push_back(static_cast<uint8_t>(~n));
        z.push_back(static_cast<uint8_t>((~n) >> 8));
        z.insert(z.end(), raw.begin() + static_cast<std::ptrdiff_t>(off),
                 raw.begin() + static_cast<std::ptrdiff_t>(off + n));
        off += n;
        if (last) break;
    }
    const uint32_t adler = (b << 16) | a;
    for (int i = 3; i >= 0; --i) z.push_back(static_cast<uint8_t>(adler >> (i * 8)));
    FILE *f = std::fopen(path, "wb");
    if (!f) return false;
    auto be32 = [&](uint32_t v) {
        uint8_t q[4] = {static_cast<uint8_t>(v >> 24), static_cast<uint8_t>(v >> 16),
                        static_cast<uint8_t>(v >> 8), static_cast<uint8_t>(v)};
        std::fwrite(q, 1, 4, f);
    };
    auto chunk = [&](const char *type, const uint8_t *data, size_t n) {
        be32(static_cast<uint32_t>(n));
        uint32_t c = 0xFFFFFFFFu;
        for (int i = 0; i < 4; ++i) c = crc_table[(c ^ static_cast<uint8_t>(type[i])) & 0xFFu] ^ (c >> 8);
        for (size_t i = 0; i < n; ++i) c = crc_table[(c ^ data[i]) & 0xFFu] ^ (c >> 8);
        std::fwrite(type, 1, 4, f);
        if (n) std::fwrite(data, 1, n, f);
        be32(c ^ 0xFFFFFFFFu);
    };
    static const uint8_t sig[8] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
    std::fwrite(sig, 1, 8, f);
    const uint8_t ihdr[13] = {
        static_cast<uint8_t>(w >> 24), static_cast<uint8_t>(w >> 16),
        static_cast<uint8_t>(w >> 8), static_cast<uint8_t>(w),
        static_cast<uint8_t>(h >> 24), static_cast<uint8_t>(h >> 16),
        static_cast<uint8_t>(h >> 8), static_cast<uint8_t>(h),
        8, 2, 0, 0, 0};
    chunk("IHDR", ihdr, 13);
    chunk("IDAT", z.data(), z.size());
    chunk("IEND", nullptr, 0);
    const bool ok = std::ferror(f) == 0;
    std::fclose(f);
    return ok;
}

std::string json_escape(const std::string &s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (unsigned char c : s) {
        switch (c) {
        case '"':  out += "\\\""; break;
        case '\\': out += "\\\\"; break;
        case '\b': out += "\\b"; break;
        case '\f': out += "\\f"; break;
        case '\n': out += "\\n"; break;
        case '\r': out += "\\r"; break;
        case '\t': out += "\\t"; break;
        default:
            if (c < 0x20u) {
                char buf[8];
                std::snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned>(c));
                out += buf;
            } else {
                out.push_back(static_cast<char>(c));
            }
            break;
        }
    }
    return out;
}

std::string fmt_float(float v) {
    if (!std::isfinite(v)) return "0.0";
    char buf[48];
    std::snprintf(buf, sizeof(buf), "%.6g", static_cast<double>(v));
    std::string s(buf);
    if (s.find('.') == std::string::npos && s.find('e') == std::string::npos && s.find('E') == std::string::npos) {
        s += ".0";
    }
    return s;
}

bool is_ui_or_hud_hit(const InspectHit &h) {
    return h.source == "hud_ui" || h.kind == "KIND_HUD" || h.kind == "KIND_UI_WIDGET";
}

// Tiny 5x7 uppercase/digit/symbol bitmap font for zero-dependency corner stamp.
struct Glyph5x7 {
    char ch;
    uint8_t rows[7];
};

const uint8_t *glyph_for(char c) {
    if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    static constexpr Glyph5x7 kFont[] = {
        {' ', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}},
        {'0', {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}},
        {'1', {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}},
        {'2', {0x0E, 0x11, 0x01, 0x06, 0x08, 0x10, 0x1F}},
        {'3', {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}},
        {'4', {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}},
        {'5', {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}},
        {'6', {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}},
        {'7', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}},
        {'8', {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}},
        {'9', {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}},
        {'A', {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
        {'B', {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E}},
        {'C', {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E}},
        {'D', {0x1C, 0x12, 0x11, 0x11, 0x11, 0x12, 0x1C}},
        {'E', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F}},
        {'F', {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10}},
        {'G', {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F}},
        {'H', {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}},
        {'I', {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E}},
        {'J', {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C}},
        {'K', {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11}},
        {'L', {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F}},
        {'M', {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11}},
        {'N', {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11}},
        {'O', {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
        {'P', {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10}},
        {'Q', {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D}},
        {'R', {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11}},
        {'S', {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E}},
        {'T', {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
        {'U', {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E}},
        {'V', {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}},
        {'W', {0x11, 0x11, 0x11, 0x15, 0x15, 0x1B, 0x11}},
        {'X', {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11}},
        {'Y', {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04}},
        {'Z', {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F}},
        {'(', {0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02}},
        {')', {0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08}},
        {',', {0x00, 0x00, 0x00, 0x00, 0x04, 0x04, 0x08}},
        {'|', {0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04}},
        {'-', {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}},
        {'_', {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F}},
        {'.', {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C}},
        {':', {0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00}},
        {'/', {0x01, 0x02, 0x02, 0x04, 0x08, 0x08, 0x10}},
    };
    for (const auto &g : kFont) {
        if (g.ch == c) return g.rows;
    }
    return kFont[0].rows;
}

void write_hit_json(std::ostringstream &os, const InspectHit &h, int indent) {
    const std::string pad(static_cast<size_t>(indent), ' ');
    const std::string pad2(static_cast<size_t>(indent + 2), ' ');
    os << pad << "{\n";
    os << pad2 << "\"source\": \"" << json_escape(h.source) << "\",\n";
    os << pad2 << "\"depth_ndc\": " << fmt_float(h.depth_ndc) << ",\n";
    os << pad2 << "\"depth_delta_from_closest\": " << fmt_float(h.depth_delta_from_closest) << ",\n";
    if (h.linear_depth_m >= 0.0f) {
        os << pad2 << "\"linear_depth_m\": " << fmt_float(h.linear_depth_m) << ",\n";
    }
    if (h.depth_delta_m >= 0.0f) {
        os << pad2 << "\"depth_delta_m\": " << fmt_float(h.depth_delta_m) << ",\n";
    }
    os << pad2 << "\"draw_submission_index\": " << h.draw_submission_index << ",\n";
    os << pad2 << "\"kind\": \"" << json_escape(h.kind) << "\",\n";
    os << pad2 << "\"tex_name_or_id\": \"" << json_escape(h.tex_name_or_id) << "\",\n";
    os << pad2 << "\"pipeline_key\": " << h.pipeline_key << ",\n";
    os << pad2 << "\"bias_tier\": " << static_cast<unsigned>(h.bias_tier) << ",\n";
    os << pad2 << "\"depth_bias\": " << fmt_float(h.depth_bias) << ",\n";
    os << pad2 << "\"depth_bias_clamp\": " << fmt_float(h.depth_bias_clamp) << ",\n";
    os << pad2 << "\"slope_scaled_depth_bias\": " << fmt_float(h.slope_scaled_depth_bias) << ",\n";
    os << pad2 << "\"cull_mode\": \"" << json_escape(h.cull_mode) << "\",\n";
    os << pad2 << "\"blend_mode\": \"" << json_escape(h.blend_mode) << "\",\n";
    os << pad2 << "\"alpha_test\": " << (h.alpha_test ? "true" : "false") << ",\n";
    os << pad2 << "\"ui_widget_id\": \"" << json_escape(h.ui_widget_id) << "\",\n";
    if (h.has_ui_rect) {
        os << pad2 << "\"ui_rect\": [" << fmt_float(h.ui_rect.x0) << ", "
           << fmt_float(h.ui_rect.y0) << ", " << fmt_float(h.ui_rect.x1) << ", "
           << fmt_float(h.ui_rect.y1) << "],\n";
    } else {
        os << pad2 << "\"ui_rect\": null,\n";
    }
    os << pad2 << "\"source_file\": \"" << json_escape(h.source_file) << "\",\n";
    os << pad2 << "\"source_line\": " << h.source_line << ",\n";
    os << pad2 << "\"source_func\": \"" << json_escape(h.source_func) << "\"\n";
    os << pad << "}";
}

}  // namespace

void set_host_hooks(const HostHooks &hooks) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_hooks = hooks;
}

void set_repick_callback(bool (*fn)()) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_repick_cb = fn;
}

void set_active(bool active) {
    const bool prev = g_active.exchange(active, std::memory_order_acq_rel);
    if (prev == active) return;
    HostHooks hooks_copy;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        hooks_copy = g_hooks;
        if (!active) {
            g_capture_next_frame.store(false, std::memory_order_release);
            g_scene_picked.store(false, std::memory_order_release);
            g_capture_wait_vblanks.store(0u, std::memory_order_release);
            g_pending_hits.clear();
        }
    }
    if (active) {
        if (hooks_copy.pause_physics) hooks_copy.pause_physics();
        if (hooks_copy.set_cursor_unlocked) hooks_copy.set_cursor_unlocked(true);
    } else {
        if (hooks_copy.set_cursor_unlocked) hooks_copy.set_cursor_unlocked(false);
        if (hooks_copy.unpause_physics) hooks_copy.unpause_physics();
    }
}

void toggle() {
    set_active(!is_active());
}

bool is_active() {
    return g_active.load(std::memory_order_acquire);
}

bool is_capture_requested() {
    return g_capture_next_frame.load(std::memory_order_relaxed);
}

void request_capture(int px, int py, int win_w, int win_h) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_win_w = std::max(1, win_w);
    g_win_h = std::max(1, win_h);
    g_click_x = std::clamp(px, 0, g_win_w - 1);
    g_click_y = std::clamp(py, 0, g_win_h - 1);
    // Plume Vulkan uses positive-height VkViewport (no Y flip): NDC y = -1 is top, +1 is bottom.
    g_ndc_x = (2.0f * (static_cast<float>(g_click_x) + 0.5f) / static_cast<float>(g_win_w)) - 1.0f;
    g_ndc_y = (2.0f * (static_cast<float>(g_click_y) + 0.5f) / static_cast<float>(g_win_h)) - 1.0f;
    g_pending_hits.clear();
    g_scene_picked.store(false, std::memory_order_release);
    g_capture_wait_vblanks.store(0u, std::memory_order_release);
    g_capture_next_frame.store(true, std::memory_order_release);
}

void capture_query(int &px, int &py, int &win_w, int &win_h, float &ndc_x, float &ndc_y) {
    std::lock_guard<std::mutex> lk(g_mtx);
    px = g_click_x;
    py = g_click_y;
    win_w = g_win_w;
    win_h = g_win_h;
    ndc_x = g_ndc_x;
    ndc_y = g_ndc_y;
}

void mark_scene_picked() {
    g_scene_picked.store(true, std::memory_order_release);
}

bool is_scene_picked() {
    return g_scene_picked.load(std::memory_order_acquire);
}

void clear_scene_hits() {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_pending_hits.erase(
        std::remove_if(g_pending_hits.begin(), g_pending_hits.end(),
                       [](const InspectHit &h) { return h.kind != "KIND_UI_WIDGET"; }),
        g_pending_hits.end());
}

void record_hit(InspectHit hit, std::source_location loc) {
    if (!g_capture_next_frame.load(std::memory_order_relaxed)) return;
    if (hit.source_file.empty()) hit.source_file = loc.file_name();
    if (hit.source_line == 0) hit.source_line = static_cast<uint32_t>(loc.line());
    if (hit.source_func.empty()) hit.source_func = loc.function_name();
    std::lock_guard<std::mutex> lk(g_mtx);
    g_pending_hits.push_back(std::move(hit));
    g_scene_picked.store(true, std::memory_order_release);
}

void record_ui_hit(InspectHit hit, std::source_location loc) {
    if (hit.source.empty()) hit.source = "hud_ui";
    if (hit.kind.empty()) hit.kind = "KIND_UI_WIDGET";
    if (hit.source_file.empty()) hit.source_file = loc.file_name();
    if (hit.source_line == 0) hit.source_line = static_cast<uint32_t>(loc.line());
    if (hit.source_func.empty()) hit.source_func = loc.function_name();
    std::lock_guard<std::mutex> lk(g_mtx);
    g_pending_hits.push_back(std::move(hit));
}

void decode_bias_tier(uint8_t tier, float &depth_bias, float &clamp, float &slope) {
    if (tier == 2u) {
        depth_bias = 8.0f;
        clamp = 2.5e-4f;
        slope = 1.5f;
    } else if (tier == 1u) {
        depth_bias = 4.0f;
        clamp = 2.5e-4f;
        slope = 1.0f;
    } else {
        depth_bias = 0.0f;
        clamp = 0.0f;
        slope = 0.0f;
    }
}

std::string decode_pipeline_blend_mode(uint32_t key) {
    constexpr uint32_t kGeneric = 1u << 15;
    constexpr uint32_t kStraightAlpha = 1u << 25;
    if (key & kStraightAlpha) return "ALPHA_BLEND";
    if (key & kGeneric) {
        const uint32_t sf = (key >> 16) & 3u;
        const uint32_t df = (key >> 18) & 3u;
        const uint32_t op = (key >> 20) & 3u;
        if (op == 0u && sf == 1u && df == 0u) return "OPAQUE";
        if (op == 0u && sf == 0u && df == 1u) return "KEEP";
        if (op == 0u && df == 1u && (sf == 1u || sf == 2u)) return "ADDITIVE";
        return "ALPHA_BLEND";
    }
    switch (key & 15u) {
    case 0u: return "OPAQUE";
    case 1u: return "ALPHA_BLEND";
    case 2u: return "ADDITIVE";
    case 3u: return "REVSUB";
    case 4u: return "SCALE";
    case 5u: return "DST_ADD";
    case 6u: return "INV_MIX";
    case 7u: return "KEEP";
    case 8u: return "SHADOW";
    default: return "UNKNOWN";
    }
}

const char *kind_to_string(uint32_t kind) {
    switch (kind) {
    case 0u: return "KIND_QUEUE";
    case 1u: return "KIND_WORLD";
    case 2u: return "KIND_WATER";
    case 3u: return "KIND_SHADOW";
    case 4u: return "KIND_FLARE";
    case 5u: return "KIND_PARTICLE";
    case 6u: return "KIND_SPRITE";
    case 7u: return "KIND_IMMEDIATE";
    case 8u: return "KIND_COCKPIT";
    case 9u: return "KIND_HUD";
    default: return "KIND_UNKNOWN";
    }
}

bool test_projected_triangle(const float v0[4], const float v1[4], const float v2[4],
                             float ndc_x, float ndc_y, float &out_ndc_z, float &out_clip_w,
                             bool check_depth) {
    // Reject triangles with any vertex at or behind the near clip plane (w <= 0).
    if (v0[3] <= 1e-5f || v1[3] <= 1e-5f || v2[3] <= 1e-5f) return false;
    const float inv_w0 = 1.0f / v0[3];
    const float inv_w1 = 1.0f / v1[3];
    const float inv_w2 = 1.0f / v2[3];
    const float x0 = v0[0] * inv_w0, y0 = v0[1] * inv_w0;
    const float x1 = v1[0] * inv_w1, y1 = v1[1] * inv_w1;
    const float x2 = v2[0] * inv_w2, y2 = v2[1] * inv_w2;

    const float min_x = std::min({x0, x1, x2});
    const float max_x = std::max({x0, x1, x2});
    if (ndc_x < min_x || ndc_x > max_x) return false;
    const float min_y = std::min({y0, y1, y2});
    const float max_y = std::max({y0, y1, y2});
    if (ndc_y < min_y || ndc_y > max_y) return false;

    const float denom = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2);
    if (std::fabs(denom) < 1e-9f) return false;
    const float inv_d = 1.0f / denom;
    const float l0 = ((y1 - y2) * (ndc_x - x2) + (x2 - x1) * (ndc_y - y2)) * inv_d;
    const float l1 = ((y2 - y0) * (ndc_x - x2) + (x0 - x2) * (ndc_y - y2)) * inv_d;
    const float l2 = 1.0f - l0 - l1;
    constexpr float kEps = -1e-5f;
    if (l0 < kEps || l1 < kEps || l2 < kEps) return false;

    const float z0 = v0[2] * inv_w0;
    const float z1 = v1[2] * inv_w1;
    const float z2 = v2[2] * inv_w2;
    const float z = l0 * z0 + l1 * z1 + l2 * z2;
    if (check_depth && (z < -1e-5f || z > 1.0f + 1e-5f)) return false;

    const float interp_inv_w = l0 * inv_w0 + l1 * inv_w1 + l2 * inv_w2;
    out_ndc_z = check_depth ? std::clamp(z, 0.0f, 1.0f) : z;
    out_clip_w = (interp_inv_w > 1e-6f) ? (1.0f / interp_inv_w) : -1.0f;
    return true;
}

CaptureReport analyze_hits(int px, int py, int win_w, int win_h,
                           const std::string &map_name,
                           std::vector<InspectHit> raw_hits) {
    CaptureReport rep;
    rep.click_x = px;
    rep.click_y = py;
    rep.window_w = std::max(1, win_w);
    rep.window_h = std::max(1, win_h);
    rep.ndc_x = (2.0f * (static_cast<float>(px) + 0.5f) / static_cast<float>(rep.window_w)) - 1.0f;
    rep.ndc_y = (2.0f * (static_cast<float>(py) + 0.5f) / static_cast<float>(rep.window_h)) - 1.0f;
    rep.map_name = map_name.empty() ? "unknown" : map_name;
    rep.depth_format = "D32_SFLOAT";
    rep.reverse_z = true;
    rep.depth_func = "GREATER_EQUAL";

    std::vector<InspectHit> hits_3d;
    for (auto &h : raw_hits) {
        if (is_ui_or_hud_hit(h)) {
            rep.ui_hits_at_pixel.push_back(std::move(h));
        } else {
            hits_3d.push_back(std::move(h));
        }
    }

    // Reversed-Z: higher depth_ndc is closer to camera (near = 1.0, far = 0.0).
    std::sort(hits_3d.begin(), hits_3d.end(), [](const InspectHit &a, const InspectHit &b) {
        if (a.depth_ndc != b.depth_ndc) return a.depth_ndc > b.depth_ndc;
        return a.draw_submission_index < b.draw_submission_index;
    });
    if (hits_3d.size() > 8u) hits_3d.resize(8u);

    if (!hits_3d.empty()) {
        const float closest_ndc = hits_3d.front().depth_ndc;
        const float closest_m = hits_3d.front().linear_depth_m;
        for (auto &h : hits_3d) {
            h.depth_delta_from_closest = std::fabs(closest_ndc - h.depth_ndc);
            if (closest_m >= 0.0f && h.linear_depth_m >= 0.0f) {
                h.depth_delta_m = std::fabs(h.linear_depth_m - closest_m);
            } else {
                h.depth_delta_m = -1.0f;
            }
        }
    }

    // Detect Z-fighting pairs among top 8 3D hits.
    ZFightingSummary zf;
    for (size_t i = 0; i < hits_3d.size(); ++i) {
        for (size_t j = i + 1; j < hits_3d.size(); ++j) {
            const auto &a = hits_3d[i];
            const auto &b = hits_3d[j];
            const bool distinct = (a.tex_name_or_id != b.tex_name_or_id) ||
                                  (a.draw_submission_index != b.draw_submission_index);
            if (!distinct) continue;
            const float d_ndc = std::fabs(a.depth_ndc - b.depth_ndc);
            const bool have_m = (a.linear_depth_m >= 0.0f && b.linear_depth_m >= 0.0f);
            const float d_m = have_m ? std::fabs(a.linear_depth_m - b.linear_depth_m) : -1.0f;
            const bool close = have_m ? (d_m <= zf.threshold_m) : (d_ndc <= zf.threshold_ndc);
            if (close) {
                zf.detected = true;
                zf.pairs.push_back({i, j, a.draw_submission_index, b.draw_submission_index, d_ndc, d_m});
            }
        }
    }

    rep.hits_at_pixel = std::move(hits_3d);
    rep.z_fighting_suspects = std::move(zf);
    return rep;
}

std::string build_context_json(const CaptureReport &rep) {
    std::ostringstream os;
    os << "{\n";
    os << "  \"map\": \"" << json_escape(rep.map_name) << "\",\n";
    os << "  \"click\": {\n";
    os << "    \"x\": " << rep.click_x << ",\n";
    os << "    \"y\": " << rep.click_y << ",\n";
    os << "    \"window_w\": " << rep.window_w << ",\n";
    os << "    \"window_h\": " << rep.window_h << ",\n";
    os << "    \"ndc_x\": " << fmt_float(rep.ndc_x) << ",\n";
    os << "    \"ndc_y\": " << fmt_float(rep.ndc_y) << "\n";
    os << "  },\n";
    os << "  \"depth_state\": {\n";
    os << "    \"depth_format\": \"" << json_escape(rep.depth_format) << "\",\n";
    os << "    \"reverse_z\": " << (rep.reverse_z ? "true" : "false") << ",\n";
    os << "    \"depth_func\": \"" << json_escape(rep.depth_func) << "\"\n";
    os << "  },\n";
    os << "  \"z_fighting_suspects\": {\n";
    os << "    \"detected\": " << (rep.z_fighting_suspects.detected ? "true" : "false") << ",\n";
    os << "    \"threshold_m\": " << fmt_float(rep.z_fighting_suspects.threshold_m) << ",\n";
    os << "    \"threshold_ndc\": " << fmt_float(rep.z_fighting_suspects.threshold_ndc) << ",\n";
    os << "    \"pairs\": [";
    if (!rep.z_fighting_suspects.pairs.empty()) {
        os << "\n";
        for (size_t i = 0; i < rep.z_fighting_suspects.pairs.size(); ++i) {
            const auto &p = rep.z_fighting_suspects.pairs[i];
            os << "      {\"hit_a\": " << p.index_a << ", \"hit_b\": " << p.index_b
               << ", \"draw_a\": " << p.draw_index_a << ", \"draw_b\": " << p.draw_index_b
               << ", \"depth_delta_ndc\": " << fmt_float(p.depth_delta_ndc);
            if (p.depth_delta_m >= 0.0f) {
                os << ", \"depth_delta_m\": " << fmt_float(p.depth_delta_m);
            }
            os << "}" << (i + 1 < rep.z_fighting_suspects.pairs.size() ? "," : "") << "\n";
        }
        os << "    ";
    }
    os << "]\n";
    os << "  },\n";

    os << "  \"hits_at_pixel\": [";
    if (!rep.hits_at_pixel.empty()) {
        os << "\n";
        for (size_t i = 0; i < rep.hits_at_pixel.size(); ++i) {
            write_hit_json(os, rep.hits_at_pixel[i], 4);
            os << (i + 1 < rep.hits_at_pixel.size() ? "," : "") << "\n";
        }
        os << "  ";
    }
    os << "],\n";

    os << "  \"ui_hits_at_pixel\": [";
    if (!rep.ui_hits_at_pixel.empty()) {
        os << "\n";
        for (size_t i = 0; i < rep.ui_hits_at_pixel.size(); ++i) {
            write_hit_json(os, rep.ui_hits_at_pixel[i], 4);
            os << (i + 1 < rep.ui_hits_at_pixel.size() ? "," : "") << "\n";
        }
        os << "  ";
    }
    os << "]\n";
    os << "}\n";
    return os.str();
}

void stamp_crosshair_and_banner(std::vector<uint32_t> &rgba, int w, int h,
                                int cx, int cy,
                                const std::string &map_name,
                                size_t hit_count) {
    if (w <= 0 || h <= 0 || rgba.size() < static_cast<size_t>(w) * static_cast<size_t>(h)) return;

    auto put_px = [&](int x, int y, uint32_t col) {
        if (x < 0 || y < 0 || x >= w || y >= h) return;
        rgba[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)] = col;
    };
    auto blend_px = [&](int x, int y, uint8_t r, uint8_t g, uint8_t b, uint8_t a) {
        if (x < 0 || y < 0 || x >= w || y >= h) return;
        uint32_t &dst = rgba[static_cast<size_t>(y) * static_cast<size_t>(w) + static_cast<size_t>(x)];
        const uint32_t dr = dst & 0xFFu;
        const uint32_t dg = (dst >> 8) & 0xFFu;
        const uint32_t db = (dst >> 16) & 0xFFu;
        const uint32_t ia = 255u - a;
        const uint32_t nr = (r * a + dr * ia) / 255u;
        const uint32_t ng = (g * a + dg * ia) / 255u;
        const uint32_t nb = (b * a + db * ia) / 255u;
        dst = (0xFFu << 24) | (nb << 16) | (ng << 8) | nr;
    };

    // 24px red crosshair (radius 12px), 2px stroke, 4px open center gap (|d| in [2..12]).
    // RGBA packed as 0xAABBGGRR (matches gs.cpp write_png).
    constexpr uint32_t kRed = 0xFF2020FFu;
    constexpr int kHalfLen = 12;
    constexpr int kGapHalf = 2;

    // Horizontal arms: y in [cy, cy+1], x in [cx - 12 .. cx - 2] and [cx + 2 .. cx + 12]
    for (int dx = -kHalfLen; dx <= kHalfLen; ++dx) {
        if (dx > -kGapHalf && dx < kGapHalf) continue;
        put_px(cx + dx, cy, kRed);
        put_px(cx + dx, cy + 1, kRed);
    }
    // Vertical arms: x in [cx, cx+1], y in [cy - 12 .. cy - 2] and [cy + 2 .. cy + 12]
    for (int dy = -kHalfLen; dy <= kHalfLen; ++dy) {
        if (dy > -kGapHalf && dy < kGapHalf) continue;
        put_px(cx, cy + dy, kRed);
        put_px(cx + 1, cy + dy, kRed);
    }

    // Compact top-left corner stamp: "map | (x,y) | N hits"
    char label[128];
    const std::string m = map_name.empty() ? "unknown" : map_name;
    std::snprintf(label, sizeof(label), "%s | (%d,%d) | %zu hits",
                  m.c_str(), cx, cy, hit_count);
    const size_t len = std::strlen(label);
    const int scale = (h >= 1440) ? 2 : 1;
    const int char_w = 6 * scale;
    const int char_h = 7 * scale;
    const int pad = 6 * scale;
    const int bx0 = 8;
    const int by0 = 8;
    const int bx1 = std::min(w - 1, bx0 + static_cast<int>(len) * char_w + pad * 2);
    const int by1 = std::min(h - 1, by0 + char_h + pad * 2);

    for (int y = by0; y <= by1; ++y) {
        for (int x = bx0; x <= bx1; ++x) {
            blend_px(x, y, 14, 14, 18, 210);
        }
    }
    constexpr uint32_t kTextCol = 0xFFF0F6FFu;  // warm off-white
    int pen_x = bx0 + pad;
    const int pen_y = by0 + pad;
    for (size_t i = 0; i < len; ++i) {
        const uint8_t *rows = glyph_for(label[i]);
        for (int r = 0; r < 7; ++r) {
            for (int c = 0; c < 5; ++c) {
                if ((rows[r] & (1u << (4 - c))) != 0) {
                    for (int sy = 0; sy < scale; ++sy) {
                        for (int sx = 0; sx < scale; ++sx) {
                            put_px(pen_x + c * scale + sx, pen_y + r * scale + sy, kTextCol);
                        }
                    }
                }
            }
        }
        pen_x += char_w;
    }
}

bool finalize_capture(const std::string &output_dir, bool force_immediate) {
    if (!g_capture_next_frame.load(std::memory_order_acquire)) return false;

    bool (*repick_cb)() = nullptr;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        repick_cb = g_repick_cb;
    }

    // Re-pick against the renderer's complete cached frame (matches shot.png
    // identically for live mid-frame clicks AND paused CMD_REDRAW captures).
    if (repick_cb && repick_cb()) {
        g_scene_picked.store(true, std::memory_order_release);
    }

    if (!force_immediate && !g_scene_picked.load(std::memory_order_acquire)) {
        const uint32_t waited = g_capture_wait_vblanks.fetch_add(1u, std::memory_order_acq_rel) + 1u;
        if (waited < kMaxCaptureWaitVblanks) return false;
    }

    if (!g_capture_next_frame.exchange(false, std::memory_order_acq_rel)) return false;
    g_scene_picked.store(false, std::memory_order_release);
    g_capture_wait_vblanks.store(0u, std::memory_order_release);

    int px = 0, py = 0, win_w = 1280, win_h = 720;
    std::vector<InspectHit> raw_hits;
    HostHooks hooks_copy;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        px = g_click_x;
        py = g_click_y;
        win_w = g_win_w;
        win_h = g_win_h;
        raw_hits.swap(g_pending_hits);
        hooks_copy = g_hooks;
    }

    std::string map_name = hooks_copy.active_map_name ? hooks_copy.active_map_name() : "unknown";
    if (map_name.empty()) map_name = "unknown";

    CaptureReport report = analyze_hits(px, py, win_w, win_h, map_name, std::move(raw_hits));
    const size_t total_hits = report.hits_at_pixel.size() + report.ui_hits_at_pixel.size();

    std::error_code ec;
    const std::filesystem::path dir(output_dir);
    std::filesystem::create_directories(dir, ec);

    // 1. Write context.json
    const std::filesystem::path json_path = dir / "context.json";
    {
        std::ofstream ofs(json_path, std::ios::binary | std::ios::trunc);
        if (ofs) {
            const std::string json = build_context_json(report);
            ofs.write(json.data(), static_cast<std::streamsize>(json.size()));
        }
    }

    // 2. Readback framebuffer, stamp crosshair + corner banner, write shot.png
    const std::filesystem::path png_path = dir / "shot.png";
    std::vector<uint32_t> img;
    int fb_w = 0, fb_h = 0;
    bool wrote_png = false;
    if (hooks_copy.read_display && hooks_copy.read_display(img, fb_w, fb_h) && fb_w > 0 && fb_h > 0) {
        const int sx = (win_w > 0)
            ? static_cast<int>(std::clamp<int64_t>((int64_t(px) * fb_w) / win_w, 0, fb_w - 1))
            : (fb_w / 2);
        const int sy = (win_h > 0)
            ? static_cast<int>(std::clamp<int64_t>((int64_t(py) * fb_h) / win_h, 0, fb_h - 1))
            : (fb_h / 2);
        stamp_crosshair_and_banner(img, fb_w, fb_h, sx, sy, report.map_name, total_hits);
        const std::string png_str = png_path.string();
        wrote_png = hooks_copy.write_png
                        ? hooks_copy.write_png(png_str.c_str(), img, fb_w, fb_h)
                        : fallback_write_png(png_str.c_str(), img, fb_w, fb_h);
    }

    // 3. Arm 1.5s toast banner
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        g_toast_msg = "Captured " + output_dir + "/ (" + std::to_string(total_hits) + " hits)";
        g_toast_until_us = now_us_internal() + 1500000ull;
    }
    std::fprintf(stderr, "[visual-inspector] captured %s/shot.png (%s) + context.json (%zu 3D + %zu UI hits, z_fight=%s)\n",
                 output_dir.c_str(), wrote_png ? "ok" : "no-fb",
                 report.hits_at_pixel.size(), report.ui_hits_at_pixel.size(),
                 report.z_fighting_suspects.detected ? "true" : "false");
    return true;
}

std::string toast_message(uint64_t now_us) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_toast_msg.empty() || now_us >= g_toast_until_us) return {};
    return g_toast_msg;
}

}  // namespace visual_inspector
