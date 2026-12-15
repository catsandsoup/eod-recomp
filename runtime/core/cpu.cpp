// cpu.cpp - glue between recompiled code and the runtime: indirect calls,
// coprocessor 0, FPU control registers and fault reporting.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "cpu.h"
#include "ee.h"
#include "log.h"
#include "memory.h"
#include "../kernel/kernel.h"
#include "../hw/hw.h"
#include "../platform/platform.h"

EEState g_ee;
#ifdef EE_TRACE_CALLS
uint32_t g_ee_trace[256];
uint32_t g_ee_trace_pos;
volatile uint32_t *g_ee_watch_ptr;
uint32_t g_ee_watch_val;
// The watched word changed since the last function entry: the code that wrote it ran in the calls
// just before this one (oldest first; the last entry is the function being entered now).
void ee_func_watch_hit(void) {
    static int hits;
    const uint32_t now = *g_ee_watch_ptr;
    if (hits++ < 40) {
        fprintf(stderr, "[FUNCWATCH] %08x -> %08x at call#%u ra=%08x sp=%08x\n  recent:", g_ee_watch_val, now, g_ee_trace_pos,
                g_ee.r[31].uw[0], g_ee.r[29].uw[0]);
        for (int i = 24; i >= 1; i--) fprintf(stderr, " %08x", g_ee_trace[(g_ee_trace_pos - i) & 255]);
        fprintf(stderr, "\n  regs:");
        static const int regs[] = {2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23};
        for (int r : regs) fprintf(stderr, " r%d=%08x", r, g_ee.r[r].uw[0]);
        fprintf(stderr, "\n");
        for (int r : {4, 19}) {
            const uint32_t p = g_ee.r[r].uw[0];
            if (p < EE_RAM_SIZE - 0x40) {
                fprintf(stderr, "  [r%d]:", r);
                for (int i = 0; i < 24; i++) { uint32_t v; memcpy(&v, g_ram + p + 4 * i, 4); fprintf(stderr, " %08x", v); }
                fprintf(stderr, "\n");
            }
        }
        {
            uint32_t buf = 0;
            if (g_ee.r[4].uw[0] < EE_RAM_SIZE - 8) memcpy(&buf, g_ram + g_ee.r[4].uw[0] + 4, 4);
            if (buf && buf < EE_RAM_SIZE - 0x80) {
                fprintf(stderr, "  [stream buf %08x]:", buf);
                for (int i = 0; i < 32; i++) { uint32_t v; memcpy(&v, g_ram + buf + 4 * i, 4); fprintf(stderr, " %08x", v); }
                fprintf(stderr, "\n  [buf+0x600]:");
                for (int i = 0; i < 24; i++) { uint32_t v; memcpy(&v, g_ram + buf + 0x600 + 4 * i, 4); fprintf(stderr, " %08x", v); }
                fprintf(stderr, "\n  [stream struct 0x2c]:");
                for (int i = 0; i < 11; i++) { uint32_t v; memcpy(&v, g_ram + g_ee.r[4].uw[0] + 4 * i, 4); fprintf(stderr, " %08x", v); }
                fprintf(stderr, "\n");
            }
        }
        fflush(stderr);
    }
    g_ee_watch_val = now;
}
#endif

// ------------------------------------------------------------ lookup
namespace {
struct CacheEnt {
    uint32_t addr;
    EEFunc fn;
};
constexpr unsigned kCacheSize = 8192;
CacheEnt g_cache[kCacheSize];

EEFunc g_override_fn[64];
uint32_t g_override_addr[64];
int g_override_count;
}  // namespace

void cpu_register_override(uint32_t addr, EEFunc fn) {
    if (g_override_count == 64) fatal("too many overrides");
    g_override_addr[g_override_count] = addr;
    g_override_fn[g_override_count++] = fn;
}

extern "C" EEFunc ee_lookup_func(uint32_t addr) {
    CacheEnt &c = g_cache[(addr >> 2) & (kCacheSize - 1)];
    if (c.addr == addr && c.fn) return c.fn;
    for (int i = 0; i < g_override_count; i++)
        if (g_override_addr[i] == addr) return c.addr = addr, c.fn = g_override_fn[i];
    unsigned lo = 0, hi = ee_func_table_size;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (ee_func_table[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo < ee_func_table_size && ee_func_table[lo].addr == addr) {
        c.addr = addr;
        c.fn = ee_func_table[lo].fn;
        return c.fn;
    }
    return nullptr;
}

static void dump_and_die(const char *what, uint32_t addr) {
    cpu_dump_state();
    uint32_t sp = (uint32_t)g_ee.r[29].sd[0];
    LOG(LOG_CORE, "Stack dump at sp=%08x:", sp);
    for (int i = 0; i < 64; i++) {
        uint32_t a = sp + i * 4;
        if (a < EE_RAM_SIZE) {
            LOG(LOG_CORE, "  [sp+%03x] %08x = %08x", i * 4, a, ee_r32(a));
        }
    }
    uint32_t a0 = (uint32_t)g_ee.r[4].sd[0];
    LOG(LOG_CORE, "Object at a0=%08x:", a0);
    for (int i = 0; i < 48; i++) {
        uint32_t a = a0 + i * 4;
        if (a < EE_RAM_SIZE) {
            LOG(LOG_CORE, "  [+0x%02x] %08x", i * 4, ee_r32(a));
        }
    }
    { /* TEMPDBG */ uint32_t car = ee_r32(sp + 80), q = ee_r32(car + 60);
      LOG(LOG_CORE, "TEMPDBG car=%08x car+60=%08x node=%d nodes=%08x cnt=%d", car, q, (int)(int16_t)ee_r32(q + 48), ee_r32(0x3D2098), ee_r32(0x3DC18C));
      for (int i = 0; i < 32; i++) LOG(LOG_CORE, "TEMPDBG q+%02x %08x", i*4, ee_r32(q + i*4));
      for (int i = 0; i < 16; i++) LOG(LOG_CORE, "TEMPDBG nodes+%02x %08x", i*4, ee_r32(ee_r32(0x3D2098) + i*4));
      for (int i = 0; i < 66; i++) LOG(LOG_CORE, "TEMPDBG tab[%d] %08x", i, ee_r32(0x4AF058 + i*4)); }
    fatal("%s to %08x: no recompiled function at that address", what, addr);
}

extern "C" void ee_call(uint32_t addr) {
    if (!addr) return;
    if (EEFunc f = ee_lookup_func(addr)) {
        f();
        return;
    }
    if (kernel_call_trampoline(addr)) return;
    dump_and_die("indirect call", addr);
}

extern "C" void ee_jump(uint32_t addr) {
    if (!addr) return;
    // Tail jump to a computed address: treat as a call whose return is ours.
    if (EEFunc f = ee_lookup_func(addr)) {
        f();
        return;
    }
    if (kernel_call_trampoline(addr)) return;
    dump_and_die("indirect jump", addr);
}

extern "C" void ee_call_unknown(uint32_t addr) { ee_call(addr); }
extern "C" void ee_jump_unknown(uint32_t addr) { ee_jump(addr); }

extern "C" void ee_bad_instruction(uint32_t pc, uint32_t instr) {
    cpu_dump_state();
    fatal("invalid/unsupported instruction %08x at %08x", instr, pc);
}

extern "C" void ee_break(uint32_t pc, uint32_t instr) {
    cpu_dump_state();
    fatal("BREAK %d executed at %08x (game assertion?)", (instr >> 6) & 0xFFFFF, pc);
}

void cpu_dump_state() {
    static const char *names[32] = {"zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2",
                                    "t3",   "t4", "t5", "t6", "t7", "s0", "s1", "s2", "s3", "s4", "s5",
                                    "s6",   "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"};
    char line[256];
    for (int i = 0; i < 32; i += 4) {
        int n = 0;
        for (int j = i; j < i + 4; j++)
            n += snprintf(line + n, sizeof line - n, "%4s=%016llx ", names[j], (unsigned long long)g_ee.r[j].ud[0]);
        log_write(LOG_CORE, "%s", line);
    }
    kernel_dump_threads();
#ifdef EE_TRACE_CALLS
    char buf[1024];
    int n = 0;
    for (int i = 32; i >= 1; i--) {
        n += snprintf(buf + n, sizeof buf - n, "%08x ", g_ee_trace[(g_ee_trace_pos - i) & 255]);
        if (i % 8 == 1) {
            log_write(LOG_CORE, "recent calls: %s", buf);
            n = 0;
        }
    }
#endif
}

// ------------------------------------------------------------- COP0
static uint32_t g_cop0[32];

void cpu_init() {
    g_cop0[12] = 0x70030C13;  // Status: COP0/1 usable, EIE, user mode (EXL set until ei)
    g_cop0[12] = 0x70030C11;
    g_cop0[15] = 0x2E20;      // PRId: R5900 rev 2.0
    g_cop0[16] = 0x440;       // Config
#ifdef EE_TRACE_CALLS
    if (const char *w = getenv("EOD_FUNC_WATCH")) {
        const uint32_t a = (uint32_t)strtoul(w, nullptr, 16) & ~3u;
        g_ee_watch_ptr = (volatile uint32_t *)(g_ram + a);
        g_ee_watch_val = *g_ee_watch_ptr;
    }
#endif
}

#include "diff_harness.h"

uint32_t cpu_cycles() {
    // 294.912 MHz derived from host time (frozen during EOD_DIFF comparisons)
    const uint64_t ft = diff_frozen_time_us();
    return (uint32_t)((ft ? ft : platform_time_us()) * 294912ull / 1000ull);
}

extern "C" uint32_t ee_mfc0(int reg) {
    switch (reg) {
    case 9:
        return cpu_cycles();
    case 12: {
        uint32_t s = g_cop0[12] & ~0x10001u;
        if (kernel_interrupts_enabled()) s |= 0x10001;
        return s;
    }
    default:
        return g_cop0[reg];
    }
}

extern "C" void ee_mtc0(int reg, uint32_t v) {
    LOG(LOG_HW, "mtc0 $%d = %08x", reg, v);
    if (reg == 12) {
        kernel_set_interrupts_enabled((v & 0x10001) == 0x10001 && !(v & 6));
    }
    g_cop0[reg] = v;
}

extern "C" void ee_ei(void) { kernel_set_interrupts_enabled(true); }
extern "C" void ee_di(void) { kernel_set_interrupts_enabled(false); }
extern "C" void ee_eret(void) { kernel_set_interrupts_enabled(true); }

static uint32_t g_pccr, g_pcr0, g_pcr1;
extern "C" uint32_t ee_mfpc(int sel) {
    // sel: 0 = PCCR, 1 = PCR0, 3 = PCR1
    if (sel == 0) return g_pccr;
    uint32_t c = cpu_cycles();
    return sel == 1 ? c - g_pcr0 : c - g_pcr1;
}
extern "C" void ee_mtpc(int sel, uint32_t v) {
    if (sel == 0) g_pccr = v;
    else if (sel == 1) g_pcr0 = cpu_cycles() - v;
    else g_pcr1 = cpu_cycles() - v;
}

extern "C" int ee_cpcond0(void) { return hw_cpcond0(); }
extern "C" void ee_cache(int, uint32_t) {}

// -------------------------------------------------------------- FPU
extern "C" uint32_t ee_cfc1(int reg) {
    if (reg == 0) return 0x2E30;  // FCR0: implementation/revision
    if (reg == 31) return (g_ee.fcr31 & ~0x00800000u) | (g_ee.fcc ? 0x00800000u : 0);
    return 0;
}

extern "C" void ee_ctc1(int reg, uint32_t v) {
    if (reg == 31) {
        g_ee.fcr31 = v;
        g_ee.fcc = (v >> 23) & 1;
    }
}
