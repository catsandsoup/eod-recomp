#pragma once
// Per-car bit set shared by netplay, mutators and the lobby: one bit per grid slot, sized by
// battle_layout::kMaxCars (no fixed 16/32-player cap). Wire form: kSlotMaskBytes bytes, slot 0 = bit 0
// of the first byte. Writer/Reader are any type with u8() (netplay::Writer/Reader).
#include <bitset>
#include <cstddef>
#include <cstdint>
#include "battle_layout.h"

namespace netplay {
constexpr size_t kMaxSlotBits = battle_layout::kMaxCars;
// Slot ids, AI counts and the AI "fill" sentinel travel as u8 (0xFE/0xFF are reserved markers).
static_assert(kMaxSlotBits <= 0xFD, "slot ids are u8 on the wire; widen them before raising kMaxCars past 253");
using SlotMask = std::bitset<kMaxSlotBits>;
constexpr size_t kSlotMaskBytes = (kMaxSlotBits + 7) / 8;

inline bool slot_in(const SlotMask &m, size_t slot) { return slot < m.size() && m[slot]; }
inline void slot_set(SlotMask &m, size_t slot, bool on = true) { if (slot < m.size()) m[slot] = on; }
// Low 64 bits (tests, trace logs).
inline uint64_t slot_mask_low64(const SlotMask &m) {
    uint64_t v = 0;
    for (size_t i = 0; i < m.size() && i < 64; ++i) if (m[i]) v |= uint64_t(1) << i;
    return v;
}
inline SlotMask slot_mask_from64(uint64_t v) {
    SlotMask m;
    for (size_t i = 0; i < m.size() && i < 64; ++i) m[i] = (v >> i) & 1u;
    return m;
}
template <class W> inline void put_slot_mask(W &w, const SlotMask &m) {
    for (size_t b = 0; b < kSlotMaskBytes; ++b) {
        uint32_t byte = 0;
        for (size_t k = 0; k < 8 && b * 8 + k < m.size(); ++k) if (m[b * 8 + k]) byte |= 1u << k;
        w.u8(byte);
    }
}
// Fails (returns false) when a bit above kMaxSlotBits is set.
template <class Rd> inline bool get_slot_mask(Rd &r, SlotMask &m) {
    m.reset();
    bool ok = true;
    for (size_t b = 0; b < kSlotMaskBytes; ++b) {
        const uint32_t byte = r.u8();
        for (size_t k = 0; k < 8; ++k) {
            if (!(byte & (1u << k))) continue;
            if (b * 8 + k < m.size()) m[b * 8 + k] = true; else ok = false;
        }
    }
    return ok;
}
}  // namespace netplay
