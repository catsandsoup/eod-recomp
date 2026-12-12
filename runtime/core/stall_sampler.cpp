// stall_sampler.cpp - EOD_STALL_SAMPLE_MS=<ms> (Windows, dev only): when the EE thread goes
// <ms> without service_events() (vblank + SPU2 mix, runtime/kernel/kernel.cpp), a watcher
// thread suspends it every 100 ms and logs its native stack as RVAs:
//   [stall] #N +Tms rva rva ...   (innermost first; at most 12 samples per stall)
// Generated guest functions are f_XXXXXXXX COFF symbols: resolve with
//   llvm-nm -n build/eod.exe   (symbol = 0x140000000 + rva, nearest lower).
// Any EE stall > 100 ms drops audio (runtime/iop/spu2.cpp spu2_update: debt cap kRate/10).
// EOD_EE_PROFILE=<file>: also sample the EE thread every ~1 ms and rewrite <file> every 10 s with
// cumulative counts: "L <rva> <n>" = innermost frame, "I <rva> <n>" = any frame of the stack
// (once per sample), "S <rva> <n>" = first eod.exe frame of a sample whose leaf is outside it. Same RVA resolution as above; aggregate per symbol offline.
#include "stall_sampler.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#if defined(_WIN32) && (defined(_M_X64) || defined(__x86_64__))
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#pragma push_macro("R")
#undef R
#include <windows.h>
#pragma pop_macro("R")
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <mmsystem.h>

namespace {
std::atomic<uint64_t> g_last_tick_us{0};
HANDLE g_ee = nullptr;
uint64_t g_threshold_us = 0;

uint64_t now_us() {
    static LARGE_INTEGER f = [] { LARGE_INTEGER v; QueryPerformanceFrequency(&v); return v; }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    return (uint64_t)(c.QuadPart / f.QuadPart * 1000000 + c.QuadPart % f.QuadPart * 1000000 / f.QuadPart);
}

int sample(DWORD64 *pcs, int max, HANDLE th = g_ee) {
    CONTEXT ctx{};
    ctx.ContextFlags = CONTEXT_FULL;
    if (SuspendThread(th) == (DWORD)-1) return 0;
    int n = 0;
    if (GetThreadContext(th, &ctx)) {
        while (n < max && ctx.Rip) {
            pcs[n++] = ctx.Rip;
            DWORD64 base = 0;
            PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(ctx.Rip, &base, nullptr);
            if (!fn) {  // leaf: return address at [rsp]
                ctx.Rip = *(DWORD64 *)ctx.Rsp;
                ctx.Rsp += 8;
                continue;
            }
            void *handler_data = nullptr;
            DWORD64 frame = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, ctx.Rip, fn, &ctx, &handler_data, &frame, nullptr);
        }
    }
    ResumeThread(th);
    return n;
}

std::string g_profile_path;

void profile(HANDLE th, std::string path) {
    timeBeginPeriod(1);
    const DWORD64 image = (DWORD64)GetModuleHandleW(nullptr);
    std::unordered_map<uint32_t, uint32_t> leaf, incl, sys;
    std::unordered_set<uint32_t> seen;
    uint64_t next_dump = now_us() + 10000000, total = 0;
    for (;;) {
        Sleep(1);
        DWORD64 pcs[48];
        const int n = sample(pcs, 48, th);
        if (!n) continue;
        ++total;
        auto rva = [&](DWORD64 pc) { return pc - image < 0x10000000ull ? (uint32_t)(pc - image) : 0u; };
        ++leaf[rva(pcs[0])];
        if (!rva(pcs[0]))  // leaf in a system DLL/driver: also count its first frame in eod.exe
            for (int i = 1; i < n; i++)
                if (const uint32_t r = rva(pcs[i])) { ++sys[r]; break; }
        seen.clear();
        for (int i = 0; i < n; i++) {
            const uint32_t r = rva(pcs[i]);
            if (r && seen.insert(r).second) ++incl[r];
        }
        if (now_us() < next_dump) continue;
        next_dump += 10000000;
        if (FILE *f = std::fopen(path.c_str(), "w")) {
            std::fprintf(f, "# samples %llu\n", (unsigned long long)total);
            for (auto &kv : leaf) std::fprintf(f, "L %x %u\n", kv.first, kv.second);
            for (auto &kv : incl) std::fprintf(f, "I %x %u\n", kv.first, kv.second);
            for (auto &kv : sys) std::fprintf(f, "S %x %u\n", kv.first, kv.second);
            std::fclose(f);
        }
    }
}

void watch() {
    const DWORD64 image = (DWORD64)GetModuleHandleW(nullptr);
    std::fprintf(stderr, "[stall] sampler on: threshold %llu ms, image %llx\n",
                 (unsigned long long)(g_threshold_us / 1000), (unsigned long long)image);
    uint64_t stall_start = 0, episodes = 0;
    int samples = 0;
    for (;;) {
        Sleep(20);
        const uint64_t last = g_last_tick_us.load(std::memory_order_relaxed);
        const uint64_t now = now_us();
        if (now - last < g_threshold_us) {
            if (stall_start) {
                std::fprintf(stderr, "[stall] #%llu ended after %llu ms\n", (unsigned long long)episodes,
                             (unsigned long long)((now - stall_start) / 1000));
                stall_start = 0;
            }
            continue;
        }
        if (stall_start != last) { stall_start = last; samples = 0; ++episodes; }
        if (samples >= 12) continue;
        ++samples;
        DWORD64 pcs[32];
        const int n = sample(pcs, 32);
        char line[1024];
        int len = std::snprintf(line, sizeof line, "[stall] #%llu +%llums", (unsigned long long)episodes,
                                (unsigned long long)((now - last) / 1000));
        for (int i = 0; i < n && len < (int)sizeof line - 20; i++)
            len += std::snprintf(line + len, sizeof line - len, " %llx",
                                 (unsigned long long)(pcs[i] - image));
        std::fprintf(stderr, "%s\n", line);
        Sleep(80);
    }
}
}  // namespace

void stall_sampler_tick_slow() {
    static bool started = [] {
        const char *v = std::getenv("EOD_STALL_SAMPLE_MS");
        const char *prof = std::getenv("EOD_EE_PROFILE");
        g_threshold_us = v ? std::strtoull(v, nullptr, 10) * 1000 : 0;
        if (!g_threshold_us && !(prof && *prof)) return false;
        DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &g_ee,
                        THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
        g_last_tick_us = now_us();
        if (g_threshold_us) std::thread(watch).detach();
        if (prof && *prof) {
            g_profile_path = prof;
            std::thread(profile, g_ee, g_profile_path).detach();
        }
        return true;
    }();
    if (started) g_last_tick_us.store(now_us(), std::memory_order_relaxed);
    else g_stall_sampler_off = true;
}

void stall_sampler_profile_this_thread(const char *env) {
    const char *path = std::getenv(env);
    if (!path || !*path) return;
    HANDLE h = nullptr;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &h,
                    THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION, FALSE, 0);
    if (h) std::thread(profile, h, std::string(path)).detach();
}
#else
void stall_sampler_tick_slow() { g_stall_sampler_off = true; }
void stall_sampler_profile_this_thread(const char *) {}
#endif

bool g_stall_sampler_off = false;
