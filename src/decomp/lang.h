// The words the ported game code is written in (src/decomp_race_ai*.cpp): memory, numbers and calls with the exact
// results of the original. A port reads its arguments with arg()/arg_f(), leaves with ret()/ret_f(), and calls other game
// code through its public f_ name, so hooks, traces and EOD_DIFF see every call.
#pragma once

#include "ee.h"

#include <cstdint>
#include <cstring>
#include <type_traits>
#include <utility>

#ifdef DECOMP_PARITY_TEST
void decomp_parity_args(unsigned given);  // which arguments the port gives its next call: bit n $a0 + n, bit 8 + n $f12 + n
#endif

extern "C" uint32_t eod_visual_car_slot_read(uint32_t address);  // src/visual_car_list.cpp

namespace decomp_lang {

// ---- numbers: no infinities, division by zero saturates (runtime/include/ee.h) ----
struct Num {
    float v;
    Num() = default;
    constexpr Num(float f) : v(f) {}
};
inline Num operator+(Num a, Num b) { return fadd_ps2(a.v, b.v); }
inline Num operator-(Num a, Num b) { return fsub_ps2(a.v, b.v); }
inline Num operator*(Num a, Num b) { return fmul_ps2(a.v, b.v); }
inline Num operator/(Num a, Num b) { return fdiv_ps2(a.v, b.v); }
inline Num &operator+=(Num &a, Num b) { return a = a + b; }
inline Num &operator-=(Num &a, Num b) { return a = a - b; }
inline Num &operator*=(Num &a, Num b) { return a = a * b; }
inline Num &operator/=(Num &a, Num b) { return a = a / b; }
inline bool operator<(Num a, Num b) { return fcmp_lt(a.v, b.v); }
inline bool operator>(Num a, Num b) { return fcmp_lt(b.v, a.v); }
inline bool operator<=(Num a, Num b) { return fcmp_le(a.v, b.v); }
inline bool operator>=(Num a, Num b) { return fcmp_le(b.v, a.v); }
inline bool operator==(Num a, Num b) { return fcmp_eq(a.v, b.v); }
inline bool operator!=(Num a, Num b) { return !fcmp_eq(a.v, b.v); }
inline int32_t bits_of(Num n) { int32_t u;  /* signed, like every whole number here */ std::memcpy(&u, &n.v, 4); return u; }
inline Num bits(uint32_t u) { float f; std::memcpy(&f, &u, 4); return f; }
inline Num operator-(Num a) { return bits(bits_of(a) ^ 0x80000000u); }  // flips the sign, also of 0
inline Num abs(Num a) { return bits(bits_of(a) & 0x7FFFFFFFu); }
inline Num max(Num a, Num b) { return fmax_ps2(a.v, b.v); }
inline Num min(Num a, Num b) { return fmin_ps2(a.v, b.v); }
inline Num sqrt(Num a) { return fsqrt_ps2(a.v); }
inline Num rsqrt(Num a, Num b) { return frsqrt_ps2(a.v, b.v); }  // a / sqrt(b)
inline Num to_float(int32_t n) { return static_cast<float>(n); }
inline int32_t to_int(Num a) { return fcvtw_ps2(a.v); }
inline int32_t quotient(int32_t n, int32_t d) { return d == 0 ? (n < 0 ? 1 : -1) : d == -1 ? static_cast<int32_t>(0u - static_cast<uint32_t>(n)) : n / d; }
inline int32_t modulo(int32_t n, int32_t d) { return d == 0 ? n : d == -1 ? 0 : n % d; }
// The same without a sign. Never a bare / or % on a number from the game: a Windows PC stops at a division by 0, a Mac with an M chip does not.
inline int32_t quotientu(int32_t n, int32_t d) { return d == 0 ? -1 : static_cast<int32_t>(static_cast<uint32_t>(n) / static_cast<uint32_t>(d)); }
inline int32_t modulou(int32_t n, int32_t d) { return d == 0 ? n : static_cast<int32_t>(static_cast<uint32_t>(n) % static_cast<uint32_t>(d)); }
inline int32_t mulh(int32_t a, int32_t b) { return static_cast<int32_t>((static_cast<int64_t>(a) * b) >> 32); }
inline int32_t mulhu(int32_t a, int32_t b) { return static_cast<int32_t>((static_cast<uint64_t>(static_cast<uint32_t>(a)) * static_cast<uint32_t>(b)) >> 32); }

// ---- game memory: i32(object + offset) reads and assigns ----
// A chip register is read and written whole; only pairs at an odd multiple of 4 go in two halves.
inline uint64_t load64(uint32_t a) { if (!(a & 7u)) return MEM_LD(a); return MEM_LW(a) | static_cast<uint64_t>(MEM_LW(a + 4u)) << 32; }
inline void store64(uint32_t a, uint64_t v) { if (!(a & 7u)) return MEM_SD(a, v); MEM_SW(a, static_cast<uint32_t>(v)); MEM_SW(a + 4u, static_cast<uint32_t>(v >> 32)); }
inline R128 load128(uint32_t a) { R128 v; MEM_LQ(a, &v); return v; }
// Four words put together: low_halves(third, low_words(second, first)). A lone word is spread over 64 bits with its sign.
inline int64_t half(int32_t v) { return v; }
inline int64_t half(uint32_t v) { return static_cast<int32_t>(v); }
inline int64_t half(uint64_t v) { return static_cast<int64_t>(v); }
inline int64_t half(const R128 &v) { return v.sd[0]; }
template <class High, class Low>
R128 low_words(const High &high, const Low &low) { R128 v; v.sd[0] = half(low); v.sd[1] = half(high); std::swap(v.uw[1], v.uw[2]); return v; }
template <class High, class Low>
R128 low_halves(const High &high, const Low &low) { R128 v; v.sd[0] = half(low); v.sd[1] = half(high); return v; }
// A pixel laid over another by its own alpha (the top byte). The alpha that comes out means nothing: callers keep the old one.
inline int32_t laid_over(uint32_t top, int32_t below) {
    const uint32_t alpha = top >> 24;
    uint32_t out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        const uint32_t sum = (static_cast<uint32_t>(below) >> shift & 0xFFu) * (alpha ^ 0xFFu) + (top >> shift & 0xFFu) * alpha;
        out |= ((sum >> 8) + (sum >> 15) & 0xFFu) << shift;
    }
    return static_cast<int32_t>(out);
}
inline R128 words_right(R128 v, int32_t bits) { for (uint32_t &w : v.uw) w >>= bits; return v; }  // four numbers at once
template <class T, class Load, class Store>
struct Cell {
    uint32_t at;
    explicit Cell(int32_t a) : at(static_cast<uint32_t>(a)) {}
    Cell(const Cell &) = default;
    operator T() const { return Load{}(at); }
    const Cell &operator=(T v) const { Store{}(at, v); return *this; }
    const Cell &operator=(const Cell &o) const { return *this = static_cast<T>(o); }
    const Cell &operator+=(T v) const { return *this = static_cast<T>(static_cast<T>(*this) + v); }
    const Cell &operator-=(T v) const { return *this = static_cast<T>(static_cast<T>(*this) - v); }
};
#define DECOMP_CELL(name, word, type, load, store) \
    struct name##Load { type operator()(uint32_t a) const { return load; } }; \
    struct name##Store { void operator()(uint32_t a, type v) const { store; } }; \
    using name = Cell<type, name##Load, name##Store>; \
    inline name word(int32_t a) { return name(a); }
DECOMP_CELL(I32, i32, int32_t, static_cast<int32_t>(MEM_LW(a)), MEM_SW(a, static_cast<uint32_t>(v)))
DECOMP_CELL(I16, i16, int32_t, static_cast<int16_t>(MEM_LH(a)), MEM_SH(a, static_cast<uint16_t>(v)))
DECOMP_CELL(U16, u16, int32_t, static_cast<uint16_t>(MEM_LH(a)), MEM_SH(a, static_cast<uint16_t>(v)))
DECOMP_CELL(I8, i8, int32_t, static_cast<int8_t>(MEM_LB(a)), MEM_SB(a, static_cast<uint8_t>(v)))
DECOMP_CELL(U8, u8, int32_t, static_cast<uint8_t>(MEM_LB(a)), MEM_SB(a, static_cast<uint8_t>(v)))
DECOMP_CELL(F32, f32, Num, bits(MEM_LW(a)), MEM_SW(a, bits_of(v)))
DECOMP_CELL(U64, u64, uint64_t, load64(a), store64(a, v))
inline uint64_t u32(int32_t a) { return MEM_LW(a); }  // without its sign, for 64-bit packets
DECOMP_CELL(Q128, q128, R128, load128(a), MEM_SQ(a, &v))
#undef DECOMP_CELL
// Comparisons and sums of two cells: the operands convert, C++ only needs to be told to which type.
#define DECOMP_F32_OP(op, result) \
    inline result operator op(F32 a, F32 b) { return static_cast<Num>(a) op static_cast<Num>(b); } \
    inline result operator op(F32 a, Num b) { return static_cast<Num>(a) op b; } \
    inline result operator op(Num a, F32 b) { return a op static_cast<Num>(b); }
DECOMP_F32_OP(+, Num) DECOMP_F32_OP(-, Num) DECOMP_F32_OP(*, Num) DECOMP_F32_OP(/, Num)
DECOMP_F32_OP(<, bool) DECOMP_F32_OP(>, bool) DECOMP_F32_OP(<=, bool) DECOMP_F32_OP(>=, bool) DECOMP_F32_OP(==, bool) DECOMP_F32_OP(!=, bool)
#undef DECOMP_F32_OP
inline Num operator-(F32 a) { return -static_cast<Num>(a); }

// ---- registers at the border of a function ----
constexpr int kFirstArg = 4, kStackReg = 29, kReturnReg = 31;
inline int32_t arg(int n) { return g_ee.r[kFirstArg + n].sw[0]; }
inline uint64_t arg_pair(int n) { return g_ee.r[kFirstArg + n].ud[0]; }  // two floats, or a method pointer, in one register
inline Num arg_f(int n) { return g_ee.fpr[12 + n].f; }
inline int32_t result() { return g_ee.r[2].sw[0]; }
inline int32_t result_hi() { return g_ee.r[3].sw[0]; }
inline Num result_f() { return g_ee.fpr[0].f; }
inline void ret(int32_t v) { g_ee.r[2].sd[0] = v; }
inline void ret(uint32_t v) { ret(static_cast<int32_t>(v)); }
inline void ret(uint64_t v) { g_ee.r[2].ud[0] = v; }
inline void ret(const R128 &v) { g_ee.r[2] = v; }
inline void ret_f(Num v) { g_ee.fpr[0].f = v.v; }
template <class T>
void ret_f(Num v, T left) { g_ee.fpr[0].f = v.v; ret(left); }  // `left`: what the original leaves in the integer result

// The stack room of a function: its locals live at sp + n, where its callees can fill them.
struct Frame {
    int32_t caller_sp, sp;
    uint64_t home;
    explicit Frame(int32_t size) : caller_sp(g_ee.r[kStackReg].sw[0]), sp(caller_sp - size), home(g_ee.r[kReturnReg].ud[0]) { g_ee.r[kStackReg].sd[0] = sp; }
    ~Frame() { leave(); }
    void leave() const { g_ee.r[kStackReg].sd[0] = caller_sp; g_ee.r[kReturnReg].ud[0] = home; }
    Frame(const Frame &) = delete;
    Frame &operator=(const Frame &) = delete;
};

// ---- calls: call(function, address it returns to in the original, arguments ...) ----
struct Keep {};
inline constexpr Keep kKeep{};  // an argument the callee has but does not read here
namespace detail {
struct Slots { int whole = 0, real = 0; unsigned given = 0; void whole_given() { given |= 1u << whole; } void real_given() { given |= 0x100u << real; } };
inline void put(Slots &s, Keep) { ++s.whole; }
inline void put(Slots &s, Num v) { s.real_given(); g_ee.fpr[12 + s.real++].f = v.v; }
void put(Slots &, float) = delete;  // would arrive as a whole number
inline void put(Slots &s, F32 v) { put(s, static_cast<Num>(v)); }
inline void put(Slots &s, int32_t v) { s.whole_given(); g_ee.r[kFirstArg + s.whole++].sd[0] = v; }
inline void put(Slots &s, uint32_t v) { put(s, static_cast<int32_t>(v)); }
inline void put(Slots &s, const R128 &v) { s.whole_given(); g_ee.r[kFirstArg + s.whole++] = v; }  // four words in one register
inline void put(Slots &s, uint64_t v) { s.whole_given(); g_ee.r[kFirstArg + s.whole++].ud[0] = v; }  // a pair of floats travels in one register
inline void put(Slots &s, U64 v) { put(s, static_cast<uint64_t>(v)); }
template <class... A>
void args(A... a) {
    Slots s;
    (put(s, a), ...);
#ifdef DECOMP_PARITY_TEST
    decomp_parity_args(s.given);
#endif
}
}  // namespace detail
// Arguments are read before any register changes: they are plain values by the time args() runs.
template <class... A>
int32_t call(void (*fn)(void), uint32_t back, A... a) {
    detail::args(a...);
    g_ee.r[kReturnReg].ud[0] = back;
    fn();
    return result();
}
template <class... A>
uint64_t call_wide(void (*fn)(void), uint32_t back, A... a) { call(fn, back, a...); return g_ee.r[2].ud[0]; }  // a double
template <class... A>
Num call_f(void (*fn)(void), uint32_t back, A... a) { call(fn, back, a...); return result_f(); }
template <class... A>
int32_t call_at(int32_t fn, uint32_t back, A... a) {
    detail::args(a...);
    g_ee.r[2].sd[0] = fn;
    g_ee.r[kReturnReg].ud[0] = back;
    ee_call(static_cast<uint32_t>(fn));
    return result();
}
template <class... A>
Num call_f_at(int32_t fn, uint32_t back, A... a) { call_at(fn, back, a...); return result_f(); }

// The last thing a function does is another function: it returns straight to our caller.
template <class... A>
void tail(void (*fn)(void), A... a) { detail::args(a...); fn(); }
template <class... A>
void tail(const Frame &frame, void (*fn)(void), A... a) { detail::args(a...); frame.leave(); fn(); }
template <class... A>
void tail_at(int32_t fn, A... a) { detail::args(a...); g_ee.r[2].sd[0] = fn; ee_call(static_cast<uint32_t>(fn)); }
template <class... A>
void tail_at(const Frame &frame, int32_t fn, A... a) { detail::args(a...); frame.leave(); g_ee.r[2].sd[0] = fn; ee_call(static_cast<uint32_t>(fn)); }

// A field behind the car records of a race setup, which moved when the grid grew past twenty (src/battle_layout.h kSetup*).
inline int32_t setup_fix(int32_t a) { return static_cast<int32_t>(eod_setup_fix(static_cast<uint32_t>(a))); }
// How much of a race setup to clear: `native` bytes, more when it is one of those that grew with the grid.
inline int32_t setup_bytes(uint32_t setup, int32_t native) { return native + (eod_setup_is_wd(setup) ? static_cast<int32_t>(EOD_SETUP_GROWTH) : 0); }
// Native drawing code around some calls (src/render_trace.cpp, native_texture_upload.cpp, native_effects_imm.cpp,
// arcade_mod_badges.cpp) looks up a value of the caller where the original kept it: register n. It is there while this lives.
struct Shown {
    int reg;
    uint64_t before;
    explicit Shown(int n) : reg(n), before(g_ee.r[n].ud[0]) {}
    Shown(int n, int32_t v) : Shown(n) { *this = v; }
    ~Shown() { g_ee.r[reg].ud[0] = before; }
    void operator=(int32_t v) { g_ee.r[reg].sd[0] = v; }
    Shown(const Shown &) = delete;
    Shown &operator=(const Shown &) = delete;
};
struct ShownNum {
    int reg;
    uint32_t before;
    ShownNum(int n, Num v) : reg(n), before(g_ee.fpr[n].u) { g_ee.fpr[n].f = v.v; }
    ~ShownNum() { g_ee.fpr[reg].u = before; }
    ShownNum(const ShownNum &) = delete;
    ShownNum &operator=(const ShownNum &) = delete;
};
// The same for the place a function was called from, which it kept in its frame.
inline void show_return(const Frame &frame, int32_t at) {
#ifndef DECOMP_PARITY_TEST  // the test drops a round in which a port touches a place of saved registers
    i32(frame.sp + at) = static_cast<int32_t>(frame.home);
#else
    (void)frame, (void)at;
#endif
}
// One turn of a loop that waits for something an interrupt changes: lets the next interrupt in.
inline void wait_turn() { ee_idle_poll(); }
// The function keeps a race setup at the bottom of its stack frame: while it lives, setup_fix() knows it.
struct SetupOwner {
    uint32_t setup;
    explicit SetupOwner(int32_t at) : setup(static_cast<uint32_t>(at)) { eod_setup_enter(setup); }
    ~SetupOwner() { eod_setup_leave(setup); }
    SetupOwner(const SetupOwner &) = delete;
    SetupOwner &operator=(const SetupOwner &) = delete;
};
inline int32_t at_most(uint32_t n, int32_t most) { return static_cast<int32_t>(n) > most ? most : static_cast<int32_t>(n); }
// The drawn car behind an entry of the original table of twenty; cars past it live in src/visual_car_list.cpp.
inline int32_t visual_car(int32_t entry) { return static_cast<int32_t>(eod_visual_car_slot_read(static_cast<uint32_t>(entry))); }

}  // namespace decomp_lang
