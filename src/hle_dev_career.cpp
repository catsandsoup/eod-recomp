// hle_dev_career.cpp - developer shortcut: EOD_CAREER_EVE=<Eve index> runs that Eve of the
// loaded Career (CareerDoEve, 0x2DDC08) right where the Career driver (0x112298) would start the
// free-roam drive (0x2D58E8), as if the player had just driven into the Eve. Once per run; when
// the Eve ends the game carries on with the normal free roam. Off unless the variable is set.
#include "match_hooks.h"
#include "core/cpu.h"
#include "core/engine.h"
#include "core/memory.h"
#include "funcs.h"
#include "session_start.h"
#include "battle_layout.h"
#include "match_rules.h"
#include "mutator_hooks.h"
#include "netplay_car.h"
#include "netplay_hooks.h"

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <string>

extern "C" {
void port_002D58E8(void);
void eod_paintkit_restore_all(void);
}

extern "C" void f_002D58E8(void) {
    static bool env_done = false;
    // EOD_CAREER_EVE=<n>, eve=<n> in EOD_DIRECT_START, or resettable PendingCareerWarp::target_eve.
    const char *text = std::getenv("EOD_CAREER_EVE");
    const SessionRequest *warp_req = career_warp_request();
    PendingCareerWarp &pending = career_warp_state();
    int target_eve = -1;
    if (pending.target_eve >= 0) {
        target_eve = pending.target_eve;
        pending.target_eve = -1;
    } else if (!env_done && ((text && *text) || (warp_req && warp_req->eve >= 0))) {
        env_done = true;
        target_eve = (warp_req && warp_req->eve >= 0) ? warp_req->eve
                                                      : static_cast<int>(std::strtoul(text, nullptr, 0));
    }
    if (target_eve >= 0) {
        const uint32_t eve = static_cast<uint32_t>(target_eve);
        ee_w32(0x004AAFC8, eve);  // chosen Eve (read by 0x2E2F28)
        ee_w32(0x004AAFCC, 1);    // its "chosen" flag (set by 0x2E2F38)
        constexpr uint32_t kEveCount = 0x003C4CF4u, kEves = 0x003C4D08u, kEveStride = 0x84u;
        if (eve < ee_r32(kEveCount)) {
            auto read_str = [](uint32_t addr, size_t max_len) {
                std::string s;
                while (addr && addr < EE_RAM_SIZE && s.size() < max_len) {
                    const char c = static_cast<char>(ee_r8(addr++));
                    if (!c) break;
                    s.push_back(c);
                }
                return s;
            };
            const uint32_t rec = kEves + eve * kEveStride;
            std::string track = read_str(rec + 8u, 32u);
            if (track.empty()) track = read_str(rec + 0x28u, 40u);
            if (!track.empty()) eod::engine::request_track(track);
        }
        std::fprintf(stderr, "[CAREER_EVE] entering Eve %u\n", eve);
        const EEState saved = g_ee;
        port_002D58E8();
        eod_paintkit_restore_all();
        g_ee = saved;
        const EEState saved_eve = g_ee;
        g_ee.r[4].ud[0] = eve;
        f_002DDC08();
        g_ee = saved_eve;
        std::fprintf(stderr, "[CAREER_EVE] Eve %u returned to the Career driver\n", eve);
    }
    port_002D58E8();
    eod_paintkit_restore_all();
}

// EOD_BATTLE_END_AFTER=<updates>: after that many Battle updates (0x167D58, once per frame) the second participant
// is given the winning score (a lead of match_rules::kill_target(), which 0x167D58 turns into the finished state), so a headless run
// reaches the end-of-event path without playing a match. Developer only.
#include "decomp_battle_ai.h"

extern "C" void f_00201938(void);   // BattlePublishFinalStandings(ranking, count, flags)

static void finish_battle(uint32_t master, const std::vector<uint32_t> &places) {
    const uint32_t count = std::min<uint32_t>(ee_r32(master + battle_layout::kCount), static_cast<uint32_t>(places.size()));
    for (uint32_t i = 0; i < count; ++i) ee_w32(master + battle_layout::kRanking + 4 * i, places[i]);
    ee_w32(master + 4, 2);
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = master + battle_layout::kRanking; g_ee.r[5].ud[0] = count; g_ee.r[6].ud[0] = 0;
    f_00201938();
    g_ee = saved;
}

// Battle Royale is over when one car is left. Its order is the order the cars went out in, not the kills.
static void royale_update(uint32_t master, const netplay::SlotMask &eligible) {
    if (ee_r32(master + 4) != 1 || (netplay_hooks::chicken_authority && netplay_hooks::chicken_authority() == 0)) return;   // a guest waits for the host
    const uint32_t count = std::min<uint32_t>(ee_r32(master + battle_layout::kCount), battle_layout::kCapacity);
    netplay::SlotMask running;
    for (uint32_t slot = 0; slot < count; ++slot) {
        const uint32_t car = netplay_car::car_of_slot(slot);
        const bool dead = ee_r32(master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride + 4) != 0;
        netplay::slot_set(running, slot, car && !dead && !netplay::slot_in(mutator_hooks::hud.eliminated_mask, slot) && ee_r32(car + 0x1BE8) < 10 && netplay::slot_in(eligible, slot));
    }
    if (!mutator_hooks::royale.update(running)) return;
    const auto order = mutator_hooks::royale.places(count);
    const std::vector<uint32_t> places(order.begin(), order.begin() + count);
    finish_battle(master, places);
    std::fprintf(stderr, "[battle] last car running: slot %u of %u, match finished\n", places[0], count);
}

extern "C" void f_00167D58(void) {
    static long updates = 0;
    static const char *text = std::getenv("EOD_BATTLE_END_AFTER");
    if (text && *text && ee_r32(arg_u32(0) + 4) == 1 && ++updates == std::atol(text)) {
        const uint32_t master = arg_u32(0);
        ee_w32(master + 0x460 + 0x50 * 1, ee_r32(master + 0x468 + 0x50 * 1) + match_rules::kill_target());
        std::fprintf(stderr, "[BATTLE_END] gave participant 1 a winning lead after %ld updates\n", updates);
    }
    const uint32_t master = arg_u32(0);
    netplay::SlotMask eligible = netplay_hooks::eligible_battle_slots ? netplay_hooks::eligible_battle_slots() : netplay::SlotMask().set();
    if (match_hooks::over) {   // a match of our own judges: no number of kills wins it, its end is the end
        if (match_hooks::over() && ee_r32(master + 4) == 1) finish_battle(master, match_hooks::places());
        eligible.reset();
    }
    if (mutator_hooks::infection.on) {   // the engine judges; a guest never gets there and waits for the host
        if (mutator_hooks::infection.over && ee_r32(master + 4) == 1) finish_battle(master, mutator_hooks::infection.places);
        eligible.reset();
    }
    if (mutator_hooks::last_car_wins) { royale_update(master, eligible); eligible.reset(); }   // no number of kills wins it
    if (eligible.all() || ee_r32(master + 4) != 1) { eod_battle_00167D58(); return; }

    // Only the host's eligible competitors may trigger a native victory. Keep
    // client combat/HUD updates running, including temporary deaths and respawns.
    const uint32_t count = ee_r32(master + battle_layout::kCount);
    std::array<uint32_t, battle_layout::kCapacity> saved_kills{};
    netplay::SlotMask masked;
    for (uint32_t slot = 0; slot < count && slot < saved_kills.size(); ++slot) {
        if (netplay::slot_in(eligible, slot)) continue;
        const uint32_t record = master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride;
        const uint32_t kills = ee_r32(record + 0x0C), penalties = ee_r32(record + 0x14);
        if (static_cast<int32_t>(kills - penalties) < match_rules::kill_target()) continue;
        saved_kills[slot] = kills;
        masked[slot] = true;
        ee_w32(record + 0x0C, penalties + match_rules::kill_target() - 1);
    }
    eod_battle_00167D58();
    for (uint32_t slot = 0; slot < saved_kills.size(); ++slot) {
        if (netplay::slot_in(masked, slot)) ee_w32(master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride + 0x0C,
                              saved_kills[slot]);
    }
}
