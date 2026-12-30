#include "match_hooks.h"
#include "match_rules.h"
#include "watch_camera.h"
#include "netplay_hooks.h"
#include "mutator_hooks.h"
// Battle has no native AI controller: arena factory 0x138288 chooses NullDriver.
// Supply its missing input policy after the native AICar update, not
// at vblank. NullDriver does not join the native driver update list. Native cars retain physics, damage, recovery and weapon ownership.
#include "battle_driver.h"
#include "open_world_ai.h"
#include "decomp_battle_ai.h"
#include "battle_bots.h"
#include "netplay_puppet.h"
#include "chicken_weapon.h"
#include "battle_layout.h"
#include "battle_navigation.h"
#include "core/config.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "vfs/custom_map.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <limits>

extern "C" void f_0017E000();
extern "C" void f_001671E8();
namespace {
bool valid(uint32_t a,uint32_t size) { return a && !(a&3) && size<=EE_RAM_SIZE && a<=EE_RAM_SIZE-size; }
float rf(uint32_t a){uint32_t u=ee_r32(a);float f;std::memcpy(&f,&u,4);return f;}
void wf(uint32_t a,float f){uint32_t u;std::memcpy(&u,&f,4);ee_w32(a,u);}
struct State {
    uint32_t car=0, target=UINT32_MAX;
    float last=0, choose_at=0, blocked=0, stalled=0, reverse_until=0, escape_until=0;
    float anchor_x=0,anchor_z=0,sample_at=0,turn=1,trace_at=0;
};
std::array<State,battle_layout::kCapacity> states{};
battle_navigation::Navigation navigation;
uint32_t navigation_word(void *,uint32_t address) { return ee_r32(address); }
void controls(uint32_t car,float steer,float gas,float brake,float handbrake,int gear) {
    // Native setters 0x18AA50/60/68/70/78. -10 requests automatic forward gears.
    wf(car+0x1B6C,steer);wf(car+0x1B70,gas);wf(car+0x1B74,brake);
    // Native Derby 0x1975B0 keeps drivetrain engagement at one.
    // 0x1B7C is the rear-wheel brake input; zero engagement prevents drive.
    wf(car+0x1B78,1);wf(car+0x1B7C,handbrake);ee_w32(car+0x1B90,(uint32_t)gear);
}
void trigger(uint32_t iface,uint32_t car,bool down) {
    uint32_t sp=g_ee.r[29].uw[0];
    if(sp<0x1000 || !valid(sp-0x40,0x40) || (sp&15)) return;
    EEState saved=g_ee;
    std::array<uint8_t,64> scratch;
    ee_read_block(sp-0x40,scratch.data(),64);
    // Reserve input ABOVE the callee's stack frame, not among its saved registers.
    ee_w32(sp-0x10,down?1:0);ee_w32(sp-0x0C,0);
    g_ee.r[29].ud[0]=sp-0x40;
    g_ee.r[4].ud[0]=iface;g_ee.r[5].ud[0]=car;g_ee.r[6].ud[0]=sp-0x10;
    f_0017E000();
    ee_write_block(sp-0x40,scratch.data(),64);
    g_ee=saved;
}
void drive(uint32_t slot,uint32_t car,uint32_t master,uint32_t count) {
    auto &s=states[slot];
    float now=rf(0x3CDACC),x=rf(car+0x88),z=rf(car+0x90);
    if(!std::isfinite(now)||!std::isfinite(x)||!std::isfinite(z)) return;
    if(s.car!=car || now<s.last) s={};
    if(!s.car) {s.car=car;s.last=now;s.anchor_x=x;s.anchor_z=z;s.sample_at=now;}
    float dt=std::clamp(now-s.last,0.0f,0.1f);s.last=now;
    // Same event-active conditions used by native arena drivers; never start the
    // event here. Native 0x1DA618/0x167FE0 own the countdown->combat transition.
    const bool active=ee_r32(master+4)==1 && ee_r32(0x3CF198) && !ee_r32(0x44744C) && !ee_r32(0x447454);
    const bool dead=ee_r32(master+0x458+slot*0x50)!=0;
    if(!active || dead) {
        controls(car,0,0,1,0,-10);s.blocked=0;s.stalled=0;s.reverse_until=0;s.escape_until=0;s.sample_at=now;s.anchor_x=x;s.anchor_z=z;
        if(active && dead && ee_r32(master+0x450)>0 && ee_r32(master+0x450)<=16) {
            // A human presses SELECT to request this native two-second respawn.
            // Bots make the same request; native code owns timer/reset/spawn.
            const EEState saved=g_ee;
            g_ee.r[4].ud[0]=master;g_ee.r[5].ud[0]=slot;
            f_001671E8();g_ee=saved;
        }
        return;
    }
    const bool tips_mode = mutator_hooks::is_tips_active();
    const auto infected=[&](uint32_t i){return mutator_hooks::slots[i].role==mutator::RoleId::Infected;};
    const bool infection=mutator_hooks::infection.on && slot<mutator::kMaxSlots;
    // Whom this car runs from: the tagged car, or the nearest infected one.
    uint32_t tips_in = mutator_hooks::tips_tagger_slot();
    if(infection && !infected(slot)) {
        float best=1e30f;tips_in=UINT32_MAX;
        for(uint32_t i=0;i<count && i<mutator::kMaxSlots;++i) if(infected(i) && !ee_r32(master+0x458+i*0x50)) {
            const uint32_t c=ee_r32(battle_layout::kParticipantTable+i*4);
            if(!valid(c,0x1C34)) continue;
            const float d=std::hypot(rf(c+0x88)-x,rf(c+0x90)-z);
            if(d<best){best=d;tips_in=i;}
        }
    }
    auto opponent=[&](uint32_t index)->uint32_t {
        if(index>=count || index==slot || ee_r32(master+0x458+index*0x50)) return 0;
        if(tips_mode && netplay::slot_in(mutator_hooks::hud.eliminated_mask, index)) return 0;
        if(infection && infected(slot) && infected(index)) return 0;
        uint32_t c=ee_r32(battle_layout::kParticipantTable+index*4);
        if(!valid(c,0x1C34) || !std::isfinite(rf(c+0x88)) || !std::isfinite(rf(c+0x90))) return 0;
        if(tips_mode && ee_r32(c+0x1BE8)>=10u) return 0;
        return c;
    };
    bool tips_fleeing = false;
    float flee_dx = 0.0f, flee_dz = 0.0f;
    uint32_t target = 0;
    if ((tips_mode || (infection && !infected(slot))) && tips_in < count && slot != tips_in) {
        const uint32_t it_car = ee_r32(battle_layout::kParticipantTable + tips_in * 4);
        if (valid(it_car, 0x1C34) && std::isfinite(rf(it_car + 0x88)) && std::isfinite(rf(it_car + 0x90))) {
            tips_fleeing = true;
            target = it_car;
            float away_x = x - rf(it_car + 0x88), away_z = z - rf(it_car + 0x90);
            float away_len = std::hypot(away_x, away_z);
            if (away_len > 0.01f) { away_x /= away_len; away_z /= away_len; }
            else { away_x = rf(car + 0x7C); away_z = rf(car + 0x84); }
            // Blend a gentle pull toward arena center when far out so fleeing bots curve smoothly
            float cx = 0.0f, cz = 0.0f;
            const uint32_t rcount = ee_r32(master + battle_layout::kRespawnCount);
            if (rcount > 0 && rcount <= 16) {
                double sx = 0.0, sz = 0.0;
                uint32_t vn = 0;
                for (uint32_t i = 0; i < rcount; ++i) {
                    const uint32_t rec = master + 0x10u + i * 0x44u;
                    const float rxp = rf(rec + 0x24u), rzp = rf(rec + 0x2Cu);
                    if (std::isfinite(rxp) && std::isfinite(rzp)) { sx += rxp; sz += rzp; ++vn; }
                }
                if (vn > 0) { cx = static_cast<float>(sx / vn); cz = static_cast<float>(sz / vn); }
            }
            const float to_cx = cx - x, to_cz = cz - z;
            const float dist_c = std::hypot(to_cx, to_cz);
            if (dist_c > 35.0f) {
                const float pull = std::clamp((dist_c - 35.0f) / 60.0f, 0.0f, 0.65f);
                away_x = away_x * (1.0f - pull) + (to_cx / dist_c) * pull;
                away_z = away_z * (1.0f - pull) + (to_cz / dist_c) * pull;
            }
            flee_dx = away_x * 25.0f;
            flee_dz = away_z * 25.0f;
        }
    }
    if (!tips_fleeing) {
        target = opponent(s.target);
        if (tips_mode && slot == tips_in && s.target < count && mutator_hooks::slot_tips_immune(s.target)) {
            target = 0;
        }
        if (!target || now >= s.choose_at) {
            float best = 1e30f; uint32_t chosen = UINT32_MAX;
            for (int pass = 0; pass < (tips_mode && slot == tips_in ? 2 : 1) && chosen == UINT32_MAX; ++pass) {
                for (uint32_t i = 0; i < count; ++i) if (uint32_t c = opponent(i)) {
                    if (pass == 0 && tips_mode && slot == tips_in && mutator_hooks::slot_tips_immune(i)) continue;
                    float dx = rf(c + 0x88) - x, dz = rf(c + 0x90) - z;
                    float score = dx * dx + dz * dz;
                    if (i == s.target) score *= .7f; // avoid switching on every near pass
                    if (score < best) { best = score; chosen = i; }
                }
            }
            s.target = chosen; s.choose_at = now + .65f; target = opponent(chosen);
        }
    }
    if(!target){controls(car,0,0,1,0,-10);s.blocked=0;return;}
    float vx=rf(car+0x104),vz=rf(car+0x10C),speed=std::hypot(vx,vz);
    float rx=rf(car+0x64),rz=rf(car+0x6C),fx=rf(car+0x7C),fz=rf(car+0x84);
    float tx=rf(target+0x88),tz=rf(target+0x90),tvx=rf(target+0x104),tvz=rf(target+0x10C);
    float range=std::hypot(tx-x,tz-z),lead=std::min(range/(speed+12),1.0f);
    float dx = tips_fleeing ? flee_dx : (tx + tvx * lead - x);
    float dz = tips_fleeing ? flee_dz : (tz + tvz * lead - z);
    battle_navigation::Point waypoint;
    const bool course_available = !tips_fleeing && navigation.refresh({nullptr,navigation_word});
    const bool routing = course_available &&
        navigation.waypoint(slot,s.target,{x,z},{fx,fz},speed,{tx,tz},waypoint);
    if(routing) {dx=waypoint.x-x;dz=waypoint.z-z;}
    static const bool trace=std::getenv("EOD_BATTLE_TRACE")!=nullptr;
    if(trace && now>=s.trace_at) {
        std::fprintf(stderr,"[BATTLE_ROUTE] t=%.3f slot=%u course=%u routing=%u target=%u\n",
                     now,slot,unsigned(course_available),unsigned(routing),s.target);
        s.trace_at=now+1;
    }
    // Routing changes only steering's aim. Range, lead and the native weapon
    // trigger below continue to refer to the actual opponent.
    if(now<s.escape_until){dx+=rx*s.turn*10;dz+=rz*s.turn*10;}
    float distance=std::max(std::hypot(dx,dz),.01f);
    float lateral=(dx*rx+dz*rz)/distance,front=(dx*fx+dz*fz)/distance;
    if(!std::isfinite(speed)||!std::isfinite(lateral)||!std::isfinite(front)) {controls(car,0,0,1,0,-10);return;}
    float angle=std::atan2(lateral,front);
    // A target exactly behind still requires a turn; a dot-only steering law
    // produces zero steering there and drives away forever.
    float steer=std::clamp(angle*1.25f,-1.0f,1.0f);
    if(std::fabs(lateral)<.02f && front<0) steer=(slot&1)?1.0f:-1.0f;
    if(now>=s.escape_until) {
        if(speed<1.5f) s.blocked+=dt;else s.blocked=0;
        if(now-s.sample_at>=.4f){
            if(std::hypot(x-s.anchor_x,z-s.anchor_z)<.5f) s.stalled+=now-s.sample_at;
            else s.stalled=0;
            s.anchor_x=x;s.anchor_z=z;s.sample_at=now;
        }
        if(std::max(s.blocked,s.stalled)>=1.5f){s.turn=steer>=0?-1:1;s.reverse_until=now+1.7f;s.escape_until=now+3.0f;s.blocked=0;s.stalled=0;}
    }
    if(now<s.escape_until) {
        s.blocked=0;s.stalled=0;s.anchor_x=x;s.anchor_z=z;s.sample_at=now;
    }
    bool reversing=now<s.reverse_until;
    float gas=1,brake=0,handbrake=0;
    if(reversing){steer=s.turn*.8f;}
    else {
        // Drive at the opponent, control speed for the turn, and accelerate
        // into aligned contact. Brief handbraking helps turn without permanent spin.
        static constexpr float kPace[]={0.7f,1.0f,1.15f,1.3f,1.5f};  // Rookie to Legend
        const float pace=kPace[std::clamp(match_rules::active().difficulty,1,5)-1+(match_rules::active().difficulty==0)];
        float desired=(front>.8f?25.0f:(front>.2f?12.0f:6.0f))*pace;
        if(routing) desired=std::min(desired,18.0f);
        if(speed>desired){gas=.1f;brake=.45f;}
        if(front<.1f && speed>9){handbrake=.35f;}
    }
    controls(car,steer,gas,brake,handbrake,reversing?-1:-10);
    if (mutator_hooks::is_tips_active()) return;
    const auto *own=mutator_hooks::state_for_slot(static_cast<int>(slot));
    if(own ? !(own->feat_bits&(mutator::FB_CHICKEN_MORTAR|mutator::FB_RAIN_CHICKENS)) && !netplay_hooks::rule(netplay_hooks::Chickens,false)
           : (ee_r32(0x3C4190)&9)!=9) return;
    if(uint32_t iface=chicken_weapon::interface_for(slot)) {
        float flight=range/(28+speed);
        float ax=tx+tvx*flight-x,az=tz+tvz*flight-z;
        float aim_length=std::max(std::hypot(ax,az),.01f);
        float facing=(ax*fx+az*fz)/aim_length;
        float aim_error=std::fabs(ax*rx+az*rz);
        float elevation=rf(target+0x8C)-rf(car+0x8C);
        // Native state 1 needs a released input first; do not edit reload state.
        float radius=netplay_hooks::tuned(netplay_hooks::ChickenSize,g_config.chicken_radius_scale)*(own?own->traits.chicken_radius_scale:1.0f);
        if(!std::isfinite(radius) || radius<=0) radius=1;
        float safe_range=7.5f*radius+3.0f+speed*.15f;
        bool fire=ee_r32(iface+4)==2 && !reversing && range>safe_range && range<85 &&
            facing>.97f && aim_error<2.0f && std::fabs(elevation)<3.0f;
        trigger(iface,car,fire);
    }
}
} // namespace

namespace {
struct PieLiveControl {
    bool ai_autodrive = false;
    bool free_cam = false;
    int camera_view = -1;
    float speed_boost = 1.0f;
    float grip_boost = 1.0f;
    float ride_height_delta = 0.0f;
    float applied_ride_height = 0.0f;
    uint32_t ride_height_car = 0;
    int arcade_mode = 0; // 0=none, 1=tag, 2=cat_mouse, 3=juggernaut
    uint32_t it_slot = 0;
    float last_tag_time = 0.0f;
};
PieLiveControl g_pie_ctrl{};
uint32_t g_pie_poll_counter = 0;

int parse_arcade_mode_value(const char *v) {
    if (!v) return 0;
    while (*v == ' ' || *v == '\t') ++v;
    if (std::strncmp(v, "tag", 3) == 0) return 1;
    if (std::strncmp(v, "cat_mouse", 9) == 0) return 2;
    if (std::strncmp(v, "juggernaut", 10) == 0) return 3;
    if (std::strncmp(v, "off", 3) == 0 || std::strncmp(v, "none", 4) == 0 ||
        std::strncmp(v, "free_roam", 9) == 0) return 0;
    return std::clamp(std::atoi(v), 0, 3);
}

void poll_pie_live_control() {
    static bool init_done = false;
    if (!init_done) {
        init_done = true;
        if (const char *ad = std::getenv("EOD_AI_AUTODRIVE")) g_pie_ctrl.ai_autodrive = (ad[0] == '1');
        if (const char *fc = std::getenv("EOD_FREE_CAM")) {
            g_pie_ctrl.free_cam = (fc[0] == '1');
        }
        if (const char *am = std::getenv("EOD_ARCADE_MODE")) {
            g_pie_ctrl.arcade_mode = parse_arcade_mode_value(am);
        }
    }
    static char prev_buf[512] = {};
    static size_t prev_len = 0;
    const char *ctrl_path = std::getenv("EOD_PIE_CONTROL_FILE");
    if (!ctrl_path || !*ctrl_path) return;
    if ((++g_pie_poll_counter & 15) != 0) return;
    FILE *fp = std::fopen(ctrl_path, "rb");
    if (!fp) return;
    char buf[512] = {};
    const size_t n = std::fread(buf, 1, sizeof(buf) - 1, fp);
    std::fclose(fp);
    if (!n || (n == prev_len && std::memcmp(buf, prev_buf, n) == 0)) return;
    prev_len = n;
    std::memcpy(prev_buf, buf, n);
    auto parse_kv = [&](const char *key) -> const char * {
        const char *p = std::strstr(buf, key);
        if (!p) return nullptr;
        p += std::strlen(key);
        while (*p == ' ' || *p == '=') ++p;
        return p;
    };
    if (const char *v = parse_kv("ai_autodrive")) g_pie_ctrl.ai_autodrive = (std::atoi(v) != 0);
    if (const char *v = parse_kv("free_cam")) g_pie_ctrl.free_cam = (std::atoi(v) != 0);
    if (const char *v = parse_kv("camera_view")) g_pie_ctrl.camera_view = std::atoi(v);
    if (const char *v = parse_kv("speed_boost")) g_pie_ctrl.speed_boost = std::clamp((float)std::atof(v), 0.3f, 3.0f);
    if (const char *v = parse_kv("grip_boost")) g_pie_ctrl.grip_boost = std::clamp((float)std::atof(v), 0.3f, 3.0f);
    if (const char *v = parse_kv("ride_height_delta")) g_pie_ctrl.ride_height_delta = std::clamp((float)std::atof(v), -1.5f, 2.5f);
    if (const char *v = parse_kv("arcade_mode")) g_pie_ctrl.arcade_mode = parse_arcade_mode_value(v);
}

void sync_opt_terrain_mask() {
    static int env_mask = -2;
    if (env_mask == -2) {
        const char *e = std::getenv("EOD_OPT_TERRAIN_MASK");
        env_mask = (e && *e) ? (int)std::strtol(e, nullptr, 0) : -1;
    }
    if (env_mask >= 0) {
        ee_w32(0x003D1C70, (uint32_t)env_mask);
        return;
    }
    // Check if modded track.bsc has the All-Events optional terrain sync marker (table2[0].aux[1] == 0xFE)
    const uint32_t scol = ee_r32(0x003D2098);
    if (valid(scol, 12)) {
        const uint32_t t2 = ee_r32(scol + 8);
        if (valid(t2, 20) && ee_r8(t2 + 19) == 0xFE) {
            ee_w32(0x003D1C70, 0xFFFFu);
        }
    }
}

bool route_target(const std::vector<eod::vfs::MapPoint> &route, float x, float z, float fx, float fz,
                  float speed, float &tx, float &tz) {
    if (route.size() < 3) return false;
    size_t nearest = 0;
    double fraction = 0.0;
    double best = std::numeric_limits<double>::infinity();
    double lap_length = 0.0;
    for (size_t i = 0; i < route.size(); ++i) {
        const auto &a = route[i];
        const auto &b = route[(i + 1) % route.size()];
        const double dx = double(b[0]) - a[0], dz = double(b[2]) - a[2];
        const double length_squared = dx * dx + dz * dz;
        if (length_squared <= 0.0) continue;
        const double length = std::sqrt(length_squared);
        lap_length += length;
        const double off_x = double(x) - a[0], off_z = double(z) - a[2];
        const double t = std::clamp((off_x * dx + off_z * dz) / length_squared, 0.0, 1.0);
        const double side_x = off_x - t * dx, side_z = off_z - t * dz;
        const double forward = std::clamp((dx * fx + dz * fz) / length, -1.0, 1.0);
        // Use car direction to disambiguate nearby parallel segments and crossings.
        const double score = side_x * side_x + side_z * side_z + 16.0 * (1.0 - forward);
        if (score < best) {
            best = score;
            nearest = i;
            fraction = t;
        }
    }
    if (!std::isfinite(best) || !std::isfinite(lap_length) || lap_length <= 0.0) return false;

    double lead = std::clamp(8.0 + 0.45 * speed, 8.0, 32.0);
    // Whole laps return to the projected position. Walk only the remaining arc.
    if (lead >= lap_length) lead = std::fmod(lead, lap_length);
    for (size_t offset = 0; offset <= route.size(); ++offset) {
        const size_t i = (nearest + offset) % route.size();
        const auto &a = route[i];
        const auto &b = route[(i + 1) % route.size()];
        const double dx = double(b[0]) - a[0], dz = double(b[2]) - a[2];
        const double length = std::hypot(dx, dz);
        if (length <= 0.0) continue;
        const double remaining = (1.0 - fraction) * length;
        const double t = std::min(1.0, fraction + lead / length);
        tx = float(a[0] + t * dx);
        tz = float(a[2] + t * dz);
        if (lead <= remaining) break;
        lead -= remaining;
        fraction = 0.0;
    }
    return true;
}

void drive_player_along_ilin(uint32_t car, uint32_t pad = 0) {
    if (ee_r32(car + 0x1BE8) >= 10) return;  // a wreck has no driver
    const float x = rf(car + 0x88), z = rf(car + 0x90);
    const float vx = rf(car + 0x104), vz = rf(car + 0x10C), speed = std::hypot(vx, vz);
    const float rx = rf(car + 0x64), rz = rf(car + 0x6C), fx = rf(car + 0x7C), fz = rf(car + 0x84);
    if (!std::isfinite(x) || !std::isfinite(z) || !std::isfinite(fx) || !std::isfinite(fz)) return;

    float tx = x + fx * 25.0f, tz = z + fz * 25.0f;
    uint32_t resource = 0;
    const auto map = eod::vfs::active_map();
    if (!map || !route_target(map->navigation_route, x, z, fx, fz, speed, tx, tz)) {
        // Locate active ILIN resource in cache table 0x3CD190..0x3CD1B4
        const uint32_t entries = ee_r32(0x3CD1B4);
        if (entries >= 1 && entries <= 8) {
            for (uint32_t i = 0; i < entries; ++i) {
                const uint32_t p = 0x3CD190 + i * 12;
                const uint32_t cand = ee_r32(p);
                if (valid(cand, 48) && ee_r32(cand) == 0x104F128B && ee_r32(cand + 8) == 60) {
                    resource = cand;
                    if (ee_r32(p + 4) == 0x101) break;
                }
            }
        }
        if (resource) {
            const uint32_t count = ee_r32(resource + 28) >> 16;
            const uint32_t root = ee_r32(resource + 32);
            if (count >= 3 && count <= 4096 && valid(root, count * 60)) {
                uint32_t best_idx = 0;
                float best_score = 1e30f;
                for (uint32_t i = 0; i < count; ++i) {
                    const uint32_t np = root + i * 60;
                    const float nx = rf(np), nz = rf(np + 4);
                    const float d2 = (nx - x) * (nx - x) + (nz - z) * (nz - z);
                    if (d2 < best_score) {
                        best_score = d2;
                        best_idx = i;
                    }
                }
                const uint32_t target_idx = (best_idx + 2) % count;
                const uint32_t tp = root + target_idx * 60;
                tx = rf(tp);
                tz = rf(tp + 4);
            }
        }
    }
    const float dx = tx - x, dz = tz - z;
    const float dist = std::max(std::hypot(dx, dz), 0.01f);
    const float lateral = (dx * rx + dz * rz) / dist;
    const float front = (dx * fx + dz * fz) / dist;
    const float angle = std::atan2(lateral, front);
    const float steer = std::clamp(angle * 1.35f, -1.0f, 1.0f);
    const float desired = front > 0.85f ? 32.0f : (front > 0.35f ? 18.0f : 9.0f);
    const float gas = (speed > desired) ? 0.15f : 1.0f;
    const float brake = (speed > desired + 4.0f) ? 0.45f : 0.0f;
    const float handbrake = (front < 0.1f && speed > 10.0f) ? 0.35f : 0.0f;
    // Pinned against a wall or a wreck (no progress for 1.5 s): back out turning the other way for 1.5 s, as the
    // battle bots do (drive() above).
    struct Recovery { uint32_t stuck_frames = 0, reverse_until = 0; float turn = 1.0f; };
    static Recovery seats[4];
    auto &[stuck_frames, reverse_until, turn] = seats[pad & 3];
    const uint32_t now_vb = ee_r32(0x003E579C);
    if (now_vb < reverse_until && reverse_until - now_vb <= 90u) {
        controls(car, turn * 0.8f, 1.0f, 0.0f, 0.0f, -1);
        return;
    }
    stuck_frames = speed < 1.5f ? stuck_frames + 1 : 0;
    if (stuck_frames >= 90u) {
        stuck_frames = 0;
        turn = steer >= 0.0f ? -1.0f : 1.0f;
        reverse_until = now_vb + 90u;
    }
    controls(car, steer, gas, brake, handbrake, -10);
#ifdef EOD_TRACY
    static const bool trace_input = std::getenv("EOD_RACE_STRESS_TRACE") != nullptr;
    static uint32_t last_sample = 0;
    const uint32_t vb = ee_r32(0x003E579C);
    if (trace_input && vb - last_sample >= 30) {
        last_sample = vb;
        std::fprintf(stderr, "[race-ai] vb=%u line=%08x x=%.2f z=%.2f target=%.2f,%.2f speed=%.3f steer=%.3f gas=%.3f brake=%.3f\n",
                     vb, resource, x, z, tx, tz, speed, steer, gas, brake);
    }
#endif
}

void apply_live_car_tuner_and_arcade(uint32_t player_car) {
    if (g_pie_ctrl.camera_view >= 0 && g_pie_ctrl.camera_view <= 18) {
        ee_w32(0x3C411C, (uint32_t)g_pie_ctrl.camera_view);
        ee_w32(0x48CB90, (uint32_t)g_pie_ctrl.camera_view);
    }
    const bool is_it = g_pie_ctrl.arcade_mode == 1 &&
        ee_r32(battle_layout::kParticipantTable + g_pie_ctrl.it_slot * 4) == player_car;
    const bool is_juggernaut = (g_pie_ctrl.arcade_mode == 3);
    const float boost = g_pie_ctrl.speed_boost * (is_it ? 1.18f : (is_juggernaut ? 1.10f : 1.0f));
    if (std::fabs(boost - 1.0f) > 0.02f) {
        const float gas = rf(player_car + 0x1B70);
        if (gas > 0.2f) {
            const float fx = rf(player_car + 0x7C), fz = rf(player_car + 0x84);
            const float vx = rf(player_car + 0x104), vz = rf(player_car + 0x10C);
            const float spd = std::hypot(vx, vz);
            if (spd < 45.0f * boost && std::isfinite(fx) && std::isfinite(fz)) {
                const float accel = (boost - 1.0f) * 0.18f * gas;
                wf(player_car + 0x104, vx + fx * accel);
                wf(player_car + 0x10C, vz + fz * accel);
            }
        }
    }
    if (std::fabs(g_pie_ctrl.grip_boost - 1.0f) > 0.02f) {
        const float rx = rf(player_car + 0x64), rz = rf(player_car + 0x6C);
        const float vx = rf(player_car + 0x104), vz = rf(player_car + 0x10C);
        if (std::isfinite(rx) && std::isfinite(rz) && std::isfinite(vx) && std::isfinite(vz)) {
            const float lat = vx * rx + vz * rz;
            // grip_boost > 1 damps lateral slip; < 1 increases drift slip slightly
            const float damp = std::clamp((g_pie_ctrl.grip_boost - 1.0f) * 0.08f, -0.04f, 0.20f);
            wf(player_car + 0x104, vx - rx * lat * damp);
            wf(player_car + 0x10C, vz - rz * lat * damp);
        }
    }
    if (g_pie_ctrl.ride_height_car != player_car) {
        g_pie_ctrl.ride_height_car = player_car;
        g_pie_ctrl.applied_ride_height = 0.0f;
    }
    const float rh_diff = g_pie_ctrl.ride_height_delta - g_pie_ctrl.applied_ride_height;
    if (std::fabs(rh_diff) > 0.01f) {
        const float y = rf(player_car + 0x8C);
        if (std::isfinite(y)) {
            wf(player_car + 0x8C, y + rh_diff);
            g_pie_ctrl.applied_ride_height = g_pie_ctrl.ride_height_delta;
        }
    }
    // Tag / Infected contact check across active cars
    if (g_pie_ctrl.arcade_mode == 1) {
        const float now = rf(0x3CDACC);
        if (now - g_pie_ctrl.last_tag_time > 2.0f) {
            const uint32_t it_car = ee_r32(battle_layout::kParticipantTable + g_pie_ctrl.it_slot * 4);
            if (valid(it_car, 0x1C34)) {
                const float ix = rf(it_car + 0x88), iz = rf(it_car + 0x90);
                for (uint32_t s = 0; s < battle_layout::kCapacity; ++s) {
                    if (s == g_pie_ctrl.it_slot) continue;
                    const uint32_t oc = ee_r32(battle_layout::kParticipantTable + s * 4);
                    if (!valid(oc, 0x1C34)) continue;
                    const float d = std::hypot(rf(oc + 0x88) - ix, rf(oc + 0x90) - iz);
                    if (d > 0.1f && d < 5.2f) {
                        g_pie_ctrl.it_slot = s;
                        g_pie_ctrl.last_tag_time = now;
                        break;
                    }
                }
            }
        }
    }
}
} // namespace

void battle_driver_controls(uint32_t car, float steer, float gas, float brake, float handbrake, int gear) { controls(car, steer, gas, brake, handbrake, gear); }
void battle_driver_fire(uint32_t slot, uint32_t car) { if (const uint32_t iface = chicken_weapon::interface_for(slot)) trigger(iface, car, ee_r32(iface + 4) == 2); }
void battle_driver_reset(){
    if (match_hooks::new_world) match_hooks::new_world();
    if (match_hooks::drivers_new_world) match_hooks::drivers_new_world();
    states={};
    navigation.reset();
    if (open_world_ai::g_reset_hook) open_world_ai::g_reset_hook();
    g_pie_ctrl.applied_ride_height=0.0f;
    g_pie_ctrl.ride_height_car=0;
}

bool battle_driver_has_camera_view() { return g_pie_ctrl.camera_view >= 0; }
bool battle_driver_is_free_cam() {
    poll_pie_live_control();
    return g_pie_ctrl.free_cam || watch_camera::free();
}

void battle_driver_set_live_control(const PieLiveControlUpdate &u) {
    poll_pie_live_control();
    if (u.has_ai_autodrive) g_pie_ctrl.ai_autodrive = u.ai_autodrive;
    if (u.has_free_cam) g_pie_ctrl.free_cam = u.free_cam;
    if (u.has_camera_view) g_pie_ctrl.camera_view = u.camera_view;
    if (u.has_speed_boost && std::isfinite(u.speed_boost)) {
        g_pie_ctrl.speed_boost = std::clamp(u.speed_boost, 0.3f, 3.0f);
    }
    if (u.has_grip_boost && std::isfinite(u.grip_boost)) {
        g_pie_ctrl.grip_boost = std::clamp(u.grip_boost, 0.3f, 3.0f);
    }
    if (u.has_ride_height_delta && std::isfinite(u.ride_height_delta)) {
        g_pie_ctrl.ride_height_delta = std::clamp(u.ride_height_delta, -1.5f, 2.5f);
    }
    if (u.has_arcade_mode) g_pie_ctrl.arcade_mode = std::clamp(u.arcade_mode, 0, 3);
}

PieLiveControlUpdate battle_driver_get_live_control() {
    PieLiveControlUpdate out{};
    out.has_ai_autodrive = true;
    out.ai_autodrive = g_pie_ctrl.ai_autodrive;
    out.has_free_cam = true;
    out.free_cam = g_pie_ctrl.free_cam;
    out.has_camera_view = true;
    out.camera_view = g_pie_ctrl.camera_view;
    out.has_speed_boost = true;
    out.speed_boost = g_pie_ctrl.speed_boost;
    out.has_grip_boost = true;
    out.grip_boost = g_pie_ctrl.grip_boost;
    out.has_ride_height_delta = true;
    out.ride_height_delta = g_pie_ctrl.ride_height_delta;
    out.has_arcade_mode = true;
    out.arcade_mode = g_pie_ctrl.arcade_mode;
    return out;
}

// Race census: one "[grid]" line when a race's cars first exist, then every 5 s with EOD_FPS.
// Called once per native world update (f_001B5840, game_patches.cpp) so it runs in every mode.
// Reads the participant table (battle_layout::kParticipantTable, slot -> car) for every car the
// physics owns (0x494D28). spawn_overlaps counts car pairs whose centres start under 1.5 m apart.
void race_census() {
    static uint32_t s_last_tick = 0, s_logged_start = 0xFFFFFFFFu, s_next_periodic = 0;
    static const bool periodic = std::getenv("EOD_FPS") != nullptr;
    const uint32_t tick = ee_r32(0x003CDA8Cu);
    const bool new_race = tick < s_last_tick;
    s_last_tick = tick;
    if (new_race) { s_logged_start = 0xFFFFFFFFu; s_next_periodic = 0; }
    const uint32_t bodies = ee_r32(0x00494D28u), drivers = ee_r32(0x0048522Cu);
    if (!bodies || bodies > battle_layout::kMaxCars) return;
    const bool start_line = s_logged_start == 0xFFFFFFFFu;
    if (!start_line && !(periodic && tick >= s_next_periodic)) return;
    std::array<std::array<float, 3>, battle_layout::kMaxCars> pos{};
    uint32_t live = 0, nan = 0, moving = 0, wrecked = 0;
    for (uint32_t i = 0; i < bodies; ++i) {
        const uint32_t car = ee_r32(battle_layout::kParticipantTable + i * 4u);
        if (!valid(car, 0x1C34)) { pos[i] = {NAN, NAN, NAN}; continue; }
        ++live;
        float v[3];
        for (int k = 0; k < 3; ++k) {
            uint32_t a = ee_r32(car + 0x64u + 36u + k * 4u), b = ee_r32(car + 0x104u + k * 4u);
            std::memcpy(&pos[i][k], &a, 4); std::memcpy(&v[k], &b, 4);
        }
        // nan counts lost cars: a non-finite position, or one far outside any world (a blown-up body, ~1e33)
        bool lost = false;
        for (int k = 0; k < 3; ++k) lost |= !(std::fabs(pos[i][k]) < 1e5f);
        if (lost) {
            std::fprintf(stderr, "[grid] lost car: slot %u at %g %g %g, tick %u\n", i,
                         pos[i][0], pos[i][1], pos[i][2], tick);
            pos[i] = {NAN, NAN, NAN};
            ++nan;
            continue;
        }
        if (std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]) > 2.0f) ++moving;
        if (ee_r32(car + 0x1BE8u)) ++wrecked;
    }
    uint32_t overlaps = 0; float min_gap = 1e9f;
    for (uint32_t i = 0; i < bodies; ++i) for (uint32_t j = i + 1; j < bodies; ++j) {
        if (!std::isfinite(pos[i][0]) || !std::isfinite(pos[j][0])) continue;
        const float dx = pos[i][0] - pos[j][0], dy = pos[i][1] - pos[j][1], dz = pos[i][2] - pos[j][2];
        const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
        min_gap = std::min(min_gap, d);
        if (d < 1.5f) ++overlaps;
    }
    // The first human's car (CarInfo 0x495D80, 0x12C per slot, name +0xF8): Gauntlet / Detention give it the
    // hearse / bus.
    char human_car[0x34] = "-";
    for (uint32_t i = 0; i < bodies; ++i) {
        const uint32_t car = ee_r32(battle_layout::kParticipantTable + i * 4u), info = ee_r32(0x00495D80u);
        if (!valid(car, 0x1C34) || !netplay_car::is_human(car) || !valid(info + i * 0x12Cu, 0x12C)) continue;
        for (uint32_t k = 0; k + 1 < sizeof human_car; ++k) {
            human_car[k] = static_cast<char>(ee_r8(info + i * 0x12Cu + 0xF8u + k));
            human_car[k + 1] = 0;
            if (!human_car[k] || human_car[k] == ' ') { human_car[k] = 0; break; }
        }
        break;
    }
    std::fprintf(stderr, "[grid] %s tick=%u event=%08x drivers=%u bodies=%u live=%u nan=%u moving=%u wrecked=%u "
                 "min_gap=%.2f %s=%u human_car=%s\n", start_line ? "start" : "live", tick, ee_r32(0x003CF19Cu), drivers,
                 bodies, live, nan, moving, wrecked, min_gap, start_line ? "spawn_overlaps" : "overlaps", overlaps,
                 human_car);
    if (start_line) s_logged_start = tick;
    s_next_periodic = tick + 300u;
}

void pie_update_player(uint32_t car) {
    if (!valid(car, 0x1C34) || netplay_car::is_puppet(car)) return;
    sync_opt_terrain_mask();
    poll_pie_live_control();
    // The HumanDriver writes the pedals and steering even when the pad is idle.
    // Apply ILIN input here after those writes and before the next physics step.
    // A seat built while "AI drives" was on already has the event's own driver, which never comes through here.
    if (g_pie_ctrl.ai_autodrive && !ee_r32(0x44744C) && !ee_r32(0x447454)) {
        drive_player_along_ilin(car);
    }
    apply_live_car_tuner_and_arcade(car);
}

void pie_update_split_seat(uint32_t car, uint32_t pad) {
    if (!valid(car, 0x1C34) || netplay_car::is_puppet(car)) return;
    if (g_pie_ctrl.ai_autodrive && !ee_r32(0x44744C) && !ee_r32(0x447454)) drive_player_along_ilin(car, pad);
}

extern "C" void f_001A2D20(){
    uint32_t updated_car=g_ee.r[4].uw[0];
    if(netplay_car::is_puppet(updated_car)) return;  // remote player's car: state comes from the network
    eod_battle_001A2D20();
    if(!valid(updated_car,0x1C34)) return;
    sync_opt_terrain_mask();
    struct Orders { uint32_t car; ~Orders() { if (match_hooks::drivers_driven) match_hooks::drivers_driven(car); if (match_hooks::driven) match_hooks::driven(car, true); } } orders{updated_car};  // whatever drove it, an order comes after
    if(ee_r32(0x3CF19C)!=0x18000224) return;
    uint32_t master=ee_r32(0x3CF194);
    if(!valid(master,battle_layout::kMasterSize) || ee_r32(master)!=battle_layout::kMasterVtable) return;
    uint32_t count=ee_r32(master+battle_layout::kCount);
    if(count<2 || count>battle_layout::kCapacity) return;
    for(uint32_t i=0;i<count;++i) {
        if(!battle_bots_is_ai_slot(i)) continue;
        uint32_t car=ee_r32(battle_layout::kParticipantTable+i*4);
        if(car==updated_car){
            if (open_world_ai::g_drive_slot_hook && open_world_ai::g_drive_slot_hook(i, car, master, count))
                return;
            // FR-12: Strictly disable Battle chase/ram AI fallback on open-world maps.
            const auto active_map = eod::vfs::active_map();
            if (active_map && !active_map->visual_track.empty()) {
                return;
            }
            drive(i,car,master,count);
            return;
        }
    }
}

// Builds the car of the current seat (descriptor at *0x447444). With "AI drives" on, a player's seat (bit 2 of +0xD8)
// is built with the event's own AI driver, so it races exactly like its opponents; cameras and HUD stay the player's.
extern "C" void port_001384C0(void);
extern "C" void f_001384C0(void) {
    poll_pie_live_control();
    const uint32_t flags = ee_r32(0x447444) + 0xD8;
    const uint8_t seat = ee_r8(flags);
    const bool replace = g_pie_ctrl.ai_autodrive && (seat & 4);
    if (replace) ee_w8(flags, uint8_t(seat & ~4u));
    port_001384C0();
    if (replace) ee_w8(flags, seat);
}
