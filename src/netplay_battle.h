#pragma once

#include "battle_layout.h"
#include "netplay_wire.h"
#include <array>

namespace netplay {

struct BattleLife {
    uint32_t kills = 0, deaths = 0, penalties = 0;
    bool dead = false;
    uint32_t spawn_tick = 0;
    netplay_car::State spawn{};
};

struct BattleFrame {
    uint32_t tick = 0;
    std::array<BattleLife, battle_layout::kCapacity> seats{};
};

inline void put_battle_frame(Writer &w, const BattleFrame &frame, size_t count) {
    w.u32(frame.tick);
    w.u8(count);
    for (size_t i = 0; i < count; ++i) {
        const auto &s = frame.seats[i];
        w.u32(s.kills); w.u32(s.deaths); w.u32(s.penalties); w.u8(s.dead);
        w.u8(s.spawn_tick != 0);
        if (s.spawn_tick) put_car(w, i, s.spawn_tick, s.spawn);
    }
}

inline bool get_battle_frame(Reader &r, size_t count, BattleFrame &out) {
    BattleFrame frame;
    frame.tick = r.u32();
    if (!frame.tick || r.u8() != count || !count || count > frame.seats.size()) return false;
    for (size_t i = 0; i < count; ++i) {
        auto &s = frame.seats[i];
        s.kills = r.u32(); s.deaths = r.u32(); s.penalties = r.u32();
        unsigned dead = r.u8(), spawned = r.u8();
        if (dead > 1 || spawned > 1 || s.kills > INT32_MAX || s.deaths > INT32_MAX || s.penalties > INT32_MAX) return false;
        s.dead = dead != 0;
        if (spawned) {
            uint8_t slot;
            if (!get_car(r, slot, s.spawn_tick, s.spawn) || slot != i || !s.spawn_tick ||
                s.spawn_tick > frame.tick || !s.deaths) return false;
        }
    }
    if (!r.ok || r.p != r.e) return false;
    out = frame;
    return true;
}

constexpr size_t kMaxBattleSeatsPerPacket = 14;

struct BattleFramePage {
    uint32_t tick = 0;
    uint8_t total_count = 0;
    uint8_t page = 0;
    uint8_t pages = 0;
    uint8_t start = 0;
    uint8_t count = 0;
    std::array<BattleLife, kMaxBattleSeatsPerPacket> seats{};
};

inline uint8_t battle_frame_page_count(size_t count) {
    return count ? static_cast<uint8_t>((count + kMaxBattleSeatsPerPacket - 1) / kMaxBattleSeatsPerPacket) : 0;
}

inline void put_battle_frame_page(Writer &w, const BattleFrame &frame, size_t total_count, uint8_t page) {
    const uint8_t pages = battle_frame_page_count(total_count);
    const size_t start = static_cast<size_t>(page) * kMaxBattleSeatsPerPacket;
    const size_t end = start < total_count ? std::min(total_count, start + kMaxBattleSeatsPerPacket) : start;
    w.u32(frame.tick);
    w.u8(static_cast<uint32_t>(total_count));
    w.u8(page);
    w.u8(pages);
    w.u8(static_cast<uint32_t>(start));
    w.u8(static_cast<uint32_t>(end - start));
    for (size_t i = start; i < end; ++i) {
        const auto &s = frame.seats[i];
        w.u32(s.kills); w.u32(s.deaths); w.u32(s.penalties); w.u8(s.dead);
        w.u8(s.spawn_tick != 0);
        if (s.spawn_tick) put_car(w, static_cast<uint8_t>(i), s.spawn_tick, s.spawn);
    }
}

inline bool get_battle_frame_page(Reader &r, size_t expected_total, BattleFramePage &out) {
    BattleFramePage p{};
    p.tick = r.u32();
    const uint32_t total = r.u8(), pg = r.u8(), pg_count = r.u8(), start = r.u8(), count = r.u8();
    if (!r.ok || !p.tick || total != expected_total || !total || total > battle_layout::kCapacity) return false;
    const uint8_t expected_pages = battle_frame_page_count(total);
    if (pg_count != expected_pages || pg >= pg_count) return false;
    const size_t expected_start = static_cast<size_t>(pg) * kMaxBattleSeatsPerPacket;
    const size_t expected_count = std::min(static_cast<size_t>(total) - expected_start, kMaxBattleSeatsPerPacket);
    if (start != expected_start || count != expected_count) return false;
    for (size_t k = 0; k < count; ++k) {
        auto &s = p.seats[k];
        s.kills = r.u32(); s.deaths = r.u32(); s.penalties = r.u32();
        const unsigned dead = r.u8(), spawned = r.u8();
        if (dead > 1 || spawned > 1 || s.kills > INT32_MAX || s.deaths > INT32_MAX || s.penalties > INT32_MAX) return false;
        s.dead = dead != 0;
        if (spawned) {
            uint8_t slot = 0;
            if (!get_car(r, slot, s.spawn_tick, s.spawn) || slot != static_cast<uint8_t>(start + k) ||
                !s.spawn_tick || s.spawn_tick > p.tick || !s.deaths) return false;
        }
    }
    if (!r.ok || r.p != r.e) return false;
    p.total_count = static_cast<uint8_t>(total);
    p.page = static_cast<uint8_t>(pg);
    p.pages = static_cast<uint8_t>(pg_count);
    p.start = static_cast<uint8_t>(start);
    p.count = static_cast<uint8_t>(count);
    out = p;
    return true;
}

}  // namespace netplay
