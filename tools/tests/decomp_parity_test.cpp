// Every ported function of src/decomp/ against the original, on random worlds. Memory has no contents of its
// own: a word nobody wrote yet is a hash of the round, its address and how many calls were made, shaped like the game's
// data (pointers, small counts, -1, floats). Callees are never run: each call is recorded with the arguments it takes and
// answers with another hash. Both sides must return the same registers, make the same calls in the same order and leave
// the same memory. usage: [rounds per function] [address, or part/parts] [save FILE | load FILE]
// "save" notes what the test took from the game program (the numbers functions compare with, jump targets, how many values a
// text asks for) and a checksum of every function's results. "load" runs on a computer without the game and must also arrive
// at the same checksums: a port and its original could agree with each other there and still differ from the first computer.
#include "core/diff_harness.h"
#include "ee.h"
#include "visual_car_list.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 1;  // the original reports every turn of a loop
int g_ee_irq_hold = 0;
extern "C" { uint32_t g_setup_live_n = 0; uint32_t g_setup_live[EOD_SETUP_MAX_LIVE]; }
extern "C" void eod_setup_enter(uint32_t setup) { if (g_setup_live_n < EOD_SETUP_MAX_LIVE) g_setup_live[g_setup_live_n++] = setup; }
extern "C" void eod_setup_leave(uint32_t) { if (g_setup_live_n) --g_setup_live_n; }

extern "C" {
#define DECLARE(address, whole, real) void f_##address(void);
#include "decomp_parity_callees.inc"
#undef DECLARE
#define DECLARE(address) void entry_##address(void); void f_##address##_orig(void);
#define PORT(address) DECLARE(address)
#include "decomp_parity_ports.inc"
#undef PORT
#undef DECLARE
}

namespace {
constexpr uint32_t kStack = 0x007F0000u, kDriverTable = 0x0009F400u;  // src/battle_layout.h
struct Port { uint32_t address; void (*entry)(void); void (*original)(void); };
const Port kPorts[] = {
#define PORT(address) {0x##address, entry_##address, f_##address##_orig},
#include "decomp_parity_ports.inc"
#undef PORT
};
// What each callee takes: bit n of `whole` is $a0 + n, of `real` $f12 + n.
struct Callee { uint32_t address, whole, real; };
const Callee kCallees[] = {
#define DECLARE(address, whole, real) {0x##address, whole, real},
#include "decomp_parity_callees.inc"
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
    uint32_t address;
    uint64_t value[17];
    uint32_t given = ~0u;
    uint32_t back = 0;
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
#ifdef _WIN32  // no frame: longjmp puts the registers back as elsewhere, instead of unwinding through frames without unwind data
#define COME_BACK() _setjmp(g_out, nullptr)
#else
#define COME_BACK() setjmp(g_out)
#endif
std::vector<uint64_t> g_homes;  // what the registers a function must keep held on entry
bool g_inside = false;

void step() {
    if (++g_steps > 40000 || g_run->memory.written.size() > 30000) std::longjmp(g_out, 1);
}
// The game program's own bytes: constants of the code under test and its jump tables.
const std::vector<uint8_t> &program() {
    static const std::vector<uint8_t> bytes = [] {
        std::vector<uint8_t> data;
        if (std::FILE *f = std::fopen(EOD_GAME_PROGRAM, "rb")) {
            uint8_t block[65536];
            for (size_t n; (n = std::fread(block, 1, sizeof block, f)) > 0;) data.insert(data.end(), block, block + n);
            std::fclose(f);
        }
        return data;
    }();
    return bytes;
}
struct Notes {
    bool save = false, load = false;
    size_t size = 0;  // of the program
    std::map<uint32_t, uint32_t> words;
    std::map<uint32_t, int> takes;
    std::map<uint32_t, std::vector<uint32_t>> numbers;
    std::set<uint32_t> floats;
    std::map<uint32_t, std::pair<uint64_t, uint64_t>> results;  // rounds asked for, checksum
} g_notes;
[[noreturn]] void missing(const char *what, uint32_t address) {
    std::printf("the notes have no %s for %06X\n", what, address);
    std::exit(1);
}
void save_notes(const char *path) {
    std::ofstream out(path);
    out << std::hex << "size " << g_notes.size << '\n';
    for (const auto &[at, w] : g_notes.words) out << "word " << at << ' ' << w << '\n';
    for (const auto &[at, n] : g_notes.takes) out << "takes " << at << ' ' << n << '\n';
    for (const uint32_t at : g_notes.floats) out << "float " << at << '\n';
    for (const auto &[at, list] : g_notes.numbers) {
        out << "numbers " << at << ' ' << list.size();
        for (const uint32_t n : list) out << ' ' << n;
        out << '\n';
    }
    for (const auto &[at, r] : g_notes.results) out << "result " << at << ' ' << r.first << ' ' << r.second << '\n';
}
void load_notes(const char *path) {
    std::ifstream in(path);
    in >> std::hex;
    uint32_t at = 0, n = 0;
    for (std::string kind; in >> kind;) {
        if (kind == "size") in >> g_notes.size;
        else if (kind == "word") in >> at, in >> g_notes.words[at];
        else if (kind == "takes") in >> at, in >> g_notes.takes[at];
        else if (kind == "float") in >> at, g_notes.floats.insert(at);
        else if (kind == "result") in >> at, in >> g_notes.results[at].first >> g_notes.results[at].second;
        else if (kind == "numbers") {
            in >> at >> n;
            std::vector<uint32_t> &list = g_notes.numbers[at];
            list.resize(n);
            for (uint32_t &v : list) in >> v;
        }
    }
}
// Callees that answer with a double, which fills the whole register.
const uint32_t kWide[] = {
    0,
#define DECLARE(address, whole, real)
#define TABLE(base, entries)
#define WIDE(address) address,
#define SITE(back, mask)
#include "decomp_parity_callees.inc"
#undef SITE
#undef WIDE
#undef TABLE
#undef DECLARE
};
struct Table { uint32_t base, entries; };
const Table kTables[] = {
    {0, 0},
#define DECLARE(address, whole, real)
#define TABLE(base, entries) {base, entries},
#define WIDE(address)
#define SITE(back, mask)
#include "decomp_parity_callees.inc"
#undef SITE
#undef WIDE
#undef TABLE
#undef DECLARE
};
// Calls through a pointer, by the address they return to: the argument registers the original writes just before.
struct Site { uint32_t back, mask; };
const Site kSites[] = {
    {0, 0},
#define DECLARE(address, whole, real)
#define TABLE(base, entries)
#define WIDE(address)
#define SITE(back, mask) {back, mask},
#include "decomp_parity_callees.inc"
#undef SITE
#undef WIDE
#undef TABLE
#undef DECLARE
};
// Soccer: a random team size or car number says nothing, because the original only has five seats a side and stops the
// game when a car sits in none. So its referee gets what a real one holds: at most five a side, each car in one seat.
uint32_t g_under_test = 0, g_soccer = 0;  // g_soccer: a referee handed over as the first argument
constexpr uint32_t kSoccerReferee = 0x3CD5BCu, kSoccerObject = 0x00310000u;
bool soccer() { return g_under_test >= 0x14C268u && g_under_test <= 0x1500D0u; }
bool soccer_word(uint32_t a, uint64_t h, uint32_t &w) {
    if (a == kSoccerReferee) return w = kSoccerObject, true;
    if (g_under_test == 0x1500D0u && a == g_soccer + 0x10u) return w = h % 5, true;  // a driver's place in the team
    for (const uint32_t referee : {g_soccer, kSoccerObject}) {
        const uint32_t at = a - referee;
        if (at == 4) return w = h % 6, true;
        if (at == 0x7A8 || at == 0xE98) return w = h % 6 - 1, true;
        for (uint32_t team = 0; team < 2; ++team)
            for (uint32_t i = 0; i < 5; ++i) if (at == 0xC8 + team * 0x6F0 + i * 0x15C) return w = i * 2 + team, true;
    }
    return false;
}
uint32_t untouched(uint32_t word, size_t calls) {
    for (const Table &t : kTables)
        if (word - (t.base >> 2) < t.entries) {
            uint32_t w;
            if (g_notes.load) {
                const auto known = g_notes.words.find(word << 2);
                return known != g_notes.words.end() ? known->second : (missing("jump target", word << 2), 0u);
            }
            std::memcpy(&w, &program()[(word << 2) - 0x100000u + 0x1000u], 4);
            if (g_notes.save) g_notes.words[word << 2] = w;
            return w;
        }
    const uint64_t h = mix(g_round * 0x9E3779B97F4A7C15ull + word);
    if (uint32_t w = 0; soccer() && soccer_word(word << 2, h, w)) return w;
    if (word - (kDriverTable >> 2) < 128u) return h & 1 ? 0x00200000u + (static_cast<uint32_t>(h >> 32) & 0x000FFFF0u) : 0u;  // cars or nobody
    if (word == 0x00439704u >> 2) return static_cast<uint32_t>(h % 600);  // number of vehicles: sizes a list on the stack
    // One word in eight changes whenever something was called, as other code would change it.
    return shaped((h >> 20 & 7) == 0 ? mix(h + calls) : h);
}
// Where the original parked its caller's registers. A port has nothing there, so a round in which random numbers lead an
// index of a local array to such a place says nothing.
std::vector<uint32_t> g_parked;
bool parked(uint32_t word) { return std::find(g_parked.begin(), g_parked.end(), word) != g_parked.end(); }
bool g_unfair = false;
void touch(uint32_t word) {
    if (g_run != &g_port || word >= (kStack >> 2) || !parked(word)) return;
    g_unfair = true;
    std::longjmp(g_out, 1);
}
uint32_t load(uint32_t word) {
    step();
    touch(word);
    const Overlay::Slot &s = g_run->memory.at(word);
    return s.stamp == g_run->memory.stamp ? s.value : untouched(word, g_run->calls.size());
}
void store(uint32_t word, uint32_t value) {
    step();
    touch(word);
    Overlay::Slot &s = g_run->memory.at(word);
    if (s.stamp != g_run->memory.stamp) g_run->memory.written.push_back(word), s.word = word, s.stamp = g_run->memory.stamp;
    s.value = value;
}
bool g_any_address = false;
void sane(uint32_t a) {
    if (!g_any_address && a >= 0xFFFF0000u) std::longjmp(g_out, 1);  // a field of -1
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
    if (!g_any_address && (a < 0x00090000u || a - 0x02000000u < 0x6E000000u || a >= 0x70004000u)) std::longjmp(g_out, 1);  // no place to write to: a small number, or a float
    if (g_run == &g_original && a < kStack && a + 0x4000u >= kStack && sizeof(T) >= 4) {
        uint64_t bits = 0;
        std::memcpy(&bits, &v, sizeof v);
        for (const uint64_t home : g_homes) if (bits == home && home != 0 && !parked(a >> 2)) { g_parked.push_back(a >> 2); if (sizeof(T) == 8) g_parked.push_back((a >> 2) + 1); break; }
    }
    // An unaligned copy puts its neighbours back as they were. That must not pin a word that changes with the calls.
    const auto put_back = [](uint32_t word, uint32_t value) {
        const bool stack = word < (kStack >> 2) && word + 0x1000u >= (kStack >> 2);
        return !stack && g_run->memory.at(word).stamp != g_run->memory.stamp && value == untouched(word, g_run->calls.size());
    };
    if (sizeof(T) >= 4 && a % 4 == 0) {
        uint32_t w[2] = {};
        std::memcpy(w, &v, sizeof v);
        if (!put_back(a >> 2, w[0])) store(a >> 2, w[0]);
        if (sizeof(T) == 8 && !put_back((a >> 2) + 1, w[1])) store((a >> 2) + 1, w[1]);
        return;
    }
    uint8_t b[sizeof(T)];
    std::memcpy(b, &v, sizeof v);
    for (uint32_t i = 0; i < sizeof(T); ++i) {
        const uint32_t word = (a + i) >> 2, shift = (a + i) % 4 * 8;
        const uint32_t all = (load(word) & ~(0xFFu << shift)) | static_cast<uint32_t>(b[i]) << shift;
        if (!put_back(word, all)) store(word, all);
    }
}

// A print on the screen takes the text to fill in third and then what the text asks for: the registers after that hold leftovers.
uint32_t print_takes(uint32_t whole) {
    const uint32_t text = g_ee.r[6].uw[0], at = text - 0x100000u + 0x1000u;
    if (text < 0x3E8000u || at >= (g_notes.load ? g_notes.size : program().size())) return whole;
    int takes = 3;
    if (g_notes.load) {
        const auto known = g_notes.takes.find(text);
        if (known == g_notes.takes.end()) missing("text", text);
        takes = known->second;
    }
    for (uint32_t i = at; i < program().size() && program()[i] != 0; ++i) if (program()[i] == '%') { if (program()[i + 1] == '%') ++i; else ++takes; }
    if (g_notes.save) g_notes.takes[text] = takes;
    return whole & ((1u << std::min(takes, 8)) - 1u);
}

void answer(uint32_t address, uint32_t whole, uint32_t real) {
    step();
    if (address == 0x0032FAB0u) whole = print_takes(whole);
    Call c{address, {}, ~0u, 0};
    for (int i = 0; i < 8; ++i) {
        if (whole >> i & 1) c.value[i] = g_ee.r[4 + i].ud[0];
        if (real >> i & 1) c.value[8 + i] = g_ee.fpr[12 + i].u;
    }
    c.value[16] = g_ee.r[29].uw[0];
    g_run->calls.push_back(c);
    const uint64_t h = mix(g_round ^ mix(address + g_run->calls.size() * 0x100000001ull));
    for (int i = 0; i < 8; ++i) {  // locals handed out by address come back filled
        const uint32_t p = g_ee.r[4 + i].uw[0];
        if ((whole >> i & 1) && p >= g_ee.r[29].uw[0] && p < kStack + 64u)
            for (uint32_t n = 0; n < 2; ++n) if (!parked((p >> 2) + n)) store((p >> 2) + n, shaped(mix(h + p + n)));
    }
    for (int r : {1, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25}) g_ee.r[r].sd[0] = static_cast<int32_t>(shaped(mix(h + r)));
    for (int f = 0; f < 20; ++f) g_ee.fpr[f].u = shaped(mix(h + 64 + f));
    const float real_answer = static_cast<float>(static_cast<int32_t>(h >> 40) % 4001 - 2000) / (h & 1 ? 2000.0f : 25.0f);
    g_ee.fpr[0].f = real_answer;
    g_ee.facc = 0.5f;
    g_ee.fcc = 1;
    g_ee.r[2].sd[0] = static_cast<int32_t>((h & 6) == 0 ? 0u : (h & 6) == 2 ? 1u : shaped(mix(h + 2)));
    for (const uint32_t wide : kWide) if (wide != 0u && address == wide) g_ee.r[2].ud[0] = mix(h + 3);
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
    g_setup_live_n = 0;
    for (int r = 1; r < 32; ++r) g_ee.r[r].sd[0] = static_cast<int32_t>(shaped(mix(round * 77 + r)));
    for (int r = 4; r < 8; ++r) if (mix(round * 3 + r) % 3) g_ee.r[r].sd[0] = 0x00200000 + (mix(round * 5 + r) & 0xFFFF0);
    for (int f = 0; f < 32; ++f) g_ee.fpr[f].f = static_cast<float>(static_cast<int32_t>(mix(round * 131 + f) % 4001) - 2000) / (round & 1 ? 2000.0f : 20.0f);
    for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30}) g_ee.r[r].sd[0] = 0x00C0DE00 + r;  // no number of the game, so it is known again
    for (int f = 20; f < 32; ++f) g_ee.fpr[f].u = 0x3F8C0DE0u + f;
    if (g_soccer = 0; soccer()) {
        if (g_under_test != 0x14C268u && g_under_test != 0x14C388u && g_under_test != 0x14C6B8u) g_ee.r[4].sd[0] = 0x00200000 + (mix(round * 5 + 4) & 0xFFFF0);  // those take a driver
        g_soccer = g_ee.r[4].uw[0];
        if (g_under_test == 0x14F8C0u || g_under_test == 0x14FB00u) g_ee.r[5].sd[0] = mix(round * 7) % 2, g_ee.r[6].sd[0] = mix(round * 9) % 5;
        if (g_under_test == 0x14C918u) g_ee.r[6].sd[0] = mix(round * 7) % 11;
    }
    g_ee.r[29].sd[0] = kStack;
    g_ee.r[31].sd[0] = 0x00123458;
    if (&run != &g_original) return;
    g_parked.clear();
    g_homes.clear();
    for (int r : {16, 17, 18, 19, 20, 21, 22, 23, 30, 31}) g_homes.push_back(g_ee.r[r].ud[0]);
    for (int f = 20; f < 32; ++f) g_homes.push_back(g_ee.fpr[f].u);
}

int compare(uint32_t address, bool report) {
    int bad = 0;
    const auto say = [&](const char *what, uint32_t a, uint64_t want, uint64_t got) {
        if (bad++ < 6 && report) std::printf("  %06X round %llu: %s %X: original %08llX, port %08llX\n", address, static_cast<unsigned long long>(g_round), what, a, static_cast<unsigned long long>(want), static_cast<unsigned long long>(got));
    };
    const EEState &o = g_original.after, &p = g_port.after;
    for (int r : {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31})
        if (o.r[r].ud[0] != p.r[r].ud[0]) say("register", r, o.r[r].ud[0], p.r[r].ud[0]);
    if ((g_flags & kDiffFloatRet) && o.fpr[0].u != p.fpr[0].u) say("float result", 0, o.fpr[0].u, p.fpr[0].u);
    for (int f = 20; f < 32; ++f) if (o.fpr[f].u != p.fpr[f].u) say("float register", f, o.fpr[f].u, p.fpr[f].u);
    if (g_original.calls.size() != g_port.calls.size()) say("number of calls", 0, g_original.calls.size(), g_port.calls.size());
    for (size_t i = 0; i < std::min(g_original.calls.size(), g_port.calls.size()); ++i) {
        const Call &a = g_original.calls[i], &b = g_port.calls[i];
        if (a.address != b.address) { say("call", static_cast<uint32_t>(i), a.address, b.address); break; }
        if (b.back) for (const Site &site : kSites) if (site.back == b.back && (site.mask & ~b.given)) say("argument left out, call returning to", site.back, site.mask, b.given & 0xFFFFu);
        for (int n = 0; n < 17; ++n) if ((b.given >> n & 1) && a.value[n] != b.value[n]) say(n < 8 ? "call argument a" : n < 16 ? "call argument f" : "call stack", a.address * 16 + n, a.value[n], b.value[n]);
        if (bad) break;
    }
    for (const Run *run : {&g_original, &g_port})
        for (uint32_t word : run->memory.written) {
            const uint32_t a = word << 2;
            if (a < kStack && a + 0x40000u >= kStack) continue;  // the callee's own stack
            // A side that never wrote the word agrees when the other one only put back what was there: an unaligned copy
            // rewrites its neighbours.
            const Overlay::Slot &x = g_original.memory.at(word), &y = g_port.memory.at(word);
            const bool wrote_x = x.stamp == g_original.memory.stamp, wrote_y = y.stamp == g_port.memory.stamp;
            bool same = wrote_x && wrote_y && x.value == y.value;
            for (size_t calls = 0; wrote_x != wrote_y && !same && calls <= g_original.calls.size(); ++calls) same = untouched(word, calls) == (wrote_x ? x.value : y.value);
            if (!same) say("memory", a, wrote_x ? x.value : untouched(word, 0), wrote_y ? y.value : untouched(word, 0));
        }
    return bad;
}

// Everything a round is judged by, from either side.
uint64_t checksum(uint64_t h, const Run &run) {
    const auto add = [&h](uint64_t v) { h = mix(h * 0x100000001B3ull + v + 1); };
    for (int r : {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31}) add(run.after.r[r].ud[0]);
    if (g_flags & kDiffFloatRet) add(run.after.fpr[0].u);
    for (int f = 20; f < 32; ++f) add(run.after.fpr[f].u);
    for (const Call &c : run.calls) {
        add(c.address);
        for (int n = 0; n < 17; ++n) if (c.given >> n & 1) add(c.value[n]);
    }
    for (uint32_t word : run.memory.written) {
        const uint32_t a = word << 2;
        if (!(a < kStack && a + 0x40000u >= kStack)) add(static_cast<uint64_t>(a) << 32 | const_cast<Run &>(run).memory.at(word).value);
    }
    return h;
}

// Numbers worth meeting: the constants in the original's own code, read from the game program.
std::vector<uint32_t> numbers_of(uint32_t address) {
    if (g_notes.load) {
        const auto known = g_notes.numbers.find(address);
        if (known == g_notes.numbers.end()) missing("numbers", address);
        return known->second;
    }
    uint32_t end = address + 0x1000;
    for (const Port &p : kPorts) if (p.address > address) end = std::min(end, p.address);
    std::vector<uint32_t> found;
    uint32_t upper[32] = {};
    for (uint32_t a = address; a < end; a += 4) {
        const size_t at = a - 0x100000u + 0x1000u;
        if (at + 4 > program().size()) break;
        uint32_t w;
        std::memcpy(&w, &program()[at], 4);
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

void decomp_parity_args(unsigned given) { g_given = given; }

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
void ee_idle_poll(void) { step(); }  // a loop that waits
void eod_awards_fix_humans(uint32_t record) { MEM_SW(record + 0x130C, static_cast<uint32_t>(g_round) + 7); }  // leaves a mark: both sides have to call it
int32_t eod_last_man_survivors(uint32_t driver, int32_t rank) { return static_cast<int32_t>(shaped(mix(g_round + driver * 7ull + static_cast<uint32_t>(rank)))); }
uint32_t eod_visual_car_slot_read(uint32_t address) { return MEM_LW(address); }
int32_t g_davmap_fallback = 0, g_davmap_last = -1;
int eod_davmap_human_special(uint32_t car) { return static_cast<int>(mix(g_round + car) >> 9 & 1); }
void eod_visual_car_register(uint32_t address, uint32_t object) { MEM_SW(address, object); }
void eod_visual_car_unregister(uint32_t address, uint32_t object) { MEM_SW(address, object ^ 1u); }  // a mark: both sides have to call it
void eod_visual_car_reset(void) { MEM_SW(0x003D1C90u, static_cast<uint32_t>(g_round) + 5); }
uint32_t eod_visual_car_batch_owner_slot(uint32_t object) { return MEM_LW(object + 0x40u); }
uint32_t eod_visual_car_ordered_read(const VisualCarTraversal *, uint32_t address) { return MEM_LW(address); }
int32_t eod_visual_car_order_limit(const VisualCarTraversal *) { return 20; }
uint32_t eod_visual_car_batch_read(const VisualCarTraversal *, uint32_t address) { return MEM_LW(address); }
void eod_visual_car_batch_write(VisualCarTraversal *, uint32_t address, uint32_t object) { MEM_SW(address, object); }
uint32_t eod_model_instance_table(uint32_t record, uint32_t proto, uint32_t inst, uint32_t baked) { return shaped(mix(g_round + record + proto * 3ull + inst * 7ull + baked)); }
void eod_model_instance_release(uint32_t record) { MEM_SW(record + 0x10u, static_cast<uint32_t>(g_round) + 9); }
void eod_matrix_seed_camera_row(void) { g_vu0.vf[0] = VUReg{}; g_vu0.vf[0].f[3] = 1.0f; g_vu0.vf[1] = g_vu0.vf[0]; }
// The few vector instructions the originals use outside vector programs: add, subtract, multiply (whole or by one lane), clip, move.
void vu0_macro(uint32_t w) {
    const uint32_t op = w & 63u, wide = (w >> 6 & 31u) << 2 | (w & 3u), lanes = w >> 21 & 15u;
    VUReg &to = g_vu0.vf[op >= 60 ? w >> 16 & 31u : w >> 6 & 31u];
    g_vu0.vf[0] = VUReg{}; g_vu0.vf[0].f[3] = 1.0f;
    const VUReg a = g_vu0.vf[w >> 11 & 31u], b = g_vu0.vf[w >> 16 & 31u];
    if (op >= 60 && (wide == 0x2F || wide == 0x30)) return;  // nothing, wait
    if (op >= 60 && wide == 0x1F) {
        const float most = std::fabs(b.f[3]);
        uint32_t flags = 0;
        for (int i = 0; i < 3; ++i) flags |= (fcmp_lt(most, a.f[i]) ? 1u : 0u) << i * 2 | (fcmp_lt(a.f[i], -most) ? 2u : 0u) << i * 2;
        g_vu0.clip = (g_vu0.clip << 6 | flags) & 0xFFFFFFu;
        return;
    }
    const bool move = op >= 60 && wide == 0x33;
    if (!move && !(op < 8 || (op >= 0x18 && op < 0x1C) || op == 0x28 || op == 0x2A || op == 0x2C)) std::abort();
    for (int i = 0; i < 4; ++i) {
        if (!(lanes >> (3 - i) & 1u)) continue;
        const float y = op < 0x1C ? b.f[op & 3u] : b.f[i];
        to.f[i] = move ? a.f[i] : op < 4 || op == 0x28 ? fadd_ps2(a.f[i], y) : op < 8 || op == 0x2C ? fsub_ps2(a.f[i], y) : fmul_ps2(a.f[i], y);
    }
}
uint32_t vu0_cfc2(int reg) { return reg == 18 ? g_vu0.clip : (std::abort(), 0u); }
void ee_break(uint32_t, uint32_t) { std::longjmp(g_out, 1); }
void ee_call(uint32_t target) {
    answer(target, 0xFF, 0xFF);
    g_run->calls.back().given = g_given | 1u << 16;  // the original cannot say what its callee takes
    g_run->calls.back().back = g_ee.r[31].uw[0];
}
void ee_call_unknown(uint32_t target) { ee_call(target); }
void ee_jump(uint32_t target) { ee_call(target); }
void ee_jump_unknown(uint32_t target) { ee_call(target); }
#define DECLARE(address, whole, real) __attribute__((weak)) void f_##address(void) { answer(0x##address, whole, real); }
#include "decomp_parity_callees.inc"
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

// Functions whose float result some caller of the original reads. A port of one that is not marked kDiffFloatRet would leave
// a stale number there, and compare() would never look: a race that runs behind the loading screen, once.
std::set<uint32_t> float_results() {
    if (g_notes.load) return g_notes.floats;
    std::set<uint32_t> found;
    for (const auto &file : std::filesystem::directory_iterator(EOD_GAME_CODE)) {
        std::ifstream in(file.path());
        std::set<uint32_t> open;  // called, and register f0 not yet read, set or lost since
        for (std::string line; std::getline(in, line);) {
            const size_t at = line.find("f_00");
            const bool calls = at != std::string::npos && line.compare(at + 10, 3, "();") == 0;
            const size_t set = line.find("FPR[0].");
            const bool sets = set != std::string::npos && line.find(" = ", set) < set + 10 && line.find("FPR[0].", set + 7) == std::string::npos && line.find("if (") == std::string::npos;
            if (set != std::string::npos && !sets && line.find("if (") == std::string::npos) found.insert(open.begin(), open.end());
            if (set != std::string::npos || calls || line.find("ee_call") != std::string::npos || line.find("goto") != std::string::npos || line.starts_with("L_") || line.starts_with("}")) open.clear();
            if (calls) open.insert(static_cast<uint32_t>(std::strtoul(line.c_str() + at + 2, nullptr, 16)));
        }
    }
    return found;
}

int main(int argc, char **argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);  // a crash must not take the lines before it along
    const uint64_t rounds = argc > 1 ? std::strtoull(argv[1], nullptr, 10) : 400;
    unsigned part = 0, parts = 0;
    if (argc > 2 && std::strchr(argv[2], '/')) std::sscanf(argv[2], "%u/%u", &part, &parts);
    const uint32_t only = argc > 2 && !parts ? static_cast<uint32_t>(std::strtoul(argv[2], nullptr, 16)) : 0;
    if (argc > 4) {
        g_notes.save = !std::strcmp(argv[3], "save"), g_notes.load = !std::strcmp(argv[3], "load");
        if (g_notes.load) load_notes(argv[4]);
        if (g_notes.save) g_notes.size = program().size();
    }
    size_t tested = 0;
    int failed = 0, thin = 0, elsewhere = 0;
    uint64_t compared = 0;
    const std::set<uint32_t> floats = float_results();
    g_notes.floats = floats;
    if (floats.empty()) return std::puts("no callers found in " EOD_GAME_CODE), 1;
    for (const Port &port : kPorts) {
        if (only && port.address != only) continue;
        if (parts && static_cast<size_t>(&port - kPorts) % parts != part - 1) continue;
        ++tested;
        g_first = true;
        port.entry();
        const std::vector<uint32_t> words = numbers_of(port.address);
        g_words = &words;
        if (g_notes.save) g_notes.numbers[port.address] = words;
        uint64_t sum = 0;
        uint64_t good = 0, bad = 0;
        g_under_test = port.address;
        // A function that seldom ends gets more worlds, in which a bad address is memory like any other, until enough of them end.
        g_any_address = false;
        for (g_round = 1; g_round <= rounds || (good * 20 < rounds && g_round <= rounds * 2); ++g_round) {
            if (g_round > rounds) g_any_address = true;
            for (Run *run : {&g_original, &g_port}) {
                begin(*run, g_round);
                if (run == &g_original) g_unfair = false;
                if (COME_BACK()) run->gave_up = true;
                else (run == &g_original ? port.original : g_replacement)();
                run->after = g_ee;
                if (run == &g_original && run->gave_up) break;
            }
            if (g_original.gave_up) continue;  // an endless list or a deliberate stop in this random world
            if (g_unfair) continue;
            ++good;
            sum = checksum(checksum(sum + g_round, g_original), g_port);
            if (g_port.gave_up) { if (++bad == 1) std::printf("  %06X round %llu: the port does not end\n", port.address, static_cast<unsigned long long>(g_round)); }
            else if (compare(port.address, bad == 0)) ++bad;
        }
        compared += good;
        if (g_notes.save) g_notes.results[port.address] = {rounds, sum};
        if (g_notes.load) {
            const auto known = g_notes.results.find(port.address);
            if (known == g_notes.results.end() || known->second.first != rounds) missing("result of as many rounds", port.address);
            if (known->second.second != sum) ++elsewhere, std::printf("ELSEWHERE %06X: other results than on the first computer\n", port.address);
        }
        if (floats.count(port.address) && !(g_flags & kDiffFloatRet)) ++bad, std::printf("  %06X returns a float that a caller reads: mark it kDiffFloatRet\n", port.address);
        if (bad) ++failed, std::printf("FAIL %06X: %llu of %llu rounds differ\n", port.address, static_cast<unsigned long long>(bad), static_cast<unsigned long long>(good));
        else if (good * 20 < rounds) ++thin, std::printf("thin %06X: only %llu rounds end\n", port.address, static_cast<unsigned long long>(good));
    }
    std::printf("%zu functions, %llu comparisons, %d differ, %d hardly tested\n", tested, static_cast<unsigned long long>(compared), failed, thin);
    if (g_notes.load) std::printf("%d of them with other results than on the first computer\n", elsewhere);
    if (g_notes.save) save_notes(argv[4]);
    return failed || elsewhere || tested == 0 ? 1 : 0;
}
