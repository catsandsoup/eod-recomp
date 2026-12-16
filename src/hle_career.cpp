// hle_career.cpp - Career unlocks (docs/CAREER_UNLOCKS.md): native Career functions wrapped so the
// whole Career is open from the start. Every wrapper does nothing unless its [Cheats] setting is on
// (all on by default), and none changes damage or physics values. The per-frame money / rank / gate
// patches are in game_patches.cpp (game_patches_vblank).
#include "battle_layout.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <atomic>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#include "core/config.h"
#include "career_upgrades.h"
#include "core/cpu.h"
#include "core/eodsave.h"
#include "core/host_file.h"
#include "core/log.h"
#include "core/memory.h"
#include "decomp_career_garage.h"
#include "funcs.h"
#include "hle_career.h"
#include "hle_showroom.h"
#include "platform/platform.h"

extern "C" {
void f_002E0F10_orig(void);
void f_002E5758_orig(void);
void decomp_car_can_take_damage(void);  // 0x18AAD0 as readable C++ (src/decomp_vehicle_control.cpp)
void f_001741C0_orig(void);
void decomp_car_set_throttle(void);     // 0x18AA70 as readable C++ (src/decomp_vehicle_control.cpp)
void decomp_car_set_brake(void);        // 0x18AA68 as readable C++ (src/decomp_vehicle_control.cpp)
void f_003702F0_orig(void);
void f_00370608_orig(void);
void f_0036E9C0_orig(void);
void f_00370DD8_orig(void);
void f_0016F4E8_orig(void);
void f_0016F748_orig(void);
void f_002E2420_orig(void);
void f_0012BEB8_orig(void);
}

namespace {

// ---- Career state (see docs/CAREER_UNLOCKS.md)
const uint32_t kCDBRes = 0x3D9394;        // pointer: +0 rank (zero-based, 0 = champion)
const uint32_t kEventWord = 0x3CF19C;   // the running event: 0x8000226 in the free-roam world
const uint32_t kASChassisList = 0x3D93B8; // 8-byte records: name pointer, price
const uint32_t kASChassisCount = 0x3D93BC;
const uint32_t kASCarList = 0x3D93C0;     // 0x14-byte records: +0 index, +4 vehicle, +8 price, +0xC chassis name
const uint32_t kASCarCount = 0x3D93C4;
const uint32_t kShopSlots = 0x4AB130;     // the five dealer slots: indices into ASCarList
const uint32_t kShopCount = 0x3D93D0;     // 5
const uint32_t kVehicleTable = 0x003CBEE4; // pointer to 0x54-byte vehicle records
const uint32_t kVehicleCount = 0x00439704; // vehicle count
const uint32_t kOwnedCarList = 0x004AB0E0; // owned car records (0x14 bytes each, +4 = vehicle_id)

bool sane(uint32_t p, uint32_t span) { return p && !(p & 3) && p <= EE_RAM_SIZE - span; }
bool sane_str(uint32_t p) { return p != 0 && p < EE_RAM_SIZE - 64; }
bool same_chassis_name(uint32_t a, uint32_t b) {
    if (a == b) return true;
    if (!sane_str(a) || !sane_str(b)) return false;
    return std::strcmp(reinterpret_cast<const char *>(ee_ptr(a)),
                       reinterpret_cast<const char *>(ee_ptr(b))) == 0;
}
bool is_drivable_non_trailer(uint32_t veh_id, uint32_t flags) {
    return veh_id != 0 && (flags & 1u) == 0 && (veh_id < 400u || veh_id > 413u);
}

// ---- dealer ---------------------------------------------------------------------------------
// The native dealer offers five cars picked by wealth tier and chance. With AllCars the five
// slots are filled from one list of every chassis in the shop (cheapest first, Phantom and the
// Cup car included). Every visit (every build of the Homebase hub menu, which asks for the stock)
// shows the next page. L2/R2, L1/R1, Q/E, 1/3, or Left/Right cycle pages live on the Buy screen;
// entering Homebase also advances to the next page. Yard cars stay from lot load;
// off-page selections focus the yard bay smoothly without triggering the native get_slot_for_car panic.
int s_page = 0;            // current page of the dealer list
int s_variant = 0;         // paint job rotation, so every ASCarList entry shows up over time
std::atomic<int> s_dealer_frames{0};   // vblanks since the dealer's selection callback (f_003702F0) last ran
std::atomic<bool> s_banner_due{true};   // say once per visit which page this is
int s_pages = 0;                       // pages of the dealer list, for the banner
bool s_visited = false;                // a first visit shows the first page

struct Offer {
    uint32_t index;   // ASCarList index
    uint32_t vehicle; // vehicle number
};

void append_all_drivable_vehicles_to_ascarlist() {
    const uint32_t cars = ee_r32(kASCarList);
    uint32_t ncar = ee_r32(kASCarCount);
    if (!sane(cars, 0x14 * 512) || ncar > 512) return;
    const uint32_t vtable = ee_r32(kVehicleTable);
    const uint32_t vcount = ee_r32(kVehicleCount);
    if (vcount == 0 || vcount > 4096 || !sane(vtable, vcount * 0x54)) return;

    for (uint32_t vi = 0; vi < vcount && ncar < 512; ++vi) {
        const uint32_t v = vtable + vi * 0x54;
        const uint32_t veh_id = ee_r32(v + 4);
        const uint32_t flags = ee_r32(v + 0x44);
        if (!is_drivable_non_trailer(veh_id, flags)) continue;

        bool exists = false;
        for (uint32_t j = 0; j < ncar; ++j) {
            if (ee_r32(cars + 0x14 * j + 4) == veh_id) {
                exists = true;
                break;
            }
        }
        if (exists) continue;

        const uint32_t car_class = ee_r32(v + 0x40);
        uint32_t price = 1500u;
        if (car_class == 0) price = 500u;
        else if (car_class == 1) price = 1500u;
        else if (car_class == 2) price = 3000u;
        else price = 5000u;

        const uint32_t dst = cars + 0x14 * ncar;
        ee_w32(dst + 0x00, ncar);
        ee_w32(dst + 0x04, veh_id);
        ee_w32(dst + 0x08, price);
        ee_w32(dst + 0x0C, v + 8);
        ee_w32(dst + 0x10, car_class);
        ncar++;
    }
    ee_w32(kASCarCount, ncar);
}

std::vector<Offer> dealer_catalog() {
    std::vector<Offer> out;
    append_all_drivable_vehicles_to_ascarlist();
    const uint32_t chassis = ee_r32(kASChassisList), nch = ee_r32(kASChassisCount);
    const uint32_t cars = ee_r32(kASCarList), ncar = ee_r32(kASCarCount);
    if (!sane(chassis, 8 * 64) || !sane(cars, 0x14) || nch == 0 || nch > 64 || ncar == 0 || ncar > 512) return out;
    struct Ch { uint32_t name, price; std::vector<uint32_t> idx; };
    std::vector<Ch> ch;
    for (uint32_t i = 0; i < nch; i++) ch.push_back({ee_r32(chassis + 8 * i), ee_r32(chassis + 8 * i + 4), {}});
    for (uint32_t i = 0; i < ncar; i++) {
        const uint32_t name = ee_r32(cars + 0x14 * i + 0xC);
        bool matched = false;
        for (Ch &c : ch) {
            if (same_chassis_name(c.name, name)) {
                c.idx.push_back(i);
                matched = true;
                break;
            }
        }
        if (!matched && sane_str(name)) {
            ch.push_back({name, ee_r32(cars + 0x14 * i + 8), {i}});
        }
    }
    std::stable_sort(ch.begin(), ch.end(), [](const Ch &a, const Ch &b) { return a.price < b.price; });
    for (const Ch &c : ch) {
        if (c.idx.empty()) continue;
        const uint32_t i = c.idx[(size_t)s_variant % c.idx.size()];
        out.push_back({i, ee_r32(cars + 0x14 * i + 4)});
    }
    return out;
}

void fill_dealer(uint32_t out) {
    const std::vector<Offer> cat = dealer_catalog();
    if (cat.empty()) return;
    const int n = (int)cat.size();
    const int pages = (n + 4) / 5;
    s_page = ((s_page % pages) + pages) % pages;
    for (int i = 0; i < 5; i++) {
        const Offer &o = cat[(size_t)((s_page * 5 + i) % n)];
        ee_w32(kShopSlots + 4 * i, o.index);
        if (out) ee_w32(out + 4 * i, o.vehicle);
    }
    ee_w32(kShopCount, 5);
    s_pages = pages;
    s_banner_due.store(true);
    static int logged;
    if (logged++ < 12)
        LOG(LOG_CORE, "career dealer: page %d/%d (%d cars): %u %u %u %u %u", s_page + 1, pages, n,
            ee_r32(kShopSlots), ee_r32(kShopSlots + 4), ee_r32(kShopSlots + 8), ee_r32(kShopSlots + 12),
            ee_r32(kShopSlots + 16));
}

static bool s_buyscreen_active = false;
static int s_queued_page_delta = 0;
static bool s_page_turned = false;          // the list menu was ended by a page turn, not by a choice
constexpr uint32_t kMenuDone = 0x004A1AC0, kMenuResult = 0x004A1AC4;   // the running menu's done flag and result (MenuRun)

void career_show_page_banner() {
    char text[96];
    if (s_pages > 1)
        std::snprintf(text, sizeof text, "PAGE %d OF %d   Q/E or L1/R1: MORE CARS", s_page + 1, s_pages);
    else
        std::snprintf(text, sizeof text, "DEALER LOT: STOCK UNLOCKED");
    platform_show_hud_banner(text, 3000);
}

}  // namespace

// AutoShopSetAvailable(out[5], mincap): the native pick, then the paged list over it.
extern "C" void f_002E35F0(void) {
    const uint32_t out = g_ee.r[4].uw[0];
    decomp_auto_shop_set_available();
    if (!g_config.career_all_cars) return;
    static const char *start = std::getenv("EOD_CAREER_DEALER_PAGE");  // developer: the first page shown (0-based)
    if (!s_visited && start) s_page = std::atoi(start);
    else if (s_visited) { s_page++; s_variant++; }
    s_visited = true;
    fill_dealer(sane(out, 20) ? out : 0);
}

// The dealer's per-frame selection callback runs only while its car list is on screen.
extern "C" void f_003702F0(void) {
    s_dealer_frames.store(0);
    if (s_queued_page_delta != 0 && s_pages > 1 && s_buyscreen_active) {
        s_page = ((s_page + s_queued_page_delta) % s_pages + s_pages) % s_pages;
        s_queued_page_delta = 0;
        s_variant++;
        fill_dealer(0);
        s_banner_due.store(true);
        career_show_page_banner();
        // Show the new page now: end the list menu as if a row had been chosen. The Buy screen then asks
        // DealerBuySelected (wrapped below), which answers "nothing bought" for a page turn, and the screen's
        // own loop rebuilds the list from the dealer stock just written.
        s_page_turned = true;
        ee_w32(kMenuResult, 0);
        ee_w32(kMenuDone, 1);
    }
    s_queued_page_delta = 0;
    f_003702F0_orig();
}

// DealerBuySelected: the trade / pay flow for the highlighted car. A page turn is not a purchase.
extern "C" void f_00370608(void) {
    if (s_page_turned) {
        s_page_turned = false;
        g_ee.r[2].ud[0] = 0;
        return;
    }
    f_00370608_orig();
}

// dealer Buy screen: pass-through to native MenuRun loop without stack tampering
extern "C" void f_0036E9C0(void) {
    s_buyscreen_active = true;
    f_0036E9C0_orig();
    s_buyscreen_active = false;
}

// home: get_buy_slot_for_car(home, car) - maps car index (5..9 on page 1, 10..14 on page 2)
// to buy slot 0..4 without asserting on off-page cars (Panic 0x00331DF0).
extern "C" void f_0016F748(void) {
    const uint32_t home = g_ee.r[4].uw[0];
    const uint32_t car_num = g_ee.r[5].uw[0];
    if (sane(home, 0x4D0)) {
        for (uint32_t i = 0; i < 5; i++) {
            if (ee_r32(home + 0x4BC + 4 * i) == car_num) {
                g_ee.r[2].sd[0] = (int64_t)(int32_t)i;
                return;
            }
        }
    }
    uint32_t slot = (car_num >= 5) ? ((car_num - 5) % 5) : (car_num % 5);
    g_ee.r[2].sd[0] = (int64_t)(int32_t)slot;
}

// HomebaseGetSlotForCar(car) - looks up Homebase instance at 0x003CDA04 and maps car to slot
extern "C" void f_0016F4E8(void) {
    const uint32_t car_num = g_ee.r[4].uw[0];
    const uint32_t home = ee_r32(0x003CDA04);
    if (sane(home, 0x4D0)) {
        for (uint32_t i = 0; i < 5; i++) {
            if (ee_r32(home + 0x4BC + 4 * i) == car_num) {
                g_ee.r[2].sd[0] = (int64_t)(int32_t)i;
                return;
            }
        }
    }
    uint32_t slot = (car_num >= 5) ? ((car_num - 5) % 5) : (car_num % 5);
    g_ee.r[2].sd[0] = (int64_t)(int32_t)slot;
}

// dealer get_slot_for_car: maps vehicle to yard slot or UI slot without panicking
extern "C" void f_00370DD8(void) {
    const uint32_t vehicle_id = g_ee.r[4].uw[0];
    const uint32_t yard_table = ee_r32(0x00495D80);
    const uint32_t yard_count = sane(yard_table, battle_layout::kCarMgrSize)
        ? ee_r32(yard_table + battle_layout::kCarMgrCounters + 4) : 0;
    for (uint32_t i = 0; i < yard_count && i < battle_layout::kMaxCars; i++) {
        const uint32_t entry = yard_table + i * battle_layout::kCarMgrStride;
        if (sane(entry, 0x124) && ee_r32(entry + 0x120) == vehicle_id) {
            f_00370DD8_orig();
            return;
        }
    }
    // Car is on another dealer page and not spawned as a physical yard model:
    // Focus the bay corresponding to the UI selection without asserting.
    uint32_t sel = ee_r32(0x004DD388 + 0x280);
    if (sel >= 5) sel = 0;
    uint32_t slot = (yard_count > 0) ? (sel % yard_count) : sel;
    g_ee.r[2].sd[0] = (int64_t)(int32_t)(slot % 5);
}

// dealer buy -> drive-out: handles off-page purchases without passing -1 to f_001767B8/f_0016F478
extern "C" void f_002E2420(void) {
    const uint32_t vehicle_id = g_ee.r[4].uw[0];
    const uint32_t yard_table = ee_r32(0x00495D80);
    const uint32_t yard_count = sane(yard_table, battle_layout::kCarMgrSize)
        ? ee_r32(yard_table + battle_layout::kCarMgrCounters + 4) : 0;
    for (uint32_t i = 0; i < yard_count && i < battle_layout::kMaxCars; i++) {
        const uint32_t entry = yard_table + i * battle_layout::kCarMgrStride;
        if (sane(entry, 0x124) && ee_r32(entry + 0x120) == vehicle_id) {
            f_002E2420_orig();
            return;
        }
    }

    // Off-page purchase: vehicle is not spawned in CarMgr yard.
    // Activate the newly bought car from the owned list and exit Sweeny's Garage cleanly.
    const uint64_t saved_ra = g_ee.r[31].ud[0];
    f_002E1BB0();  // CareerGetGarageCarCount
    const int32_t owned_count = (int32_t)g_ee.r[2].sd[0];
    int32_t owned_slot = -1;
    for (int32_t i = 0; i < owned_count && i < 16; i++) {
        if (ee_r32(kOwnedCarList + 0x14 * (uint32_t)i + 4) == vehicle_id) {
            owned_slot = i;
            break;
        }
    }
    if (owned_slot >= 0) {
        f_002E23A8();
        g_ee.r[4].sd[0] = (int64_t)owned_slot;
        f_002E2318();
    }
    f_0016F480();
    g_ee.r[31].ud[0] = saved_ra;
}

// Career Mode Eve vehicle eligibility: allow all drivable non-trailer cars in non-car-locked Eves
extern "C" void f_0012BEB8(void) {
    const uint32_t veh = g_ee.r[4].uw[0];
    const uint32_t eve_rec = g_ee.r[5].uw[0];
    const uint64_t saved_a0 = g_ee.r[4].ud[0];
    const uint64_t saved_a1 = g_ee.r[5].ud[0];
    const uint64_t saved_ra = g_ee.r[31].ud[0];

    f_002DE250();
    const bool in_career = (g_ee.r[2].uw[0] != 0);

    if (in_career && sane(eve_rec, 0x80) && ee_r32(eve_rec + 0x7C) == 0 && sane(veh, 0x54)) {
        const uint32_t veh_id = ee_r32(veh + 4);
        const uint32_t flags = ee_r32(veh + 0x44);
        if (is_drivable_non_trailer(veh_id, flags)) {
            g_ee.r[31].ud[0] = saved_ra;
            g_ee.r[2].sd[0] = 1;
            return;
        }
    }

    g_ee.r[4].ud[0] = saved_a0;
    g_ee.r[5].ud[0] = saved_a1;
    g_ee.r[31].ud[0] = saved_ra;
    f_0012BEB8_orig();
}

// ---- Eves, gates, Troy's Place -----------------------------------------------------------
// The Eve rank window [max_rank, min_rank]: f_002E5200(rank, i) is true when Eve record i is open at
// this rank. The Eve screen lists the open Eves in record order (easiest first) but shows four of them,
// so with OpenCareer an Eve is open when its native window says so OR it has not been played yet (result
// byte 0xFF at CDBRes + 0x118 + Eve): the screen offers the first four Eves not played yet, whatever the
// rank, and finishing one brings the next up. With every Eve played they are all open again (replay).
// Every other caller (the refill of the four open Eves, the "new Eves" count) sees the same. career_eves.val
// is untouched.
bool eve_unplayed(uint32_t record) {
    const uint32_t res = ee_r32(kCDBRes), recs = 0x4AB158;
    if (!sane(res, 0x1C0) || record >= ee_r32(0x4AB150) || record > 64) return true;
    const uint32_t eve = ee_r32(recs + 12 * record);
    return eve >= 40 || ee_r8(res + 0x118 + eve) == 0xFF;
}

extern "C" void f_002E5200(void) {
    const uint32_t record = g_ee.r[5].uw[0];
    decomp_career_check_eve_rank_gate();
    if (!g_config.career_open || g_ee.r[2].sd[0]) return;
    bool any_unplayed = false;
    for (uint32_t i = 0, n = ee_r32(0x4AB150); i < n && i < 64 && !any_unplayed; i++) any_unplayed = eve_unplayed(i);
    g_ee.r[2].sd[0] = !any_unplayed || eve_unplayed(record) ? 1 : 0;
}

// Home challenges (Troy's Place, T.J.'s): rep_required (record + 0x2C) is the reputation a
// challenge asks for; none is asked for with OpenCareer. Records are 0x44 bytes at a2.
extern "C" void f_002E5758(void) {
    const uint32_t count = g_ee.r[4].uw[0], base = g_ee.r[6].uw[0], max = g_ee.r[7].uw[0];
    f_002E5758_orig();
    if (!g_config.career_open || !sane(count, 4) || !sane(base, 0x44)) return;
    const uint32_t n = ee_r32(count);
    if (n > max || n > 256) return;
    for (uint32_t i = 0; i < n; i++) ee_w32(base + 0x44 * i + 0x2C, 0);
}

// ---- rank ------------------------------------------------------------------------------------
// New rank after an Eve (native: rank - 6 + place, and 0 = champion when it is won at rank 1).
// With CareerRank the player stays on the list: never below 1.
extern "C" void f_002E6C78(void) {
    decomp_career_update_rank_after_eve();
    const uint32_t res = ee_r32(kCDBRes);
    if (!g_config.career_rank || !sane(res, 4) || (int32_t)ee_r32(res) < 1) return;
    if ((int32_t)g_ee.r[2].sd[0] < 1) g_ee.r[2].sd[0] = 1;
}

// The Career screens show rank + 1 (stored 1 -> "2nd"). With CareerRank the screens that only
// display the rank (return addresses below: the ones that follow the call with the "st/nd/th"
// suffix function f_002E2A70) see 0, so the player reads 1st. Game logic gets the real value.
// Developer probe (EOD_CAREER_TRACE): from the free-roam HUD's rank call (guest context, once a second) asks the
// native "can this car be damaged" test (f_0018AAD0) about every world car and logs the answers.
static void can_damage_probe() {
    static int calls;
    if (++calls % 60 != 0 || calls > 60 * 12) return;
    const uint32_t n = ee_r32(0x48522C);
    if (n < 1 || n > (int)battle_layout::kMaxCars) return;
    const EEState saved = g_ee;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t car = ee_r32(battle_layout::kParticipantTable + 4 * i);
        if (!sane(car, 0x270)) continue;
        g_ee.r[4].ud[0] = car;
        decomp_car_can_take_damage();
        const int result = (int)g_ee.r[2].sd[0];
        const uint32_t drv = ee_r32(car + 0x260);
        LOG(LOG_CORE, "[CAN_DAMAGE_PROBE] call=%d car#%u %08x id=%x driver=%08x -> %d event_word=%08x", calls, i, car,
            ee_r32(car + 0x1E0), drv, result, ee_r32(kEventWord));
    }
    g_ee = saved;
}

extern "C" void f_002E0F10(void) {
    static const bool probe = std::getenv("EOD_CAREER_TRACE") != nullptr;
    if (probe && g_ee.r[31].uw[0] == 0x170DDC) can_damage_probe();
    f_002E0F10_orig();
    if (!g_config.career_rank || (int32_t)g_ee.r[2].sd[0] != 1) return;
    static const uint32_t kDisplay[] = {0x36A7AC, 0x36A7B4, 0x36AD54, 0x36AD5C, 0x36B11C, 0x36B124, 0x36B780, 0x36B788,
                                        0x36BC7C, 0x36BC84, 0x36C858, 0x36C860, 0x382DA8, 0x382DB0, 0x383164, 0x38316C,
                                        0x170DDC /* the free-roam HUD */, 0x372CB4 /* "You are ranked" */, 0x3716B0 /* Eve list */};
    const uint32_t ra = g_ee.r[31].uw[0];
    for (uint32_t a : kDisplay)
        if (ra == a) { g_ee.r[2].sd[0] = 0; return; }
}

// ---- cars -------------------------------------------------------------------------------------
// Depreciation of a car being sold or traded in. With FreeSwap there is none (full refund).
extern "C" void f_002E3BC8(void) {
    if (g_config.career_free_swap) {
        g_ee.r[2].sd[0] = 0;
        return;
    }
    decomp_career_calc_depreciation();
}

// "Used Value" of an owned car (slot in a0): the native sale price is 90 % of the price paid
// (record + 8 of the owned-car list at 0x4AB0E0, 0x14 bytes each). FreeSwap pays the whole price.
extern "C" void f_002E3E70(void) {
    const uint32_t slot = g_ee.r[4].uw[0];
    if (g_config.career_free_swap && slot < 8) {
        g_ee.r[2].sd[0] = (int32_t)ee_r32(0x4AB0E0 + 0x14 * slot + 8);
        return;
    }
    decomp_career_get_used_value();
}

// ---- challengers ------------------------------------------------------------------------------
extern "C" void f_0018AAD0(void) {
    const uint32_t car = g_ee.r[4].uw[0];
    decomp_car_can_take_damage();
    static const bool trace = std::getenv("EOD_CAREER_TRACE") != nullptr;
    if (trace && sane(car, 0x270) && ee_r32(car + 0x1E0) != 0) {
        static int logged;
        const uint32_t drv = ee_r32(car + 0x260);
        if (logged++ < 400)
            LOG(LOG_CORE, "[CAN_DAMAGE] car=%08x id=%x driver=%08x -> %d", car, ee_r32(car + 0x1E0), drv,
                (int)g_ee.r[2].sd[0]);
    }
}

// Native f_001741C0 returns 1 when the Career free-roam / Highway challenge state machine
// (*(int32_t*)0x3CDA24) is active (!= 6). In f_0018AAD0 (can_damage, RA = 0x18AB2C) that 1
// enables collision damage in Career free roam; in f_0018CA98 (collision deformation and damage,
// RA = 0x18D3F8 and RA = 0x18D7EC) that same 1 clamps car->damage (car + 0x1BEC) back to 0.9f
// (0x3F666666) and skips the instant-wreck path so free-roam cars never die.
// With KillableChallengers on, returning 0 at those two call sites for any non-player car
// (car in $s2 = R[18], car + 0x1E0 != 0x50) lets Highway and Malt Shop challengers reach 1.0f
// damage and wreck while keeping the player's car from softlocking free roam.
extern "C" void f_001741C0(void) {
    const uint32_t ra = g_ee.r[31].uw[0];
    const uint32_t car = g_ee.r[18].uw[0];
    f_001741C0_orig();
    if (!g_config.career_killable || !g_ee.r[2].ud[0]) return;
    if ((ra == 0x0018D3F8 || ra == 0x0018D7EC) && sane(car, 0x1C00) && ee_r32(car + 0x1E0) != 0x50) {
        g_ee.r[2].ud[0] = 0;
    }
}

// A wrecked challenger stops. With KillableChallengers a Highway / Malt Shop challenger can reach 100 %
// damage, but its free-roam driver keeps steering it along its route to the race start. The car's
// controls are set through CarSetThrottle (0x18AA70, car + 0x1B70) and CarSetBrake (0x18AA68,
// car + 0x1B74), value in $f12: for a wrecked non-player car in Career free roam the throttle is held at
// 0 and the brake at full, so it rolls to a stop where it died, like a wrecked car in a race.
namespace {
bool wrecked_freeroam_ai(uint32_t car) {
    if (!g_config.career_killable || ee_r32(kEventWord) != 0x8000226u) return false;
    if (!sane(car, 0x1C00) || ee_r32(car + 0x1E0) == 0x50) return false;
    const uint32_t bits = ee_r32(car + 0x1BEC);
    float damage; std::memcpy(&damage, &bits, 4);
    const uint32_t state = ee_r32(car + 0x1BE8);
    return damage >= 1.0f || (state >= 0xA && state <= 0xC);
}
}  // namespace

extern "C" void f_0018AA70(void) {  // CarSetThrottle(car, $f12)
    if (wrecked_freeroam_ai(g_ee.r[4].uw[0])) FPR[12].f = 0.0f;
    decomp_car_set_throttle();
}
extern "C" void f_0018AA68(void) {  // CarSetBrake(car, $f12)
    if (wrecked_freeroam_ai(g_ee.r[4].uw[0])) FPR[12].f = 1.0f;
    decomp_car_set_brake();
}

// ---- per-frame (game_patches_vblank) ----------------------------------------------------------
namespace {
const uint32_t kCareerSave = 0x3D9384;  // pointer: +0 non-zero while a Career is active
const uint32_t kCDBupgr = 0x3D9398;     // pointer: +4 money
const uint32_t kRankGates = 0x41EFF8;   // {80th, 50th, champion}: stored rank thresholds
const uint32_t kFreeRoamEvent = 0x8000226;
const int32_t kMoneyFloor = 10000;      // the dearest car (Rocket) costs $10,000
}  // namespace

// Developer probes (docs/CAREER_UNLOCKS.md, "Challengers"): EOD_CAREER_TRACE logs the native damage test and the
// event word; EOD_CAREER_CRASH_TEST=<world car index of an AI> (after a Jump To TJ's) drives the player at it.
// Developer probe (EOD_CAREER_CRASH_TEST=<world car index of an AI>): in Career free roam, throws the
// player's car at that AI car and logs what each car's damage state does. Off unless the variable is set.
static float rf(uint32_t a) { uint32_t v = ee_r32(a); float f; std::memcpy(&f, &v, 4); return f; }
static void wf(uint32_t a, float f) { uint32_t v; std::memcpy(&v, &f, 4); ee_w32(a, v); }
static void crash_probe() {
    static const char *text = std::getenv("EOD_CAREER_CRASH_TEST");
    if (!text) return;
    static int frame;
    frame++;
    const uint32_t n = ee_r32(0x48522C);
    if (n < 2 || n > (int)battle_layout::kMaxCars) return;
    const uint32_t target = ee_r32(battle_layout::kParticipantTable + 4 * (uint32_t)std::atoi(text));
    uint32_t player = 0;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t c = ee_r32(battle_layout::kParticipantTable + 4 * i);
        if (sane(c, 0x1C34) && ee_r32(c + 0x1E0) == 0x50) player = c;
    }
    if (!sane(target, 0x1C34) || !player) return;
    // Close enough (after a jump to TJ's): drive at the target for a second and a half.
    const float dx = rf(target + 0x88) - rf(player + 0x88), dz = rf(target + 0x90) - rf(player + 0x90);
    const float dist = std::sqrt(dx * dx + dz * dz);
    static int started;
    if (!started && dist < 60.0f && frame > 120) started = frame;
    if (started && frame < started + 90) {
        wf(player + 0x104, 30.0f * dx / dist); wf(player + 0x108, 0.0f); wf(player + 0x10C, 30.0f * dz / dist);
    }
    if ((started && frame >= started - 5 && frame <= started + 300 && frame % 6 == 0) || frame % 120 == 0)
        LOG(LOG_CORE, "[CRASH_PROBE] f=%d dist=%.1f target pos=%.1f,%.1f,%.1f vel=%.2f health=%.3f id=%x | player pos=%.1f,%.1f,%.1f vel=%.1f health=%.3f",
            frame, dist, rf(target + 0x88), rf(target + 0x8C), rf(target + 0x90), rf(target + 0x104), rf(target + 0x1BEC),
            ee_r32(target + 0x1E0), rf(player + 0x88), rf(player + 0x8C), rf(player + 0x90), rf(player + 0x104), rf(player + 0x1BEC));
}

void career_vblank(uint16_t pressed) {
    if (s_buyscreen_active || s_dealer_frames.load() < 10) {
        // L1/R1 or L2/R2 (Q/E and 1/3 on the keyboard). Left/Right belong to the game: they switch Buy / Sell / Drive.
        if (pressed & (PAD_R2 | PAD_R1)) {
            s_queued_page_delta = 1;
        } else if (pressed & (PAD_L2 | PAD_L1)) {
            s_queued_page_delta = -1;
        }
    }
    // the idle state: the Career's free-roam world (event word 0x8000226; a race or Battle has another value)
    const uint32_t event = ee_r32(kEventWord);
    const bool idle = event == kFreeRoamEvent;
    static const bool trace = std::getenv("EOD_CAREER_TRACE") != nullptr;
    if (trace) {
        static uint32_t last_event = 0xFFFFFFFF, last_mode = 0xFFFFFFFF;
        const uint32_t mode = ee_r32(0x3C4C04);
        if (event != last_event || mode != last_mode) {
            LOG(LOG_CORE, "[CAREER_STATE] event=%08x mode=%x dealer_frames=%d", event, mode, s_dealer_frames.load());
            last_event = event; last_mode = mode;
        }
    }
    if (idle) crash_probe();
    // Developer probe (EOD_CAREER_WRECK_TEST=<frame>): at that free-roam frame every AI car is set to 100 % damage;
    // each AI car's speed is logged every second afterwards (a wrecked challenger should roll to a stop).
    if (idle) {
        static const char *wt = std::getenv("EOD_CAREER_WRECK_TEST");
        static int f;
        if (wt && ++f >= std::atoi(wt)) {
            const uint32_t n = ee_r32(0x48522C);
            for (uint32_t i = 0; n <= battle_layout::kMaxCars && i < n; i++) {
                const uint32_t c = ee_r32(battle_layout::kParticipantTable + 4 * i);
                if (!sane(c, 0x1C34) || ee_r32(c + 0x1E0) == 0x50) continue;
                if (f == std::atoi(wt)) wf(c + 0x1BEC, 1.0f);
                if ((f - std::atoi(wt)) % 60 == 0)
                    LOG(LOG_CORE, "[WRECK_TEST] t=%ds car %u speed=%.2f damage=%.2f throttle=%.2f brake=%.2f", (f - std::atoi(wt)) / 60, i,
                        std::sqrt(rf(c + 0x104) * rf(c + 0x104) + rf(c + 0x10C) * rf(c + 0x10C)), rf(c + 0x1BEC), rf(c + 0x1B70), rf(c + 0x1B74));
            }
        }
    }
    showroom_update_camera(1.0f / 60.0f);
    showroom_update_turntable(1.0f / 60.0f);
    // the dealer's car list is on screen (its callback ran within the last few vblanks): say which page it is
    if (g_config.career_all_cars && s_dealer_frames.fetch_add(1) < 4 && s_banner_due.exchange(false))
        career_show_page_banner();
    // The rank gate table (data in the executable's image, read by f_002E27F8 / f_002E2838): the
    // Upgrades and the Time Challenges ask for rank 80th, the dealer's full stock and Highway for
    // 50th, the champion lock-out for 1st. All open with OpenCareer; the champion entry stays 0.
    static const uint32_t kNative[2] = {79, 49}, kOpen[2] = {99, 99};
    const uint32_t *want = g_config.career_open ? kOpen : kNative;
    if (ee_r32(kRankGates) != want[0]) ee_w32(kRankGates, want[0]);
    if (ee_r32(kRankGates + 4) != want[1]) ee_w32(kRankGates + 4, want[1]);

    if (!idle) return;
    if (g_config.career_killable) {
        // If the active Highway challenger (0x3CDA78 -> entry+8 = car_idx) is wrecked while the
        // challenge prompt is waiting or showing (state 0 or 1 at 0x3CDA24), retire the prompt
        // (state 6) so a wrecked car never offers a race.
        const int32_t hwy_state = (int32_t)ee_r32(0x3CDA24);
        const uint32_t entry = ee_r32(0x3CDA78);
        if ((hwy_state == 0 || hwy_state == 1) && sane(entry, 12)) {
            const uint32_t idx = ee_r32(entry + 8);
            if (idx < battle_layout::kMaxCars) {
                const uint32_t car = ee_r32(battle_layout::kParticipantTable + 4 * idx);
                if (sane(car, 0x1C00) && rf(car + 0x1BEC) >= 1.0f) ee_w32(0x3CDA24, 6);
            }
        }
    }
    const uint32_t save = ee_r32(kCareerSave);
    if (!sane(save, 4) || !ee_r32(save)) return;  // no Career active
    if (g_config.career_money) {
        const uint32_t up = ee_r32(kCDBupgr);
        if (sane(up, 0x10) && (int32_t)ee_r32(up + 4) < kMoneyFloor) ee_w32(up + 4, (uint32_t)kMoneyFloor);
    }
    if (g_config.career_rank) {
        const uint32_t res = ee_r32(kCDBRes);
        if (sane(res, 4) && (int32_t)ee_r32(res) > 1) ee_w32(res, 1);
    }
}

// ---- Choose Eve (area 2 of the Career free roam) ---------------------------------------------
// 0x3711E8 ChooseEve (called by the area menu 0x369DB8 for area 2 and the Career main menu 0x36A368 state 1)
// replaced natively. Retail state graph (all retail screens, never shown now):
//   0x3711E8: clears 0x3E5B54; career won (0x2E27F8(2): rank tier 2 reached) -> note 0x385C40(4), returns 0.
//   -500 Eve list 0x3712D0: eligible Eves = career Eve entries i < 0x2E5238() (record 0x2E52B8(i) = 0x4AB158 + 12i,
//        +0 Eve index) passing the rank gate 0x2E5200(rank, i) (OpenCareer = all); names 0x125558(eve) + 0x28;
//        list kept in 0x4DD6D8 (count 0x4DDAA8). Pick -> -502, Back -> -1 (returns 0), Details -> -501 (0x3724C8 info).
//   -502 Enter/Back 0x3721D0 -> 0x372000 (camera fly-by 0x1D2DC8, menu 0x36D5D0): Enter = 0x372160(eve):
//        0x2E2F38 (chosen Eve 0x4AAFC8, chosen flag 0x4AAFCC, 0x3D93A4 = 1) + 0x2E0D50 (career "new" marks
//        0xFE -> 0xFF at save +0x140..+0x16F); returns 1 (the Career driver then runs CareerDoEve). Back -> -500.
// No money, unlock or save change happens here; the Eve itself (CareerDoEve 0x2DDC08) does those.
// Now: the Unified UI CAREER tab lists the same Eves (unified_results::eve_pick_*) and the game waits for it.
#include "../runtime/ui/results_screen.h"
extern "C" {
void f_002E27F8(void);
void f_002E5238(void);
void f_002E52B8(void);
void f_002E5200(void);
void f_00125558(void);
void f_00372160(void);
void f_002E2EC8(void);  // current garage slot
void f_002E2ED8(void);  // set current garage slot
void f_002E4280(void);  // garage record (0x14 bytes, +4 vehicle)
void f_0012A460(void);  // VehicleInfoGetById (+0x08 name)
void f_0035C3F8(void);  // FrameWaitVblank
}

namespace {
uint32_t guest_call(void (*fn)(void), uint32_t a0, uint32_t a1 = 0) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0;
    g_ee.r[5].ud[0] = a1;
    g_ee.r[31].ud[0] = 0;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}
std::string guest_str(uint32_t a, size_t max) {
    std::string s;
    while (a && a < EE_RAM_SIZE && s.size() < max) {
        const char c = (char)ee_r8(a++);
        if (!c) break;
        s.push_back(c);
    }
    return s;
}
}  // namespace

// Opens a pick in the Unified UI and holds the game until the player answers (-1 = back).
int unified_pick(const unified_results::PickScreen &screen) {
    unified_results::eve_pick_open(screen);
    int id = -1;
    while (!unified_results::eve_pick_take(id)) {
        g_ee.r[31].ud[0] = 0;
        f_0035C3F8();  // the overlay draws the CAREER tab and holds the game until the player answers
    }
    return id;
}

extern "C" void f_003711E8(void) {
    ee_w32(0x003E5B54, 0);
    unified_results::PickScreen eves;
    eves.title = "CHOOSE EVE";
    eves.back_label = "BACK TO FREE ROAM";
    eves.back_help = "Leave Choose Eve and keep driving.";
    if (guest_call(f_002E27F8, 2)) {
        eves.note = "CAREER WON: NO EVES LEFT";
    } else {
        const uint32_t rank = guest_call(f_002E0F10, 0);
        const uint32_t entries = guest_call(f_002E5238, 0);
        uint32_t listed = 0;
        for (uint32_t i = 0; i < entries; ++i) {
            const uint32_t rec = guest_call(f_002E52B8, i);
            if (!guest_call(f_002E5200, rank, i)) continue;
            const int eve = (int)ee_r32(rec);
            if (listed < 41) ee_w32(0x004DD6D8 + 4 * listed, (uint32_t)eve);
            ++listed;
            const uint32_t info = guest_call(f_00125558, (uint32_t)eve);
            const std::string track = guest_str(info + 0x08, 32);
            eves.options.push_back({eve, guest_str(info + 0x28, 40), "[ ENTER EVE ]",
                                    "Enter this Eve at " + track + ". Its field is drawn once and raced for every event."});
        }
        ee_w32(0x004DDAA8, std::min<uint32_t>(listed, 41));
    }
    for (;;) {
        std::fprintf(stderr, "[CAREER] Choose Eve: %zu Eves listed in the Unified UI\n", eves.options.size());
        const int eve = unified_pick(eves);
        if (eve < 0) {
            std::fprintf(stderr, "[CAREER] Choose Eve: back to free roam\n");
            g_ee.r[2].sd[0] = 0;
            return;
        }
        // "Drive which car?" (0x36C0E8, retail 4 rows): every garage car (GarageExpansion up to 16).
        unified_results::PickScreen cars;
        cars.title = "DRIVE WHICH CAR?";
        cars.back_label = "BACK TO EVE LIST";
        cars.back_help = "Choose a different Eve.";
        const int current = (int)guest_call(f_002E2EC8, 0);
        const int count = (int)guest_call(f_002E1BB0, 0);
        for (int slot = 0; slot < count; ++slot) {
            const uint32_t vehicle = ee_r32(guest_call(f_002E4280, (uint32_t)slot) + 4);
            const std::string name = guest_str(guest_call(f_0012A460, vehicle) + 0x08, 32);
            cars.options.push_back({slot, name, slot == current ? "[ DRIVING ]" : "[ DRIVE ]", "Race this Eve in your " + name + "."});
        }
        const int slot = unified_pick(cars);
        if (slot < 0) continue;
        if (slot != current) {  // 0x36CEC8: make it the driven car (0x2E2ED8) and swap the free-roam body (0x2E2420)
            const uint32_t vehicle = ee_r32(guest_call(f_002E4280, (uint32_t)slot) + 4);
            guest_call(f_002E2ED8, (uint32_t)slot);
            const EEState saved = g_ee;
            g_ee.r[4].ud[0] = vehicle;
            g_ee.r[5].ud[0] = 1;
            g_ee.r[6].ud[0] = 0;
            g_ee.r[31].ud[0] = 0;
            f_002E2420();
            g_ee = saved;
        }
        std::fprintf(stderr, "[CAREER] Choose Eve: Eve %d chosen, garage slot %d\n", eve, slot);
        guest_call(f_00372160, (uint32_t)eve);  // 0x2E2F38 + 0x2E0D50, as the retail Enter
        g_ee.r[2].sd[0] = 1;
        return;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Native Career save. The hub's Save (0x382380) runs the pre-save copies 0x369838 (garage cars -> CDB upgrades, loop
// 0x36A058) and 0x2E0138 (play time, upgrades + standings -> Crer), then the card manager 0x338C70, whose WidgetWindow
// dialogs are gone. This runs the copies and the writer 0x338F88's body directly: every registered section (table
// 0x4B2620 x 0x14 {tag, version, data, size, callback}, count 0x3DC870; the callback gets 3 before and 4 after its
// copy) after the 0x90-byte "HSCM" header {magic, 3, 0x90, payload size, checksum, count, {tag, version, size} x n},
// written to the card file the loader 0x338850 reads. Extended garage slots go to the card's eod_garage_ext.dat.
extern "C" {
void f_002DD718(void);  // vehicle id -> vehicle info
void f_002DD5B8(void);  // (info, out): the car's 0x2A0-byte upgrades record
void f_002E1638(void);  // (slot, record) -> CDB upgrades slot (4 slots of 0x300)
void f_002E0138(void);  // play time, upgrades and standings into the Crer section
void f_00338850_orig(void);
}
std::string mc_port_dir(int port);  // runtime/iop/mc.cpp

namespace {
constexpr uint32_t kCareer = 0x003D9384;       // Crer section data (career struct), 0 outside a Career
constexpr uint32_t kSections = 0x004B2620, kSectionCount = 0x003DC870, kSectionStride = 0x14;
constexpr uint32_t kSaveMagic = 0x4D435348, kSaveVersion = 3, kSaveHeader = 0x90, kSaveMaxSections = (0x90 - 0x18) / 0xC;
constexpr int kNativeGarageSlots = 4;          // CDB upgrades slots 0x2E1638 writes (extended slots live in career_upgrades)
const char *const kSaveName = "BASLUS-20910DRIVEN";

std::string card_save_dir() { return mc_port_dir(0) + "/" + kSaveName; }

// Guest call with a scratch buffer of `bytes` carved below the caller's stack.
uint32_t guest_call_buf(void (*fn)(void), uint32_t a0, uint32_t bytes, uint32_t *buf) {
    const EEState saved = g_ee;
    const uint32_t base = (g_ee.r[29].uw[0] - bytes - 0x40) & ~0x3Fu;
    *buf = base;
    g_ee.r[29].ud[0] = base - 0x100;
    g_ee.r[4].ud[0] = a0;
    g_ee.r[5].ud[0] = base;
    g_ee.r[31].ud[0] = 0;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}

void section_callback(uint32_t fn, uint32_t phase) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = phase;
    g_ee.r[31].ud[0] = 0;
    ee_call(fn);
    g_ee = saved;
}
}  // namespace

bool career_save_now(std::string &message) {
    if (!ee_r32(kCareer)) { message = "No Career is running."; return false; }
    const uint32_t count = ee_r32(kSectionCount);
    if (count == 0 || count > kSaveMaxSections) { message = "Career save data is not ready."; return false; }
    // 0x36A058 for the native slots (with GarageExpansion 0x2E1BB0 counts up to 16; 0x2E1638 holds 4).
    const int cars = std::min<int>((int)guest_call(f_002E1BB0, 0), kNativeGarageSlots);
    for (int slot = 0; slot < cars; ++slot) {
        const uint32_t info = guest_call(f_002DD718, ee_r32(guest_call(f_002E4280, (uint32_t)slot) + 4));
        uint32_t record = 0;
        guest_call_buf(f_002DD5B8, info, 0x2D0, &record);
        // the record stays below the stack top for the copy: 0x2E1638 reads it at once
        const EEState saved = g_ee;
        g_ee.r[29].ud[0] = record - 0x100;
        g_ee.r[4].ud[0] = (uint32_t)slot;
        g_ee.r[5].ud[0] = record;
        g_ee.r[31].ud[0] = 0;
        f_002E1638();
        g_ee = saved;
    }
    guest_call(f_002E0138, 0);

    std::vector<uint8_t> file(kSaveHeader, 0);
    auto put = [&](size_t off, uint32_t v) { std::memcpy(&file[off], &v, 4); };
    put(0x00, kSaveMagic);
    put(0x04, kSaveVersion);
    put(0x08, kSaveHeader);
    put(0x14, count);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t s = kSections + i * kSectionStride;
        const uint32_t data = ee_r32(s + 8), size = ee_r32(s + 12), cb = ee_r32(s + 16);
        if (!data || size > EE_RAM_SIZE || data > EE_RAM_SIZE - size) { message = "Career save data is not ready."; return false; }
        put(0x18 + i * 0xC, ee_r32(s));
        put(0x1C + i * 0xC, ee_r32(s + 4));
        put(0x20 + i * 0xC, size);
        if (cb) section_callback(cb, 3);
        file.insert(file.end(), g_ram + data, g_ram + data + size);
        if (cb) section_callback(cb, 4);
    }
    put(0x0C, (uint32_t)(file.size() - kSaveHeader));
    put(0x10, eodsave_checksum(file.data() + kSaveHeader, file.size() - kSaveHeader));

    const std::string dir = card_save_dir();
    std::error_code ec;
    std::filesystem::create_directories(host_path(dir), ec);
    const std::string path = dir + "/" + kSaveName, tmp = path + ".tmp";
    FILE *f = host_fopen(tmp.c_str(), "wb");
    bool ok = f && std::fwrite(file.data(), 1, file.size(), f) == file.size();
    if (f) ok = std::fclose(f) == 0 && ok;
    if (ok) {
        std::filesystem::rename(host_path(tmp), host_path(path), ec);
        ok = !ec;
    }
    if (!ok) {
        std::filesystem::remove(host_path(tmp), ec);
        message = "Could not write the Career save to the Memory Card.";
        LOG(LOG_CORE, "[CAREER] save failed: %s", path.c_str());
        return false;
    }
    if (!eod::Garage_SaveExtendedSlots(dir)) {
        message = "Career saved, but the extended garage could not be written.";
        return false;
    }
    LOG(LOG_CORE, "[CAREER] saved %zu bytes (%u sections, money %d) to %s", file.size(), count,
        (int32_t)ee_r32(ee_r32(kCareer) + 0x84), path.c_str());
    message = "Career saved to Memory Card.";
    return true;
}

// Memory card load (0x338850 -> 1 when the save was read): the extended garage slots come from the same folder.
extern "C" void f_00338850(void) {
    f_00338850_orig();
    if (g_ee.r[2].uw[0]) {
        const uint32_t v0 = g_ee.r[2].uw[0];
        eod::Garage_LoadExtendedSlots(card_save_dir());
        g_ee.r[2].ud[0] = v0;
    }
}
