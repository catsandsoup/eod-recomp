// hle_career.cpp - Career unlocks (docs/CAREER_UNLOCKS.md): native Career functions wrapped so the
// whole Career is open from the start. Every wrapper does nothing unless its [Cheats] setting is on
// (all on by default), and none changes damage or physics values. The per-frame money / rank / gate
// patches are in game_patches.cpp (game_patches_vblank).
#include "mod_cars.h"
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
#include "career_saves.h"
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
#include "mutator_hooks.h"
#include "native_save.h"
#include "platform/pad_script.h"
#include "platform/platform.h"
#include "session_start.h"

extern "C" {
void port_002E0F10(void);
void port_002E5758(void);
void decomp_car_can_take_damage(void);  // 0x18AAD0 as readable C++ (src/decomp_vehicle_control.cpp)
void port_001741C0(void);
void decomp_car_set_throttle(void);     // 0x18AA70 as readable C++ (src/decomp_vehicle_control.cpp)
void decomp_car_set_brake(void);        // 0x18AA68 as readable C++ (src/decomp_vehicle_control.cpp)
void port_003702F0(void);
void port_00370608(void);
void port_0036E9C0(void);
void port_003698E8(void);
void port_0016FF70(void);
void port_0012BEB8(void);
}

static float rf(uint32_t a);
static void wf(uint32_t a, float f);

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
        if (!is_drivable_non_trailer(veh_id, flags) || mod_cars::driver(veh_id)) continue;  // added cars stay out of Career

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

// The garage list (0x4AB0E0, 0x14-byte records, +4 vehicle; count CDBupgr +0xC).
bool owned_vehicle(uint32_t veh) {
    const uint32_t cdb = ee_r32(0x3D9398);
    const uint32_t n = sane(cdb, 0x10) ? ee_r32(cdb + 0xC) : 0;
    for (uint32_t i = 0; i < n && i < 16; i++)
        if (ee_r32(kOwnedCarList + 0x14 * i + 4) == veh) return true;
    return false;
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
        // The paint shown rotates per visit; a paint the player already owns is skipped, so every lot car has a
        // vehicle number of its own (DealerGetSlotForCar 0x370DD8 and the buy 0x2E2420 find the car by it).
        for (size_t k = 0; k < c.idx.size(); k++) {
            const uint32_t i = c.idx[((size_t)s_variant + k) % c.idx.size()];
            const uint32_t veh = ee_r32(cars + 0x14 * i + 4);
            if (owned_vehicle(veh)) continue;
            out.push_back({i, veh});
            break;
        }
    }
    return out;
}

void fill_dealer(uint32_t out, const std::vector<Offer> &cat) {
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

// ---- the dealer lot ---------------------------------------------------------------------------
// Every car the dealer list can show stands on the lot as a whole car of its own, so buying it is the native buy
// (0x2E2420 finds the lot car by vehicle number and puts the player in it) and its .car resources are loaded for
// the paint shop, Home and races. The Homebase world is built from a DAVMap (HomebaseBuildMenu 0x3698E8: n +0,
// drivers +4, m +0x244, vehicles +0x248): participants 0..4 Home challengers, 5..9 the five for-sale bays
// (home +0x4BC = their participant numbers, bay spots home +0xCC + 0x30 * bay), then the garage cars. With AllCars
// every other catalog car is appended after the garage and parked in rows behind the bays (HomeSpawnLocation
// 0x16FF70 wrap); a page turn swaps the page's five cars into the bays (HomePlaceCar 0x171110) and the cars they
// replace into the spots they leave, and points home +0x4BC at them.
constexpr uint32_t kHome = 0x3CDA04;            // Home Driver object while the Career free roam runs
constexpr uint32_t kBayLoc = 0xCC, kBayCars = 0x4BC, kLocStride = 0x30;
struct LotCar {
    Offer offer;
    uint32_t idx;   // participant number
    int spot;       // 0..4 bay, kParked + n parking spot n
};
constexpr int kParked = 100;
std::vector<LotCar> s_lot;      // this Homebase build's lot (bays and parked cars)
uint32_t s_lot_first_parked = 0; // first appended participant
uint32_t s_lot_parked = 0;       // appended participants

uint32_t call_native(void (*fn)(void), uint32_t a0, uint32_t a1, uint32_t a2, uint32_t stack_top) {
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = a0; g_ee.r[5].ud[0] = a1; g_ee.r[6].ud[0] = a2;
    if (stack_top) g_ee.r[29].ud[0] = stack_top;
    fn();
    const uint32_t v0 = g_ee.r[2].uw[0];
    g_ee = saved;
    return v0;
}

// A parking spot as a Home location record (+24 / +32 heading x / z, +36 / +40 / +44 position) written below the
// live EE stack; returns the record address. Rows of eight, 7 m apart, behind the five bays.
uint32_t park_record(uint32_t home, int n) {
    const uint32_t b0 = home + kBayLoc, b4 = home + kBayLoc + 4 * kLocStride;
    const float dx = rf(b4 + 36) - rf(b0 + 36), dz = rf(b4 + 44) - rf(b0 + 44);
    const float len = std::sqrt(dx * dx + dz * dz);
    const float ux = len > 1.0f ? dx / len : 1.0f, uz = len > 1.0f ? dz / len : 0.0f, step = len > 1.0f ? len / 4.0f : 4.6f;
    const float hx = rf(b0 + 24), hz = rf(b0 + 32);
    const float col = (float)(n % 8) - 1.5f, row = (float)(n / 8 + 1) * 7.0f;
    const uint32_t rec = ((g_ee.r[29].uw[0] - 0x200) & ~0xFu);
    for (uint32_t o = 0; o < kLocStride; o += 4) ee_w32(rec + o, 0);
    wf(rec + 24, hx); wf(rec + 32, hz);
    wf(rec + 36, rf(b0 + 36) + ux * step * col - hx * row);
    wf(rec + 40, rf(b0 + 40));
    wf(rec + 44, rf(b0 + 44) + uz * step * col - hz * row);
    return rec;
}

uint32_t spot_record(uint32_t home, int spot) {
    return spot < kParked ? home + kBayLoc + kLocStride * (uint32_t)spot : park_record(home, spot - kParked);
}

// The page's five cars into the bays. A car listed twice (the last page wraps) stays in its first bay.
void lot_show_page() {
    const uint32_t home = ee_r32(kHome);
    if (s_lot.empty() || !sane(home, 0x4D0)) return;
    bool placed[5] = {};
    for (int bay = 0; bay < 5; bay++) {
        const uint32_t want = ee_r32(kShopSlots + 4 * bay);
        LotCar *in = nullptr, *out = nullptr;
        for (LotCar &c : s_lot) {
            if (c.offer.index == want) in = &c;
            if (c.spot == bay) out = &c;
        }
        if (!in || (in->spot < 5 && placed[in->spot])) continue;
        placed[bay] = true;
        if (in == out) continue;
        const int from = in->spot;
        in->spot = bay;
        call_native(f_00171110, home, in->idx, home + kBayLoc + kLocStride * (uint32_t)bay, 0);
        if (out) {
            out->spot = from;
            const uint32_t rec = spot_record(home, from);
            call_native(f_00171110, home, out->idx, rec, from >= kParked ? rec - 0x10 : 0);
        }
        ee_w32(home + kBayCars + 4 * bay, in->idx);
    }
}

// The cars a page turn can show: the lot minus the cars bought this visit.
std::vector<Offer> lot_offers() {
    std::vector<Offer> out;
    for (const LotCar &c : s_lot)
        if (!owned_vehicle(c.offer.vehicle)) out.push_back(c.offer);
    return out;
}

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
    fill_dealer(sane(out, 20) ? out : 0, dealer_catalog());
}

// The dealer's per-frame selection callback runs only while its car list is on screen.
extern "C" void f_003702F0(void) {
    s_dealer_frames.store(0);
    if (s_queued_page_delta != 0 && s_pages > 1 && s_buyscreen_active) {
        s_page = ((s_page + s_queued_page_delta) % s_pages + s_pages) % s_pages;
        s_queued_page_delta = 0;
        fill_dealer(0, s_lot.empty() ? dealer_catalog() : lot_offers());
        lot_show_page();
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
    port_003702F0();
}

// DealerBuySelected: the trade / pay flow for the highlighted car. A page turn is not a purchase.
extern "C" void f_00370608(void) {
    if (s_page_turned) {
        s_page_turned = false;
        g_ee.r[2].ud[0] = 0;
        return;
    }
    port_00370608();
}

// dealer Buy screen: pass-through to native MenuRun loop without stack tampering
extern "C" void f_0036E9C0(void) {
    s_buyscreen_active = true;
    port_0036E9C0();
    s_buyscreen_active = false;
}

// HomebaseBuildMenu(davmap): the native build (five challengers, the five for-sale cars, the garage), then with
// AllCars every other catalog car appended. Each appended car gets an unused driver from the driver table
// (*0x3CBEE0, 0x54-byte records, +4 id; count *0x439700), as the native build does for the lot cars.
extern "C" void f_003698E8(void) {
    const uint32_t map = g_ee.r[4].uw[0];
    port_003698E8();
    s_lot.clear();
    s_lot_parked = 0;
    constexpr uint32_t kDavmapChassisCount = 0x7Cu + battle_layout::kDavmapShift;
    constexpr uint32_t kDavmapChassisBase  = 0x80u + battle_layout::kDavmapShift;
    if (!g_config.career_all_cars || !sane(map, battle_layout::kDavmapSize)) return;
    uint32_t n = ee_r32(map);
    if (n < 10 || n > battle_layout::kSetupCapacity || ee_r32(map + kDavmapChassisCount) != n) return;
    const std::vector<Offer> cat = dealer_catalog();
    for (uint32_t bay = 0; bay < 5; bay++) {
        const uint32_t slot = ee_r32(kShopSlots + 4 * bay);
        for (const Offer &o : cat)
            if (o.index == slot) { s_lot.push_back({o, 5 + bay, (int)bay}); break; }
    }
    const uint32_t drivers = ee_r32(0x3CBEE0), ndrivers = ee_r32(0x439700) - (ee_r32(kVehicleCount) - mod_cars::disc_vehicle_count());  // one driver per added car
    s_lot_first_parked = n;
    for (const Offer &o : cat) {
        if (n >= battle_layout::kSetupCapacity) break;
        bool shown = false;
        for (const LotCar &c : s_lot) shown |= c.offer.vehicle == o.vehicle;
        if (shown) continue;
        uint32_t driver = 0;
        for (uint32_t j = 0; j < ndrivers && j < 1024 && !driver && sane(drivers, 0x54 * (j + 1)); j++) {
            const uint32_t id = ee_r32(drivers + 0x54 * j + 4);
            bool used = false;
            for (uint32_t k = 0; k < n && !used; k++) used = ee_r32(map + 4 + 4 * k) == id;
            if (!used) driver = id;
        }
        if (!driver) break;
        ee_w32(map + 4 + 4 * n, driver);
        ee_w32(map + kDavmapChassisBase + 4 * n, o.vehicle);
        s_lot.push_back({o, n, kParked + (int)s_lot_parked});
        s_lot_parked++;
        n++;
    }
    ee_w32(map, n);
    ee_w32(map + kDavmapChassisCount, n);
    LOG(LOG_CORE, "career dealer: lot of %zu cars (%u parked from participant %u)", s_lot.size(), s_lot_parked, s_lot_first_parked);
}

// DAVMapLoadCustom (0x002E2C20): Malt Shop & Troy's Place save their custom roster via f_002E5E18 -> f_002E2D50
// in the retail 0xF8 DAVMap layout (m @ +0x7C, chassis[30] @ +0x80) at static 0x004AAFDC. Because battle_layout
// expanded DAVMap to kDavmapSize (0x888, m @ +0x444, chassis[] @ +0x448), copying only 0xF8 bytes left the grown
// chassis count/array as uninitialized stack garbage, freezing or crashing Malt Shop / Troy's Place launches.
extern "C" void f_002E2C20(void) {
    const uint32_t dst = g_ee.r[4].uw[0];
    if (!g_ram || ee_r32(0x003D93A0) == 0 || ee_r32(0x004AAFD8) == 0) {
        g_ee.r[2].ud[0] = 0ull;
        return;
    }
    if (!sane(dst, battle_layout::kDavmapSize)) {
        g_ee.r[2].ud[0] = 0ull;
        return;
    }
    constexpr uint32_t kCustomDavmap = 0x004AAFDCu;
    constexpr uint32_t kRetailMax    = 30u;
    constexpr uint32_t kDstChassisCount = 0x7Cu + battle_layout::kDavmapShift;
    constexpr uint32_t kDstChassisBase  = 0x80u + battle_layout::kDavmapShift;
    std::memset(g_ram + dst, 0, battle_layout::kDavmapSize);
    const uint32_t n = std::min<uint32_t>(ee_r32(kCustomDavmap + 0x00u), kRetailMax);
    ee_w32(dst + 0x00u, n);
    for (uint32_t i = 0; i < kRetailMax; ++i)
        ee_w32(dst + 0x04u + i * 4u, ee_r32(kCustomDavmap + 0x04u + i * 4u));
    const uint32_t m = std::min<uint32_t>(ee_r32(kCustomDavmap + 0x7Cu), kRetailMax);
    ee_w32(dst + kDstChassisCount, m);
    for (uint32_t i = 0; i < kRetailMax; ++i)
        ee_w32(dst + kDstChassisBase + i * 4u, ee_r32(kCustomDavmap + 0x80u + i * 4u));
    LOG(LOG_CORE, "career custom roster: relocated DAVMap (n=%u, m=%u) into grown layout at 0x%08X", n, m, dst);
    g_ee.r[2].sd[0] = 1;
}

// HomeSpawnLocation(home, out, participant, kind): the appended lot cars start on their parking spots.
extern "C" void f_0016FF70(void) {
    const uint32_t home = g_ee.r[4].uw[0], out = g_ee.r[5].uw[0], idx = g_ee.r[6].uw[0], kind = g_ee.r[7].uw[0];
    if (kind == 0x50 || idx < s_lot_first_parked || idx >= s_lot_first_parked + s_lot_parked || !sane(home, 0xC04)) {
        port_0016FF70();
        return;
    }
    ee_w32(out + 68, 2);
    const uint32_t rec = park_record(home, (int)(idx - s_lot_first_parked));
    call_native(f_001D94D8, out, rec, 0, rec - 0x10);
    g_ee.r[2].sd[0] = 1;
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
    port_0012BEB8();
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
    port_002E5758();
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
    port_002E0F10();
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
    port_001741C0();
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

static void tmpdbg_dump(const char *why) { // TMPDBG
    const uint32_t mgr = ee_r32(0x495D80), home = ee_r32(0x3CDA04);
    const uint32_t n = sane(mgr, 0x9608) ? ee_r32(mgr + 0x9604) : 0;
    char b[1024]; int o = 0;
    for (uint32_t i = 0; i < n && i < 40; i++) {
        const uint32_t e = mgr + i * 0x12C;
        const uint32_t car = ee_r32(0x9F000 + 4 * i);
        o += std::snprintf(b + o, sizeof b - o, " %u:v%u/%.8s/c%x", i, ee_r32(e + 0x120), (const char *)ee_ptr(e + 0xF8),
                           sane(car, 0x250) ? ee_r32(car + 588) : 0xdead);
        if (o > 900) break;
    }
    LOG(LOG_CORE, "TMPDBG %s ev=%x n=%u player=%d%s", why, ee_r32(kEventWord), n,
        sane(ee_r32(0x495C48), 0x400) ? (int)ee_r32(ee_r32(0x495C48) + 916 + 4 * ee_r32(0x3D1A78)) : -1, b);
    if (sane(home, 0x4D0)) {
        o = 0;
        for (uint32_t a = 0x48C; a <= 0x4CC; a += 4) o += std::snprintf(b + o, sizeof b - o, " %d", (int)ee_r32(home + a));
        LOG(LOG_CORE, "TMPDBG home slots:%s shop: %u %u %u %u %u", b, ee_r32(kShopSlots), ee_r32(kShopSlots + 4),
            ee_r32(kShopSlots + 8), ee_r32(kShopSlots + 12), ee_r32(kShopSlots + 16));
        static int locs; // TMPDBG
        if (locs++ % 2 == 1) {
            const uint32_t bases[] = {0xCC};
            for (uint32_t base : bases) for (uint32_t k = 0; k < 8; k++) {
                const uint32_t r = home + base + 0x30 * k;
                LOG(LOG_CORE, "TMPDBG loc +%x[%u] dir %.2f %.2f pos %.2f %.2f %.2f", base, k, rf(r + 24), rf(r + 32), rf(r + 36), rf(r + 40), rf(r + 44));
            }
            for (uint32_t i = 0; i < n && i < 64; i++) { const uint32_t c = ee_r32(0x9F000 + 4 * i);
                if (sane(c, 0x200)) LOG(LOG_CORE, "TMPDBG car%u pos %.2f %.2f %.2f", i, rf(c + 0x88), rf(c + 0x8C), rf(c + 0x90)); }
        }
    }
    const uint32_t cdb = ee_r32(0x3D9398);
    if (sane(cdb, 0xC68)) {
        o = 0;
        for (uint32_t i = 0; i < 6; i++) o += std::snprintf(b + o, sizeof b - o, " [%u]v%u", i, ee_r32(kOwnedCarList + 0x14 * i + 4));
        LOG(LOG_CORE, "TMPDBG cdb cnt=%u active=%d money=%u owned:%s", ee_r32(cdb + 0xC), (int)ee_r32(0x4AAFD4), ee_r32(cdb + 4), b);
    }
}

void career_vblank(uint16_t pressed) {
    { static int f; static const bool on = std::getenv("EOD_TMPDBG"); if (on && ++f % 300 == 0) tmpdbg_dump("tick"); } // TMPDBG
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

// Opens a pick in the Unified UI and holds the game until the player answers (-1 = explicit back, -2 = cancel/close/unwind).
int unified_pick(const unified_results::PickScreen &screen) {
    const char *headless = std::getenv("EOD_HEADLESS");
    if (headless && headless[0] == '1') {
        return -2;
    }
    unified_results::eve_pick_open(screen);
    int id = -2;
    while (!unified_results::eve_pick_take(id)) {
        if (g_ram && ee_r32(0x003D93A8) != 0) {
            unified_results::eve_pick_answer(-2);
            return -2;
        }
        g_ee.r[31].ud[0] = 0;
        f_0035C3F8();  // the overlay draws the CAREER tab and holds the game until the player answers
    }
    return id;
}

extern "C" void port_003711E8(void);
extern "C" void f_003711E8(void) {
    // Owner override (docs/128_CAR_ACCEPTANCE.md + 2026-12-26): offline Career runs retail ChooseEve natively.
    port_003711E8();
}

// ---------------------------------------------------------------------------------------------------------------------
// Native PC/macOS JSON Career save & load (src/native_save.h/.cpp).
// Replaces all PS2 Memory Card / icon.sys / HSCM binary RPC & modal paths with <user_data_root>/saves/profile.json.
extern "C" {
void f_002DD718(void);  // vehicle id -> vehicle info
void f_002DD5B8(void);  // (info, out): the car's 0x2A0-byte upgrades record
void f_002E1638(void);  // (slot, record) -> CDB upgrades slot (4 slots of 0x300)
void f_002E0138(void);  // play time, upgrades and standings into the Crer section
}

namespace {
constexpr uint32_t kCareer = 0x003D9384;          // Crer section data (career struct), 0 outside a Career
constexpr uint32_t kMcLoadedFlag = 0x004B26F0;    // non-zero when a save is loaded/synced
constexpr uint32_t kMcEnabledFlag = 0x004B26EC;   // non-zero when saves are enabled
constexpr uint32_t kMcNoSpaceFlag = 0x004B26F4;   // non-zero when PS2 card had insufficient space
constexpr int kNativeGarageSlots = 4;             // CDB upgrades slots 0x2E1638 writes (extended slots live in career_upgrades)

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
}  // namespace

bool career_save_now(std::string &message) {
    if (!ee_r32(kCareer)) { message = "No Career is running."; return false; }
    // Guard against saving during CareerEve (race loop active or Eve chosen outside free roam).
    if (ee_r32(0x003CDA04) == 0 && ee_r32(0x003C4C04) == 0x130 &&
        (ee_r32(0x00437BB8) != 0 || (ee_r32(0x003D93A4) != 0 && ee_r32(0x003D93A8) == 0))) {
        message = "Finish or quit the Eve before saving.";
        return false;
    }
    // 0x36A058 for the native slots (with GarageExpansion 0x2E1BB0 counts up to 16; 0x2E1638 holds 4).
    const int cars = std::min<int>((int)guest_call(f_002E1BB0, 0), kNativeGarageSlots);
    for (int slot = 0; slot < cars; ++slot) {
        const uint32_t info = guest_call(f_002DD718, ee_r32(guest_call(f_002E4280, (uint32_t)slot) + 4));
        uint32_t record = 0;
        guest_call_buf(f_002DD5B8, info, 0x2D0, &record);
        // A car that has not been driven or shown this session has a blank live record: keep its saved slot.
        if (eod::DamageIsBlank(static_cast<const uint8_t *>(ee_ptr(record)))) continue;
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

    if (!native_save::save_from_ee()) {
        message = "Could not write the Career save.";
        LOG(LOG_CORE, "[SAVE] career_save_now failed: %s", native_save::profile_path().c_str());
        return false;
    }
    ee_w32(kMcNoSpaceFlag, 0);
    ee_w32(kMcEnabledFlag, 1);
    ee_w32(kMcLoadedFlag, 1);
    LOG(LOG_CORE, "[CAREER] saved native profile (money %d) to %s",
        (int32_t)ee_r32(ee_r32(kCareer) + 0x84), native_save::profile_path().c_str());
    message = "Career saved.";
    return true;
}

// What the player would miss after closing the window: money, cars, parts, rank and Eves. Wear is left out, it changes with every bump.
static uint64_t career_owned() {
    const uint32_t garage = ee_r32(0x003D9398), results = ee_r32(0x003D9394);  // the live blocks, decomp/layout/career_save.h
    uint64_t h = 0xCBF29CE484222325ull;
    const auto add = [&h](uint32_t v) { h = (h ^ v) * 0x100000001B3ull; };
    for (uint32_t at = 4; at < 0x68; at += 4) add(ee_r32(garage + at));                                      // money to parts
    for (int slot = 0; slot < kNativeGarageSlots; ++slot) add(ee_r32(garage + 0x68 + uint32_t(slot) * 0x300));  // which cars
    add(ee_r32(results));                                                                                    // rank
    for (uint32_t at = 0x118; at < 0x170; at += 4) add(ee_r32(results + at));                                // Eves and challenges
    return h;
}

void career_autosave_tick() {
    static uint64_t saved = 0, seen = 0;
    static int still = 0;
    static bool known = false;
    const EEStateKind st = session_ee_state();
    if (!g_ram || !ee_r32(kCareer) || !ee_r32(0x003D9398) || !ee_r32(0x003D9394) || st == EEStateKind::MainMenu || st == EEStateKind::Boot) { known = false; return; }  // a bet race counts as part of it
    if (st != EEStateKind::CareerRoam || pad_script_frame_exact()) { still = 0; return; }
    const uint64_t now = career_owned();
    if (!known) {
        known = true;
        saved = seen = now;
        if (career_saves::current().fresh) ++saved;  // a new Career has no file yet
    }
    still = now == seen ? still + 1 : 0;
    seen = now;
    if (now == saved || still < 90) return;
    saved = now;
    std::string message;
    if (!career_save_now(message)) mutator_hooks::queue_banner("YOUR CAREER COULD NOT BE SAVED. IS THE DISK FULL?", 6000);
}

// 0x00338588 MemCardSystemCheckSpace: native PC/macOS saves have no PS2 card space check.
extern "C" void f_00338588(void) {
    ee_w32(kMcNoSpaceFlag, 0);
}

// 0x003386B8 MemCardAutoLoad: load <user_data_root>/saves/profile.json (auto-migrating valid legacy save once).
extern "C" void f_003386B8(void) {
    ee_w32(kMcNoSpaceFlag, 0);
    ee_w32(kMcEnabledFlag, 1);
    if (native_save::load_into_ee()) {
        ee_w32(kMcLoadedFlag, 1);
        g_ee.r[2].sd[0] = 1;
    } else {
        ee_w32(kMcLoadedFlag, 0);
        g_ee.r[2].sd[0] = 0;
    }
}

// 0x00338850 MemCardLoad: load native JSON profile into EE sections and extended garage.
extern "C" void f_00338850(void) {
    const bool ok = native_save::load_into_ee();
    ee_w32(kMcNoSpaceFlag, 0);
    if (ok) {
        ee_w32(kMcEnabledFlag, 1);
        ee_w32(kMcLoadedFlag, 1);
    }
    g_ee.r[2].sd[0] = ok ? 1 : 0;
}

// 0x00338F88 MemCardSave: snapshot EE sections and extended garage into native JSON profile.
extern "C" void f_00338F88(void) {
    const bool ok = native_save::save_from_ee();
    if (!ok) mutator_hooks::queue_banner("YOUR GAME COULD NOT BE SAVED. IS THE DISK FULL?", 6000);
    ee_w32(kMcNoSpaceFlag, 0);
    if (ok) {
        ee_w32(kMcEnabledFlag, 1);
        ee_w32(kMcLoadedFlag, 1);
    }
    g_ee.r[2].sd[0] = ok ? 1 : 0;
}

// 0x00339A30 MemCardCheckState: 3 = valid profile (or valid migratable legacy save), 2 = none/quarantined.
extern "C" void f_00339A30(void) {
    g_ee.r[2].sd[0] = native_save::has_valid_save() ? 3 : 2;
}

// 0x00339F58 universal funnel for all 11 legacy PS2 Memory Card modals: suppress without calling vtable+16.
extern "C" void f_00339F58(void) {
    LOG(LOG_CORE, "[SAVE] suppressed legacy PS2 memcard modal");
    g_ee.r[2].sd[0] = 0;
}

// 0x0033A110 icon.sys existence/size check: always succeed (PS2 icon.sys retired).
extern "C" void f_0033A110(void) {
    g_ee.r[2].sd[0] = 1;
}
