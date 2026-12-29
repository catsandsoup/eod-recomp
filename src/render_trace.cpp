// render_trace.cpp - EOD_RENDER_TRACE (diagnostic): runtime evidence for the EE 3D submission path in
// docs/EE_RENDER_SUBMISSION.md. Queue wrappers call the readable implementations in
// src/render_queue.cpp. The display-chain wrappers also attach native operations to EE packets.
//
//   EOD_RENDER_TRACE=<vblank>[,<vblank>...]  log every submission/flush event in those vblanks, in order
//   EOD_RENDER_TRACE_EVERY=<n>               per-vblank counters every n vblanks (default 0: off)
//
// Checks it reports: whether batch emission (0x35CB88) ever happens outside a flush (0x34AF98), whether
// queued records equal flushed records, and which callers queue through 0x34BDA8 / 0x34BF90.
#include "live_track_hooks.h"
#include "gs/material_state.h"
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "kernel/kernel.h"
#include "render/native_renderer.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

extern uint32_t g_vu1_program_starts[0x800];  // runtime/vu/vif.cpp
extern uint32_t g_vu1_nops_retired;
extern uint32_t g_vu1_world_leaf_retires;
extern void (*g_vu1_start_hook)(uint32_t addr);  // runtime/vu/vif.cpp
extern uint32_t g_vif1_dma_tag;                  // runtime/hw/hw.cpp: DMA tag VIF1 is reading

extern "C" {
void f_0035BBD0_orig(void);
void f_0034C9C0_orig(void);  // FrameBegin
void f_0034C930_orig(void);  // flush layers 0..8
void f_0034C860_orig(void);  // flush layer 9 and reset the pool
void f_0034AF98_orig(void);  // Flush(layer, set)
void f_0034BDA8_orig(void);  // queue (model, m, material, flags)
void f_0034BF90_orig(void);  // queue without material (model, m, layer)
void eod_r4_0034C208(void);  // projected shadow (src/native_shadows_flares.cpp)
void eod_r4_0034C4B0(void);  // projected shadow (layer mask, src/native_shadows_flares.cpp)
void f_0035CB88_orig(void);  // emit one batch
void f_0035B3D0_orig(void);  // camera packet (VU1 q1..16)
void eod_env_0035B3D0(void);  // readable camera packet (src/decomp_graphics_env.cpp; EOD_DIFF)
void f_0035CD28_orig(void);  // matrix packet (TOPS+0..6)
void eod_r4_0035D298(void);  // shadow batch emit (src/native_shadows_flares.cpp)
void f_0034B140_orig(void);  // append a model's batches to the queue (from 0x34BDA8 and 0x34CC98)
void f_00366C88_orig(void);  // PacketReserveTop(qwc), packet manager *(0x3E5978)
void f_00366D30_orig(void);  // PacketReserve(qwc), packet manager *(0x3E5978); 0x366CD0 commits
void f_00366D78_orig(void);  // PacketReserve(qwc), packet manager *(0x3E597C)
void f_00366DD8_orig(void);  // PacketReserve(qwc), packet manager *(0x3E597C)
// Readable replacements (src/render_queue.cpp), checked against the originals with EOD_DIFF.
void eod_rq_0034C9C0(void);
void eod_rq_0034C930(void);
void eod_rq_0034C860(void);
void eod_rq_0034AF98(void);
void eod_rq_0034BDA8(void);
void eod_rq_0034BF90(void);
void eod_rq_0034B140(void);
}

namespace {

constexpr uint32_t kPoolCount = 0x4C96C8;

std::set<uint64_t> g_frames;
uint64_t g_every = 0;
bool g_on = false;

struct Counts {
    uint64_t vb = ~0ull;
    unsigned begin = 0, flush = 0, q1 = 0, q1_kept = 0, q2 = 0, q2_kept = 0, shadow = 0, batch = 0,
             batch_outside = 0, cam = 0, mat = 0, shadow_batch = 0, app = 0, app_records = 0, app_world = 0,
             app_world_records = 0;
} g_c;
int g_in_flush = 0;

// ---- VU1 program-start attribution (milestone M1, docs/NATIVE_RENDERER_SUCCESS.md) ----------------
// Every packet the EE reserves (0x366C88, 0x366D30, 0x366D78, 0x366DD8) is tagged with the reserving
// call's return address and the emitter it ran under (batch, shadow, camera, matrix). When VIF1
// starts a VU1 program, the DMA tag it was reading (runtime/hw/hw.cpp) is looked up: the start is
// attributed when that tag lies in a tagged packet. Model data a tag REFs is attributed through the
// tag, so the same data drawn as a model and as a shadow is told apart.
const char *g_ctx = "-";
struct Ctx {
    const char *prev;
    explicit Ctx(const char *c) : prev(g_ctx) { g_ctx = c; }
    ~Ctx() { g_ctx = prev; }
};
struct Sender {
    uint32_t ra;
    const char *ctx;
    bool operator<(const Sender &o) const { return ra != o.ra ? ra < o.ra : std::strcmp(ctx, o.ctx) < 0; }
};
std::map<Sender, uint32_t> g_sender_ids;
std::vector<Sender> g_senders;
std::map<uint32_t, std::pair<uint32_t, uint32_t>> g_ranges;  // start -> (end, sender id); latest writer wins

void tag_range(uint32_t start, uint32_t bytes, uint32_t reserve_ra) {
    if (!bytes) bytes = 16;
    const uint32_t end = start + bytes;
    const Sender key{reserve_ra, g_ctx};
    auto [sit, added] = g_sender_ids.try_emplace(key, (uint32_t)g_senders.size());
    if (added) g_senders.push_back(key);
    const uint32_t id = sit->second;
    auto it = g_ranges.lower_bound(start);
    if (it != g_ranges.begin()) {
        auto prev = std::prev(it);
        if (prev->second.first > start) {
            const auto old = prev->second;
            prev->second.first = start;
            if (old.first > end) g_ranges[end] = old;
        }
    }
    it = g_ranges.lower_bound(start);
    while (it != g_ranges.end() && it->first < end) {
        if (it->second.first > end) {
            const auto old = it->second;
            g_ranges.erase(it);
            g_ranges[end] = old;
            break;
        }
        it = g_ranges.erase(it);
    }
    g_ranges[start] = {end, id};
}

std::map<std::pair<uint32_t, uint32_t>, unsigned> g_vu1_by_sender;  // (sender id, program) -> starts
std::map<std::pair<uint32_t, uint32_t>, unsigned> g_vu1_unknown;    // (tag address, program) -> starts
unsigned g_vu1_total = 0, g_vu1_attributed = 0;

void on_vu1_start(uint32_t program) {
    g_vu1_total++;
    const uint32_t tag = g_vif1_dma_tag;
    auto it = g_ranges.upper_bound(tag);
    if (it != g_ranges.begin()) {
        --it;
        if (tag < it->second.first) {
            g_vu1_attributed++;
            g_vu1_by_sender[{it->second.second, program}]++;
            return;
        }
    }
    g_vu1_unknown[{tag, program}]++;
}
std::map<uint32_t, unsigned> g_q1_callers, g_q2_callers;

const bool g_init = [] {
    if (const char *e = std::getenv("EOD_RENDER_TRACE")) {
        for (const char *p = e; *p;) {
            char *end;
            const unsigned long long v = std::strtoull(p, &end, 10);
            if (end == p) break;
            g_frames.insert(v);
            p = *end == ',' ? end + 1 : end;
        }
    }
    if (const char *e = std::getenv("EOD_RENDER_TRACE_EVERY")) g_every = std::strtoull(e, nullptr, 10);
    g_on = !g_frames.empty() || g_every;
#ifndef EOD_R7_RELEASE
    if (g_on) g_vu1_start_hook = on_vu1_start;
#endif
    return true;
}();

uint32_t arg(int i) { return g_ee.r[4 + i].uw[0]; }
uint32_t ra() { return g_ee.r[31].uw[0]; }
uint32_t pool() { return MEM_LW(kPoolCount); }
float MEM_LF(uint32_t a) {
    const uint32_t w = MEM_LW(a);
    float f;
    std::memcpy(&f, &w, 4);
    return f;
}

void report(const Counts &c) {
    std::fprintf(stderr,
                 "[rtrace] vb %llu begin %u flush %u queue34BDA8 %u (kept %u) queue34BF90 %u (kept %u) shadow %u "
                 "shadow_batches %u batches %u (outside flush %u) camera_pkts %u matrix_pkts %u append %u (records %u) "
                 "append_from_34CC98 %u (records %u)\n",
                 (unsigned long long)c.vb, c.begin, c.flush, c.q1, c.q1_kept, c.q2, c.q2_kept, c.shadow,
                 c.shadow_batch, c.batch, c.batch_outside, c.cam, c.mat, c.app, c.app_records, c.app_world,
                 c.app_world_records);
    std::string s;
    for (auto &kv : g_q1_callers) { char t[32]; std::snprintf(t, sizeof t, " %08x:%u", kv.first, kv.second); s += t; }
    std::fprintf(stderr, "[rtrace] vb %llu 34BDA8 callers(ra):%s\n", (unsigned long long)c.vb, s.c_str());
    s.clear();
    for (auto &kv : g_q2_callers) { char t[32]; std::snprintf(t, sizeof t, " %08x:%u", kv.first, kv.second); s += t; }
    std::fprintf(stderr, "[rtrace] vb %llu 34BF90 callers(ra):%s\n", (unsigned long long)c.vb, s.c_str());
    // VU1 program starts since the previous trace frame, by program address (runtime/vu/vif.cpp)
    s.clear();
    for (uint32_t i = 0; i < 0x800; i++)
        if (g_vu1_program_starts[i]) {
            char t[32];
            std::snprintf(t, sizeof t, " %04x:%u", i * 8, g_vu1_program_starts[i]);
            s += t;
        }
    std::fprintf(stderr, "[rtrace] vb %llu vu1 programs:%s\n", (unsigned long long)c.vb, s.c_str());
    if (g_vu1_nops_retired)
        std::fprintf(stderr, "[rtrace] vb %llu VU1 no-ops retired %u\n", (unsigned long long)c.vb, g_vu1_nops_retired);
    if (g_vu1_world_leaf_retires)
        std::fprintf(stderr, "[rtrace] vb %llu world leaves retired %u\n", (unsigned long long)c.vb, g_vu1_world_leaf_retires);
    // split-screen state (1P/2P comparison): track-pass gate, view count, 0x212DD0 source, 0x495D68
    std::fprintf(stderr, "[rtrace] vb %llu views: gate3D1B0C %u viewcount3D1A74 %u v495D64 %08x v495D68 %u v495D58 %08x\n",
                 (unsigned long long)c.vb, MEM_LW(0x3D1B0C), MEM_LW(0x3D1A74), MEM_LW(0x495D64), MEM_LW(0x495D68),
                 MEM_LW(0x495D58));
    std::fprintf(stderr, "[rtrace] vb %llu vu1 starts %u attributed %u unattributed %u\n", (unsigned long long)c.vb,
                 g_vu1_total, g_vu1_attributed, g_vu1_total - g_vu1_attributed);
    std::map<uint32_t, std::string> per;
    for (const auto &[k, n] : g_vu1_by_sender) {
        char t[32];
        std::snprintf(t, sizeof t, " %04x:%u", k.second, n);
        per[k.first] += t;
    }
    for (const auto &[id, list] : per)
        std::fprintf(stderr, "[rtrace] vb %llu vu1 sender %s reserve_ra %08x:%s\n", (unsigned long long)c.vb,
                     g_senders[id].ctx, g_senders[id].ra, list.c_str());
    unsigned shown = 0;
    for (const auto &[k, n] : g_vu1_unknown)
        if (shown++ < 24)
            std::fprintf(stderr, "[rtrace] vb %llu vu1 unattributed tag %08x program %04x: %u\n",
                         (unsigned long long)c.vb, k.first, k.second, n);
}

// A trace frame runs from the first FrameBegin of a vblank to the next one in a later vblank (the game
// renders every other vblank in races; split screen opens one frame per viewport in the same vblank).
bool g_log = false;
uint64_t g_last_bucket = ~0ull;

void roll() {
    const uint64_t vb = kernel_vblank_count();
    if (vb == g_c.vb) return;
    if (g_c.vb != ~0ull) {
        if (g_log || (g_every && g_c.vb / g_every != g_last_bucket)) {
            report(g_c);
            if (g_every) g_last_bucket = g_c.vb / g_every;
        }
    }
    g_c = Counts{};
    g_c.vb = vb;
    std::memset(g_vu1_program_starts, 0, sizeof g_vu1_program_starts);
    g_vu1_nops_retired = 0;
    g_vu1_world_leaf_retires = 0;
    g_vu1_by_sender.clear();
    g_vu1_unknown.clear();
    g_vu1_total = g_vu1_attributed = 0;
    g_q1_callers.clear();
    g_q2_callers.clear();
    g_log = false;
    if (!g_frames.empty() && *g_frames.begin() <= vb) {
        g_log = true;
        while (!g_frames.empty() && *g_frames.begin() <= vb) g_frames.erase(g_frames.begin());
    }
}

bool tick() { return g_log; }

#define EV(...) do { if (log) std::fprintf(stderr, "[rtrace] vb %llu " __VA_ARGS__); } while (0)
#define VB (unsigned long long)g_c.vb

}  // namespace

extern "C" void f_0034C9C0(void) {
    if (!g_on) return eod_rq_0034C9C0();
    roll();
    const bool log = tick();
    g_c.begin++;
    EV("FrameBegin ra %08x pool %u\n", VB, ra(), pool());
    eod_rq_0034C9C0();
}

extern "C" void f_0034C930(void) {
    if (!g_on) return eod_rq_0034C930();
    const bool log = tick();
    EV("FlushLayers0-8 ra %08x pool %u\n", VB, ra(), pool());
    eod_rq_0034C930();
}

extern "C" void f_0034C860(void) {
    if (!g_on) return eod_rq_0034C860();
    const bool log = tick();
    EV("FlushLayer9+Reset ra %08x pool %u\n", VB, ra(), pool());
    eod_rq_0034C860();
}

extern "C" void f_0034AF98(void) {
    if (!g_on) return eod_rq_0034AF98();
    const bool log = tick();
    const uint32_t layer = arg(0), set = arg(1), r = ra();
    const unsigned before = g_c.batch;
    g_c.flush++;
    g_in_flush++;
    eod_rq_0034AF98();
    g_in_flush--;
    if (g_c.batch != before) EV("Flush layer %d set %u ra %08x batches %u\n", VB, (int)layer, set, r, g_c.batch - before);
}

extern "C" void f_0034BDA8(void) {
    if (eod::live_edit::hook_submit(false)) return;
    if (!g_on) return eod_rq_0034BDA8();
    const bool log = tick();
    const uint32_t r = ra(), model = arg(0), mat = arg(2), flags = arg(3), p0 = pool();
    eod_rq_0034BDA8();
    g_c.q1++;
    g_q1_callers[r]++;
    if (pool() != p0) g_c.q1_kept++;
    EV("Queue34BDA8 ra %08x model %u material %d flags %08x records +%u\n", VB, r, model, (int)mat, flags, pool() - p0);
}

extern "C" void f_0034BF90(void) {
    if (!g_on) return eod_rq_0034BF90();
    const bool log = tick();
    const uint32_t r = ra(), model = arg(0), layer = arg(2), p0 = pool();
    eod_rq_0034BF90();
    g_c.q2++;
    g_q2_callers[r]++;
    if (pool() != p0) g_c.q2_kept++;
    EV("Queue34BF90 ra %08x model %u layer %d records +%d\n", VB, r, model, (int)layer, (int)(pool() - p0));
}

extern "C" void f_0034C208(void) {
    if (!g_on) return eod_r4_0034C208();
    const bool log = tick();
    g_c.shadow++;
    EV("Shadow34C208 ra %08x model %u\n", VB, ra(), arg(1));
    eod_r4_0034C208();
}

extern "C" void f_0034C4B0(void) {
    if (!g_on) return eod_r4_0034C4B0();
    const bool log = tick();
    g_c.shadow++;
    EV("Shadow34C4B0 ra %08x model %u mask %08x\n", VB, ra(), arg(1), arg(3));
    eod_r4_0034C4B0();
}

extern "C" void f_0035CB88(void) {
    if (!g_on) return f_0035CB88_orig();
    tick();
    g_c.batch++;
    const Ctx ctx("batch");
    if (!g_in_flush) {
        g_c.batch_outside++;
        std::fprintf(stderr, "[rtrace] vb %llu batch emitted outside a flush: ra %08x batch %08x\n", VB, ra(), arg(0));
    }
    f_0035CB88_orig();
}

extern "C" void f_0035B3D0(void) {
    if (!g_on) return eod_env_0035B3D0();
    const bool log = tick();
    g_c.cam++;
    const Ctx ctx("camera");
    EV("CameraPacket ra %08x near %g far %g viewport %g,%g %gx%g\n", VB, ra(), (double)MEM_LF(0x4D7C10),
       (double)MEM_LF(0x4D7C14), (double)MEM_LF(0x4D7C20), (double)MEM_LF(0x4D7C24), (double)MEM_LF(0x4D7C28),
       (double)MEM_LF(0x4D7C2C));
    eod_env_0035B3D0();
}

extern "C" void f_0035CD28(void) {
    if (!g_on) return f_0035CD28_orig();
    tick();
    g_c.mat++;
    const Ctx ctx("matrix");
    f_0035CD28_orig();
}

extern "C" void f_0035D298(void) {
    if (!g_on) return eod_r4_0035D298();
    tick();
    g_c.shadow_batch++;
    const Ctx ctx("shadow");
    eod_r4_0035D298();
}

extern "C" void f_0034B140(void) {
    if (!g_on) return eod_rq_0034B140();
    const bool log = tick();
    const uint32_t r = ra(), model = arg(1), p0 = pool();
    eod_rq_0034B140();
    const uint32_t n = pool() - p0;  // 0 also when it flushed at once (no frame open)
    g_c.app++;
    g_c.app_records += n;
    if (r == 0x0034CCFC) {  // return address of the call in 0x34CC98
        g_c.app_world++;
        g_c.app_world_records += n;
        EV("Append34CC98 model %u records +%u\n", VB, model, n);
    }
}

static bool scene_clear_inputs(uint32_t qwc, uint32_t caller, native::SceneClear &clear) {
    // 0x360EF0 is the unaligned-width branch of the same rectangle producer.
    // Capture its saved arguments before the seven-qword DMA reservation.
    if (caller == 0x360F48 && qwc == 7 && native::scene_clear_enabled() && !diff_in_original_side()) {
        const auto byte = [](int i) { return g_ee.r[i].uw[0] & 255; };
        const uint32_t zbuf = (MEM_LW(0x4D8BD0) & 511) | ((MEM_LW(0x4D8BD4) & 15) << 24);
        clear = {g_ee.r[16].sw[0], g_ee.r[17].sw[0], g_ee.r[19].sw[0], g_ee.r[30].sw[0],
                 byte(18) | (byte(20) << 8) | (byte(21) << 16) | (byte(22) << 24), zbuf,
                 g_ee.r[23].sw[0] ? native::SceneClearTarget::RectColorDepth : native::SceneClearTarget::RectDepth};
        return true;
    }
    if (caller != 0x361154) return false;
    // The aligned branch in 0x361098 has spilled the original rectangle/color
    // into these registers before its sole reserve call at 0x361154.
    const uint32_t strips = g_ee.r[17].uw[0];
    if (!native::scene_clear_enabled() || diff_in_original_side() || strips < 1 || strips > 20 || qwc != 6 + 2 * strips)
        return false;
    const bool depth_only = g_ee.r[21].ud[0] == 0;
    if (depth_only) {
        static const bool dc_trace = std::getenv("EOD_DEPTH_CLEAR_TRACE") != nullptr;
        if (dc_trace) {
            static unsigned logged = 0;
            if (logged < 32) {
                ++logged;
                const uint32_t sp = g_ee.r[29].uw[0];
                std::fprintf(stderr,
                    "[depth-clear] caller=%08x qwc=%u sp=%08x sp+176=%08x sp+208=%08x sp+256=%08x "
                    "x=%d y0=%d y1=%d zbuf=%08x native_only=%d\n",
                    caller, qwc, sp, MEM_LW(sp + 176), MEM_LW(sp + 208), MEM_LW(sp + 256),
                    g_ee.r[18].sw[0], g_ee.r[19].sw[0], g_ee.r[20].sw[0],
                    (MEM_LW(0x4D8BD0) & 0x1ff) | ((MEM_LW(0x4D8BD4) & 0xf) << 24),
                    native::native_only() ? 1 : 0);
            }
        }
        // v1.1.3 (BUG-008): Accept aligned 20-strip depth_only clears from
        // 0x35BBAC -> 0x35B9F8 -> 0x365228 (used by both the front-end and the
        // in-race cockpit pass) so Native Plume Classic executes clearDepth cleanly
        // under EOD_NATIVE_ONLY=1 instead of dropping them and rendering black windows.
        const uint32_t sp = g_ee.r[29].uw[0];
        if (MEM_LW(sp + 176) != 0x365228 || MEM_LW(sp + 208) != 0x35B9F8 ||
            MEM_LW(sp + 256) != 0x35BBAC)
            return false;
    }
    const int32_t x = g_ee.r[18].sw[0], y0 = g_ee.r[19].sw[0], y1 = g_ee.r[20].sw[0];
    const bool bootstrap = !depth_only && native::bootstrap_raster_enabled() &&
        x == 1727 && y0 == 1823 && y1 == 2242 &&
        MEM_LW(g_ee.r[29].uw[0] + 176) == 0x365228 &&
        MEM_LW(g_ee.r[29].uw[0] + 208) == 0x35B9F8 &&
        MEM_LW(g_ee.r[29].uw[0] + 256) == 0x35E264;
    // Split screen: the cockpit's depth clear covers its own player's view only.
    const bool view = depth_only && (strips != 20 || y1 - y0 != 448);
    const int32_t width = int32_t(strips) * 32;
    if (x < 0 || x > 4095 - width || y0 < 0 || y1 <= y0 || y1 > 4095 ||
        (!view && !bootstrap && (strips != 20 || y1 - y0 != 448)))
        return false;
    const uint32_t rgba = (g_ee.r[22].uw[0] & 0xff) | ((g_ee.r[23].uw[0] & 0xff) << 8) |
                          ((g_ee.r[30].uw[0] & 0xff) << 16) | ((g_ee.r[11].uw[0] & 0xff) << 24);
    const uint32_t zbuf = (MEM_LW(0x4D8BD0) & 0x1ff) | ((MEM_LW(0x4D8BD4) & 0xf) << 24);
    clear = {x, y0, x + width, y1, rgba, zbuf,
             bootstrap ? native::SceneClearTarget::Bootstrap : view ? native::SceneClearTarget::ViewDepth :
             depth_only ? native::SceneClearTarget::Depth : native::SceneClearTarget::ColorAndDepth};
    return true;
}

// Packet reserves: tag the returned space with the reserving call (VU1 start attribution), and tell
// the native renderer (render/native_renderer.h), which tags the batch packets of queue records.
#define RESERVE_WRAPPER(addr)                                                     \
    extern "C" void f_##addr(void) {                                             \
        const bool nat = native::enabled();                                       \
        if (!g_on && !nat) return f_##addr##_orig();                              \
        const uint32_t qwc = arg(0), r = ra();                                    \
        native::SceneClear clear{};                                               \
        const bool scene_clear = nat && scene_clear_inputs(qwc, r, clear); \
        f_##addr##_orig();                                                        \
        if (nat && r == 0x363720 && qwc == 4 && gs::material_state_enabled() && !diff_in_original_side()) \
            gs::record_shadow_blend(g_ee.r[2].uw[0], g_ee.r[16].ud[0] != 0);       \
        if (g_on && g_ee.r[2].uw[0]) tag_range(g_ee.r[2].uw[0], qwc * 16, r);     \
        if (nat) native::ee_packet_reserved(g_ee.r[2].uw[0], qwc, r,              \
                                            scene_clear ? &clear : nullptr);      \
    }
RESERVE_WRAPPER(00366C88)
RESERVE_WRAPPER(00366D30)
RESERVE_WRAPPER(00366D78)
RESERVE_WRAPPER(00366DD8)

extern "C" void f_0035BBD0() {
    const uint32_t addr = arg(0), caller = ra();
    if (!native::enabled() || !native::display_copy_enabled() || diff_in_original_side() ||
        caller != 0x0035e978 || !addr)
        return f_0035BBD0_orig();
    int32_t fix = static_cast<int32_t>(MEM_LW(0x3E57FC));
    if (static_cast<int32_t>(MEM_LW(0x3E57A4)) > 0 && fix > 16)
        fix = 16;
    const native::DisplayCopy copy{(MEM_LW(0x3E57F8) << 5) & 0x3fe0,
                                  static_cast<uint32_t>(fix) & 0xff, caller};
    f_0035BBD0_orig();  // retain the original packet, EE return value and countdown
    if (g_ee.r[2].uw[0] == native::kDisplayCopyDirectQwc + 1)
        native::ee_tag_display_copy(addr & 0x0fffffffu, copy);  // EE RAM alias to VIF DMA address
}

namespace {
// 0x35BE08 uses the game's quarter-sine table. The phase is an eight-bit
// turn. Multiplication takes the low EE word before the arithmetic shift.
uint32_t boot_sine(uint32_t phase) {
    const uint32_t quarter = phase & 0x3f;
    const uint32_t index = ((phase & 0x40) ? 0x3f - quarter : quarter) >> 1;
    const uint32_t value = MEM_LW(0x429bf0 + index * 4);
    return (phase & 0x80) ? 0u - value : value;
}

uint32_t boot_project(uint32_t wave, uint32_t radius) {
    return static_cast<uint32_t>(static_cast<int32_t>(wave * radius) >> 8);
}

void build_bootstrap_quad() {
    const uint32_t address = arg(0);
    constexpr uint32_t settings = 0x4d7cd0;
    const uint32_t center_x = (MEM_LW(settings) + 0x6bf) << 4;
    const uint32_t center_y = (MEM_LW(settings + 4) + 0x71f) << 4;
    const uint32_t radius_x = MEM_LW(settings + 8) << 4;
    const uint32_t radius_y = MEM_LW(settings + 12) << 4;
    const uint32_t phase = MEM_LW(0x3e579c) << 1;
    const uint32_t sine = boot_sine(phase);
    const uint32_t cosine = boot_sine(phase + 0x40);
    const uint32_t sin_x = boot_project(sine, radius_x), sin_y = boot_project(sine, radius_y);
    const uint32_t cos_x = boot_project(cosine, radius_x), cos_y = boot_project(cosine, radius_y);
    native::BootstrapQuad quad{
        {{center_x - cos_x + sin_y, center_y - sin_x - cos_y},
         {center_x + cos_x + sin_y, center_y + sin_x - cos_y},
         {center_x - cos_x - sin_y, center_y - sin_x + cos_y},
         {center_x + cos_x - sin_y, center_y + sin_x + cos_y}},
        {},
    };
    for (unsigned i = 0; i < 4; ++i) {
        quad.uv[i][0] = MEM_LW(settings + 16 + 8 * (i & 1)) << 4;
        quad.uv[i][1] = MEM_LW(settings + 20 + 8 * (i >> 1)) << 4;
    }

    // Retain the same DMA/VIF packet for compatibility and offline replay.
    constexpr uint64_t header[][2] = {
        {0x1000000e, 0x5000000e13000000ull},
        {0x4000000000000001ull, 0xeeee},
        {0x8000000044ull, 0x42},
        {0x60, 0x14},
        {0x200000066802a300ull, 0x06},
        {0x40808080, 0x01},
        {0x80aa400000008001ull, 0x53535353},
    };
    uint32_t out = address;
    for (const auto &word : header) {
        MEM_SD(out, word[0]);
        MEM_SD(out + 8, word[1]);
        out += 16;
    }
    for (unsigned i = 0; i < 4; ++i) {
        MEM_SW(out, quad.uv[i][0]);
        MEM_SW(out + 4, quad.uv[i][1]);
        MEM_SD(out + 8, 0);
        MEM_SW(out + 16, quad.xy[i][0]);
        MEM_SW(out + 20, quad.xy[i][1]);
        MEM_SD(out + 24, 0);
        out += 32;
    }
    g_ee.r[2].ud[0] = native::kBootstrapQuadDirectQwc + 1;
    if (!diff_in_original_side() && native::bootstrap_quad_enabled() && native::enabled())
        native::ee_tag_bootstrap_quad(quad);
}
}  // namespace

extern "C" void f_0035BE08_orig();
extern "C" void f_0035BE08() {
    if (ra() != 0x35e994 || (arg(0) & 0x0fffffffu) != native::kBootstrapQuadDmaTag)
        return f_0035BE08_orig();
    diff_run(0x0035be08, build_bootstrap_quad, f_0035BE08_orig);
}
