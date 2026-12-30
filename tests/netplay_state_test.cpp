// Netplay state sync: wire format, quaternion/pose maths, remote-car smoothing, puppet writes.
#include "netplay_eve.h"
#include "core/memory.h"
#include "netplay_car.h"
#include "netplay_peer_activity.h"
#include "netplay_names.h"
#include "netplay_wire.h"
#include "netplay_battle.h"
#include "netplay_chicken.h"
#include "netplay_hit.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <limits>
using namespace netplay_car;
uint8_t *g_ram;
extern "C" uint8_t ee_read8_slow(uint32_t a) { return g_ram[a]; }
extern "C" void ee_write8_slow(uint32_t a, uint8_t v) { g_ram[a] = v; }
extern "C" uint16_t ee_read16_slow(uint32_t a) { uint16_t v; std::memcpy(&v, g_ram + a, 2); return v; }
extern "C" void ee_write16_slow(uint32_t a, uint16_t v) { std::memcpy(g_ram + a, &v, 2); }
extern "C" uint32_t ee_read32_slow(uint32_t a) { uint32_t v; std::memcpy(&v, g_ram + a, 4); return v; }
extern "C" void ee_write32_slow(uint32_t a, uint32_t v) { std::memcpy(g_ram + a, &v, 4); }
extern "C" uint64_t ee_read64_slow(uint32_t a) { uint64_t v; std::memcpy(&v, g_ram + a, 8); return v; }
extern "C" void ee_write64_slow(uint32_t a, uint64_t v) { std::memcpy(g_ram + a, &v, 8); }
static std::vector<uint8_t> ram(EE_RAM_SIZE);
static void require(bool ok, const char *msg) { if (!ok) { std::fprintf(stderr, "FAIL: %s\n", msg); std::exit(1); } }
static float getf(uint32_t a) { float f; std::memcpy(&f, g_ram + a, 4); return f; }
static State make(float x, float z, float yaw, float vx, float vz) {
    State s; float c = std::cos(yaw), n = std::sin(yaw);
    float m[9] = {c, 0, n, 0, 1, 0, -n, 0, c};
    std::memcpy(s.pose, m, sizeof m); s.pose[9] = x; s.pose[10] = 1; s.pose[11] = z; s.vel[0] = vx; s.vel[2] = vz; s.steer = .25f; s.gas = 1; s.gear = 3; s.damage = .4f;
    return s;
}
static uint64_t simulated_time;
uint64_t platform_time_us() { return simulated_time; }

int main() {
    netplay::PeerActivity peer;
    simulated_time = 100;
    peer.heard();
    // The next poll takes six seconds to drain, and accepts a packet at its end.
    simulated_time += 6000000;
    peer.heard();
    simulated_time += 1;
    if (peer.expired()) return 1;
    simulated_time -= 2;
    if (peer.expired()) return 1;
    simulated_time += 5000001;
    if (peer.expired()) return 1;
    ++simulated_time;
    if (!peer.expired()) return 1;
    {
        using namespace netplay;
        ChickenEvent shot;
        shot.slot = 3; shot.shot = 48; shot.life = 901;
        shot.position = {3.5f, 1.2f, -8.f}; shot.velocity = {1.f, 2.f, 42.f};
        Writer w;
        put_chicken(w, shot);
        ChickenEvent decoded;
        Reader full(w.b.data(), w.b.size());
        require(get_chicken(full, decoded) && decoded.shot == 48 &&
                decoded.position == shot.position && decoded.velocity == shot.velocity, "chicken launch round trip");
        Reader truncated(w.b.data(), w.b.size()-1);
        require(!get_chicken(truncated, decoded), "chicken packet rejects missing velocity");
        auto bad_shot = shot;
        bad_shot.velocity[1] = std::numeric_limits<float>::quiet_NaN();
        Writer invalid; put_chicken(invalid, bad_shot);
        Reader bad(invalid.b.data(), invalid.b.size());
        require(!get_chicken(bad, decoded), "chicken packet rejects nonfinite velocity");

        auto prop = shot;
        prop.action = ChickenAction::Prop;
        prop.prop.type = chicken_prop::Type::Panel;
        prop.prop.object = 2; prop.prop.part = 1u << 8; prop.prop.donor_life = 356;
        prop.prop.pose = {1,0,0, 0,1,0, 0,0,1, -12,0.4f,43};
        prop.prop.impulse = {-12500,6250,0};
        prop.prop.point = {-11.7f,0.6f,42.9f};
        Writer contact; put_chicken(contact, prop);
        Reader contact_in(contact.b.data(), contact.b.size());
        require(get_chicken(contact_in, decoded) && decoded.prop.impulse == prop.prop.impulse &&
                decoded.prop.pose == prop.prop.pose && decoded.prop.point == prop.prop.point &&
                decoded.prop.part == prop.prop.part && decoded.prop.donor_life == prop.prop.donor_life,
                "host-selected loose part preserves identity, pose, impulse and contact point");
        ChickenChannel sent_props, received_props;
        auto contact_blast = shot; contact_blast.action = ChickenAction::Blast;
        require(sent_props.queue(contact_blast) && sent_props.queue(prop), "queue blast and its prop contact");
        sent_props.transmit(1, [&](uint32_t serial, const ChickenEvent &event) {
            if (serial == 2) received_props.receive(serial, event); // initial blast datagram lost
        });
        std::vector<ChickenAction> delivered;
        auto accept = [&](const ChickenEvent &event) { delivered.push_back(event.action); return true; };
        received_props.apply(accept);
        require(delivered.empty(), "prop waits behind its missing blast");
        sent_props.transmit(100002, [&](uint32_t serial, const ChickenEvent &event) {
            received_props.receive(serial, event); received_props.receive(serial, event);
        });
        received_props.apply(accept);
        require(delivered == std::vector<ChickenAction>{ChickenAction::Blast, ChickenAction::Prop},
                "retransmitted prop contact applies exactly once following the blast");

        prop.prop.part = 3;
        Writer bad_part; put_chicken(bad_part, prop);
        Reader part_in(bad_part.b.data(), bad_part.b.size());
        require(!get_chicken(part_in, decoded), "two combined panel bits cannot identify a detached part");

        auto blast = shot; blast.action = ChickenAction::Blast;
        auto next = shot; next.shot++;
        ChickenChannel source, sink;
        require(source.queue(shot) && source.queue(blast) && source.queue(next), "queue consecutive shots");
        uint32_t applied = 0;
        source.transmit(1, [&](uint32_t seq, const ChickenEvent &e) {
            if (seq != 1) { sink.receive(seq, e); sink.receive(seq, e); }
        });
        sink.apply([&](const ChickenEvent &) { ++applied; return true; });
        require(!applied, "a reordered blast waits for its dropped launch");
        source.acknowledge(500); // impossible acknowledgement cannot discard the real launch
        uint32_t retries = 0;
        source.transmit(100002, [&](uint32_t seq, const ChickenEvent &e) {
            ++retries; sink.receive(seq, e);
        });
        require(retries == 3, "unacknowledged events retransmitted");
        std::vector<ChickenAction> effects;
        sink.apply([&](const ChickenEvent &e) {
            if (e.action == ChickenAction::Blast) return false; // native seat/life not ready
            effects.push_back(e.action); return true;
        });
        require(sink.received() == 1, "wait for native replay before acknowledging a blast");
        sink.apply([&](const ChickenEvent &e) { effects.push_back(e.action); return true; });
        require(effects == std::vector<ChickenAction>{ChickenAction::Launch, ChickenAction::Blast, ChickenAction::Launch},
                "lost, duplicate, reordered launch and blast replay in native order once");
        source.transmit(200003, [&](uint32_t seq, const ChickenEvent &e) { sink.receive(seq, e); });
        sink.apply([&](const ChickenEvent &) { ++applied; return true; });
        require(!applied, "lost acknowledgement does not double-apply a native effect");
        source.acknowledge(sink.received());
        source.transmit(300004, [&](uint32_t, const ChickenEvent &) { ++applied; });
        require(!applied, "completed stream stops sending");
    }
    {
        using namespace netplay;
        BattleFrame host, guest;
        host.tick = 480;
        host.seats[1].deaths = 1;
        host.seats[1].spawn_tick = 450;
        host.seats[1].spawn.pose[9] = 23;
        host.seats[0].kills = 1;
        Writer w;
        put_battle_frame(w, host, 2);
        Reader full(w.b.data(), w.b.size());
        require(get_battle_frame(full, 2, guest) && guest.seats[0].kills == 1 &&
                guest.seats[1].spawn.pose[9] == 23 && guest.seats[1].deaths == 1, "Battle life round trip");
        Reader short_frame(w.b.data(), w.b.size() - 1);
        require(!get_battle_frame(short_frame, 2, guest) && guest.tick == 480, "truncated Battle spawn preserves last frame");
        host.tick = 449;
        Writer future;
        put_battle_frame(future, host, 2);
        Reader bad(future.b.data(), future.b.size());
        require(!get_battle_frame(bad, 2, guest), "Battle spawn cannot come from a future simulation step");
    }
    {
        using namespace netplay::names;
        const Camera camera = {{2,3,4}, {{1,0,0}, {0,1,0}, {0,0,1}}, 320, -300, 640, 448};
        Tag tag{};
        require(project(camera, {2,3,14}, tag) && tag.x == .5f && tag.y == .5f, "tag at scene optical center");
        require(project(camera, {3,4,14}, tag) && tag.x > .5f && tag.y < .5f, "tag moves right and up");
        require(!project(camera, {2,3,3}, tag) && !project(camera, {100,3,14}, tag), "behind and off-screen tags culled");
        const Tube rail = {{0,0,0}, {0,0,1}, 1, 2};
        require(intersects(rail, {-5,0,0}, {5,0,0}), "tube body hides tag");
        require(intersects(rail, {0,.5f,6}, {0,.5f,2.5f}), "rounded end hides tag along tube axis");
        require(!intersects(rail, {0,1.5f,6}, {0,1.5f,-6}), "sightline clears tube");
        const Box wall = {{0,0,0}, {{0,0,1},{0,1,0},{-1,0,0}}, {2,1,.25f}};
        require(intersects(wall, {-5,0,0}, {5,0,0}), "rotated wall hides tag");
        require(!intersects(wall, {-5,2,0}, {5,2,0}), "tag above wall remains visible");
        const TerrainFace ground = {{{1,0,0}, {0,1,0}, {-1,-1,5}}, {0,1,0}, 0, 0};
        require(intersects(ground, {1,2,1}, {1,-3,1}), "terrain hides tag");
        require(!intersects(ground, {5,2,5}, {5,-3,5}), "outside terrain triangle remains visible");
        require(enabled("No-Rules Race", 0) && !enabled("Demolition Derby", 0), "race and derby name defaults");
        require(!enabled("No-Rules Race", toggle_bit("No-Rules Race")) &&
                enabled("Demolition Derby", toggle_bit("Demolition Derby")), "host can override each mode group");
    }

    // quaternion round trip over many orientations
    for (int i = 0; i < 200; ++i) {
        float yaw = i * 0.05f, c = std::cos(yaw), n = std::sin(yaw), p = std::sin(i * .13f) * .4f, cp = std::cos(p), sp = std::sin(p);
        float m[9] = {c, n * sp, n * cp, 0, cp, -sp, -n, c * sp, c * cp}, q[4], b[9];
        matrix_to_quat(m, q); quat_to_matrix(q, b);
        for (int k = 0; k < 9; ++k) require(std::fabs(m[k] - b[k]) < 1e-4f, "quaternion round trip");
    }
    // wire format
    {
        State a = make(12.5f, -40.25f, 1.1f, 3.f, -4.f); a.ang[1] = .7f; a.damage = .534291f; a.damage_stage = 3;
        netplay::Writer w; netplay::put_car(w, 5, 1234, a);
        netplay::Reader r(w.b.data(), w.b.size()); uint8_t slot; uint32_t tick; State b;
        require(netplay::get_car(r, slot, tick, b) && slot == 5 && tick == 1234, "wire header");
        require(std::fabs(b.pose[9] - 12.5f) < 1e-4f && std::fabs(b.pose[11] + 40.25f) < 1e-4f && std::fabs(b.vel[2] + 4.f) < 1e-4f, "wire position/velocity");
        for (int k = 0; k < 9; ++k) require(std::fabs(a.pose[k] - b.pose[k]) < 2e-3f, "wire orientation");
        require(std::fabs(b.ang[1] - .7f) < 1e-3f && std::fabs(b.steer - .25f) < 1e-3f && b.gear == 3 && b.damage == a.damage && b.damage_stage == 3, "wire controls/damage");
        auto corrupted = w.b;
        corrupted.back() = 255;
        netplay::Reader invalid(corrupted.data(), corrupted.size());
        require(!netplay::get_car(invalid, slot, tick, b), "invalid damage stage rejected");
        require(w.b.size() < 70, "snapshot stays compact");
        netplay::Reader bad(w.b.data(), 10); require(!netplay::get_car(bad, slot, tick, b), "truncated packet rejected");
    }
    // a remote car driving straight at 15 m/s, snapshots at 30 Hz: the puppet follows ~6 ticks behind, smoothly
    {
        Remote rc; float maxstep = 0, prev = 0;
        for (uint32_t t = 0; t <= 300; t += 2) rc.push(t, make(15.f * t / 60.f, 0, 0, 15, 0));
        // replay as if snapshots arrive live: feed two per two local steps
        Remote live; State shown;
        for (uint32_t t = 0; t < 240; ++t) {
            if (t % 2 == 0) live.push(t, make(15.f * t / 60.f, 0, 0, 15, 0));
            if (!live.ready()) continue;
            shown = live.advance();
            if (t > 30) { maxstep = std::fmax(maxstep, std::fabs(shown.pose[9] - prev)); }
            prev = shown.pose[9];
        }
        float expect = 15.f * (239 - 6) / 60.f;
        require(std::fabs(shown.pose[9] - expect) < 1.0f, "remote car trails by the interpolation delay");
        require(maxstep < 0.45f, "remote car moves smoothly (no jumps)");
    }
    {
        Remote nearby, distant;
        State now, buffered;
        for (uint32_t tick = 0; tick < 180; ++tick) {
            // At 20 m/s an extra 100 ms of visual buffering moves a
            // solid bumper two metres behind even the last received pose.
            const uint32_t sender_tick = 100 + tick;
            State leader = make(20.f * sender_tick / 60.f, 0, 0, 20, 0);
            State follower = make(leader.pose[9] - 5, 0, 0, 20, 0);
            State observer = make(leader.pose[9] - 100, 0, 0, 20, 0);
            if (!(tick % 2)) {
                State arrived = make(20.f * (sender_tick - 8) / 60.f, 0, 0, 20, 0);
                nearby.push(sender_tick - 8, arrived);
                distant.push(sender_tick - 8, arrived);
            }
            now = nearby.advance(100, nearby.proximity_to(follower), 266);
            buffered = distant.advance(100, distant.proximity_to(observer), 266);
            if (tick > 30) {
                require(std::fabs(now.pose[9] - leader.pose[9]) < .55f, "nearby solid car keeps its bumper near the owner");
                require(buffered.pose[9] + 3 < now.pose[9], "distant cars keep jitter protection");
            }
        }
    }
    {
        // A phone hotspot: 30 ms, then nothing for 0.6 s and everything at once. The close car keeps its place in time.
        Remote live; std::vector<std::pair<uint32_t, uint32_t>> flying; State shown; float worst = 0;
        const auto at = [](uint32_t t) { return make(20.f * t / 60.f, 0, 0, 20, 0); };
        for (uint32_t t = 0; t < 900; ++t) {
            if (t % 8 == 0) flying.push_back({std::max(t + 2, t % 300 > 200 && t % 300 < 238 ? t - t % 300 + 238 + (t % 300 - 200) / 3 : 0u), 100 + t});
            for (size_t i = 0; i < flying.size();) if (flying[i].first <= t) { live.push(flying[i].second, at(flying[i].second)); flying.erase(flying.begin() + i); } else ++i;
            if (!live.ready()) continue;
            shown = live.advance(100, 1, 60);
            if (t % 300 > 262 && t > 300) worst = std::fmax(worst, std::fabs(shown.pose[9] - at(100 + t).pose[9]));
        }
        require(worst < 5.f, "a gap in the packets does not move a close car back in time");
    }
    {
        Remote short_buffer, long_buffer;
        State recent, delayed;
        for (uint32_t tick = 0; tick < 240; ++tick) {
            if (tick % 2 == 0) {
                const State car = make(15.f * tick / 60.f, 0, 0, 15, 0);
                short_buffer.push(tick, car);
                long_buffer.push(tick, car);
            }
            recent = short_buffer.advance(60);
            delayed = long_buffer.advance(140);
        }
        require(std::fabs((recent.pose[9] - delayed.pose[9]) - 1.2f) < .1f,
                "80 ms of extra buffering at 15 m/s shifts the remote by 1.2 metres");
    }
    {
        Remote remote;
        auto intact = make(0, 0, 0, 10, 0);
        auto hit = intact; hit.damage = .58f; hit.damage_stage = 3;
        remote.push(1, intact); remote.advance();
        remote.push(3, hit); remote.push(2, intact);
        const auto shown = remote.advance();
        require(shown.damage == hit.damage && shown.damage_stage == 3, "damage bypasses pose interpolation and stale snapshots");
    }
    // a correction is blended over several steps, never teleported
    {
        Remote live; State shown;
        for (uint32_t t = 0; t < 60; ++t) { if (t % 2 == 0) live.push(t, make(0, 0, 0, 0, 0)); if (live.ready()) shown = live.advance(); }
        for (uint32_t t = 60; t < 120; ++t) { if (t % 2 == 0) live.push(t, make(6, 0, 0, 0, 0)); shown = live.advance(); if (t == 70) require(shown.pose[9] < 5.9f, "correction is not an instant teleport"); }
        require(std::fabs(shown.pose[9] - 6.f) < 0.2f, "correction converges");
    }
    // On a bend the nose turns with the way: a car guessed ahead or eased along once turned against it and drove sideways.
    {
        const auto bend = [](uint32_t t) {   // 25 m/s round 50 m, the nose along the way
            const float a = t / 120.f; State s = make(50 * std::sin(a), 50 * std::cos(a), 0, 25 * std::cos(a), -25 * std::sin(a));
            const float m[9] = {-std::sin(a), 0, -std::cos(a), 0, 1, 0, std::cos(a), 0, -std::sin(a)};
            std::memcpy(s.pose, m, sizeof m); s.ang[1] = .5f;
            return s;
        };
        const auto off = [](const State &a, const State &b) { return std::hypot(a.pose[6] - b.pose[6], a.pose[8] - b.pose[8]); };
        require(off(extrapolate(bend(0), .2f), bend(12)) < .01f, "a guess turns the car the way it is turning");
        State ahead = bend(3); take_back_step(ahead, bend(2), bend(1));
        require(off(ahead, bend(2)) < .001f && std::fabs(ahead.pose[9] - bend(2).pose[9]) < .01f, "a step taken back takes back its turn too");
        for (const float proximity : {0.f, 1.f}) {
            Remote live; State before; float sideways = 0;
            for (uint32_t t = 0; t < 600; ++t) {
                if (t % 2 == 0) live.push(t, bend(t));
                const State s = live.advance(100, proximity, 100);
                const float x = s.pose[9] - before.pose[9], z = s.pose[11] - before.pose[11];
                if (t > 120) sideways = std::max(sideways, std::fabs(std::remainder(std::atan2(s.pose[6], s.pose[8]) - std::atan2(x, z), 6.2831853f)));
                before = s;
            }
            require(sideways < .03f, "a remote car drives a bend nose first");
        }
    }
    // A car on a bend, through late and lost updates, must not shake from step to step.
    {
        Remote live; std::vector<State> path; std::vector<std::pair<uint32_t, uint32_t>> flying;  // arrival, tick
        const auto bend = [&](uint32_t t) { const float a = t / 60.f; return make(50 * std::sin(a * .5f), 50 * std::cos(a * .5f), 0, 25 * std::cos(a * .5f), -25 * std::sin(a * .5f)); };
        uint32_t dice = 7;
        for (uint32_t t = 0; t < 1200; ++t) {
            dice = dice * 1103515245u + 12345u;
            if (t % 2 == 0 && (dice >> 16) % 50) flying.push_back({t + 3 + (dice >> 20) % 3, t});
            for (size_t i = 0; i < flying.size();) if (flying[i].first <= t) { live.push(flying[i].second, bend(flying[i].second)); flying.erase(flying.begin() + i); } else ++i;
            if (live.ready()) { const State s = live.advance(100, 1.f, 130); if (t > 120) path.push_back(s); }
        }
        float worst = 0;
        for (size_t i = 3; i < path.size(); ++i) {   // change of acceleration in one step
            const auto jerk = [&](int k) { return path[i].pose[k] - 3 * path[i - 1].pose[k] + 3 * path[i - 2].pose[k] - path[i - 3].pose[k]; };
            worst = std::max(worst, std::hypot(jerk(9), jerk(11)));
        }
        require(worst < .012f, "a remote car does not shake on a jittery connection");
    }
    // The host's verdict on a crash must not make the guest's own car jump.
    {
        const State now = make(10, 0, .1f, 20, 0), settled = make(9.2f, .4f, .3f, 12, 3);
        require(netplay_car::same_outcome(now, make(10.9f, .1f, .1f, 19.5f, .3f)) && !netplay_car::same_outcome(now, settled), "a light touch leaves the driver's car alone");
        netplay_car::Easing easing; State car = easing.begin(now, settled);
        require(car.pose[9] == now.pose[9] && car.vel[0] == settled.vel[0], "a crash verdict changes speed first, not place");
        float biggest = 0;
        for (int i = 0; i < 300 && easing.active(); ++i) { const float x = car.pose[9]; easing.step(car); biggest = std::max(biggest, std::fabs(car.pose[9] - x)); }
        float off = 0; for (int i = 0; i < 12; ++i) off = std::max(off, std::fabs(car.pose[i] - settled.pose[i]));
        require(!easing.active() && biggest < .025f && off < .01f, "a crash verdict is eased in and arrives");
        // Spun right round and two metres off, with a new report every other step as a real crash sends them.
        State spun = make(2.f, 0, 0, 10, 0); spun.pose[0] = spun.pose[8] = -.9f; spun.pose[2] = -.43589f; spun.pose[6] = .43589f;
        car = now; float before = 0, hop = 0;
        for (int i = 0; i < 400; ++i) {
            const float x = car.pose[9];
            if (i < 12 && i % 2 == 0) { const State v = easing.begin(car, spun); require(v.pose[9] == x && v.pose[0] == car.pose[0], "a verdict never moves the car by itself"); }
            easing.step(car);
            const float d = car.pose[9] - x; hop = std::max(hop, std::fabs(d - before)); before = d;
        }
        require(!easing.active() && hop < .015f && std::fabs(car.pose[9] - 2.f) < .01f && std::fabs(car.pose[0] + .9f) < .02f, "repeated verdicts make one smooth glide");
        Remote remote; remote.push(1, make(0, 0, 0, 20, 0)); remote.advance(); remote.resume(make(5, 0, 0, 10, 0));
        remote.push(2, make(6, 0, 0, 10, 0));
        require(std::fabs(remote.advance().pose[9] - 5.17f) < .1f, "a car goes on from the crash without a jump");
        remote.push(4, make(80, 0, 0, 0, 0));
        require(std::fabs(remote.advance().pose[9] - 80.f) < .5f, "a car put back on the track is placed there at once");
        State back = make(88, 0, 0, 0, 0); back.pose[0] = back.pose[8] = -1.f;
        remote.push(6, back);
        require(std::fabs(remote.advance().pose[9] - 88.f) < .5f, "a car turned round and set down nearby is placed too");
    }
    // dead reckoning when snapshots stop, bounded
    {
        Remote live; State shown;
        for (uint32_t t = 0; t < 40; ++t) { if (t % 2 == 0) live.push(t, make(10.f * t / 60.f, 0, 0, 10, 0)); if (live.ready()) shown = live.advance(); }
        float at_stop = shown.pose[9];
        for (uint32_t t = 40; t < 400; ++t) shown = live.advance();
        require(shown.pose[9] > at_stop && shown.pose[9] < at_stop + 10.f * 0.65f, "late car is dead-reckoned briefly, then held");
    }
    // Prolonged loss hands a solid car to native physics until its owner resumes.
    {
        Remote remote;
        State airborne = make(0, 0, 0, 0, 0);
        airborne.pose[10] = 8;
        remote.push(100, airborne);
        for (unsigned i = 0; i < Remote::kStallSteps; ++i) {
            require(!remote.stalled(), "short gaps keep the interpolated pose");
            remote.push(100, airborne);  // the host may forward the last owner snapshot repeatedly
            remote.advance();
        }
        remote.push(99, airborne);
        require(remote.stalled(), "duplicate and reordered packets do not postpone native coasting");
        State landed = airborne;
        landed.pose[10] = .35f;
        remote.follow_native(landed);
        State owner = landed;
        owner.pose[9] = 2.f;
        owner.damage = .7f;
        remote.push(174, owner);
        State resumed = remote.advance();
        require(!remote.stalled() && std::fabs(resumed.pose[10] - .35f) < .001f &&
                resumed.pose[9] > 0 && resumed.pose[9] < 2 && resumed.damage == owner.damage,
                "fresh owner state blends from the native landing and immediately restores confirmed damage");
    }
    // A long-delayed datagram cannot rewind a current-event remote timeline.
    {
        Remote remote; remote.push(5000, make(20, 0, 0, 0, 0));
        remote.push(2, make(1000, 0, 0, 0, 0));
        require(remote.newest_tick() == 5000, "very old reordered snapshot rejected");
        require(remote.advance().pose[9] == 20, "late snapshot cannot replace current pose");
    }
    // a crash only one game had is given to both cars once; one the host met too is left alone
    {
        using namespace netplay;
        hit::Claim told; told.tick = 500; told.own_tick = 503; told.slot = 2; told.partner = 7; told.own = make(10, 4, .3f, 5, 6);
        told.own_impulse[0] = 4000; told.partner_impulse[0] = -4000; told.speed[2] = 2.5f; told.spin[1] = -.7f; told.point[1] = .6f;
        Writer w; hit::put(w, told);
        hit::Claim got; Reader r(w.b.data(), w.b.size());
        require(hit::get(r, got) && got.partner == 7 && got.own_tick == 503 && got.partner_impulse[0] == -4000 && got.spin[1] == -.7f && std::fabs(got.own.pose[9] - 10) < .01f, "a crash told to the host");
        told.speed[0] = 80; Writer bad; hit::put(bad, told); Reader b(bad.b.data(), bad.b.size());
        require(!hit::get(b, got), "no driver throws another car across the map"); told.speed[0] = 0;
        hit::Desk desk; int given = 0;
        const auto steps = [&](uint32_t from, uint32_t to) { for (uint32_t t = from; t < to; ++t) { desk.told(told, t); desk.judge(t, [&](const hit::Claim &) { ++given; }); } };
        steps(503, 503 + hit::kWaitSteps); require(given == 0, "the host waits for its own crash");
        steps(508, 520); require(given == 1, "a crash told ten times is given once");
        told.tick = 600; told.own_tick = 601; desk.met(7, 604); steps(603, 640);
        require(given == 1, "a crash both games had is not given twice");
        State car = make(0, 0, 0, 0, 0), there = make(1, .5f, .4f, 3, 0);
        netplay_car::Easing glide; car = glide.begin(car, there);
        for (int n = 0; n < 5; ++n) glide.step(car);
        const State end = glide.settled(car);
        require(std::fabs(end.pose[9] - 1) < .01f && std::fabs(end.pose[2] - there.pose[2]) < .02f, "a glide knows where it ends");
    }
    // writing a puppet updates the physics body record, found through the body table
    {
        g_ram = ram.data();
        const uint32_t car = 0x100000, body = 0x200000;
        std::memset(g_ram + car, 0, 0x1C40);
        auto putf = [](uint32_t a, float f) { std::memcpy(g_ram + a, &f, 4); };
        putf(car + 0x64, 1); putf(car + 0x74, 1); putf(car + 0x84, 1); putf(car + 0x88, 5); putf(car + 0x90, 7);
        putf(body, 5); putf(body + 8, 7); putf(body + 0x10, 1);
        MEM_SW(0x494D30, body); MEM_SW(0x494D28, 1); MEM_SW(0x3CE548, 1); MEM_SW(battle_layout::kCarObjList, car);
        require(body_of(car) == body, "body record located");
        State s = make(50, -20, 0.5f, 1, 2); write(car, s);
        release_controls(car);
        require(getf(car + kGas) == 0 && getf(car + kSteer) == 0 &&
                ee_r32(car + kGear) == static_cast<uint32_t>(s.gear), "stalled owner coasts in its current gear");
        require(std::fabs(getf(body) - 50) < 1e-4f && std::fabs(getf(body + 8) + 20) < 1e-4f && std::fabs(getf(body + 0x50) - 1) < 1e-4f, "body updated");
        require(std::fabs(getf(car + 0x88) - 50) < 1e-4f && std::fabs(getf(car + 0x104) - 1) < 1e-4f, "car copies updated");
        s.damage_stage = 3; write_condition(car, s);
        require(getf(car + kDamage) == s.damage && ee_r32(car + 0x1BE8) == 3, "remote native health and impairment");
        float q[4] = {getf(body + 0x40), getf(body + 0x44), getf(body + 0x48), getf(body + 0x4C)};
        require(std::fabs(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3] - 1.f) < 1e-3f, "unit quaternion written");
        set_puppet(car, true); require(is_puppet(car), "puppet registered"); set_puppet(car, false); require(!is_puppet(car), "puppet removed");
    }
    // The allocator can reuse a car address on rematch while its body changes.
    // A cached mapping would corrupt the old allocation and leave the new body behind.
    {
        const uint32_t car = 0x100000, old_body = 0x200000, new_body = 0x210000;
        auto putf = [](uint32_t a, float f) { std::memcpy(g_ram + a, &f, 4); };
        State s = make(91, 37, 0, 0, 0);
        for (int i = 0; i < 12; ++i) putf(car + kPose + 4 * i, s.pose[i]);
        putf(new_body, 91); putf(new_body + 8, 37); putf(new_body + 0x10, 1);
        MEM_SW(0x494D30, new_body);
        const float old_x = getf(old_body);
        s.pose[9] = 112; write(car, s);
        require(getf(new_body) == 112, "rematch resolves the new physics body");
        require(getf(old_body) == old_x, "rematch never writes the stale body");
    }
    // Every body after zero is an array element, not another global pointer.
    // Repeated/overlapping positions must still resolve by native ownership.
    {
        const uint32_t car0 = 0x100000, car1 = 0x110000, base = 0x210000;
        MEM_SW(0x494D28, 2); MEM_SW(0x3CE548, 2); MEM_SW(battle_layout::kCarObjList + 4, car1);
        require(body_of(car0) == base && body_of(car1) == base + 0xB0,
                "all contiguous native bodies resolve by car ownership");
        State s = make(57, 19, 0, 2, 3); write(car1, s);
        require(getf(base + 0xB0) == 57 && getf(base) == 112, "second car write targets its own body");
        // Native Human driver wrapper, controller, and controller's input pad.
        const uint32_t driver = 0x220000, human = 0x221000, input = 0x222000;
        MEM_SW(car1 + kType, 0x50); MEM_SW(car1 + 0x1C1C, driver); MEM_SW(driver, 0x3FA4B0);
        MEM_SW(driver + 0x10, human); MEM_SW(human, 0x3FA450); MEM_SW(human + 0x38, car1);
        MEM_SW(human + 0x3C, input); MEM_SW(input + 0x34, 0);
        require(human_controller_of(car1) == human, "native local human controller verified");
        MEM_SW(input + 0x34, 1); require(!human_controller_of(car1), "wrong input pad rejected");
        MEM_SW(input + 0x34, 0); MEM_SW(human + 0x38, car0);
        require(!human_controller_of(car1), "human controller bound to another car rejected");
    }
    // Reject invalid native/network state before it reaches terrain or physics.
    {
        State bad = make(1, 2, 0, 0, 0);
        bad.pose[9] = std::numeric_limits<float>::infinity();
        require(!valid_state(bad), "nonfinite native position rejected");
        Remote remote; remote.push(1, bad); require(!remote.ready(), "invalid snapshot never enters timeline");
        netplay::Writer w; netplay::put_car(w, 0, 1, bad);
        netplay::Reader r(w.b.data(), w.b.size()); uint8_t slot; uint32_t tick; State decoded;
        require(!netplay::get_car(r, slot, tick, decoded), "invalid wire position rejected");
        bad.pose[9] = 1e30f; require(!valid_state(bad), "corrupt terrain-scale position rejected");
    }
    // Between races: alone -> waiting race -> someone joins -> the real race; an Eve runs to its champion.
    {
        using namespace netplay::eve;
        Host h;
        uint64_t now = kSecond;
        Facts f; f.can_start = true;
        const auto step = [&](uint64_t later) { f.now = now += later; return h.step(f); };
        h.wait(); step(1);
        require(step(1) == Do::StartWaiting, "alone: the waiting race starts");
        h.started(false); f.in_event = true;
        require(step(100 * kSecond) == Do::Nothing && !h.state.deadline_ms, "alone: it goes on");
        f.people = 2; f.fresh = 1; step(1);
        require(h.state.deadline_ms != 0, "someone joined: a countdown");
        f.people = 1; f.fresh = 0; step(1);
        require(!h.state.deadline_ms, "they left again: no countdown");
        f.people = 2; f.fresh = 1; step(1); f.everyone_ready = true; step(1);
        require(step(kReadyUs - 2) == Do::Nothing && step(2) == Do::EndWaiting, "everyone ready: a few seconds");
        h.ended(now); f.in_event = false; f.fresh = 0; f.everyone_ready = false;
        require(step(1) == Do::StartReal, "the real race follows at once");
        h.started(true); f.in_event = true; h.finished({{"Ana", true, 1, 100}}); h.ended(now); f.in_event = false;
        require(step(1000 * kSecond) == Do::Nothing && h.state.table.empty(), "a plain lobby waits for its host");

        h.others = [](const Event &e, size_t n) { return std::vector<Event>(n, Event{"Elsewhere", e.contest}); };
        for (const char *track : {"Anoka", "Gilroy", "Baxter"}) h.state.plan.push_back({track, "No-Rules Race"});
        h.begin(now);
        for (int race = 0; race < 3; ++race) {
            if (race == 1) { h.vote(1, 1); h.vote(2, 1); h.vote(2, 0); h.vote(3, 1); }
            while (step(kSecond) != Do::StartReal) require(now < 5000 * kSecond, "the next event starts by itself");
            h.started(true); f.in_event = true;
            h.finished({{"Ana", true, race == 2 ? 2 : 1, race == 2 ? 85 : 100}, {"Bo", true, race == 2 ? 1 : 2, race == 2 ? 100 : 85}, {"Ana", false, 3, 75}});
            h.finished({{"Ana", true, 1, 100}});   // told twice, counted once
            h.ended(now); f.in_event = false;
        }
        require(h.state.stage == Stage::Over && !h.state.running && h.state.table.size() == 3, "three events and it is over");
        require(h.state.table[0].name == "Ana" && h.state.table[0].points == 285 && h.state.table[0].wins == 2 && h.state.table[1].points == 270, "points add up");
        require(h.state.plan[1].track == "Elsewhere" && h.state.plan[2].track == "Baxter", "the vote changed the second event only");
        netplay::eve::State got; std::vector<uint8_t> whole;
        for (int i = 0; i < 150; ++i) h.state.table.push_back({"Driver number " + std::to_string(i), false, uint16_t(i)});
        h.state.drivers.assign(78, "Somebody Smith");
        const auto wire = encode(h.state);
        Pages pages;
        const uint8_t count = uint8_t((wire.size() + kPageBytes - 1) / kPageBytes);
        for (int i = count; i-- > 0;) require(pages.take(7, uint8_t(i), count, wire.data() + i * kPageBytes, std::min(kPageBytes, wire.size() - i * kPageBytes), whole) == (i == 0), "whole only when every page is here");
        require(decode(whole.data(), whole.size(), got) && got == h.state, "every player holds the same table");
        netplay::eve::State quit = got; quit.running = true; quit.stage = Stage::Racing;   // the host left on the last event's results
        Host heir; heir.adopt(quit, now);
        require(!heir.state.running && heir.state.stage == Stage::Over, "no extra race after the last event");
        quit.next = 1; heir.others = h.others; heir.adopt(quit, now);
        require(heir.state.running && heir.state.table.size() == got.table.size() && heir.chosen(), "a new host goes on with the same points");
        heir.vote(1, 1); heir.replace({"Home", "No-Rules Race"});
        require(heir.chosen()->track == "Home" && heir.state.plan[1].track == "Home", "what the host changes by hand stays");
        Host lone; f = {}; f.can_start = true;
        const auto alone = [&](uint64_t later) { f.now = now += later; return lone.step(f); };
        lone.wait(); alone(1); alone(1); lone.started(false); f.in_event = true; f.people = f.here = 2; f.fresh = 1;
        alone(1); alone(kJoinedUs); lone.ended(now); f = {}; f.can_start = true; f.here = 1;
        require(alone(1) == Do::StartWaiting, "whoever came left while the waiting race closed: wait on");
        for (size_t cut = 0; cut < wire.size(); cut += 97) require(!decode(wire.data(), cut, got), "a cut message is refused");
    }
    std::puts("netplay_state_test ok");
    return 0;
}
