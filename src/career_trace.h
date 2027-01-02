// career_trace.h - Opt-in live Career call-graph tracing (active only when EOD_CAREER_TRACE_LOG is set).
// Zero overhead when unset (single cached boolean check) and compiled out under DECOMP_PARITY_TEST.
#pragma once

#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

#if !defined(DECOMP_PARITY_TEST) && !defined(EOD_CAREER_TRACE_HOST_ONLY)
#include "core/memory.h"
#endif

namespace career_trace {

inline const char *log_path() {
    static const char *const path = []() -> const char * {
        const char *p = std::getenv("EOD_CAREER_TRACE_LOG");
        return (p && p[0]) ? p : nullptr;
    }();
    return path;
}

inline bool enabled() {
#ifdef DECOMP_PARITY_TEST
    return false;
#else
    return log_path() != nullptr;
#endif
}

inline int64_t elapsed_ms() {
    static const auto t0 = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now() - t0)
        .count();
}

inline void write_raw(const char *line) {
    const char *path = log_path();
    if (!path) return;
    static std::mutex mu;
    std::lock_guard<std::mutex> lk(mu);
    static FILE *fp = nullptr;
    if (!fp) fp = std::fopen(path, "a");
    if (!fp) return;
    std::fputs(line, fp);
    std::fputc('\n', fp);
    std::fflush(fp);
}

inline void log_host(const char *fn, uint32_t addr, const char *fmt = nullptr, ...) {
#ifdef DECOMP_PARITY_TEST
    (void)fn;
    (void)addr;
    (void)fmt;
#else
    if (!enabled()) return;
    char extra[512] = "";
    if (fmt && fmt[0]) {
        va_list ap;
        va_start(ap, fmt);
        std::vsnprintf(extra, sizeof(extra), fmt, ap);
        va_end(ap);
    }
    char line[768];
    if (extra[0]) {
        std::snprintf(line, sizeof(line), "[CAREER_TRACE] +%lldms fn=%s addr=0x%08X %s",
                      static_cast<long long>(elapsed_ms()), fn, addr, extra);
    } else {
        std::snprintf(line, sizeof(line), "[CAREER_TRACE] +%lldms fn=%s addr=0x%08X",
                      static_cast<long long>(elapsed_ms()), fn, addr);
    }
    write_raw(line);
#endif
}

#if !defined(DECOMP_PARITY_TEST) && !defined(EOD_CAREER_TRACE_HOST_ONLY)
inline bool valid_ee_addr(uint32_t a) {
    return g_ram != nullptr && a >= 0x00100000u && a < 0x02000000u && ee_ptr(a) != nullptr;
}

inline int32_t safe_i32(uint32_t a, int32_t fallback = -1) {
    if (!valid_ee_addr(a)) return fallback;
    return static_cast<int32_t>(ee_r32(a));
}

inline uint32_t safe_u32(uint32_t a, uint32_t fallback = 0) {
    if (!valid_ee_addr(a)) return fallback;
    return ee_r32(a);
}

inline const char *safe_cstr(uint32_t a, char *buf, size_t cap) {
    if (!buf || cap == 0) return "";
    buf[0] = '\0';
    if (!valid_ee_addr(a)) return buf;
    size_t i = 0;
    for (; i + 1 < cap; ++i) {
        if (!valid_ee_addr(a + static_cast<uint32_t>(i))) break;
        const char ch = static_cast<char>(ee_r8(a + static_cast<uint32_t>(i)));
        if (ch == '\0') break;
        buf[i] = (ch >= 32 && ch < 127) ? ch : '?';
    }
    buf[i] = '\0';
    return buf;
}

inline void log_ee(const char *fn, uint32_t addr, const char *fmt = nullptr, ...) {
    if (!enabled()) return;
    char extra[512] = "";
    if (fmt && fmt[0]) {
        va_list ap;
        va_start(ap, fmt);
        std::vsnprintf(extra, sizeof(extra), fmt, ap);
        va_end(ap);
    }

    int32_t valid = -1;
    int32_t cash = -1;
    int32_t earned = -1;
    int32_t garage_cnt = -1;
    int32_t part_cnt = -1;
    int32_t driven_slot = -1;
    int32_t car_id = -1;
    int32_t rank = -1;
    uint32_t texts_mask = 0;
    uint32_t homes_mask = 0;
    int32_t area = -1;

    if (g_ram) {
        const uint32_t info = safe_u32(0x003D9384u);
        if (valid_ee_addr(info)) valid = safe_i32(info);
        const uint32_t gar = safe_u32(0x003D9398u);
        if (valid_ee_addr(gar)) {
            cash = safe_i32(gar + 0x04u);
            earned = safe_i32(gar + 0x08u);
            garage_cnt = safe_i32(gar + 0x0Cu);
            part_cnt = safe_i32(gar + 0x10u);
        }
        driven_slot = safe_i32(0x004AAFD4u);
        if (valid_ee_addr(gar) && driven_slot >= 0 && driven_slot < 4) {
            car_id = safe_i32(gar + 0x68u + static_cast<uint32_t>(driven_slot) * 0x300u);
        }
        const uint32_t res = safe_u32(0x003D9394u);
        if (valid_ee_addr(res)) {
            rank = safe_i32(res);
            homes_mask = safe_u32(res + 0x174u);
            texts_mask = safe_u32(res + 0x184u);
        }
        area = safe_i32(0x003CDA00u);
    }

    char line[1024];
    if (extra[0]) {
        std::snprintf(line, sizeof(line),
                      "[CAREER_TRACE] +%lldms fn=%s addr=0x%08X valid=%d cash=%d earned=%d rank=%d "
                      "garage=%d parts=%d slot=%d car_id=%d area=%d texts=0x%X homes=0x%X %s",
                      static_cast<long long>(elapsed_ms()), fn, addr, valid, cash, earned, rank,
                      garage_cnt, part_cnt, driven_slot, car_id, area, texts_mask, homes_mask, extra);
    } else {
        std::snprintf(line, sizeof(line),
                      "[CAREER_TRACE] +%lldms fn=%s addr=0x%08X valid=%d cash=%d earned=%d rank=%d "
                      "garage=%d parts=%d slot=%d car_id=%d area=%d texts=0x%X homes=0x%X",
                      static_cast<long long>(elapsed_ms()), fn, addr, valid, cash, earned, rank,
                      garage_cnt, part_cnt, driven_slot, car_id, area, texts_mask, homes_mask);
    }
    write_raw(line);
}
#else
inline void log_ee(const char *, uint32_t, const char * = nullptr, ...) {}
#endif

}  // namespace career_trace
