// game_patches.cpp - values the port keeps in game memory every vblank.
//
// Widescreen: the game has its own display modes (its "display_type"
// setting: 0 normal, 1 widescreen, 2 letterbox), applied by f_0034D328: in
// widescreen the 3D view widens and the HUD and menus are laid out for a
// picture stretched to 16:9. The applied mode is at 0x3DD660 (the Options
// screen's own selection, 0x4A807C, only takes effect through that function).
// AspectRatio=display uses the drawable for projection. Fixed ratios select
// the matching mode, auto follows the retail option, and movies stay 4:3.
//
// EOD_POKE=addr=value,... (hex, 32-bit words) writes arbitrary words every
// vblank (testing patches).
#include "../runtime/core/original_menus.h"
#include "match_hooks.h"
#include "../runtime/core/host_file.h"
#include <atomic>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <vector>

#include "core/config.h"
#include "core/cpu.h"
#include "core/eodsave.h"
#include "netplay_hooks.h"
#include "netplay_impacts.h"
#include "mutator_hooks.h"
#include "special_events.h"
#include "core/log.h"
#include "core/memory.h"
#include "funcs.h"
#include "game_patches.h"
#include "battle_driver.h"
#include "chicken_weapon.h"
#include "decomp_chicken_weapon.h"
#include "netplay_puppet.h"
#include "battle_layout.h"
#include "hle_career.h"
#include "iop/iop.h"
#include "platform/platform.h"
#include "platform/presentation.h"
#include "gs/modern_scene.h"

// The Career unlocks (hle_career.cpp); standalone unit tests that do not link it get this no-op.
__attribute__((weak)) void career_vblank(uint16_t) {}
// Live Link (src/live_link.cpp); standalone unit tests without live_link get no-ops.
extern "C" __attribute__((weak)) void live_link_init() {}
extern "C" __attribute__((weak)) void live_link_pump() {}
extern "C" __attribute__((weak)) void live_link_shutdown() {}

void game_patches_init(const Config &) {
    // Config parameters are accessed directly via g_config
    live_link_init();
}

void game_patches_shutdown() {
    live_link_shutdown();
}

static float ee_rf(uint32_t a) {
    uint32_t v = ee_r32(a);
    float f;
    memcpy(&f, &v, 4);
    return f;
}

static void ee_wf(uint32_t a, float f) {
    uint32_t v;
    memcpy(&v, &f, 4);
    ee_w32(a, v);
}

// Native drivetrain engagement setter (SLUS_209.10:0x0018AA60, car + 0x1B78).
// Provided with weak linkage for standalone unit tests that do not link gen/rec_023.c.
extern "C" __attribute__((weak)) void f_0018AA60(void) {
    uint32_t car = (uint32_t)g_ee.r[4].sd[0];
    if (car && !(car & 3) && car < EE_RAM_SIZE - 0x2000) {
        ee_wf(car + 0x1B78, g_ee.fpr[12].f);
    }
}

extern std::atomic<bool> g_movie_playing;  // hle_movie.cpp

namespace {
// the applied display mode and what f_0034D328 derives from it
const uint32_t kDisplayMode = 0x3DD660;   // 0 normal, 1 widescreen, 2 letterbox
const uint32_t kViewScaleY = 0x3DD65C;    // 1.0, or 0.75 in letterbox
const uint32_t kAspectScale = 0x3DD658;   // 1.0, or 0.75 in widescreen and letterbox
const uint32_t kWideFlag = 0x3DD64C;      // 1 in widescreen
const uint32_t kLetterboxFlag = 0x3DD650; // 1 in letterbox

// A negative value leaves the retail display option in charge. Match Display
// uses the pixel dimensions published by the window thread, including Retina.
int forced_aspect() {
    if (g_config.aspect == "auto" || g_config.aspect == "stretch") return -1;
    return display_aspect(g_config.aspect, presentation::active_drawable());
}

uint32_t fbits(float f) {
    uint32_t u;
    memcpy(&u, &f, 4);
    return u;
}

// What f_0034D328 does with the game's state (without its settings-table
// record and debug message), for switching while the game runs.
void set_mode(int aspect) {
    const bool wide = aspect != 0;
    ee_w32(kDisplayMode, wide);
    ee_w32(kViewScaleY, fbits(1.0f));
    ee_w32(kAspectScale, fbits(projection_x_scale(aspect)));
    ee_w32(kWideFlag, wide);
    ee_w32(kLetterboxFlag, 0);
}

struct Poke {
    uint32_t addr, value;
};

std::vector<Poke> parse_pokes() {
    std::vector<Poke> out;
    const char *s = getenv("EOD_POKE");
    while (s && *s) {
        char *end;
        uint32_t a = (uint32_t)strtoul(s, &end, 16);
        if (*end != '=') break;
        uint32_t v = (uint32_t)strtoul(end + 1, &end, 16);
        out.push_back({a & ~3u, v});
        LOG(LOG_CORE, "EOD_POKE: %08x = %08x every vblank", a & ~3u, v);
        if (*end != ',') break;
        s = end + 1;
    }
    return out;
}
// ---------------------------------------------------------------- car looks
// The game's vehicle table (a vehicle is a model in one paint job): 84-byte
// records of index, id, model name[32], paint texture[16], ..., body colour,
// class. A career car (vehicle 800-929) can be drawn as any other vehicle --
// an Action mode paint job or a special vehicle -- by giving its record the
// other one's contents (from eod.ini [Career] CarLooks, see eodsave.h). The
// career car keeps its id, so its damage, upgrades and price stay its own.
const uint32_t kVehicleTable = 0x3CBEE4;  // pointer to the records
const uint32_t kVehicleCount = 0x439704;
const uint32_t kVehicleSize = 84;

void apply_car_looks() {
    static std::string parsed_from;
    static std::vector<std::pair<int, int>> looks;
    if (g_config.car_looks != parsed_from) {
        parsed_from = g_config.car_looks;
        looks = eodsave_parse_looks(parsed_from);
    }
    uint32_t base = ee_r32(kVehicleTable);
    int32_t n = (int32_t)ee_r32(kVehicleCount);
    if (looks.empty() || !base || n <= 0 || n > 2000) return;
    // the table as the game built it (records are copied from it)
    static uint32_t snap_base;
    static std::vector<uint8_t> pristine;
    if (base != snap_base || pristine.size() != (size_t)n * kVehicleSize) {
        snap_base = base;
        pristine.resize((size_t)n * kVehicleSize);
        ee_read_block(base, pristine.data(), (uint32_t)pristine.size());
    }
    auto find = [&](int id) -> int {
        for (int32_t i = 0; i < n; i++) {
            int32_t v;
            memcpy(&v, &pristine[(size_t)i * kVehicleSize + 4], 4);
            if (v == id) return i;
        }
        return -1;
    };
    for (const auto &l : looks) {
        int host = find(l.first), look = find(l.second);
        if (host < 0 || look < 0) continue;
        // everything but the index and id
        const uint8_t *want = &pristine[(size_t)look * kVehicleSize + 8];
        uint32_t at = base + (uint32_t)host * kVehicleSize + 8;
        uint8_t cur[kVehicleSize - 8];
        ee_read_block(at, cur, sizeof cur);
        if (memcmp(cur, want, sizeof cur) == 0) continue;
        ee_write_block(at, want, sizeof cur);
        static int logged;
        if (logged++ < 8) LOG(LOG_CORE, "career car %d looks like vehicle %d", l.first, l.second);
    }
}

}  // namespace

// The game applies its display mode (at start from its settings, and from the
// Options screen): the forced mode replaces the one asked for.
extern "C" void port_0034D328(void);  // src/decomp/view.cpp
extern "C" void f_0034D328(void) {
    const int aspect = forced_aspect();
    if (aspect >= 0) g_ee.r[4].sd[0] = aspect != 0;
    port_0034D328();
    // The retail setter hardcodes 0.75 for all wide modes. Its vertical
    // scale stays 1.0: only retail letterbox mode reduces both axes.
    if (aspect > 0) ee_w32(kAspectScale, fbits(projection_x_scale(aspect)));
}


// damage_scale from a car's physics.val (DATA/CAR/<model>.car; 8.3 names on the
// disc: Gladiator -> GLADIA_1.CAR), 1 when the file or the key is missing.
// physics.val is a "VALT" resource: sections of key/value string offsets.
static float car_file_damage_scale(const std::string &model) {
    std::vector<std::string> names = {model};
    if (model.size() > 8) names.push_back(model.substr(0, 6) + "_1");
    std::vector<uint8_t> d;
    for (const std::string &n : names) {
        char path[1024];
        std::string rel = "DATA/CAR/" + n + ".car";
        bool found = false;
        const char *env_mod = getenv("EOD_MOD_DIR");
        if (env_mod && *env_mod)
            found = platform_find_file(env_mod, rel.c_str(), path, sizeof path);
        if (!found && !platform_find_file(g_game_root.c_str(), rel.c_str(), path, sizeof path)) continue;
        FILE *f = host_fopen(path, "rb");
        if (!f) continue;
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        d.resize(size > 0 ? (size_t)size : 0);
        if (fread(d.data(), 1, d.size(), f) != d.size()) d.clear();
        fclose(f);
        if (!d.empty()) break;
    }
    auto u32 = [&](size_t o) -> uint32_t {
        uint32_t v = 0;
        if (o + 4 <= d.size()) memcpy(&v, &d[o], 4);
        return v;
    };
    // the table of contents: name[32], tag, version, size, offset
    static const char kName[] = "physics.val";
    size_t at = 0;
    for (size_t o = 0; o + 48 <= d.size() && o < 0x4000; o++)
        if (!memcmp(&d[o], kName, sizeof kName) && !memcmp(&d[o + 32], "TLAV", 4)) {
            at = o;
            break;
        }
    if (!at) return 1.0f;
    size_t base = (size_t)u32(at + 44) + 0x80;
    auto str = [&](uint32_t o) -> std::string {
        size_t a = base + o, e = a;
        while (e < d.size() && d[e]) e++;
        return a < d.size() ? std::string((const char *)&d[a], e - a) : std::string();
    };
    uint32_t sections = u32(base + 8);
    for (uint32_t k = 0; k < sections && k < 64; k++) {
        size_t r = base + 16 + k * 28;
        if (str(u32(r + 4)) != "Chassis") continue;
        uint32_t pairs = u32(r + 12), list = u32(r + 16);
        for (uint32_t i = 0; i < pairs && i < 512; i++) {
            std::string key = str(u32(base + list + i * 8));
            for (char &c : key) c = (char)tolower((unsigned char)c);
            if (key != "damage_scale") continue;
            float v = (float)atof(str(u32(base + list + i * 8 + 4)).c_str());
            return v > 0.05f && v < 10.0f ? v : 1.0f;
        }
    }
    return 1.0f;
}

static float car_damage_scale(const std::string &model) {
    static std::map<std::string, float> cache;
    auto it = cache.find(model);
    if (it != cache.end()) return it->second;
    float v = car_file_damage_scale(model);
    cache[model] = v;
    return v;
}

#include "decomp_online_sim.h"
extern "C" void f_00165E10(void) {
    // 165D20 finds the local Human and stores its slot here just before
    // calling 165E10. All peers must protect and score the same bus.
    if (netplay_hooks::detention_bus_slot >= 0 && netplay_hooks::event_active && netplay_hooks::event_active())
        ee_w32(0x003CD8F4, static_cast<uint32_t>(netplay_hooks::detention_bus_slot));
    eod_online_sim_00165E10();
}

// Car setup (car in a0, its chassis parameters in a1: the mass at +8, the
// model name at +0xAC). It sets the car's damage multiplier (+0x4B0):
// event tweak * 4000 lb / mass * the upgrades' factor (+0x2EC); the
// damage_scale of the car files (which the menu's durability ratings follow)
// is never used. CarDurability=1 multiplies it in.
extern "C" void car_setup_damage_and_panels(void);  // 0x18AFE0 as readable C++ (src/car_damage.cpp)
extern "C" void f_0018AFE0(void) {
    uint32_t car = (uint32_t)g_ee.r[4].sd[0], par = (uint32_t)g_ee.r[5].sd[0];
    car_setup_damage_and_panels();
    char name[32] = {};
    for (int i = 0; i < 31; i++) name[i] = (char)ee_r8(par + 0xAC + i);
    float damage = ee_rf(car + 0x4B0), scale = netplay_hooks::rule(netplay_hooks::Durability, g_config.car_durability) ? car_damage_scale(name) : 1.0f;
    if (scale != 1.0f) ee_wf(car + 0x4B0, damage * scale);
    LOG(LOG_CORE, "car %s: mass %.0f, damage x%.3f%s", name, ee_rf(par + 8), damage * scale,
        scale != 1.0f ? " (with its damage_scale)" : "");
}

// Native damage callbacks are separate from collision impulse resolution:
// 189CD8 invokes CA98 after collision response; CA98 owns panel deformation,
// damage state transitions and destruction. Suppress those callbacks only.
// Native car setup copies the driver identity to car+1E0 (50 = human).
// This covers P1-P4 regardless of world slot, leaving AI damage native.
// Existing damage and already detached panels are not repaired.
static bool invincible_human(uint32_t car, int by = -1) {
    if (!car || (car & 3) || car > EE_RAM_SIZE - 0x1E4) return false;
    if (mutator_hooks::car_invincible(car)) return true;
    if (match_hooks::damage && match_hooks::damage(by, static_cast<int>(ee_r32(car + 0x1DC)), 1.0f) <= 0) return true;
    return netplay_hooks::rule(netplay_hooks::Invincible, g_config.cheat_invincible) &&
        (ee_r32(car + 0x1E0) == 0x50 ||
        (netplay_hooks::remote_driver_car && netplay_hooks::remote_driver_car(car)));
}
extern "C" void decomp_car_set_damage(void);       // 0x18AD20 as readable C++ (src/decomp_vehicle_control.cpp)
extern "C" void f_0018CA98_orig(void);
extern "C" void f_0018AD20(void) {
    if (!invincible_human(g_ee.r[4].uw[0])) decomp_car_set_damage();
}
extern "C" void car_apply_collision_damage(void);  // 0x18CA98 as readable C++ (src/car_damage.cpp)
extern "C" void f_0018CA98(void) {
    const uint32_t car = g_ee.r[4].uw[0];
    if (!invincible_human(car, g_ee.r[8].sw[0])) {
        if (const auto *slot_st = mutator_hooks::state_for_car(car)) {
            const uint32_t saved_cheats = ee_r32(0x003C4190);
            uint32_t masked = saved_cheats;
            if (slot_st->feat_bits & mutator::FB_ONE_HIT_KILLS) masked |= 0x101u;
            else masked &= ~0x100u;
            if (masked != saved_cheats) ee_w32(0x003C4190, masked);
            car_apply_collision_damage();
            if (masked != saved_cheats) ee_w32(0x003C4190, (ee_r32(0x003C4190) & ~0x101u) | (saved_cheats & 0x101u));
            return;
        }
        car_apply_collision_damage();
        return;
    }
    // Invincibility skips the native damage callback. Its rigid body still
    // participates in the collision and needs the same host recoil handoff.
    const uint32_t impulse = g_ee.r[5].uw[0];
    const int32_t other = g_ee.r[8].sw[0];
    if (netplay_hooks::car_contact && other >= 0 && impulse && !(impulse & 3) && impulse <= EE_RAM_SIZE - 12) {
        const float x = ee_rf(impulse), y = ee_rf(impulse + 4), z = ee_rf(impulse + 8);
        if (x * x + y * y + z * z > 300.f * 300.f)
            netplay_hooks::car_contact(car, other);
    }
}

// The native world update has one inline damage write for the timed-damage
// feat (master + bit 0x40), bypassing the collision damage callbacks. Keep the
// rest of that update intact, and preserve changes to every unrelated flag.
#include "decomp_physics_collision.h"
namespace race_results { void tick(); }
extern "C" void f_001B5840(void) {
    race_census();
    race_results::tick();
    if (mutator_hooks::on_world_tick) mutator_hooks::on_world_tick();
    if (match_hooks::step) match_hooks::step();
    if (match_hooks::drivers_step) match_hooks::drivers_step();
    const uint32_t flags = ee_r32(0x003C4190);
    // The inline feat targets the selected driver, not every world car:
    // 1B5C00 indexes 485230 by 485280; driver+4 is its car.
    const uint32_t index = ee_r32(0x00485280), count = ee_r32(0x0048522C);
    const uint32_t driver = index < count && count <= battle_layout::kMaxCars ? ee_r32(battle_layout::kDriverTable + index * 4) : 0;
    const uint32_t car = driver && !(driver & 3) && driver <= EE_RAM_SIZE - 8 ? ee_r32(driver + 4) : 0;
    uint32_t desired = flags;
    if (const auto *slot_st = mutator_hooks::state_for_car(car)) {
        if ((slot_st->feat_bits & mutator::FB_DEADLY_AMBITION) && !invincible_human(car)) {
            desired |= 0x41u;
        } else {
            desired &= ~0x40u;
        }
    } else if ((flags & 0x40u) && invincible_human(car)) {
        desired &= ~0x40u;
    }
    const bool changed = (desired != flags);
    if (changed) ee_w32(0x003C4190, desired);
    eod_physics_001B5840();
    if (changed) ee_w32(0x003C4190, (ee_r32(0x003C4190) & ~0x41u) | (flags & 0x41u));
}

// Chicken weapon explosion shockwave handler (called on chicken detonation at 0x0017E7FC).
// In EE register context:
//   $a0 = world position (const float*)
//   $a1 = attacker car index
//   $f12 = blast radius (default 7.5f meters)
//   $f13 = blast impulse force (default 25000.0f N)
extern "C" void f_0017DA58_orig(void);
extern "C" void f_0017DA58(void) {
    static const bool trace = getenv("EOD_BATTLE_TRACE") != nullptr;
    if (trace) {
        const uint32_t position = g_ee.r[4].uw[0];
        if (position && !(position & 3) && position <= EE_RAM_SIZE - 12)
            LOG(LOG_CORE, "[BATTLE_BLAST] t=%.3f attacker=%u pos=%.3f,%.3f,%.3f radius=%.3f force=%.3f",
                ee_rf(0x003CDACC), g_ee.r[5].uw[0], ee_rf(position),
                ee_rf(position + 4), ee_rf(position + 8),
                g_ee.fpr[12].f, g_ee.fpr[13].f);
    }
    const int attacker_slot = static_cast<int>(g_ee.r[5].uw[0]);
    const auto *slot_st = mutator_hooks::state_for_slot(attacker_slot);
    const float radius_scale = slot_st
        ? slot_st->traits.chicken_radius_scale
        : netplay_hooks::tuned(netplay_hooks::ChickenSize, g_config.chicken_radius_scale);
    const float force_scale = slot_st
        ? slot_st->traits.chicken_force_scale
        : netplay_hooks::tuned(netplay_hooks::ChickenForce, g_config.chicken_force_scale);
    if (radius_scale > 0.0f && radius_scale != 1.0f) {
        g_ee.fpr[12].f *= radius_scale;
    }
    if (force_scale > 0.0f && force_scale != 1.0f) {
        g_ee.fpr[13].f *= force_scale;
    }
    const int authority = netplay_hooks::chicken_authority ? netplay_hooks::chicken_authority() : -1;
    // PHY-002: Clamp online chicken blast force & radius so 4x-8x mutators never sky-launch cars.
    netplay::impacts::clamp_chicken_blast_force(g_ee.fpr[12].f, g_ee.fpr[13].f, authority >= 0);
    if (authority == 0) return;
    if (authority == 1 && netplay_hooks::chicken_blast && chicken_weapon::valid(arg_u32(0), 12)) {
        float pos[3];
        chicken_weapon::read3(arg_u32(0), pos);
        chicken_weapon::trace("blast", arg_u32(1), pos);
        netplay_hooks::chicken_blast(arg_u32(1), pos);
    }
    chicken_explosion_blast_native();
}

// HumanDriver must run for every human, including P2-P4. Its native update
// owns weapon input, release-to-rearm, shifting, death and countdown handling.
extern "C" void decomp_human_driver_update(int turbo);  // 0x18F2A8 as readable C++ (src/decomp_vehicle_control.cpp)
extern "C" void f_0018F2A8(void) {
    const uint32_t controller = (uint32_t)g_ee.r[4].ud[0];
    const bool valid = controller && !(controller & 3) && controller <= EE_RAM_SIZE - 0x44;
    const uint32_t car = valid ? ee_r32(controller + 0x38) : 0;
    const uint32_t driver = valid ? ee_r32(controller + 0x3C) : 0;
    {   // Opt-in evidence (EOD_CHEAT_TRACE): which launcher this human would fire, when that changes.
        static const bool trace = getenv("EOD_CHEAT_TRACE") != nullptr;
        if (trace && valid) {
            const uint32_t owner = ee_r32(controller + 0x40), count = ee_r32(battle_layout::kWeaponRegistryCount);
            uint32_t found = 0;
            for (uint32_t i = 0; i < count && i < battle_layout::kMaxCars; ++i)
                if (ee_r32(battle_layout::kWeaponRegistry + i * 12) == owner && ee_r32(battle_layout::kWeaponRegistry + i * 12 + 4) == 0) { found = ee_r32(battle_layout::kWeaponRegistry + i * 12 + 8); break; }
            static uint32_t last_key = ~0u;
            const uint32_t key = controller ^ (owner << 24) ^ (count << 16) ^ found;
            if (key != last_key) {
                last_key = key;
                LOG(LOG_CORE, "[CHEAT] vblank=%u human=%08x car=%08x weapon owner=%u registry=%u launcher=%08x", ee_r32(0x003E579C), controller, car, owner, count, found);
                for (uint32_t i = 0; i < count && i < battle_layout::kMaxCars; ++i)
                    LOG(LOG_CORE, "[CHEAT]   registry %u: owner=%u slot=%u iface=%08x", i, ee_r32(battle_layout::kWeaponRegistry + i * 12), ee_r32(battle_layout::kWeaponRegistry + i * 12 + 4), ee_r32(battle_layout::kWeaponRegistry + i * 12 + 8));
            }
        }
    }
    const auto *pre_slot_st = (car && !(car & 3) && car <= EE_RAM_SIZE - 0x2000) ? mutator_hooks::state_for_car(car) : nullptr;
    // The input object holds its player at +0x34 (0x18E4A8); the same number names the controller on the host.
    // Only people on this computer have one: online, cars of others are not driven through here.
    HostPadState pad_st{};
    if (driver && !(driver & 3) && driver <= EE_RAM_SIZE - 0x38 && ee_r32(driver + 0x34) < 4)
        platform_get_pad(static_cast<int>(ee_r32(driver + 0x34)), &pad_st);
    const bool turbo_held = pad_st.turbo;

    const uint32_t saved_cheats = ee_r32(0x003C4190);
    uint32_t effective_cheats = saved_cheats;
    if (pre_slot_st) {
        effective_cheats &= ~0x9Bu;
        const uint32_t fb = pre_slot_st->feat_bits;
        if (fb & mutator::FB_TURBO) effective_cheats |= 0x03u;
        if (fb & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR | mutator::FB_RAIN_CHICKENS)) {
            effective_cheats |= 0x09u;
            if ((fb & mutator::FB_CHICKEN_MORTAR) == mutator::FB_CHICKEN_MORTAR) effective_cheats |= 0x10u;
            if (fb & mutator::FB_RAIN_CHICKENS) effective_cheats |= 0x80u;
        } else if (netplay_hooks::rule(netplay_hooks::Chickens, false)) {
            // LOG-002: Keep online Chicken Fight weapon firing enabled even when a preset doesn't set FB_CHICKEN_*.
            effective_cheats |= 0x09u;
        }
    } else if (netplay_hooks::rule(netplay_hooks::Chickens, false)) {
        // LOG-002: Ensure native cheat bitmask 0x09 is active during online Chicken Fight so weapon button fires.
        effective_cheats |= 0x09u;
    }

    if (effective_cheats != saved_cheats) ee_w32(0x003C4190, effective_cheats);
    decomp_human_driver_update(turbo_held);
    if (effective_cheats != saved_cheats) ee_w32(0x003C4190, saved_cheats);
    // The contestant table is in starting-grid order. Use the native human
    // input device to identify local pad zero, regardless of grid position.
    if (driver && !(driver & 3) && driver <= EE_RAM_SIZE - 0x38 && ee_r32(driver + 0x34) == 0) {
        pie_update_player(car);
    } else if (driver && !(driver & 3) && driver <= EE_RAM_SIZE - 0x38 && ee_r32(driver + 0x34) < 4) {
        pie_update_split_seat(car, ee_r32(driver + 0x34));
    }
    if (car && match_hooks::driven) match_hooks::driven(car, false);
    const auto *slot_st = (car && !(car & 3) && car <= EE_RAM_SIZE - 0x2000) ? mutator_hooks::state_for_car(car) : nullptr;
    const bool turbo_allowed = slot_st
        ? ((slot_st->feat_bits & mutator::FB_TURBO) != 0)
        : netplay_hooks::rule(netplay_hooks::Turbo, g_config.cheat_turbo);
    if (slot_st && car && !(car & 3) && car <= EE_RAM_SIZE - 0x2000 &&
        (std::fabs(slot_st->traits.torque_scale - 1.0f) > 0.01f || std::fabs(slot_st->traits.top_speed_scale - 1.0f) > 0.01f)) {
        const float gas = ee_rf(car + 0x1B70);
        if (gas > 0.1f) {
            const float fx = ee_rf(car + 0x7C), fy = ee_rf(car + 0x80), fz = ee_rf(car + 0x84);
            const float vx = ee_rf(car + 0x104), vy = ee_rf(car + 0x108), vz = ee_rf(car + 0x10C);
            const float fwd_spd = vx * fx + vy * fy + vz * fz;
            const float cap = 44.444447f * slot_st->traits.top_speed_scale;
            if (fwd_spd < cap) {
                const float extra = (slot_st->traits.torque_scale - 1.0f) * 14.0f * gas * (1.0f / 60.0f);
                if (extra != 0.0f) {
                    ee_wf(car + 0x104, vx + fx * extra);
                    ee_wf(car + 0x108, vy + fy * extra);
                    ee_wf(car + 0x10C, vz + fz * extra);
                }
            }
        }
    }
    {
        static const bool trace = getenv("EOD_CHEAT_TRACE") != nullptr;
        static uint32_t held_by = 0;
        if (trace && turbo_held != (held_by == car)) {
            held_by = turbo_held ? car : 0;
            LOG(LOG_CORE, "[CHEAT] turbo %s car=%08x allowed=%d own_rules=%d cheats=%08x fwd=%.1f", turbo_held ? "held" : "up", car, turbo_allowed, slot_st != nullptr,
                ee_r32(0x003C4190), ee_rf(car + 0x104) * ee_rf(car + 0x7C) + ee_rf(car + 0x10C) * ee_rf(car + 0x84));
        }
    }
    if (turbo_allowed && turbo_held && car && !(car & 3) && car <= EE_RAM_SIZE - 0x2000) {
        const uint32_t cheats = ee_r32(0x003C4190);
        const float scale = slot_st
            ? std::max(slot_st->traits.top_speed_scale, 1.25f)
            : netplay_hooks::tuned(netplay_hooks::TurboStrength, g_config.turbo_scale);
        // Turbo boost while the dedicated Turbo action is held (PHY-002: clamped speed cap + vertical forward projection):
        if ((slot_st || (cheats & 0x3) == 0x3) && scale > 1.0f) {
            float fwd[3] = { ee_rf(car + 0x7C), ee_rf(car + 0x80), ee_rf(car + 0x84) };
            float vel[3] = { ee_rf(car + 0x104), ee_rf(car + 0x108), ee_rf(car + 0x10C) };
            netplay::impacts::apply_clamped_turbo_boost(vel, fwd, scale, 1.0f / 60.0f);
            ee_wf(car + 0x104, vel[0]);
            ee_wf(car + 0x108, vel[1]);
            ee_wf(car + 0x10C, vel[2]);
        }
    }
}

// Opt-in evidence only: sample native Battle state without changing simulation.
static void trace_battle() {
    static const bool enabled = getenv("EOD_BATTLE_TRACE") != nullptr;
    static unsigned tick;
    if (!enabled || ee_r32(0x003CF19C) != 0x18000224 || (++tick % 10)) return;
    uint32_t master = ee_r32(0x003CF194);
    if (!master || (master & 3) || master > EE_RAM_SIZE - battle_layout::kMasterSize) return;
    const uint32_t count = ee_r32(master + battle_layout::kCount);
    LOG(LOG_CORE, "[BATTLE] t=%.3f phase=%u humans=%u cars=%u gates=%u,%u bound=%08x flags=%x",
        ee_rf(0x003CDACC), ee_r32(master + 4), ee_r32(0x003C41AC), count,
        ee_r32(0x0044744C), ee_r32(0x00447454), ee_r32(0x003CD580), ee_r32(0x003C4190));
    for (uint32_t i = 0; i < count && i < battle_layout::kCapacity; ++i) {
        uint32_t car = ee_r32(battle_layout::kParticipantTable + i * 4);
        if (!car || (car & 3) || car > EE_RAM_SIZE - 0x1C34) continue;
        LOG(LOG_CORE, "[BATTLE_CAR] slot=%u car=%08x pos=%.3f,%.3f,%.3f vel=%.3f,%.3f,%.3f steer=%.3f gas=%.3f brake=%.3f gear=%d dead=%u score=%d damage=%.6f wreck=%u wheels=%x,%x,%x,%x panels=%u%u%u%u%u%u%u%u type=%x",
            i, car, ee_rf(car+0x88), ee_rf(car+0x8C), ee_rf(car+0x90),
            ee_rf(car+0x104), ee_rf(car+0x108), ee_rf(car+0x10C),
            ee_rf(car+0x1B6C), ee_rf(car+0x1B70), ee_rf(car+0x1B74), (int)ee_r32(car+0x1B90),
            ee_r32(master+0x458+i*0x50), (int)ee_r32(master+0x460+i*0x50)-(int)ee_r32(master+0x468+i*0x50),
            ee_rf(car+0x1BEC), ee_r32(car+0x1BE8),
            ee_r32(car+0x1A50), ee_r32(car+0x1AA4), ee_r32(car+0x1AF8), ee_r32(car+0x1B4C),
            ee_r32(car+0x13FC), ee_r32(car+0x1414), ee_r32(car+0x142C), ee_r32(car+0x1444),
            ee_r32(car+0x145C), ee_r32(car+0x1474), ee_r32(car+0x148C), ee_r32(car+0x14A4),
            ee_r32(car+0x1E0));
    }
    for (uint32_t i = 0; i < ee_r32(battle_layout::kWeaponRegistryCount) && i < battle_layout::kMaxCars; ++i) {
        uint32_t row = battle_layout::kWeaponRegistry + i * 12, iface = ee_r32(row + 8);
        if (iface < 0x1DC || (iface & 3) || iface > EE_RAM_SIZE - 0x4C) continue;
        uint32_t body = iface - 0x1DC;
        LOG(LOG_CORE, "[BATTLE_SHOT] slot=%u iface=%08x state=%u flight=%u pos=%.3f,%.3f,%.3f vel=%.3f,%.3f,%.3f effects=%08x,%08x",
            ee_r32(row), iface, ee_r32(body+0x1E0), ee_r32(body+0x1F4),
            ee_rf(body+0x88), ee_rf(body+0x8C), ee_rf(body+0x90),
            ee_rf(body+0x104), ee_rf(body+0x108), ee_rf(body+0x10C),
            ee_r32(body+0x210), ee_r32(body+0x214));
    }
}

// Opt-in evidence only (EOD_CHEAT_TRACE): the cheat word and each weapon's reload/flight state, on change.
static void trace_cheats(uint32_t cheats) {
    static const bool enabled = getenv("EOD_CHEAT_TRACE") != nullptr;
    if (!enabled) return;
    static uint32_t last_cheats = ~0u;
    const uint32_t vblank = ee_r32(0x003E579C);
    if (cheats != last_cheats) { LOG(LOG_CORE, "[CHEAT] vblank=%u cheats=%08x", vblank, cheats); last_cheats = cheats; }
    using namespace netplay_hooks;
    const int rules = (rule(Turbo, g_config.cheat_turbo) ? 1 : 0) | (rule(Chickens, g_config.cheat_chickens) ? 2 : 0) |
                      (rule(Invincible, g_config.cheat_invincible) ? 4 : 0) | (rule(Durability, g_config.car_durability) ? 8 : 0) |
                      (rule(ManualRecovery, g_config.manual_recovery) ? 16 : 0);
    static int last_rules = -1;
    if (rules != last_rules) {
        LOG(LOG_CORE, "[CHEAT] vblank=%u in effect: turbo=%d chickens=%d invincible=%d durability=%d manual_recovery=%d", vblank,
            rules & 1, (rules >> 1) & 1, (rules >> 2) & 1, (rules >> 3) & 1, (rules >> 4) & 1);
        last_rules = rules;
    }
}

// Publish the native launch after the model's muzzle transform and velocity have
// been calculated. Puppet triggers are driven by confirmed network events.
extern "C" void f_0017E000_orig(void);
extern "C" void f_0017E000(void) {
    static const bool enabled = getenv("EOD_CHEAT_TRACE") != nullptr;
    if (enabled) {
        const uint32_t iface = g_ee.r[4].uw[0], held_at = g_ee.r[6].uw[0];
        const uint32_t state = ee_r32(iface - 0x1DC + 0x1E0), held = ee_r32(held_at);
        static uint32_t last_state = ~0u, last_held = ~0u;
        if (state != last_state || held != last_held) {
            LOG(LOG_CORE, "[CHEAT] vblank=%u trigger weapon=%08x car=%08x state=%u held=%u%s", ee_r32(0x003E579C), iface,
                g_ee.r[5].uw[0], state, held, state == 2 && held ? " SHOT" : "");
            last_state = state; last_held = held;
        }
    }
    const uint32_t iface = arg_u32(0), car = arg_u32(1);
    uint32_t input = arg_u32(2);
    if (mutator_hooks::suppress_weapons) return;
    if (match_hooks::may_fire && chicken_weapon::valid(car, 0x1E4) && !match_hooks::may_fire(static_cast<int>(ee_r32(car + 0x1DC)))) {
        input = battle_layout::kScratch + 0x3F0;   // nobody pulls the trigger; what is in the air flies on and it reloads
        ee_w32(input, 0);
        g_ee.r[6].ud[0] = input;
    }
    const int authority = netplay_hooks::chicken_authority ? netplay_hooks::chicken_authority() : -1;
    if (authority >= 0 && netplay_car::is_puppet(car)) return;
    const bool capture = authority >= 0 && netplay_hooks::chicken_launch &&
        iface > chicken_weapon::kInterface && chicken_weapon::valid(iface - chicken_weapon::kInterface, 0x228) &&
        chicken_weapon::valid(input, 4) && ee_r32(iface + 4) == 2 && ee_r32(input);
    const auto *slot_st = mutator_hooks::state_for_car(car);
    if (slot_st) {
        const uint32_t saved_cheats = ee_r32(0x003C4190);
        uint32_t masked = (saved_cheats & ~0x98u);
        const uint32_t fb = slot_st->feat_bits;
        if (fb & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR | mutator::FB_RAIN_CHICKENS)) {
            masked |= 0x09u;
            if ((fb & mutator::FB_CHICKEN_MORTAR) == mutator::FB_CHICKEN_MORTAR) masked |= 0x10u;
            if (fb & mutator::FB_RAIN_CHICKENS) masked |= 0x80u;
        }
        ee_w32(0x003C4190, masked);
        chicken_launch_native();
        ee_w32(0x003C4190, saved_cheats);
    } else {
        chicken_launch_native();
    }
    if (capture) {
        const uint32_t body = iface - chicken_weapon::kInterface;
        if (!ee_r32(body + 0x1F4)) return;
        float pos[3], vel[3];
        chicken_weapon::read3(body + 0x88, pos);
        chicken_weapon::read3(body + 0x104, vel);
        chicken_weapon::trace("launch", ee_r32(body + 0x1E8), pos);
        netplay_hooks::chicken_launch(ee_r32(body + 0x1E8), pos, vel);
    }
}

// Chicken reload start (weapon body in a0). Native writes the reload state (+0x1E0 = 0) and deadline
// (+0x1E4 = race time + 3 s) only while the weapon cheat is on; a weapon built with it off keeps
// uninitialised heap bytes there, and the trigger (which acts on states 1 and 2 only) can then never
// fire for the rest of the event. The same two writes are made when the cheat is off, so the launcher
// is reloaded and ready whenever Chicken Fight is switched on. Nothing reads them while it is off.
// The reload time itself is a setting (ChickenReload).
extern "C" void f_0017E4D8_orig(void);
extern "C" void f_0017E4D8(void) {
    const uint32_t body = g_ee.r[4].uw[0];
    chicken_reload_start_native();
    if (!body || (body & 3) || body > EE_RAM_SIZE - 0x1E8) return;
    // Reload time: 3 s natively; per-slot mutator trait if active, else lobby/personal setting.
    float reload = netplay_hooks::tuned(netplay_hooks::ChickenReload, g_config.chicken_reload);
    if (body <= EE_RAM_SIZE - 0x1EC) {
        if (const auto *slot_st = mutator_hooks::state_for_slot(static_cast<int>(ee_r32(body + 0x1E8)))) {
            reload = slot_st->traits.chicken_reload_sec;
        }
    }
    const uint32_t cheats = ee_r32(0x003C4190);
    if ((cheats & 0x9) == 0x9 && reload == 3.0f) return;   // native already wrote exactly this
    ee_w32(body + 0x1E0, 0);
    float deadline = fadd_ps2(ee_rf(0x003CDACC), reload > 0.0f ? reload : 3.0f);
    uint32_t bits; memcpy(&bits, &deadline, 4);
    ee_w32(body + 0x1E4, bits);
}

static uint16_t s_suppressed_pad0_buttons = 0;

uint16_t game_patches_suppressed_buttons() {
    return s_suppressed_pad0_buttons;
}

void game_patches_vblank() {
    live_link_pump();
    // a forced mode the game hasn't applied (the setting changed while running):
    // set it (not during a movie, which restores the view it saved when it ends)
    const int want = forced_aspect();
    static int previous = -1;
    if (!g_movie_playing) {
        if (want >= 0) {
            const uint32_t want_scale = fbits(projection_x_scale(want));
            const uint32_t want_y = fbits(1.0f);
            // Re-force only a retail scale (1.0 / 0.75 written by the game's own
            // mode code). Any other value is a temporary offscreen projection
            // pushed via setter 0x34F488 (callers ~0x363524..0x363678) and is
            // restored by the game itself.
            const uint32_t cur_scale = ee_r32(kAspectScale);
            const bool retail_scale = cur_scale == fbits(1.0f) || cur_scale == fbits(0.75f);
            if (want != previous || ee_r32(kDisplayMode) != uint32_t(want != 0) ||
                (retail_scale && cur_scale != want_scale) || ee_r32(kViewScaleY) != want_y ||
                ee_r32(kLetterboxFlag) != 0)
                set_mode(want);
        }
        previous = want;
    } else {
        // The movie restores a saved retail mode. Reapply the selected
        // projection on the first game vblank after its final 4:3 frame.
        previous = -1;
    }
    apply_car_looks();
    trace_battle();
    static const std::vector<Poke> pokes = parse_pokes();
    for (const Poke &p : pokes) ee_w32(p.addr, p.value);

    // ---------------------------------------------------------------- gameplay cheats
    // Mirror the retail unlock routines without invoking the full career cheat
    // (2B6DB8 also changes money, cars and career state). 205218 supplies feat
    // prizes; bit 7 of their union with completed feats makes Home visible in
    // 2C71B0 -> 2E0AF8 -> 205368, including its native multiplayer Battle.
    // 2CBC18 writes exactly seven prize-mask bytes; do not overwrite byte +7.
    // 2CD418 supplies the event-selection override consumed by 2CD4A8.
    if (g_config.unlock_all) {
        ee_w32(0x003D18E0, 0xFFFFFFFF);
        ee_w32(0x003D18E4, 0xFFFFFFFF);
        for (uint32_t i = 0; i < 7; ++i) ee_w8(0x004A8AF8 + i, 0xFF);
        ee_w32(0x003D8180, 1);
        // Prize masks do not unlock the separate points-gated TRACK/CAR
        // roster. 12C940 loads up to 32 rows; 12CAB8 marks row i unlocked
        // at base+0x10+i*0x10. Track picker 12CC40 consumes that exact flag.
        const uint32_t unlock_count = ee_r32(0x003CBF48);
        if (unlock_count <= 32)
            for (uint32_t i = 0; i < unlock_count; ++i)
                ee_w32(0x003CBF58 + i * 0x10, 1);
    } else {
        // A save made with Unlock All on says every feat is done: show the ones that were (src/special_events.h).
        // Feats done in a save from before the record was kept count.
        const uint32_t saved = ee_r32(0x003D18E0);
        if (saved != 0xFFFFFFFF) feats::record(saved);
        ee_w32(0x003D18E0, feats::mask());
        if (ee_r32(0x003D18E4) == 0xFFFFFFFF) ee_w32(0x003D18E4, 0);
    }

    // Live controller combo detection (L1 + R1 + D-Pad, L3 + R3, Select hold)
    HostPadState pad;
    platform_get_pad(0, &pad);
    uint16_t b = pad.connected ? pad.buttons : 0;
    static uint16_t s_prev_pad = 0;
    uint16_t pressed = b & ~s_prev_pad;
    s_prev_pad = b;
    career_vblank(pressed);

    bool l1_r1_held = (b & (PAD_L1 | PAD_R1)) == (PAD_L1 | PAD_R1);
    // An online event in progress (loading, racing, results): both roles use the lobby's rules. Hosting or
    // sitting in a lobby that is still waiting changes nothing: Career and its cheats carry on as offline.
    const bool online_guest = netplay_hooks::event_active && netplay_hooks::event_active();
    platform_set_mod_overlay(l1_r1_held && !online_guest);

    // Track button suppression to protect driving and pause menus
    s_suppressed_pad0_buttons = 0;
    const bool in_unified_gameplay = g_ram &&
        (ee_r32(0x00437BB8) != 0 || ee_r32(0x003CDA04) != 0);
    if ((netplay_hooks::event_active && netplay_hooks::event_active()) || (in_unified_gameplay && !original_menus_for_test())) {
        // Suppress native PS2 freeze-pause (PAD_START) during online races and Unified Front-End
        // gameplay; START opens Screen D Quick Pause Rail instead.
        s_suppressed_pad0_buttons |= PAD_START;
    }

    // Track holding Select (30 vblanks = ~500ms quick chicken toggle)
    static int s_select_hold_frames = 0;
    if (!online_guest && !l1_r1_held && (b & PAD_SELECT)) {
        s_select_hold_frames++;
        if (s_select_hold_frames == 30) {
            g_config.cheat_chickens = !g_config.cheat_chickens;
            platform_show_hud_banner(g_config.cheat_chickens ? "★ CHICKEN FIGHT: ON ★" : "★ CHICKEN FIGHT: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(g_config.cheat_chickens);
            LOG(LOG_CORE, "[HOLD SELECT] Chicken Fight: %s", g_config.cheat_chickens ? "ON" : "OFF");
        }
        if (s_select_hold_frames >= 30) {
            s_suppressed_pad0_buttons |= PAD_SELECT;
        }
    } else {
        s_select_hold_frames = 0;
    }

    if (!online_guest && l1_r1_held) {
        // While L1+R1 modifier is held, suppress chord and navigation buttons from being sent to the game
        s_suppressed_pad0_buttons |= (PAD_L1 | PAD_R1 | PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT | PAD_TRIANGLE | PAD_SELECT | PAD_SQUARE);

        if (pressed & PAD_UP) {
            g_config.cheat_chickens = !g_config.cheat_chickens;
            platform_show_hud_banner(g_config.cheat_chickens ? "★ CHICKEN FIGHT: ON ★" : "★ CHICKEN FIGHT: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(g_config.cheat_chickens);
            LOG(LOG_CORE, "[MOD COMBO] Chicken Fight: %s", g_config.cheat_chickens ? "ON" : "OFF");
        }
        if (pressed & PAD_RIGHT) {
            g_config.cheat_turbo = !g_config.cheat_turbo;
            if (g_config.cheat_turbo && g_config.turbo_scale <= 1.0f) g_config.turbo_scale = 1.75f;
            platform_show_hud_banner(g_config.cheat_turbo ? "★ TURBO BOOST: ON ★" : "★ TURBO BOOST: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(g_config.cheat_turbo);
            LOG(LOG_CORE, "[MOD COMBO] Turbo Boost: %s", g_config.cheat_turbo ? "ON" : "OFF");
        }
        if (pressed & PAD_DOWN) {
            uint32_t c = ee_r32(0x003C4190);
            bool on = !(c & 0x80);
            if (on) {
                ee_w32(0x003C4190, (c | 0x89) & ~0x10);
                g_config.cheat_chickens = false;
            } else {
                ee_w32(0x003C4190, c & ~0x80);
            }
            platform_show_hud_banner(on ? "★ RAINING CHICKENS: ON ★" : "★ RAINING CHICKENS: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(on);
            LOG(LOG_CORE, "[MOD COMBO] Raining Chickens: %s", on ? "ON" : "OFF");
        }
        if (pressed & PAD_LEFT) {
            uint32_t c = ee_r32(0x003C4190);
            bool on = !(c & 0x20);
            if (on) ee_w32(0x003C4190, c | 0x25); // AI Vengeance (0x20) + Hardcore (0x04) + Master (0x01)
            else ee_w32(0x003C4190, c & ~0x24);
            platform_show_hud_banner(on ? "★ AI VENGEANCE & HARDCORE: ON ★" : "★ AI VENGEANCE & HARDCORE: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(on);
            LOG(LOG_CORE, "[MOD COMBO] AI Vengeance: %s", on ? "ON" : "OFF");
        }
        if (pressed & PAD_TRIANGLE) {
            bool on = !(g_config.cheat_chickens && g_config.cheat_turbo);
            g_config.cheat_chickens = on;
            g_config.cheat_turbo = on;
            if (on && g_config.turbo_scale <= 1.0f) g_config.turbo_scale = 1.75f;
            platform_show_hud_banner(on ? "★ CHAOS MODE: ON (Chickens + Turbo) ★" : "★ CHAOS MODE: OFF ★");
            platform_haptic_pulse(0, 150, 1, 200);
            platform_audio_feedback(on);
            LOG(LOG_CORE, "[MOD COMBO] Chaos Mode: %s", on ? "ON" : "OFF");
        }
        if (pressed & PAD_SELECT) {
            g_config.cheat_chickens = !g_config.cheat_chickens;
            platform_show_hud_banner(g_config.cheat_chickens ? "★ CHICKEN FIGHT: ON ★" : "★ CHICKEN FIGHT: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(g_config.cheat_chickens);
            LOG(LOG_CORE, "[MOD COMBO L1+R1+SELECT] Chicken Fight: %s", g_config.cheat_chickens ? "ON" : "OFF");
        }
        if ((b & PAD_R3) && modern::look_switch_available()) {
            s_suppressed_pad0_buttons |= PAD_R3;
            if (pressed & PAD_R3) modern::toggle_from_input("controller shortcut");
        }
        if (pressed & PAD_SQUARE) {
            g_config.cheat_invincible = !g_config.cheat_invincible;
            platform_show_hud_banner(g_config.cheat_invincible ? "★ INVINCIBILITY: ON ★" : "★ INVINCIBILITY: OFF ★");
            platform_haptic_pulse(0, 150, 1, 180);
            platform_audio_feedback(g_config.cheat_invincible);
            LOG(LOG_CORE, "[MOD COMBO L1+R1+SQUARE] Invincibility: %s", g_config.cheat_invincible ? "ON" : "OFF");
        }
    } else if (!online_guest && (pressed & (PAD_L3 | PAD_R3)) && (b & (PAD_L3 | PAD_R3)) == (PAD_L3 | PAD_R3)) {
        s_suppressed_pad0_buttons |= (PAD_L3 | PAD_R3);
        g_config.cheat_chickens = !g_config.cheat_chickens;
        platform_show_hud_banner(g_config.cheat_chickens ? "★ CHICKEN FIGHT: ON ★" : "★ CHICKEN FIGHT: OFF ★");
        platform_haptic_pulse(0, 150, 1, 180);
        platform_audio_feedback(g_config.cheat_chickens);
        LOG(LOG_CORE, "[STICK CLICK] Chicken Fight: %s", g_config.cheat_chickens ? "ON" : "OFF");
    }

    uint32_t cheats = ee_r32(0x003C4190);
    const bool turbo = netplay_hooks::rule(netplay_hooks::Turbo, g_config.cheat_turbo);
    const bool chickens = netplay_hooks::rule(netplay_hooks::Chickens, g_config.cheat_chickens);
    if ((!online_guest && g_config.career_cheats) || chickens || turbo) {
        cheats |= 0x1; // Master cheat enable
    }
    static bool turbo_mod_was_enabled = false;
    if (turbo) {
        cheats |= 0x3; // Bit 1: Turbo boost enabled + Bit 0: Master enable
    } else if (turbo_mod_was_enabled || online_guest) {
        cheats &= ~0x2u;
    }
    turbo_mod_was_enabled = turbo;
    static bool chicken_mod_was_enabled = false;
    const bool battle = ee_r32(0x003CF19C) == 0x18000224;
    if (chickens) {
        // Native trigger 0x17E000: bit 0x10 is the feat mortar, NOT weapon enable.
        cheats = (cheats | 0x09) & ~0x90u;
    } else if (chicken_mod_was_enabled || online_guest) {
        if (!battle && !(cheats & 0x80)) cheats &= ~0x08u;
    }
    chicken_mod_was_enabled = chickens;
    // The other feat prizes, as the player switched them. Never online; in Career only with Cheats in Career on.
    static uint32_t prizes_were = 0;
    const bool career = ee_r32(0x003C4C04) == 0x130;
    const uint32_t prizes = (netplay_hooks::event_active && netplay_hooks::event_active()) || (career && !g_config.career_cheats) ? 0 : g_config.feat_prizes;
    cheats = (cheats & ~(prizes_were & ~prizes)) | prizes | (prizes ? 1u : 0u);
    prizes_were = prizes;
    // Shared room rules also remove offline combo remnants. Battle owns its
    // native weapon independently of the optional Chicken Fight rule.
    if (online_guest) cheats = netplay_hooks::online_cheats(cheats, battle, turbo, chickens);
    ee_w32(0x003C4190, cheats);
    trace_cheats(cheats);

    int aspect;
    if (g_config.aspect == "stretch")
        aspect = 2;
    else if (g_movie_playing)
        aspect = 0;  // FMV is 4:3 in every mode
    else if (g_config.aspect == "display")
        aspect = want >= 0 ? want : presentation::active_drawable();
    else
        aspect = ee_r32(kDisplayMode) == 1 ? (want > 0 ? want : 1) : 0;  // (letterbox is drawn inside a 4:3 picture)
    static int last = -1;
    if (aspect != last) {
        if (aspect == 2) {
            LOG(LOG_CORE, "display aspect stretched");
        } else {
            const auto ratio = aspect_ratio(aspect);
            LOG(LOG_CORE, "display aspect %d:%d, projection x scale %.7f", ratio.width, ratio.height,
                projection_x_scale(aspect));
        }
        last = aspect;
        platform_set_aspect(aspect);
    }
}

// Running order of a race: 0xA2400 lists the driver slots, first car first. The game bubble-sorts it on every step from
// what this computer sees. Online the host's order goes in instead, and the rest of the function (leader, callbacks)
// works from that. Driver: +0x30 progress, +0x3C over the line, +0x40 laps.
static bool g_order_given = false;
// Referees look for people by car type: the one everybody hunts, the last person in a derby. Online a computer marks
// only its own player as one, and each would then referee a different event.
extern "C" void port_001D97B0(void);
extern "C" void f_001D97B0(void) {
    const uint32_t setup = g_ee.r[4].uw[0];
    std::vector<uint32_t> types;
    const auto type_at = [&](uint32_t i) { return setup + 0x2C + i * 0x78; };
    if (netplay_hooks::player_seat && netplay_hooks::event_active && netplay_hooks::event_active()) {
        const uint32_t cars = std::min(ee_r32(setup + battle_layout::setup_off(0x98C)), battle_layout::kMaxCars);
        for (uint32_t i = 0; i < cars; ++i) {
            types.push_back(ee_r32(type_at(i)));
            if (types[i] == 0x51 && netplay_hooks::player_seat(i)) ee_w32(type_at(i), 0x50);
        }
    }
    port_001D97B0();
    for (uint32_t i = 0; i < types.size(); ++i) ee_w32(type_at(i), types[i]);
}

extern "C" void port_001BB680(void);
extern "C" void f_001BB680(void) {   // may car a0 pass car a1
    if (g_order_given) { g_ee.r[2].ud[0] = 0; return; }
    port_001BB680();
}
extern "C" void port_001B7560(void);
extern "C" void f_001B7560(void) {
    const uint32_t cars = ee_r32(0x0048522C);
    if (!netplay_hooks::race_order || !netplay_hooks::event_active || !netplay_hooks::event_active() || cars < 2 || cars > battle_layout::kMaxCars) { port_001B7560(); return; }
    uint32_t order[battle_layout::kMaxCars], driver[battle_layout::kMaxCars];
    for (uint32_t i = 0; i < cars; ++i) {
        order[i] = ee_r32(battle_layout::kContestRankA + 4 * i);
        driver[i] = ee_r32(battle_layout::kDriverTable + 4 * i);
        if (!driver[i] || (driver[i] & 3) || driver[i] > EE_RAM_SIZE - 0x100) { port_001B7560(); return; }
    }
    const auto saved = g_ee;
    const auto passes = [&](uint32_t a, uint32_t b) {
        if (a >= cars || b >= cars) return false;
        g_ee.r[4].ud[0] = a; g_ee.r[5].ud[0] = b;
        port_001BB680();
        if (!g_ee.r[2].ud[0]) return false;
        const uint32_t da = driver[a], db = driver[b];
        if (!ee_r32(da + 0x3C) && !ee_r32(db + 0x3C)) {
            const int32_t la = int32_t(ee_r32(da + 0x40)), lb = int32_t(ee_r32(db + 0x40));
            if (la != lb) return la > lb;
        }
        return ee_r32(db + 0x30) < ee_r32(da + 0x30);
    };
    bool moved = true;
    for (uint32_t pass = 0; moved && pass <= cars; ++pass) {
        moved = false;
        for (uint32_t i = cars - 1; i > 0; --i)
            if (passes(order[i], order[i - 1])) { std::swap(order[i], order[i - 1]); moved = true; }
    }
    g_ee = saved;
    netplay_hooks::race_order(order, cars);
    for (uint32_t i = 0; i < cars; ++i) ee_w32(battle_layout::kContestRankA + 4 * i, order[i]);
    g_order_given = true;
    port_001B7560();
    g_order_given = false;
}
