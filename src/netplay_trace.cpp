// Default-off native diagnostics; separate explicit test controls/seed options
// modify native inputs only when requested. Normal offline behavior is retained.
#include "battle_layout.h"
#include "decomp_online_sim.h"
#include "netplay_trace.h"
#include "session_start.h"
#include "netplay_car.h"
#include "netplay_impact_fixture.h"
#include "netplay_impacts.h"
#include "netplay_modes_sync.h"
#include "netplay_session.h"
#include "mutator_hooks.h"
#include "../runtime/core/memory.h"
#include "../runtime/kernel/kernel.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {
FILE *trace() {
 static FILE *file = []() -> FILE * {
  const char *path = std::getenv("EOD_NETPLAY_TRACE");
  if (!path || !*path) return nullptr;
  FILE *f = std::fopen(path,"wb");
  if (!f) { std::perror("EOD_NETPLAY_TRACE"); std::abort(); }
  std::setvbuf(f,nullptr,_IOFBF,1024*1024);
  std::fputs("{\"event\":\"schema\",\"version\":2,\"boundary\":\"00177718-return\",\"car_bytes\":7168,\"block_bytes\":64}\n",f);
  return f;
 }();
 return file;
}
uint64_t step=0;
struct Settled { uint32_t car = 0; bool pushed = false; netplay_car::State before; } g_settled;   // this step only
uint32_t race_epoch=0;

// Directive 1 (w3-verify): 20Hz CSV kinematic trace emitter (EOD_NETPLAY_TRACE_CSV=<path>).
FILE *csv_trace() {
 static FILE *file = []() -> FILE * {
  const char *path = std::getenv("EOD_NETPLAY_TRACE_CSV");
  if (!path || !*path) return nullptr;
  FILE *f = std::fopen(path, "wb");
  if (!f) { std::perror("EOD_NETPLAY_TRACE_CSV"); return nullptr; }
  std::setvbuf(f, nullptr, _IOFBF, 256 * 1024);
  std::fputs("tick,slot,is_human,control_owner,pos_x,pos_y,pos_z,yaw,trailer_yaw,speed,g_force,ang_vel,hitch_intact,is_dnf,totaled,lap\n", f);
  return f;
 }();
 return file;
}

struct PrevSlotKinematics {
 bool valid = false;
 uint32_t last_tick = 0;
 float vel[3] = {};
 float peak_impulse_g = 0.0f;
};
PrevSlotKinematics g_prev_kin[battle_layout::kMaxCars] = {};

void record_csv_step() {
 FILE *f = csv_trace();
 if (!f) return;
 // 20Hz cadence (every 3 ticks at 60Hz) — always emit tick 0..60 at 20Hz as well.
 if ((step % 3) != 0) return;
 const uint32_t count = netplay_car::slot_count();
 const uint32_t native_tick = ee_r32(0x3CDA8C);
 const auto &ms = netplay::modes_sync::engine();
 for (uint32_t slot = 0; slot < count && slot < battle_layout::kMaxCars; ++slot) {
  const uint32_t car = netplay_car::car_of_slot(slot);
  if (!car) continue;
  netplay_car::State st;
  if (!netplay_car::read(car, st)) continue;
  const bool human = netplay_car::is_human(car);
  // Determine active control_owner: HUMAN (1) if remote human puppet or if local
  // driver wrapper active driver (+0x10) points to player (+0x0C), else AI (0).
  int control_owner = 0;
  if (human && netplay_car::is_puppet(car)) {
   control_owner = 1;
  } else {
   const uint32_t wrapper = ee_r32(car + 0x1C1C);
   if (wrapper && !(wrapper & 3) && wrapper <= EE_RAM_SIZE - 0x38) {
    const uint32_t active_drv = ee_r32(wrapper + 0x10);
    const uint32_t player_drv = ee_r32(wrapper + 0x0C);
    const uint32_t auto_drv   = ee_r32(wrapper + 0x08);
    if ((active_drv && active_drv == player_drv) ||
        (human && active_drv != auto_drv)) {
     control_owner = 1;
    }
   } else if (human) {
    control_owner = 1;
   }
  }
  const float yaw = std::atan2(st.pose[6], st.pose[8]); // forward=(pose[6],pose[7],pose[8])
  const uint32_t trl = netplay_car::attached_trailer(car);
  int hitch_intact = 0;
  float trailer_yaw = yaw;
  if (trl) {
   netplay_car::State tst;
   if (netplay_car::read(trl, tst)) {
    hitch_intact = 1;
    trailer_yaw = std::atan2(tst.pose[6], tst.pose[8]);
   }
  }
  const float speed = std::sqrt(st.vel[0] * st.vel[0] + st.vel[1] * st.vel[1] + st.vel[2] * st.vel[2]);
  const float ang_vel = std::sqrt(st.ang[0] * st.ang[0] + st.ang[1] * st.ang[1] + st.ang[2] * st.ang[2]);
  float dv_g = 0.0f;
  // Reset velocity diff across persistent-lobby Eve event transitions (native_tick wraps to 0).
  if (g_prev_kin[slot].valid && native_tick > g_prev_kin[slot].last_tick &&
      (native_tick - g_prev_kin[slot].last_tick) <= 6) {
   const float dt = static_cast<float>(native_tick - g_prev_kin[slot].last_tick) / 60.0f;
   const float dvx = st.vel[0] - g_prev_kin[slot].vel[0];
   const float dvy = st.vel[1] - g_prev_kin[slot].vel[1];
   const float dvz = st.vel[2] - g_prev_kin[slot].vel[2];
   const float dv = std::sqrt(dvx * dvx + dvy * dvy + dvz * dvz);
   dv_g = dv / (dt * 9.81f);
  }
  const float g_force = std::max(dv_g, g_prev_kin[slot].peak_impulse_g);
  g_prev_kin[slot].valid = true;
  g_prev_kin[slot].last_tick = native_tick;
  g_prev_kin[slot].vel[0] = st.vel[0];
  g_prev_kin[slot].vel[1] = st.vel[1];
  g_prev_kin[slot].vel[2] = st.vel[2];
  g_prev_kin[slot].peak_impulse_g = 0.0f;

  const auto &slot_st = ms.slot_state(static_cast<uint8_t>(slot));
  const int totaled = (st.damage_stage >= 10 || slot_st.totaled) ? 1 : 0;
  const int is_dnf = slot_st.is_dnf ? 1 : 0;
  const uint32_t lap = slot_st.lap;
  std::fprintf(f, "%u,%u,%d,%d,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%.4f,%d,%d,%d,%u\n",
               native_tick, slot, human ? 1 : 0, control_owner,
               st.pose[9], st.pose[10], st.pose[11], yaw, trailer_yaw,
               speed, g_force, ang_vel, hitch_intact, is_dnf, totaled, lap);
 }
 if ((step % 60) == 0) std::fflush(f);
}
void record_step() {
 FILE *f=trace(); if(!f)return;
 std::fprintf(f,"{\"event\":\"tick\",\"step\":%llu,\"vblank\":%llu,\"native_frame\":%u,\"clock_bits\":%u,\"phase\":%u,\"cars\":[",
  (unsigned long long)step,(unsigned long long)kernel_vblank_count(),ee_r32(0x3CDA8C),ee_r32(0x3CDACC),ee_r32(0x3CDAE8));
 uint32_t count=ee_r32(0x48522C);
 if(step==1) {
  const char *path=std::getenv("EOD_NETPLAY_INITIAL_RAM");
  if(path && *path) {
   FILE *snapshot=std::fopen(path,"wb");
   if(!snapshot) {std::perror("EOD_NETPLAY_INITIAL_RAM");std::abort();}
   uint8_t page[4096];
   for(uint32_t a=0;a<EE_RAM_SIZE;a+=sizeof(page)) {
    ee_read_block(a,page,sizeof(page));
    if(std::fwrite(page,1,sizeof(page),snapshot)!=sizeof(page))std::abort();
   }
   std::fclose(snapshot);
  }
 }
 if(count>16) { std::fprintf(stderr,"netplay trace invalid driver count %u\n",count); std::abort(); }
 for(uint32_t i=0;i<count;++i) {
  uint32_t driver=ee_r32(battle_layout::kDriverTable+4*i);
  uint32_t car=(driver && driver<EE_RAM_SIZE-8 && !(driver&3))?ee_r32(driver+4):0;
  std::fprintf(f,"%s{\"driver\":%u,\"car\":%u,\"blocks\":[",i?",":"",driver,car);
  if(car && !(car&3) && car<EE_RAM_SIZE-0x1c00) {
   for(uint32_t off=0;off<0x1c00;off+=64) {
    // All bytes in this diagnostic range, including unknown fields, participate.
    uint64_t hash=14695981039346656037ull;
    for(uint32_t j=0;j<64;++j) {hash^=ee_r8(car+off+j);hash*=1099511628211ull;}
    std::fprintf(f,"%s\"%016llx\"",off?",":"",(unsigned long long)hash);
   }
  }
  std::fputs("],\"probe_c40\":[",f);
  if(car && !(car&3) && car<EE_RAM_SIZE-0x1c00) {
   for(uint32_t j=0;j<64;j+=4) std::fprintf(f,"%s%u",j?",":"",ee_r32(car+0xc40+j));
  }
  std::fputs("]}",f);
 }
 std::fprintf(f,"],\"driver_count\":%u,\"seed_state\":[",count);
 for(uint32_t i=0;i<6;++i)std::fprintf(f,"%s%u",i?",":"",ee_r32(0x4473b0+i*4));
 std::fputs("],\"rng_streams\":[",f);
 for(uint32_t stream=0;stream<6;++stream) {
  uint64_t hash=14695981039346656037ull;
  for(uint32_t j=0;j<0x19c;++j){hash^=ee_r8(0x3cc470+stream*0x19c+j);hash*=1099511628211ull;}
  std::fprintf(f,"%s\"%016llx\"",stream?",":"",(unsigned long long)hash);
 }
 std::fputs("]}\n",f);
}
}
void netplay_trace_pad(int port,int slot,uint32_t length,const uint8_t *data) {
 FILE *f=trace();if(!f)return;
 std::fprintf(f,"{\"event\":\"pad_read\",\"step\":%llu,\"vblank\":%llu,\"port\":%d,\"slot\":%d,\"length\":%u,\"bytes\":\"",
 (unsigned long long)step,(unsigned long long)kernel_vblank_count(),port,slot,length);
 for(int i=0;i<20;++i)std::fprintf(f,"%02x",data[i]);
 std::fputs("\"}\n",f);
}
// SLUS_209.10's incident dispatcher (2577F0) starts this orbit for a qualifying
// crash. The native single-viewport check passes on every online machine. The
// orbit requests a physics pause at 1D4020 and resumes after 3s at 1C6AF0.
#include "decomp_race_lifecycle.h"

extern "C" void f_001D3FB8(void) {
    if (netplay::session().event_active()) {
        if (std::getenv("EOD_NETPLAY_LIFECYCLE"))
            std::fprintf(stderr, "[netplay] crash camera skipped at native tick %u\n", ee_r32(0x003CDA8C));
        return;
    }
    eod_race_001D3FB8();
}

extern "C" void decomp_car_apply_solved_contact(void);  // 0x189648 as readable C++ (src/decomp_vehicle_control.cpp)
extern "C" void f_00189648(void) {
    // This native callback receives the solved impulse for each body. It
    // calls the damage routine only above a second, higher threshold.
    // A light push still needs the same ownership handoff as a hard hit.
    const uint32_t victim = R[4].uw[0], impulse = R[5].uw[0], other = R[8].uw[0];
    if (netplay::session().event_active() &&
        impulse && !(impulse & 3) && impulse <= EE_RAM_SIZE - 12) {
        float v[3];
        ee_read_block(impulse, v, sizeof(v));
        const uint32_t native_tick = ee_r32(0x3CDA8C);
        const bool is_trailer_or_tow =
            (victim && !(victim & 3) && victim <= EE_RAM_SIZE - 0x1C34 &&
             (ee_r32(victim + netplay_car::kType) == 0x56 || netplay_car::attached_trailer(victim) != 0));
        const bool is_stunt = netplay::modes_sync::engine().is_stunt_mode();
        // PHY-001 / PHY-002: Clamp solved contact impulse before native physics applies it.
        if (netplay::impacts::clamp_contact_impulse(v, native_tick, is_trailer_or_tow, is_stunt)) {
            ee_write_block(impulse, v, sizeof(v));
        }
        // Record impulse G-force for Directive 1 CSV trace.
        const float mag = std::sqrt(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
        const float imp_g = mag / (1500.0f * 9.81f);
        const uint32_t sc = netplay_car::slot_count();
        for (uint32_t s = 0; s < sc && s < battle_layout::kMaxCars; ++s) {
            if (netplay_car::car_of_slot(s) == victim) {
                g_prev_kin[s].peak_impulse_g = std::max(g_prev_kin[s].peak_impulse_g, imp_g);
                break;
            }
        }
        if (R[7].uw[0] == 0x6D && other && !(other & 3) && other <= EE_RAM_SIZE - 0x1E0) {
            const float strength2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
            motion_watch::touched(victim, ee_r32(other + 0x1DC), std::sqrt(strength2));
            // Only a hit that dents hands the car over. Each computer works out leaning and rubbing by itself:
            // handing over on every touch shook the players' cars back and forth for as long as they touched.
            if (strength2 > 300.f * 300.f) {
                netplay::session().car_contact(victim, static_cast<int32_t>(ee_r32(other + 0x1DC)), other);
                if (const uint32_t at = R[6].uw[0]; at && !(at & 3) && at <= EE_RAM_SIZE - 12) {
                    float point[3];
                    ee_read_block(at, point, sizeof point);
                    netplay::session().feel_hit(victim, other, v, point);
                }
            }
            if (victim == g_settled.car) g_settled.pushed = true;
        }
    }
    decomp_car_apply_solved_contact();
}

namespace motion_watch {
namespace {
struct Last { uint32_t car = 0, n = 0; float path = 0, driven = 0; float x[3] = {}, z[3] = {}, nose = 0, turn = 0, turn_change = 0; uint32_t still = 0; };
Car g_cars[battle_layout::kMaxCars];
Last g_last[battle_layout::kMaxCars];
Clock g_clock;
uint32_t g_tick = 0;
uint64_t g_at = 0;
}  // namespace
struct Touch { uint32_t body = 0; uint8_t other = 255; float impulse = 0; };
Touch g_touch[battle_layout::kMaxCars];
static const char *paths_folder() {
    static const char *const folder = std::getenv("EOD_ONLINE_PATHS") ? std::getenv("EOD_USER_DATA_DIR") : nullptr;
    return folder;
}
void touched(uint32_t body, uint32_t other_slot, float impulse) {
    if (!paths_folder()) return;
    for (uint32_t slot = 0; slot < netplay_car::slot_count(); ++slot) if (netplay_car::car_of_slot(slot) == body) {
        if (impulse > g_touch[slot].impulse) g_touch[slot] = {body, uint8_t(std::min(other_slot, 255u)), impulse};
        return;
    }
}
static void write_paths(uint32_t tick, bool fresh) {
    if (!paths_folder()) return;
    static FILE *file = nullptr;
    if (fresh || !file) {
        if (file) std::fclose(file);
        file = std::fopen((std::string(paths_folder()) + "/race_paths.bin").c_str(), "wb");
    }
    if (!file) return;
    for (uint32_t slot = 0; slot < netplay_car::slot_count(); ++slot) {
        const uint32_t body = netplay_car::car_of_slot(slot);
        netplay_car::State s;
        if (!body || !netplay_car::read(body, s)) continue;
        PathStep row{};
        row.tick = tick; row.slot = uint8_t(slot); row.remote = netplay_car::is_puppet(body); row.stage = uint8_t(s.damage_stage);
        row.hit_by = g_touch[slot].other; row.impulse = g_touch[slot].impulse;
        std::copy(s.pose + 9, s.pose + 12, row.pos);
        netplay_car::matrix_to_quat(s.pose, row.quat);
        std::copy(s.vel, s.vel + 3, row.vel); std::copy(s.ang, s.ang + 3, row.ang);
        std::fwrite(&row, sizeof row, 1, file);
        g_touch[slot] = {};
    }
    if (tick % 60 == 0) std::fflush(file);
}
const Car &car(uint32_t slot) { return g_cars[slot]; }
const Clock &clock() { return g_clock; }
void put_back(uint32_t slot) { if (slot < std::size(g_last)) { ++g_cars[slot].placed; g_last[slot] = {}; } }
void reset() {
    std::fill(std::begin(g_cars), std::end(g_cars), Car{});
    std::fill(std::begin(g_last), std::end(g_last), Last{});
    g_clock = {};
    g_at = 0;
}
static void step() {
    const uint32_t tick = ee_r32(0x3CDA8C);
    const uint64_t now = platform_time_us();
    write_paths(tick, tick <= g_tick);
    if (tick <= g_tick) reset();   // the next race
    if (g_at) {
        const float ms = float(now - g_at) / 1000.f;
        ++g_clock.steps;
        g_clock.late += ms > 33.4f;
        g_clock.doubled += ms < 4.f;
        g_clock.skipped += tick != g_tick + 1;
        g_clock.worst_ms = std::max(g_clock.worst_ms, ms);
    }
    g_tick = tick;
    g_at = now;
    for (uint32_t slot = 0; slot < netplay_car::slot_count(); ++slot) {
        netplay_car::State s;
        const uint32_t body = netplay_car::car_of_slot(slot);
        if (!body || !netplay_car::read(body, s)) continue;
        Car &c = g_cars[slot];
        Last &l = g_last[slot];
        c.human = netplay_car::is_human(body);
        c.remote = netplay_car::is_puppet(body);
        const float x = s.pose[9], z = s.pose[11], nose = std::atan2(s.pose[6], s.pose[8]);
        if (l.car != body) l = {body};
        const float dx = l.n ? x - l.x[0] : 0, dz = l.n ? z - l.z[0] : 0, moved = std::hypot(dx, dz);
        if (moved > 3.f) { ++c.placed; l = {body}; }   // put back on the track or respawned
        const float turn = l.n ? std::remainder(nose - l.nose, 6.2831853f) : 0;
        const float turn_change = l.n > 1 ? turn - l.turn : 0;
        if (l.n >= 3 && s.pose[4] > .7f) {   // on its roof or side a car has no heading, and it tumbles
            // Change of the step's length and direction now, and one step ago.
            const float ax = dx - (l.x[0] - l.x[1]), az = dz - (l.z[0] - l.z[1]);
            const float bx = l.x[0] - 2 * l.x[1] + l.x[2], bz = l.z[0] - 2 * l.z[1] + l.z[2];
            const float opposite = -(ax * bx + az * bz), hop = opposite > 0 ? std::sqrt(opposite) : 0;
            const float turned_back = -turn_change * l.turn_change, turn_hop = turned_back > 0 ? std::sqrt(turned_back) * 57.29578f : 0;
            ++c.steps;
            c.hops += hop > kHop;
            if (hop > c.worst_hop) { c.worst_hop = hop; c.worst_tick = tick; }
            const float speed = std::hypot(s.vel[0], s.vel[2]);
            l.path += moved; l.driven += speed / 60.f;
            if (l.n % 10 == 0) {
                if (l.driven > 1.4f) {   // above 30 km/h
                    const float surge = std::fabs(l.path / l.driven - 1.f) * 100.f;
                    ++c.surge_steps; c.surge_sum += surge; c.surges += surge > kSurge;
                    c.worst_surge = std::max(c.worst_surge, surge);
                }
                l.path = l.driven = 0;
            }
            l.still = speed > 3.f && moved < .2f * speed / 60.f ? l.still + 1 : 0;
            c.frozen += l.still == 4;   // one step is a car meeting a wall
            if (l.still == 4) fprintf(stderr, "[motion] frozen slot %d tick %u %s speed %.1f moved %.3f at %.1f %.1f %.1f up %.2f vel %.1f %.1f %.1f was %.3f %.3f\n", int(slot), tick, c.remote ? "remote" : "own",
                speed, moved * 60.f, s.pose[9], s.pose[10], s.pose[11], s.pose[4], s.vel[0], s.vel[1], s.vel[2], std::hypot(l.x[0] - l.x[1], l.z[0] - l.z[1]) * 60.f, std::hypot(l.x[1] - l.x[2], l.z[1] - l.z[2]) * 60.f);
            c.turn_hops += turn_hop > kTurnHop;
            c.worst_turn = std::max(c.worst_turn, turn_hop);
        }
        l.x[2] = l.x[1]; l.x[1] = l.x[0]; l.x[0] = x;
        l.z[2] = l.z[1]; l.z[1] = l.z[0]; l.z[0] = z;
        l.nose = nose; l.turn = turn; l.turn_change = turn_change;
        ++l.n;
    }
}
}  // namespace motion_watch
static void watch_motion() { motion_watch::step(); }

extern "C" void f_00177718(void) {
 netplay::session().step_begin();
 // This hook wraps only the simulation step. The enclosing native race loop
 // still runs, sees session_abort_event's exit flags and performs teardown.
 if (!netplay::session().step_allowed()) return;
 netplay_car::before_step();
 g_settled = {};
 if (const uint32_t mine = netplay::session().host_settles(); mine && netplay_car::read(mine, g_settled.before)) g_settled.car = mine;
 eod_online_sim_00177718(); ++step;
 // The host works out this crash and its verdict comes every other step. Pushing the car here as well undid each
 // verdict, and the car shuddered: it goes on at the speed the host gave it.
 if (netplay_car::State now; g_settled.pushed && netplay_car::read(g_settled.car, now)) {
  for (int k = 0; k < 3; ++k) {
   now.vel[k] = g_settled.before.vel[k]; now.ang[k] = g_settled.before.ang[k];
   now.pose[9 + k] = g_settled.before.pose[9 + k] + now.vel[k] / 60.f;
  }
  netplay_car::write(g_settled.car, now);
 }
 // Online post-step safety clamp (PHY-001 / PHY-002 / PHY-005) and 20Hz CSV trace.
 if (netplay::session().event_active()) {
  const uint32_t native_tick = ee_r32(0x3CDA8C);
  const bool is_stunt = netplay::modes_sync::engine().is_stunt_mode();
  const float grav_scale = mutator_hooks::hud.local_gravity_scale > 0.05f ? mutator_hooks::hud.local_gravity_scale : 1.0f;
  const uint32_t sc = netplay_car::slot_count();
  for (uint32_t s = 0; s < sc && s < battle_layout::kMaxCars; ++s) {
   const uint32_t car = netplay_car::car_of_slot(s);
   if (!car) continue;
   if (!netplay_car::is_puppet(car) || native_tick <= 60) {
    netplay::impacts::clamp_native_car_velocities(car, native_tick, is_stunt, grav_scale);
   }
   // Never write the active driver (wrapper +0x10) here: f_00190A38 is the only handover. It stops the computer's driver
   // and starts the player's, and does neither when the player is already marked active.
   if (native_tick <= 60) {
    if (const uint32_t trl = netplay_car::attached_trailer(car)) {
     netplay::impacts::clamp_native_car_velocities(trl, native_tick, is_stunt, grav_scale);
     // ASSERT-SPAWN-STABLE: Keep trailer yaw within 10deg of tow car during rolling start.
     netplay_car::State cst, tst;
     if (netplay_car::read(car, cst) && netplay_car::read(trl, tst)) {
      const float cy = std::atan2(cst.pose[6], cst.pose[8]);
      const float ty = std::atan2(tst.pose[6], tst.pose[8]);
      float dy = ty - cy;
      while (dy > 3.14159265f) dy -= 6.2831853f;
      while (dy < -3.14159265f) dy += 6.2831853f;
      if (std::fabs(dy) > 0.14f) { // > ~8 deg
       netplay_car::State aligned = netplay_car::lerp(tst, cst, 0.70f);
       aligned.pose[9] = tst.pose[9]; aligned.pose[10] = tst.pose[10]; aligned.pose[11] = tst.pose[11];
       netplay_car::write(trl, aligned);
      }
     }
    }
   }
  }
 }
 record_step();
 record_csv_step();
 netplay_car::after_step(); netplay::session().step_end();
 watch_motion();
}

// The original pause menu (Resume, Restart, Quit). Online the race goes on for everybody and START opens the new menu.
extern "C" void port_00114330(void);
extern "C" void f_00114330(void) {
 if (netplay::session().event_active()) {
  std::fprintf(stderr, "[netplay] original pause menu refused, kind %u, asked at %08x\n", R[4].uw[0], R[31].uw[0]);
  return;
 }
 if (original_pause_refused()) return;
 port_00114330();
}

extern "C" void f_0038FF40_orig(void);
extern "C" void f_0038FF40(void) {
 const uint32_t port=R[4].uw[0], slot=R[5].uw[0], dst=R[6].uw[0];
 f_0038FF40_orig();
 if(port==0 && dst<EE_RAM_SIZE-32 && R[2].uw[0]>=4) {
  // online lobby START while the native main menu waits: press ACTION for the player
  uint16_t press=netplay::session().menu_buttons();
  const auto &fixture = netplay_impact_fixture::observation;
  static const bool recovery_drive = netplay_impact_fixture::enabled() && std::getenv("EOD_NETPLAY_TEST_BATTLE_RESPAWN");
  const bool driver = (fixture.observer && fixture.local_slot == 2) ||
                      (recovery_drive && fixture.local_slot == 0 && fixture.tick >= 135);
  if (slot == 0 && driver && netplay::session().event_active() && netplay::session().step_allowed()) {
   // Hold the fixture driver's real native accelerator after the starting grid is
   // bound. An absolute vblank script could select a menu on slower hosts.
   press |= 0x4000;
   if (R[2].uw[0] > 14) ee_w8(dst + 14, 220);
  }
  if(press){uint16_t keys=uint16_t(~(ee_r8(dst+2)|(ee_r8(dst+3)<<8)));keys|=press;ee_w8(dst+2,uint8_t(~keys));ee_w8(dst+3,uint8_t(~keys>>8));}
 }
 if(trace() && R[2].uw[0] && dst<EE_RAM_SIZE-32) {
  uint8_t bytes[20]={}; const uint32_t n=R[2].uw[0]<20?R[2].uw[0]:20;
  ee_read_block(dst,bytes,n);netplay_trace_pad(port,slot,R[2].uw[0],bytes);
 }
}

#include "netplay_control.h"
extern "C" void f_00191548(void) {
 const uint32_t input=R[4].uw[0], car=R[5].uw[0];
 eod_online_sim_00191548();
 if(!input || input>=EE_RAM_SIZE-48)return;
 const uint32_t record=ee_r32(input+8);
 if(!record || record>=EE_RAM_SIZE-6)return;
 static bool pattern=[](){const char *s=std::getenv("EOD_NETPLAY_TEST_CONTROLS");return s && *s=='1';}();
 if(pattern) {
  uint32_t player=0;
  const uint32_t count=ee_r32(0x48522c);
  if(count>16)std::abort();
  for(uint32_t i=0;i<count;++i) {
   const uint32_t d=ee_r32(battle_layout::kDriverTable+i*4);
   if(!d || d>=EE_RAM_SIZE-8 || (d&3))std::abort();
   const uint32_t c=ee_r32(d+4);
   if(c==car)break;
   if(c && c<EE_RAM_SIZE-0x1e4 && ee_r32(c+0x1e0)==0x50)++player;
  }
  uint8_t data[4];netplay::encode_control(netplay::test_control(uint64_t(ee_r32(0x3cda8c))+1,player),data);
  ee_write_block(record,data,sizeof(data));
 }
 FILE *f=trace();if(!f)return;
 std::fprintf(f,"{\"event\":\"driver_input\",\"step\":%llu,\"native_frame\":%u,\"car\":%u,\"record\":\"",(unsigned long long)(step+1),ee_r32(0x3cda8c),car);
 for(int i=0;i<6;++i)std::fprintf(f,"%02x",ee_r8(record+i));
 std::fprintf(f,"\",\"test_pattern\":%s}\n",pattern?"true":"false");
}

extern "C" void f_00176918(void) {
 const uint32_t dst=R[4].uw[0];
 eod_race_00176918();
 const char *env=std::getenv("EOD_NETPLAY_SEED");
 if(!env || !*env)return;
 char *end=nullptr;const unsigned long value=std::strtoul(env,&end,10);
 if(*end || value>0xfffffffful || dst<0x4473b0 || dst>0x4473c0 || (dst-0x4473b0)%8) {
  std::fputs("invalid netplay seed or unexpected seed destination\n",stderr);std::abort();
 }
 const auto seeds=netplay::session_seeds(uint32_t(value),(dst-0x4473b0)/8);
 ee_w32(dst,seeds.first);ee_w32(dst+4,seeds.second);
 FILE *f=trace();if(f)std::fprintf(f,"{\"event\":\"session_seed\",\"dst\":%u,\"first\":%u,\"second\":%u}\n",dst,seeds.first,seeds.second);
}

extern "C" void f_0012EF50(void);
extern "C" void f_00176698(void) {
 const uint32_t previous=ee_r32(0x3cda8c), next=R[4].uw[0];
 eod_race_00176698();
 static const bool align=[](){const char *s=std::getenv("EOD_NETPLAY_ALIGN_START");return s && *s=='1';}();
 if(!align || !netplay::begins_epoch(previous,next,step>0))return;
 const char *env=std::getenv("EOD_NETPLAY_SEED");
 if(!env || !*env){std::fputs("start alignment requires explicit session seed\n",stderr);std::abort();}
 char *end=nullptr;const unsigned long seed=std::strtoul(env,&end,10);
 if(*end || seed>0xfffffffful)std::abort();
 // Race seed-pair slots B0/B8/C0 correspond to native streams4/3/5.
 // Preserve those meanings while giving remaining streams agreed session seeds.
 const uint32_t ordinal[6]={3,4,5,1,0,2};
 const EEState saved=g_ee;
 for(uint32_t stream=0;stream<6;++stream) {
  const auto pair=netplay::session_seeds(uint32_t(seed),ordinal[stream]);
  R[4].ud[0]=stream;R[5].ud[0]=pair.first;R[6].ud[0]=pair.second;
  f_0012EF50();
 }
 g_ee=saved;
 ee_w32(0x3cdae8,0);
 ++race_epoch;
 FILE *f=trace();if(f)std::fprintf(f,"{\"event\":\"race_start_epoch\",\"after_step\":%llu,\"previous_native_frame\":%u,\"seed\":%lu,\"input_phase\":0}\n",(unsigned long long)step,previous,seed);
}

namespace {
void trace_rng0(const char *kind,uint32_t stream,uint32_t caller) {
 static const bool enabled=[](){const char *s=std::getenv("EOD_NETPLAY_TRACE_RNG");return s && *s=='1';}();
 static uint32_t count=0;
 if(!enabled || stream!=0 || !race_epoch)return;
 FILE *f=trace();if(!f)return;
 if(count++>=100000) {if(count==100001)std::fputs("{\"event\":\"rng_trace_limit\"}\n",f);return;}
 std::fprintf(f,"{\"event\":\"rng0_call\",\"kind\":\"%s\",\"step\":%llu,\"native_frame\":%u,\"caller\":%u,\"float_bits\":%u,\"integer\":%u}\n",kind,(unsigned long long)step,ee_r32(0x3cda8c),caller,FPR[0].u,R[2].uw[0]);
}
}
extern "C" void port_0012F3C8(void);
extern "C" void f_0012F3C8(void) {const uint32_t s=R[4].uw[0],c=R[31].uw[0];port_0012F3C8();trace_rng0("float",s,c);}
extern "C" void port_0012F470(void);
extern "C" void f_0012F470(void) {const uint32_t s=R[4].uw[0],c=R[31].uw[0];port_0012F470();trace_rng0("range",s,c);}
extern "C" void port_0012F4F0(void);
extern "C" void f_0012F4F0(void) {const uint32_t s=R[4].uw[0],c=R[31].uw[0];port_0012F4F0();trace_rng0("bound",s,c);}

// Driver wrapper (car+0x1C1C): a0 = wrapper, a1 = the driver that takes over (wrapper+8 or wrapper+12).
// Diagnostic: with EOD_NETPLAY_DEBUG each switch is logged with its caller.
extern "C" void f_00190A38(void) {
 const uint32_t wrapper = R[4].uw[0];
 uint32_t driver = R[5].uw[0];
 // LOG-003 / ASSERT-HUMAN-CONTROL: In active online races after green flag (started != 0),
 // prevent stale rolling-start or sync flags from handing a non-wrecked local human car to AI autopilot.
 if (!session_test_auto_drive() && netplay::session().event_active() && ee_r32(0x3cf198) != 0 &&
     wrapper && !(wrapper & 3) && wrapper <= EE_RAM_SIZE - 0x38) {
  const uint32_t car = ee_r32(wrapper + 32);
  const uint32_t autopilot = ee_r32(wrapper + 8);
  const uint32_t player = ee_r32(wrapper + 12);
  if (car && player && driver == autopilot &&
      netplay_car::is_human(car) && !netplay_car::is_puppet(car)) {
   netplay_car::State st;
   if (netplay_car::read(car, st) && st.damage_stage < 10) {
    driver = player;
    R[5].ud[0] = player;
    ee_w32(0x3ce55c, 0); // clear force_auto
   }
  }
 }
 static const bool debug=std::getenv("EOD_NETPLAY_DEBUG")!=nullptr;
 if(debug){
  const uint32_t state=R[17].uw[0],master=ee_r32(0x3cf194);
  const bool frame_choice=R[31].uw[0]==0x18e924;
  const uint32_t phase=frame_choice && state && !(state&3) && state<EE_RAM_SIZE-84?ee_r32(state+80):~0u;
  static uint32_t last[6]={~0u,~0u,~0u,~0u,~0u,~0u};
  const uint32_t now[6]={driver,R[31].uw[0],phase,ee_r32(0x3cf198),ee_r32(0x3ce560),ee_r32(0x3ce55c)};
  if(std::memcmp(last,now,sizeof now)){
   std::memcpy(last,now,sizeof now);
   std::fprintf(stderr,"[netplay] race state=%08x vtbl=%08x\n",state,state&&!(state&3)&&state<EE_RAM_SIZE-4?ee_r32(state):0);
   std::fprintf(stderr,"[netplay] driver switch car=%08x to=%s ra=%08x step=%u phase=%d master=%08x vtbl=%08x started=%u force_human=%u force_auto=%u w40=%u w44=%u w48=%u participant=%08x\n",
                ee_r32(wrapper+32),driver==ee_r32(wrapper+12)?"player":driver==ee_r32(wrapper+8)?"autopilot":"none",R[31].uw[0],ee_r32(0x3cda8c),(int)phase,
                master,master&&!(master&3)&&master<EE_RAM_SIZE-4?ee_r32(master):0,now[3],now[4],now[5],ee_r32(wrapper+40),ee_r32(wrapper+44),ee_r32(wrapper+48),ee_r32(wrapper+28));
  }
 }
 eod_online_sim_00190A38();
}
