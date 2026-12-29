// Every ported function of src/decomp_race_ai*.cpp against the original, on random worlds. Memory has no contents of its
// own: a word nobody wrote yet is a hash of the round, its address and how many calls were made, shaped like the game's
// data (pointers, small counts, -1, floats). Callees are never run: each call is recorded with the arguments it takes and
// answers with another hash. Both sides must return the same registers, make the same calls in the same order and leave
// the same memory. usage: [rounds per function] [address]
#include "core/diff_harness.h"
#include "decomp_race_ai.h"
#include "ee.h"

#include <algorithm>
#include <chrono>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 1;  // the original reports every turn of a loop
int g_ee_irq_hold = 0;
extern "C" { uint32_t g_setup_live_n = 0; uint32_t g_setup_live[EOD_SETUP_MAX_LIVE]; }  // no race setup is alive here

extern "C" {
#define DECLARE(address, whole, real) void f_##address(void);
#include "decomp_race_ai_callees.inc"
#undef DECLARE
#define DECLARE(address) void f_##address(void); void f_##address##_orig(void);
RACE_AI_PORTS(DECLARE)
#undef DECLARE
}

namespace {
constexpr uint32_t kStack = 0x007F0000u;
struct Port { uint32_t address; void (*entry)(void); void (*original)(void); };
const Port kPorts[] = {
#define ROW(address) {0x##address, f_##address, f_##address##_orig},
    RACE_AI_PORTS(ROW)
#undef ROW
};
// What each callee takes: bit n of `whole` is $a0 + n, of `real` $f12 + n.
struct Callee { uint32_t address, whole, real; };
const Callee kCallees[] = {
#define DECLARE(address, whole, real) {0x##address, whole, real},
#include "decomp_race_ai_callees.inc"
#undef DECLARE
};

uint64_t mix(uint64_t x) {
    x ^= x >> 30; x *= 0xbf58476d1ce4e5b9ull;
    x ^= x >> 27; x *= 0x94d049bb133111ebull;
    return x ^ (x >> 31);
}
uint64_t g_round = 0;
const std::vector<uint32_t> *g_words = nullptr;  // numbers the function compares with

uint32_t shaped(uint64_t h) {
    const uint32_t r = static_cast<uint32_t>(h >> 32), pick = static_cast<uint32_t>(h & 1023);
    if (pick < 380) return 0x00200000u + (r & 0x000FFFF0u);
    if (pick < 640) return r % 6;
    if (pick < 700) return r % 24;
    if (pick < 740) return 0xFFFFFFFFu;
    if (pick < 860 && g_words && !g_words->empty()) return (*g_words)[r % g_words->size()];
    float f = static_cast<float>(static_cast<int32_t>(r % 20001) - 10000) / (pick & 1 ? 10000.0f : pick & 2 ? 500.0f : 20.0f);
    if (pick >= 1016) f = 0.0f;
    uint32_t u;
    std::memcpy(&u, &f, 4);
    return u;
}

// Words written this run.
struct Overlay {
    struct Slot { uint32_t word, value, stamp; };
    std::vector<Slot> slots{std::vector<Slot>(1u << 16)};
    std::vector<uint32_t> written;
    uint32_t stamp = 0;
    void clear() { ++stamp; written.clear(); }
    Slot &at(uint32_t word) {
        for (uint32_t i = static_cast<uint32_t>(mix(word)) & 0xFFFFu;; i = (i + 1) & 0xFFFFu)
            if (slots[i].stamp != stamp || slots[i].word == word) return slots[i];
    }
};
struct Call {
    uint32_t address, value[17], given = ~0u;
};
struct Run {
    Overlay memory;
    std::vector<Call> calls;
    EEState after{};
    bool gave_up = false;
};
Run g_original, g_port, *g_run = nullptr;
uint32_t g_steps = 0;
std::jmp_buf g_out;
bool g_inside = false;

void step() {
    if (++g_steps > 40000 || g_run->memory.written.size() > 30000) std::longjmp(g_out, 1);
}
uint32_t untouched(uint32_t word) {
    const uint64_t h = mix(g_round * 0x9E3779B97F4A7C15ull + word);
    // One word in eight changes whenever something was called, as other code would change it.
    return shaped((h >> 20 & 7) == 0 ? mix(h + g_run->calls.size()) : h);
}
uint32_t load(uint32_t word) {
    step();
    const Overlay::Slot &s = g_run->memory.at(word);
    return s.stamp == g_run->memory.stamp ? s.value : untouched(word);
}
void store(uint32_t word, uint32_t value) {
    step();
    Overlay::Slot &s = g_run->memory.at(word);
    if (s.stamp != g_run->memory.stamp) g_run->memory.written.push_back(word), s.word = word, s.stamp = g_run->memory.stamp;
    s.value = value;
}
void sane(uint32_t a) {
    if (a >= 0xFFFF0000u) std::longjmp(g_out, 1);  // a field of -1
}
template <class T>
T read(uint32_t a) {
    sane(a);
    if (sizeof(T) >= 4 && a % 4 == 0) {
        uint32_t w[2] = {load(a >> 2), 0};
        if (sizeof(T) == 8) w[1] = load((a >> 2) + 1);
        T v;
        std::memcpy(&v, w, sizeof v);
        return v;
    }
    uint8_t b[sizeof(T)];
    for (uint32_t i = 0; i < sizeof(T); ++i) b[i] = static_cast<uint8_t>(load((a + i) >> 2) >> ((a + i) % 4 * 8));
    T v;
    std::memcpy(&v, b, sizeof v);
    return v;
}
template <class T>
void write(uint32_t a, T v) {
    sane(a);
    if (a < 0x100u) std::longjmp(g_out, 1);  // a small number is no place to write to
    if (sizeof(T) >= 4 && a % 4 == 0) {
        uint32_t w[2] = {};
        std::memcpy(w, &v, sizeof v);
        store(a >> 2, w[0]);
        if (sizeof(T) == 8) store((a >> 2) + 1, w[1]);
        return;
    }
    uint8_t b[sizeof(T)];
    std::memcpy(b, &v, sizeof v);
    for (uint32_t i = 0; i < sizeof(T); ++i) {
        const uint32_t word = (a + i) >> 2, shift = (a + i) % 4 * 8;
        store(word, (load(word) & ~(0xFFu << shift)) | static_cast<uint32_t>(b[i]) << shift);
    }
}

void answer(uint32_t address, uint32_t whole, uint32_t real) {
    step();
    Call c{address, {}, ~0u};
    for (int i = 0; i < 8; ++i) {
        if (whole >> i & 1) c.value[i] = g_ee.r[4 + i].uw[0];
        if (real >> i & 1) c.value[8 + i] = g_ee.fpr[12 + i].u;
    }
    c.value[16] = g_ee.r[29].uw[0];
    g_run->calls.push_back(c);
    const uint64_t h = mix(g_round ^ mix(address + g_run->calls.size() * 0x100000001ull));
    for (int i = 0; i < 8; ++i) {  // locals handed out by address come back filled
        const uint32_t p = g_ee.r[4 + i].uw[0];
        if ((whole >> i & 1) && p >= g_ee.r[29].uw[0] && p < kStack + 64u)
            for (uint32_t n = 0; n < 2; ++n) store((p >> 2) + n, shaped(mix(h + p + n)));
    }
    for (int r : {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25}) g_ee.r[r].sd[0] = static_cast<int32_t>(shaped(mix(h + r)));
    for (int f = 0; f < 20; ++f) g_ee.fpr[f].u = shaped(mix(h + 64 + f));
    const float real_answer = static_cast<float>(static_cast<int32_t>(h >> 40) % 4001 - 2000) / (h & 1 ? 2000.0f : 25.0f);
    g_ee.fpr[0].f = real_answer;
    g_ee.facc = 0.5f;
    g_ee.fcc = 1;
    g_ee.r[2].sd[0] = static_cast<int32_t>((h & 6) == 0 ? 0u : (h & 6) == 2 ? 1u : shaped(mix(h + 2)));
}

uint32_t g_given = ~0u;  // which argument registers the port set before a call through a pointer
bool g_first = false;  // the function under test itself, not one it calls
void (*g_replacement)(void) = nullptr;
unsigned g_flags = 0;

void begin(Run &run, uint64_t round) {
    g_run = &run;
    g_steps = 0;
    run.memory.clear();
    run.calls.clear();
    run.gave_up = false;
    std::memset(&g_ee, 0, sizeof g_ee);
    for (int r = 1; r < 32; ++r) g_ee.r[r].sd[0] = static_cast<int32_t>(shaped(mix(round * 77 + r)));
    for (int r = 4; r < 8; ++r) if (mix(round * 3 + r) % 3) g_ee.r[r].sd[0] = 0x00200000 + (mix(round * 5 + r) & 0xFFFF0);
    for (int f = 0; f < 32; ++f) g_ee.fpr[f].f = static_cast<float>(static_cast<int32_t>(mix(round * 131 + f) % 4001) - 2000) / (round & 1 ? 2000.0f : 20.0f);
    g_ee.r[29].sd[0] = kStack;
    g_ee.r[31].sd[0] = 0x00123458;
}

int compare(uint32_t address, bool report) {
    int bad = 0;
    const auto say = [&](const char *what, uint32_t a, uint32_t want, uint32_t got) {
        if (bad++ < 6 && report) std::printf("  %06X round %llu: %s %X: original %08X, port %08X\n", address, static_cast<unsigned long long>(g_round), what, a, want, got);
    };
    const EEState &o = g_original.after, &p = g_port.after;
    for (int r : {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31})
        if (o.r[r].ud[0] != p.r[r].ud[0]) say("register", r, o.r[r].uw[0], p.r[r].uw[0]);
    if ((g_flags & kDiffFloatRet) && o.fpr[0].u != p.fpr[0].u) say("float result", 0, o.fpr[0].u, p.fpr[0].u);
    for (int f = 20; f < 32; ++f) if (o.fpr[f].u != p.fpr[f].u) say("float register", f, o.fpr[f].u, p.fpr[f].u);
    if (g_original.calls.size() != g_port.calls.size()) say("number of calls", 0, g_original.calls.size(), g_port.calls.size());
    for (size_t i = 0; i < std::min(g_original.calls.size(), g_port.calls.size()); ++i) {
        const Call &a = g_original.calls[i], &b = g_port.calls[i];
        if (a.address != b.address) { say("call", static_cast<uint32_t>(i), a.address, b.address); break; }
        for (int n = 0; n < 17; ++n) if ((b.given >> n & 1) && a.value[n] != b.value[n]) say(n < 8 ? "call argument a" : n < 16 ? "call argument f" : "call stack", a.address * 16 + n, a.value[n], b.value[n]);
        if (bad) break;
    }
    for (const Run *run : {&g_original, &g_port})
        for (uint32_t word : run->memory.written) {
            const uint32_t a = word << 2;
            if (a < kStack && a + 0x40000u >= kStack) continue;  // the callee's own stack
            const auto last = [&](Run &r) { g_run = &r; const Overlay::Slot &s = r.memory.at(word); return s.stamp == r.memory.stamp ? s.value : untouched(word); };
            const uint32_t x = last(g_original), y = last(g_port);
            if (x != y) say("memory", a, x, y);
        }
    return bad;
}

// Numbers worth meeting: the constants in the original's own code, read from the game program.
std::vector<uint32_t> numbers_of(uint32_t address) {
    static const std::vector<uint8_t> program = [] {
        std::vector<uint8_t> data;
        if (std::FILE *f = std::fopen(EOD_GAME_PROGRAM, "rb")) {
            uint8_t block[65536];
            for (size_t n; (n = std::fread(block, 1, sizeof block, f)) > 0;) data.insert(data.end(), block, block + n);
            std::fclose(f);
        }
        return data;
    }();
    uint32_t end = address + 0x1000;
    for (const Port &p : kPorts) if (p.address > address) end = std::min(end, p.address);
    std::vector<uint32_t> found;
    uint32_t upper[32] = {};
    for (uint32_t a = address; a < end; a += 4) {
        const size_t at = a - 0x100000u + 0x1000u;
        if (at + 4 > program.size()) break;
        uint32_t w;
        std::memcpy(&w, &program[at], 4);
        const uint32_t op = w >> 26, rs = w >> 21 & 31, rt = w >> 16 & 31;
        const uint32_t whole = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(w)));
        if (op == 15) { upper[rt] = w << 16; if (upper[rt] >= 0x01000000u) found.push_back(upper[rt]); }
        if (op == 13 && upper[rs]) found.push_back(upper[rs] | (w & 0xFFFFu));
        if ((op == 9 && rs == 0) || op == 10 || op == 11 || op == 12) found.push_back(whole);
        if (op == 10 || op == 11) found.push_back(whole - 1u);
    }
    return found;
}
}  // namespace

void decomp_parity_args(int whole, int real) { g_given = ((1u << whole) - 1u) | ((1u << real) - 1u) << 8; }

extern "C" {
uint8_t ee_read8_slow(uint32_t a) { return read<uint8_t>(a); }
uint16_t ee_read16_slow(uint32_t a) { return read<uint16_t>(a); }
uint32_t ee_read32_slow(uint32_t a) { return read<uint32_t>(a); }
uint64_t ee_read64_slow(uint32_t a) { return read<uint64_t>(a); }
void ee_read128_slow(uint32_t a, R128 *v) { for (int i = 0; i < 4; ++i) v->uw[i] = read<uint32_t>(a + i * 4); }
void ee_write8_slow(uint32_t a, uint8_t v) { write(a, v); }
void ee_write16_slow(uint32_t a, uint16_t v) { write(a, v); }
void ee_write32_slow(uint32_t a, uint32_t v) { write(a, v); }
void ee_write64_slow(uint32_t a, uint64_t v) { write(a, v); }
void ee_write128_slow(uint32_t a, const R128 *v) { for (int i = 0; i < 4; ++i) write(a + i * 4, v->uw[i]); }
void ee_service_interrupts(void) { step(); }
void ee_break(uint32_t, uint32_t) { std::longjmp(g_out, 1); }
void ee_call(uint32_t target) {
    answer(target, 0xFF, 0xFF);
    g_run->calls.back().given = g_given | 1u << 16;  // the original cannot say what its callee takes
}
void ee_call_unknown(uint32_t target) { ee_call(target); }
void ee_jump(uint32_t target) { ee_call(target); }
void ee_jump_unknown(uint32_t target) { ee_call(target); }
#define DECLARE(address, whole, real) __attribute__((weak)) void f_##address(void) { answer(0x##address, whole, real); }
#include "decomp_race_ai_callees.inc"
#undef DECLARE
}

// The public f_ functions of the ports end here: the one under test hands over its two sides, one that is called answers.
void diff_run(uint32_t address, void (*replacement)(void), void (*)(void), unsigned flags) {
    if (g_first) {
        g_first = false;
        g_replacement = replacement;
        g_flags = flags;
        return;
    }
    for (const Callee &c : kCallees) if (c.address == address) return answer(address, c.whole, c.real);
    answer(address, 0, 0);
}

int main(int argc, char **argv) {
    const uint64_t rounds = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 400;
    const uint32_t only = argc > 2 ? static_cast<uint32_t>(std::strtoul(argv[2], nullptr, 16)) : 0;
    int failed = 0, thin = 0;
    uint64_t compared = 0;
    for (const Port &port : kPorts) {
        if (only && port.address != only) continue;
        g_first = true;
        port.entry();
        const std::vector<uint32_t> words = numbers_of(port.address);
        g_words = &words;
        uint64_t good = 0, bad = 0;
        for (g_round = 1; g_round <= rounds; ++g_round) {
            for (Run *run : {&g_original, &g_port}) {
                begin(*run, g_round);
                if (setjmp(g_out)) run->gave_up = true;
                else (run == &g_original ? port.original : g_replacement)();
                run->after = g_ee;
                if (run == &g_original && run->gave_up) break;
            }
            if (g_original.gave_up) continue;  // an endless list or a deliberate stop in this random world
            ++good;
            if (g_port.gave_up) { if (++bad == 1) std::printf("  %06X round %llu: the port does not end\n", port.address, static_cast<unsigned long long>(g_round)); }
            else if (compare(port.address, bad == 0)) ++bad;
        }
        compared += good;
        if (bad) ++failed, std::printf("FAIL %06X: %llu of %llu rounds differ\n", port.address, static_cast<unsigned long long>(bad), static_cast<unsigned long long>(good));
        else if (good * 20 < rounds) ++thin, std::printf("thin %06X: only %llu rounds end\n", port.address, static_cast<unsigned long long>(good));
    }
    std::printf("%zu functions, %llu comparisons, %d differ, %d hardly tested\n", std::size(kPorts), static_cast<unsigned long long>(compared), failed, thin);
    return failed ? 1 : 0;
}
