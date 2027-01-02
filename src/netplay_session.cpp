// Online play session: see netplay_session.h and docs/NETPLAY_STATE_SYNC.md.
#ifdef _WIN32
// Include the SDK before the EE register macros; Win64 unwind metadata has a field named R.
#include <winsock2.h>
#include <ws2tcpip.h>
#endif
#include "watch_camera.h"
#include "../runtime/core/crash_context.h"
#include "../runtime/core/crash_handler.h"
#include "../runtime/core/host_file.h"
#include "play_stats.h"
#include "netplay_session.h"
uint64_t kernel_vblank_count();
#include "join_link.h"
#include "netplay_snapshot.h"
#include "decomp_session_eve.h"
#include "netplay_impacts.h"
#include "netplay_modes_sync.h"
#include "netplay_invariants.h"
#include "netplay_peer_activity.h"
#include "netplay_lobby_maps.h"
#include "added_car_files.h"
#include "mod_cars.h"
#include "mod_tracks.h"
#include "mods/mod_library.h"
#include "netplay_mod_stream.h"
#include "netplay_livery.h"
#include "native_garage.h"
#include "paint_studio.h"
#include "paint_library.h"
#include "../runtime/mods/mod_package.h"
#include "../runtime/render/native_renderer.h"
#include "battle_layout.h"
#include "netplay_battle.h"
#include "netplay_chicken.h"
#include "battle_driver.h"
#include "match_hooks.h"
#include "mutator_engine.h"
#include "mutator_hooks.h"
#include "mutator_presets.h"
#include "../runtime/core/cpu.h"
#include <bitset>
#include <future>
#include "netplay_content.h"
#include "../runtime/app/online_profile.h"
#include "../runtime/mods/mod_library.h"
#include "netplay_impact_fixture.h"
#include "netplay_damage_detail.h"
#include "../runtime/core/config.h"
#include "netplay_online.h"
#include "netplay_relay.h"
#include "netplay_online_wire.h"
#include "netplay_voice.h"
#include "catalog_cache.h"
#include "hle_career.h"
#include "session_start.h"
#include "special_events.h"
#include "battle_bots.h"
#include "field_plan.h"
#include "special_chassis.h"
#include "netplay_trace.h"
#include "netplay_referee.h"
#include "battle_driver.h"
#include "../runtime/platform/trigger_driving_map.h"
#include "driver_eyes.h"
#include "netplay_towed.h"
#include "netplay_hit.h"
#include "netplay_eve.h"
#include "last_man.h"
#include "race_results.h"
#include "../runtime/platform/platform.h"
#include "../runtime/ui/overlay.h"
#include "../runtime/ui/quick_eve.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <atomic>
#include <memory>
#include <mutex>
#include <thread>
#include <random>
#include <sstream>
#include <set>

#include "decomp_battle_ai.h"
#include "match_rules.h"
extern "C" void f_001671E8_orig(void); // BattleMaster::requestRespawn
extern "C" void f_00189648(void);      // a solved contact: car, impulse, point, 0x6D, other car (netplay_trace.cpp)
extern "C" void f_001675C0(void);      // BattleMaster::respawn
extern "C" void f_00166F48(void); // BattleMaster::participantKilled(victim, attacker)

#ifdef _WIN32
typedef int socklen_t;
#define EOD_CLOSESOCK closesocket
static void set_nonblock(int fd) {
    u_long on = 1; ioctlsocket(fd, FIONBIO, &on);
    // Windows reports a departed player's closed port as a failed receive, which would cut the
    // receive loop short for everyone else. (SIO_UDP_CONNRESET)
    BOOL report = FALSE; DWORD got = 0;
    WSAIoctl(fd, _WSAIOW(IOC_VENDOR, 12), &report, sizeof report, nullptr, 0, &got, nullptr, nullptr);
}
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <ifaddrs.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#define EOD_CLOSESOCK close
static void set_nonblock(int fd) { fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK); }
#endif

#include "../runtime/iop/iop.h"
#include "../runtime/core/memory.h"

namespace netplay {
namespace {
float native_float(uint32_t address);
// Last Career save result (Quick Rail SAVE CAREER NOW): shown by the Unified UI, never assumed.
std::string g_career_save_message;
bool g_career_save_ok = false;
constexpr uint16_t kGamePort = 27015, kDiscoveryPort = 27014;
constexpr uint64_t kResultsDisplayUs = 20000000;   // or until every player has skipped
constexpr uint64_t kReturningUs = 900000;          // the last part of it: the pages fade to the lobby
constexpr uint64_t kResultsLeadUs = 400000;
constexpr uint32_t kNativeRaceState = 0x003D1A70;
constexpr uint32_t kNativeRaceQuit = 0x00437BAC;
constexpr uint32_t kNativeRaceClock = 0x003CDACC;
constexpr uint32_t kNativeEventType = 0x003CF19C;
constexpr uint32_t kDetention = 0x09002223;
constexpr uint32_t kNativeEventDeadline = 0x00485394;
constexpr uint64_t kDirectJoinTimeoutUs = 8000000;
constexpr uint64_t kOnlineHandshakeTimeoutUs = 10000000;
constexpr uint64_t kOnlineDiscoveryTimeoutUs = 30000000;
// Leave the next network poll and frontend frame room inside the 10s UI bound.
constexpr uint64_t kServiceAdmissionUs = 9750000;
uint64_t now_us() { return platform_time_us(); }
uint32_t now_ms() { return (uint32_t)(now_us() / 1000); }

// Optional details follow the existing one-byte mismatch refusal reason.
void put_required_content(Writer &w, const ContentFingerprint &content) {
    w.u8(1);
    w.str(content.value, 16);
    w.u8(static_cast<uint8_t>(content.profile.source));
    w.u8(content.profile.packages.size());
    for (const auto &package : content.profile.packages) w.str(package, 96);
    w.u8(content.profile.more_packages);
}
bool get_required_content(Reader &r, ContentFingerprint &out) {
    if (r.u8() != 1) return false;
    out.value = r.str();
    const auto source = r.u8(), count = r.u8();
    if (!checksum_text(out.value, 16) || source < 1 || source > 3 || count > 3 ||
        (count && source != static_cast<uint8_t>(ContentSource::Custom))) return false;
    out.profile.source = static_cast<ContentSource>(source);
    for (unsigned i = 0; i < count; ++i) {
        const auto package = r.str();
        if (!package_label(package)) return false;
        out.profile.packages.push_back(package);
    }
    const auto more = r.u8();
    out.profile.more_packages = more != 0;
    return r.ok && r.p == r.e && (more == 0 || (more == 1 && count == 3));
}

const char *kDefaultEvents[] = {"No-Rules Race", "Battle (4 AI)", "Battle (8 AI)"};   // EOD_NETPLAY_MODE=0|1|2 picks the lobby default

std::string default_name() {
    static const char *first[] = {"Dust","Iron","Rally","Nitro","Gravel","Rust","Chrome","Apex"};
    static const char *last[] = {"Fox","Hawk","Wolf","Bolt","Ace","Owl","Cat","Lynx"};
    std::random_device rand;
    return std::string(first[rand() % 8]) + last[rand() % 8] + std::to_string(10 + rand() % 90);
}
std::string sockaddr_text(const sockaddr_in &a) {
    if (GarageRelay::relayed(a)) return "relay peer " + std::to_string(ntohs(a.sin_port));
    char buf[32]; inet_ntop(AF_INET, &a.sin_addr, buf, sizeof buf);
    return std::string(buf) + ":" + std::to_string(ntohs(a.sin_port));
}
std::string clean_name(std::string n) {
    n.erase(std::remove_if(n.begin(), n.end(), [](unsigned char c) {
        return c < 32 || c > 126 || c == '%';
    }), n.end());
    const auto first = n.find_first_not_of(' ');
    if (first == n.npos) return "";
    return n.substr(first, n.find_last_not_of(' ') - first + 1).substr(0, 15);
}
bool same_addr(const sockaddr_in &a, const sockaddr_in &b) { return a.sin_family == b.sin_family && a.sin_addr.s_addr == b.sin_addr.s_addr && a.sin_port == b.sin_port; }
std::string local_ip() {
#ifndef _WIN32
    ifaddrs *ifs = nullptr;
    std::string best;
    if (getifaddrs(&ifs) == 0) {
        for (ifaddrs *i = ifs; i; i = i->ifa_next) {
            if (!i->ifa_addr || i->ifa_addr->sa_family != AF_INET || (i->ifa_flags & IFF_LOOPBACK)) continue;
            char buf[32]; inet_ntop(AF_INET, &((sockaddr_in *)i->ifa_addr)->sin_addr, buf, sizeof buf);
            std::string ip = buf;
            if (ip.compare(0, 8, "169.254.") == 0) continue;
            if (best.empty() || ip.compare(0, 4, "192.") == 0 || ip.compare(0, 3, "10.") == 0) best = ip;
        }
        freeifaddrs(ifs);
    }
    return best.empty() ? "127.0.0.1" : best;
#else
    return "127.0.0.1";
#endif
}
std::string vehicle_name(uint32_t number) {
    const uint32_t table = ee_r32(0x003CBEE4), n = ee_r32(0x00439704);
    if (!table || n == 0 || n > 4096) return "CAR " + std::to_string(number);
    for (uint32_t i = 0; i < n; ++i) {
        const uint32_t v = table + i * 0x54;
        if (ee_r32(v + 4) == number) {
            std::string s;
            for (uint32_t k = 0; k < 32; ++k) { char c = (char)ee_r8(v + 8 + k); if (!c) break; s.push_back(c); }
            return s;
        }
    }
    return "CAR " + std::to_string(number);
}
bool vehicle_known(uint32_t number) {
    const uint32_t table = ee_r32(0x003CBEE4), n = ee_r32(0x00439704);
    if (!table || n == 0 || n > 4096) return true;
    for (uint32_t i = 0; i < n; ++i)
        if (ee_r32(table + i * 0x54 + 4) == number) return true;
    return false;
}
std::string vehicle_label(const std::string &model, size_t paint_index, size_t paint_count, uint32_t number) {
    if (const auto driver = added_car::label(number); !driver.empty()) return added_car::title(model) + " / " + driver;
    return paint_count > 1 ? model + " / Paint " + std::to_string(paint_index + 1) : model;
}

EventFinishState native_outcome(uint32_t slot, EventCompletionMode mode) {
    const uint32_t car = netplay_car::car_of_slot(slot);
    if (!car || car > EE_RAM_SIZE - 0x1BEC) return EventFinishState::Active;
    const auto wreck = ee_r32(car + 0x1BE8);
    if (wreck >= 10 && wreck <= 12) return EventFinishState::Totalled;
    if (mode != EventCompletionMode::Race) return EventFinishState::Active;
    // The native lap completion path sets driver+0x34. Use the lap target as
    // well so a different mid-race native exit cannot qualify as a line finish.
    const auto driver = ee_r32(battle_layout::kDriverTable + 4 * slot);
    const auto laps = ee_r32(0x0048501C);
    if (driver && driver <= EE_RAM_SIZE - 0x44 && !(driver & 3) && laps &&
        ee_r32(driver + 4) == car && ee_r32(driver + 0x34) && ee_r32(driver + 0x40) >= laps)
        return EventFinishState::Finished;
    return EventFinishState::Active;
}

float native_float(uint32_t address);
// The game follows each car along the track in small steps. A car that was set down somewhere else has to be looked up
// again, or its place, its laps and the green flag stay with the spot it left. `fresh`: it has not driven yet.
void find_on_track(uint32_t slot, bool fresh) {
    const auto object = [](uint32_t p) { return p && !(p & 3) && p <= EE_RAM_SIZE - 0x200; };
    const uint32_t car = netplay_car::car_of_slot(slot);
    if (slot >= battle_layout::kMaxCars || !car) return;
    const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * slot);
    if (!object(driver) || !object(ee_r32(battle_layout::kContestObjs + 4 * slot))) return;
    const uint32_t place = ee_r32(driver + 0xE8);
    if (!object(place) || !object(ee_r32(place + 0x2C))) return;   // this mode has no route
    for (uint32_t i = 0; i < 12; i += 4) ee_w32(car + 0x58 + i, ee_r32(car + netplay_car::kPose + 36 + i));   // the lookup reads this copy
    const EEState saved = g_ee;
    g_ee.r[4].ud[0] = slot; g_ee.r[5].ud[0] = fresh; g_ee.r[6].ud[0] = 0; g_ee.r[31].ud[0] = 0;
    ee_call(0x001BB968);
    g_ee = saved;
}

// A car's own race clock and laps: driver +0x24 time (stands still at the finish), +0x2C best lap, +0x40 lap counter.
Standing native_standing(uint32_t slot, EventCompletionMode mode) {
    Standing out;
    out.slot = static_cast<uint8_t>(slot);
    out.state = native_outcome(slot, mode);
    const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * slot), laps = ee_r32(0x0048501C);
    if (!driver || (driver & 3) || driver > EE_RAM_SIZE - 0x44) return out;
    const auto ms = [](float seconds) { return std::isfinite(seconds) && seconds > .5f && seconds < 36000.f ? uint32_t(std::lround(seconds * 1000.f)) : 0u; };
    const int lap = static_cast<int>(ee_r32(driver + 0x40));
    out.laps = static_cast<uint8_t>(std::clamp(lap - 1, 0, static_cast<int>(std::min(laps, 255u))));
    if (out.state == EventFinishState::Finished) { out.laps = static_cast<uint8_t>(std::min(laps, 255u)); out.time_ms = ms(native_float(driver + 0x24)); }
    if (lap > 1) out.best_ms = ms(native_float(driver + 0x2C));
    return out;
}

float native_float(uint32_t address) {
    const auto bits = ee_r32(address);
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

void trace_result_rows(const std::vector<EventResultRow> &rows) {
    for (const auto &row : rows) {
        std::fprintf(stderr, "[netplay] result slot=%u status=%u rank=%u\n", row.slot,
                     static_cast<unsigned>(row.state), row.rank);
        if (row.state == EventFinishState::BattleScore)
            std::fprintf(stderr, "[netplay] battle result slot=%u rank=%u score=%d\n", row.slot, row.rank, row.score);
    }
}

struct BattleStandings {
    std::array<int32_t, battle_layout::kCapacity> points{};
    std::array<uint8_t, battle_layout::kCapacity> place{};
};

bool read_battle_standings(size_t count, const SlotMask &eligible, BattleStandings &standings) {
    const uint32_t master = ee_r32(0x003CF194);
    if (!master || (master & 3u) || master > EE_RAM_SIZE - battle_layout::kMasterSize ||
        ee_r32(master) != battle_layout::kMasterVtable || ee_r32(master + 4) != 2 ||
        !count || count > battle_layout::kCapacity || ee_r32(master + battle_layout::kCount) != count) return false;
    // 0x167D58 enters phase 2 at match_rules::kill_target() net kills, then 0x167658 orders all
    // slots by net points, kills, and deaths. Keep its native tie ordering.
    SlotMask seen;
    uint8_t rank = 0;
    for (size_t i = 0; i < count; ++i) {
        const uint32_t slot = ee_r32(master + battle_layout::kRanking + 4 * i);
        if (slot >= count || slot_in(seen, slot)) return false;
        slot_set(seen, slot);
        if (!slot_in(eligible, slot)) continue;
        const uint32_t record = master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride;
        standings.points[slot] = static_cast<int32_t>(ee_r32(record + 0x0C) - ee_r32(record + 0x14));
        standings.place[slot] = ++rank;
        if (rank == 1 && mutator_hooks::kills_decide() && standings.points[slot] < match_rules::kill_target()) return false;
    }
    return rank > 0;
}

// Headless integration fixture. Supply native terminal records at fixed world
// steps so tests exercise the normal observation, transport and native unwind.
void test_terminal_records(uint32_t event_id, uint32_t tick, size_t local_slot,
                           const std::vector<RosterSlot> &roster, bool host) {
    static const char *schedule = netplay_impact_fixture::test_session() ? std::getenv("EOD_NETPLAY_TEST_TERMINAL") : nullptr;
    static uint32_t last_event = 0, last_scheduled_tick = 0;
    if (!schedule) return;
    if (last_event != event_id) {
        last_event = event_id;
        last_scheduled_tick = 0;
    }
    std::istringstream entries(schedule);
    std::string entry;
    while (std::getline(entries, entry, ',')) {
        const auto colon = entry.find(':');
        if (colon == std::string::npos) continue;
        const auto scheduled_tick = std::strtoul(entry.c_str(), nullptr, 10);
        if (scheduled_tick <= last_scheduled_tick || scheduled_tick > tick) continue;
        last_scheduled_tick = static_cast<uint32_t>(scheduled_tick);
        const auto action = entry.substr(colon + 1);
        if (action == "battle-frag" && ee_r32(kNativeEventType) == 0x18000224) {
            const uint32_t master = ee_r32(0x003CF194);
            const uint8_t owner = (!host || std::getenv("EOD_NETPLAY_TEST_BATTLE_RESPAWN")) ? 0 : event_id % 2 ? 1 : 0xFF;
            const auto scorer = std::find_if(roster.begin(), roster.end(),
                                            [owner](const auto &r) { return r.owner == owner; });
            if (!master || master > EE_RAM_SIZE - battle_layout::kMasterSize ||
                ee_r32(master) != battle_layout::kMasterVtable || ee_r32(master + 4) != 1 ||
                ee_r32(master + battle_layout::kCount) != roster.size() ||
                roster.size() < 2 || scorer == roster.end()) continue;
            const uint32_t slot = static_cast<uint32_t>(scorer - roster.begin());
            const uint32_t victim = (slot + 1) % roster.size();
            const uint32_t record = master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride;
            // Seed a close game, then invoke the ordinary native death award.
            // Its update on the next frame must sort the actual standings.
            ee_w32(record + 0x0C, 5);
            ee_w32(record + 0x10, 3);
            ee_w32(record + 0x14, 1);
            const EEState saved = g_ee;
            g_ee.r[4].ud[0] = master;
            g_ee.r[5].ud[0] = victim;
            g_ee.r[6].ud[0] = slot;
            f_00166F48();
            g_ee = saved;
            std::fprintf(stderr, "[netplay-test] battle award event=%u slot=%u owner=%u kills=%u penalties=%u deaths=%u\n",
                         event_id, slot, owner, ee_r32(record + 0x0C), ee_r32(record + 0x14), ee_r32(record + 0x10));
            continue;
        }
        for (size_t i = 0; i < roster.size(); ++i) {
            if (action == "objective" && i == local_slot) {
                ee_w32(kNativeRaceState, 3);
                std::fprintf(stderr, "[netplay-test] terminal event=%u tick=%lu actual=%u slot=%zu action=objective\n",
                             event_id, scheduled_tick, tick, i);
                continue;
            }
            const bool ai = host && action == "ai" && roster[i].owner == 0xFF;
            if (!ai && (i != local_slot || (action != "finish" && action != "wreck"))) continue;
            const uint32_t car = netplay_car::car_of_slot(static_cast<uint32_t>(i));
            if (!car || car > EE_RAM_SIZE - 0x1BF0) continue;
            if (action == "finish") {
                const auto driver = ee_r32(battle_layout::kDriverTable + 4 * i);
                const auto laps = ee_r32(0x0048501C);
                if (!driver || driver > EE_RAM_SIZE - 0x44 || !laps || ee_r32(driver + 4) != car)
                    continue;
                ee_w32(driver + 0x34, 1);
                ee_w32(driver + 0x40, laps + 1);
            } else {
                ee_w32(car + 0x1BE8, 12);
                ee_w32(car + netplay_car::kDamage, 0x3F800000);
            }
            // Exercise the early native exit guard as part of the fixture.
            ee_w32(kNativeRaceState, 3);
            std::fprintf(stderr, "[netplay-test] terminal event=%u tick=%lu actual=%u slot=%zu action=%s\n",
                         event_id, scheduled_tick, tick, i, action.c_str());
        }
    }
}
}  // namespace

bool parse_endpoint(const std::string &text, uint32_t &ip, uint16_t &port, uint16_t default_port) {
    std::string host = text; port = default_port;
    size_t c = text.rfind(':');
    if (c != std::string::npos) { host = text.substr(0, c); long p = std::strtol(text.c_str() + c + 1, nullptr, 10); if (p <= 0 || p > 65535) return false; port = (uint16_t)p; }
    in_addr a{};
    if (inet_pton(AF_INET, host.c_str(), &a) != 1) return false;
    ip = ntohl(a.s_addr);
    return true;
}

struct DamageFeedback {
    uint32_t tick = 0;
    float flash = 0.f;
    float shake = 0.f;
};
struct Bodywork {
    std::vector<uint8_t> detail, encoded;
    uint32_t revision = 0, applied = 0, spawn = 0, capture_until = 0;
    uint64_t next_retry = 0;
};

struct Peer {
    uint32_t chat_serial = 0; float chat_credit = 5; uint64_t chat_at = 0;
    sockaddr_in addr{};
    uint8_t id = 0;
    std::string name, secret;
    std::string requested_name, join_attempt;
    bool ready = false, at_menu = true, car_done = false, got_track = false, got_roster = false, got_go = false, got_start = false;
    bool lobby_heartbeat_received = false;
    uint32_t heartbeat_serial = 0;
    uint64_t next_flow = 0, next_grid = 0;    // event setup repeats
    uint64_t next_map_send = 0; uint32_t mod_windows = 0;
    std::string verified_map;
    bool local_mods_differ = false;
    uint32_t vehicle = 0;
    std::string vname;
    uint8_t phase = P_LOBBY;
    uint32_t seen_event = 0, waiting_event = 0;
    bool rear = false;                        // drives the second car of a chain; for everything else he is a watcher
    uint32_t watching = 0; bool watch_loaded = false;   // waiting_event stays set: a watcher never drives, scores or holds anyone up
    uint32_t evening_ack = 0; uint64_t evening_next = 0; bool announced = false;   // announced: the lobby read that they joined
    uint8_t download_pct = 100;
    bool skip_results = false;
    PeerActivity activity;
    uint64_t last_lobby = 0;
    uint32_t ping_ms = 0;
    RoutePing route;   // for placing this player's cars
    uint32_t last_ts_sent = 0;
    bool alive = true;
    uint64_t identity = 0;
    // The host's native solver temporarily owns a guest body at a damaging
    // car contact. Keep its final checkpoint until that owner echoes its tick.
    uint32_t battle_respawn_requested = 0;
    uint32_t impact_through = 0, impact_revision = 0, impact_from = 0;
    void hand_over(uint32_t tick) {
        if (!impact_through) impact_from = tick;
        impact_through = tick + 12;
    }
    DamageFeedback impact_feedback;
    netplay_car::State impact_state;
    hit::Desk hits;                       // crashes this driver told of
    netplay_car::Easing told_easing;      // his car on the way from where the host had it to where it crashed
    std::array<uint32_t, kMaxPlayers> bodywork_acks{};
    ChickenChannel chickens;
    struct Driven { netplay_car::State state; uint32_t host_tick = 0; };
    std::map<uint8_t, Driven> driven;     // newest state of each car this machine drives (two in split-screen)
    snapshot::Schedule schedule;          // which cars this guest is sent next
    uint64_t latest_tick = 0; uint32_t latest_host_tick = 0; netplay_car::State latest; bool has_latest = false; uint64_t latest_at = 0;
};
using LobbyPlayer = LobbyPlayerWire;
struct LanEntry { sockaddr_in addr; std::string name; uint8_t players; uint64_t seen; };
struct Friend { std::string secret, name; };                 // remembered crew: a shared random secret per friend
struct CrewHost { sockaddr_in addr{}; std::string name; uint8_t players = 0; uint64_t seen = 0; };

struct Session::Impl {
    int fd = -1, disc_fd = -1;
    enum class Role { None, Host, Guest } role = Role::None;
    uint16_t port = 0;
    std::string status, name = default_name();
    maps::LobbyMaps maps;
    mod_stream::HostModStreamer host_mods;
    mod_stream::GuestModStreamer guest_mods;
    uint64_t last_mod_manifest_send = 0;
    livery::Asset local_appearance;
    struct LoadedPaint { livery::Asset asset; std::string stem, car_layout; size_t budget=0; };
    std::future<LoadedPaint> appearance_loading;  // reading and packing a large design takes half a second
    std::map<uint8_t,livery::Download> appearance_downloads;
    std::map<uint8_t,livery::Asset> pinned_appearances;
    std::map<uint32_t,uint64_t> appearance_bindings;
    std::map<std::string,std::string> appearance_layouts;
    uint32_t appearance_event=0;
    uint64_t next_appearance_local=0,next_appearance_offer=0,next_appearance_request=0;
    std::filesystem::file_time_type appearance_binding_stamp{};
    bool appearance_binding_present=false,appearance_local_checked=false;
    size_t appearance_local_budget=0;
    uint64_t appearance_budget_tick=0;
    unsigned appearance_budget=0, appearance_cursor=0, appearance_offer_cursor=0;
    std::vector<uint64_t> appearance_textures;
    design_offer::Inbox design_inbox;
    struct DesignPending { design_offer::Offer offer; uint64_t identity=0, next=0; unsigned attempts=0; bool request=false; };
    std::vector<DesignPending> design_pending;
    std::deque<std::string> design_recent_requests;
    std::map<uint8_t,uint64_t> design_next_request;
    uint32_t design_nonce=0;
    uint64_t design_next_local=0;
    struct DesignRoute {design_offer::Offer offer;uint64_t source=0,destination=0,expires=0,next_request=0;unsigned chunk_budget=0;bool done=false;};
    std::vector<DesignRoute> design_routes;
    struct LocalDesign {design_offer::Offer offer;std::string bytes;uint64_t expires=0,next_request=0;};
    std::vector<LocalDesign> design_sources;
    struct DesignReceipt {design_offer::Route route;uint64_t next=0;unsigned attempts=0;};
    std::vector<DesignReceipt> design_receipts;
    design_offer::Download design_download;
    design_offer::TransferStatus design_transfer;
    uint64_t design_download_next=0,design_download_expires=0;

    uint64_t design_identity(uint8_t id) const {
        if(id==0)return 0;
        auto p=peers.find(id);return p!=peers.end()&&p->second.alive?p->second.identity:UINT64_MAX;
    }
    bool design_route_live(const DesignRoute& r,uint64_t now) const {
        return now<r.expires&&design_identity(r.offer.sender)==r.source&&design_identity(r.offer.recipient)==r.destination&&
            design_player_name(r.offer.sender)==r.offer.sender_name&&design_player_name(r.offer.recipient)==r.offer.recipient_name;
    }
    void design_fail(const std::string& error){design_transfer.active=false;design_transfer.error=error;design_download={};}
    void clear_design_transfers(){design_routes.clear();design_sources.clear();design_receipts.clear();design_download={};design_transfer={};}
    void design_send(uint8_t to,uint8_t kind,const Writer& w){
        if(role==Role::Guest)send_to(host_addr,kind,my_id,w);
        else {auto p=peers.find(to);if(p!=peers.end()&&p->second.alive)send_to(p->second.addr,kind,0,w);}
    }
    void design_receive_chunk(const design_offer::PackageChunk& c){
        if(!design_transfer.active||!design_download.accept(c))return;
        design_transfer.received=design_download.received();
    }
    void design_serve_request(const design_offer::PackageRequest& q,uint64_t now){
        for(auto& source:design_sources){
            if(source.expires<=now||now<source.next_request||!design_offer::valid(q,source.offer)||
                design_player_name(q.route.recipient)!=source.offer.recipient_name)continue;
            source.next_request=now+40000;
            for(uint32_t i=0;i<design_offer::kWindow;++i){
                if(!(q.missing&(1u<<i)))continue;
                const auto index=q.first+i;
                design_offer::PackageChunk c{q.route,index,source.bytes.substr(index*design_offer::kChunkBytes,design_offer::chunk_size(source.offer.package_size,index))};
                Writer w;design_offer::put(w,c);design_send(q.route.recipient,design_offer::kPackageChunk,w);
            }
            return;
        }
    }
    void design_route_request(const design_offer::PackageRequest& q,uint8_t authenticated,uint64_t now){
        if(q.route.recipient!=authenticated)return;
        for(auto& r:design_routes){
            if(r.done||!design_route_live(r,now)||!design_offer::valid(q,r.offer)||now<r.next_request)continue;
            r.next_request=now+40000;r.chunk_budget=design_offer::kWindow;
            if(q.route.sender==0)design_serve_request(q,now);
            else {Writer w;design_offer::put(w,q);design_send(q.route.sender,design_offer::kPackageRequest,w);}
            return;
        }
    }
    void design_route_chunk(const design_offer::PackageChunk& c,uint8_t authenticated,uint64_t now){
        if(c.route.sender!=authenticated)return;
        for(auto& r:design_routes){
            if(r.done||!design_route_live(r,now)||!design_offer::valid(c,r.offer)||!r.chunk_budget)continue;
            --r.chunk_budget;
            if(c.route.recipient==0)design_receive_chunk(c);
            else {Writer w;design_offer::put(w,c);design_send(c.route.recipient,design_offer::kPackageChunk,w);}
            return;
        }
    }
    void design_release_source(const design_offer::Route& route){
        design_sources.erase(std::remove_if(design_sources.begin(),design_sources.end(),[&](const auto& s){return design_offer::route(s.offer)==route;}),design_sources.end());
    }
    void design_route_receipt(const design_offer::Route& route,uint8_t authenticated,uint64_t now){
        if(route.recipient!=authenticated)return;
        for(auto& r:design_routes){
            if(!design_route_live(r,now)||design_offer::route(r.offer)!=route)continue;
            if(r.done&&now<r.next_request)return;
            if(!r.done)r.expires=std::min(r.expires,now+2000000);
            r.done=true;r.next_request=now+40000;
            if(route.sender==0)design_release_source(route);
            else {Writer w;design_offer::put(w,route);design_send(route.sender,design_offer::kPackageDone,w);}
            return;
        }
    }
    void design_receipt(const design_offer::Offer& offer){
        if(!offer.package_size)return;
        const auto route=design_offer::route(offer);
        if(std::none_of(design_receipts.begin(),design_receipts.end(),[&](const auto& r){return r.route==route;})){
            if(design_receipts.size()>=design_offer::kInboxLimit)design_receipts.erase(design_receipts.begin());
            design_receipts.push_back({route});
        }
    }
    void poll_design_transfer(uint64_t now){
        for(auto it=design_receipts.begin();it!=design_receipts.end();){
            if(it->attempts>=4){it=design_receipts.erase(it);continue;}
            if(now>=it->next){
                if(role==Role::Host)design_route_receipt(it->route,0,now);
                else {Writer w;design_offer::put(w,it->route);design_send(0,design_offer::kPackageDone,w);}
                ++it->attempts;it->next=now+300000;
            }
            ++it;
        }
        design_routes.erase(std::remove_if(design_routes.begin(),design_routes.end(),[&](const auto& r){return !design_route_live(r,now);}),design_routes.end());
        design_sources.erase(std::remove_if(design_sources.begin(),design_sources.end(),[&](const auto& s){return now>=s.expires||design_player_name(s.offer.recipient)!=s.offer.recipient_name;}),design_sources.end());
        if(!design_transfer.active)return;
        if(design_download.complete()){
            const auto root=paint_studio::Studio::instance().user_data_root();
            const auto path=host_path(root)/"livery_share"/"incoming"/(eod::mods::random_hex(16)+".eodlivery");
            const auto& revision=design_download.offer().revision;
            std::string error;std::error_code ec;
            std::filesystem::create_directories(path.parent_path(),ec);
            paint_library::SharedRevision result;
            const bool ok=!ec&&eod::mods::sha256_hex(design_download.bytes())==revision&&
                eod::mods::write_file_atomic(path,design_download.bytes(),error)&&
                paint_library::cache_revision(root,host_path_utf8(path),revision,result,error);
            std::filesystem::remove(path,ec);
            if(!ok){design_fail(error.empty()?"Package failed verification or could not be saved.":error);return;}
            design_receipt(design_download.offer());design_transfer.active=false;design_transfer.complete=true;design_download={};return;
        }
        if(now>=design_download_expires||design_player_name(design_download.offer().sender)!=design_download.offer().sender_name){design_fail("Offer expired or the sender left the room. Ask for a new offer.");return;}
        if(now<design_download_next)return;
        design_download_next=now+50000;
        const auto q=design_download.request();
        if(role==Role::Host)design_route_request(q,0,now);
        else {Writer w;design_offer::put(w,q);design_send(0,design_offer::kPackageRequest,w);}
    }

    uint8_t design_local_id() const { return role==Role::Host?0:my_id; }
    std::string design_player_name(uint8_t id) const {
        if(role==Role::Host) {
            if(id==0)return name.substr(0,16);
            auto it=peers.find(id);if(it!=peers.end()&&it->second.alive)return it->second.name.substr(0,16);
        } else if(role==Role::Guest) {
            for(const auto& p:lobby_players)if(p.id==id)return p.name;
        }
        return {};
    }
    bool design_room_ready() const {return role==Role::Host||(role==Role::Guest&&welcomed&&lobby_received);}
    bool enqueue_design_delivery(design_offer::Offer offer,uint64_t sender_identity,uint64_t now) {
        // The source slot is bound to the socket by poll() before entering here.
        offer.sender_name=design_player_name(offer.sender);
        if(!design_offer::valid(offer)||design_player_name(offer.recipient)!=offer.recipient_name)return false;
        const auto id=std::to_string(sender_identity)+":"+design_offer::key(offer);
        if(std::find(design_recent_requests.begin(),design_recent_requests.end(),id)!=design_recent_requests.end())return true;
        if(now<design_next_request[offer.sender]||design_pending.size()>=32)return false;
        design_next_request[offer.sender]=now+1000000;
        design_recent_requests.push_back(id);if(design_recent_requests.size()>design_offer::kRecentLimit)design_recent_requests.pop_front();
        if(offer.package_size){
            if(design_routes.size()>=32)return false;
            design_routes.push_back({offer,sender_identity,design_identity(offer.recipient),now+design_offer::kTransferLifetime});
        }
        if(offer.recipient==0)return design_inbox.receive(offer,0,design_player_name(0));
        const auto peer=peers.find(offer.recipient);
        if(peer==peers.end()||!peer->second.alive)return false;
        design_pending.push_back({std::move(offer),peer->second.identity,now,0,false});return true;
    }
    void poll_design_offers(uint64_t now,bool event_active) {
        if(event_active||!design_room_ready()){
            design_pending.clear();design_routes.clear();design_sources.clear();design_receipts.clear();
            if(design_transfer.active)design_fail("The room entered an event or disconnected. Ask for a new offer.");
            return;
        }
        poll_design_transfer(now);
        for(auto it=design_pending.begin();it!=design_pending.end();) {
            if(it->attempts>=4){it=design_pending.erase(it);continue;}
            if(now<it->next){++it;continue;}
            if(design_player_name(it->offer.recipient)!=it->offer.recipient_name){it=design_pending.erase(it);continue;}
            Writer w;design_offer::put(w,it->offer);
            if(it->request&&role==Role::Guest)send_to(host_addr,design_offer::kRequest,my_id,w);
            else if(role==Role::Host&&!it->request){
                auto p=peers.find(it->offer.recipient);
                if(p==peers.end()||!p->second.alive||p->second.identity!=it->identity){it=design_pending.erase(it);continue;}
                send_to(p->second.addr,design_offer::kDelivery,0,w);
            }else{it=design_pending.erase(it);continue;}
            ++it->attempts;it->next=now+300000;++it;
        }
    }


    std::filesystem::path mods_root() const {
        return host_path(g_config_path).parent_path() / "mods";
    }
    std::filesystem::path map_directory() const {
        return mods_root() / "maps";
    }
    // host side
    std::map<uint8_t, Peer> peers;
    uint8_t rules = 0;
    names::Camera name_camera{};
    names::Occluders name_occluders;
    bool name_geometry_ready = false;
    struct TagSight { uint32_t next_tick = 0; bool known = false, clear = false; };
    std::array<TagSight, kMaxPlayers> tag_sight{};
    uint8_t tuning[netplay_hooks::TuneCount] = {7, 4, 4, 12};   // lobby cheat tuning in quarter units (netplay_hooks::Tune)
    unsigned host_capacity = kMaxPlayers;
    uint64_t next_peer_identity = 0;
    // All cars together, players included: 0 = players only, kAiGameDefault = the event's own field
    // (resolve_event_ai_count turns it into computer cars at the start).
    int ai_count = LobbyInvariants::kAiGameDefault;
    int lobby_ai_count = LobbyInvariants::kAiGameDefault; // replicated host ai_count for guests
    match_rules::Rules match{.difficulty = 2};   // host's match end rules (lobby options kills / time_limit / flags)
    match_rules::Rules lobby_match{}; // replicated host rules for guests
    match_rules::Rules event_match{}; // the running event's rules (host pick at START)
    // lobby picks: the host owns TRACK and MODE (event), every player owns CAR and PAINT
    std::string track_name, event_pick, lobby_track;
    std::string hosted_mods_key;  // mod track and cars whose packages the lobby manifest offers
    std::string my_model; int my_paint = 0;
    bool local_ready = true;
    uint64_t last_beacon = 0, last_lobby_send = 0;
    // guest side
    sockaddr_in host_addr{};
    uint8_t my_id = 0;
    bool welcomed = false, lobby_received = false;
    uint64_t last_join = 0, last_hb = 0;
    PeerActivity host_activity;
    uint32_t heartbeat_serial = 0;
    uint32_t last_host_ts = 0;
    std::vector<LobbyPlayer> lobby_players;
    uint32_t lobby_rx_ts = 0;
    uint8_t lobby_rx_total = 0;
    uint32_t lobby_rx_pages_mask = 0;
    std::vector<std::vector<LobbyPlayer>> lobby_rx_pages;
    void reset_lobby_rx() { lobby_rx_ts = 0; lobby_rx_total = 0; lobby_rx_pages_mask = 0; lobby_rx_pages.clear(); }
    unsigned lobby_capacity = kMaxPlayers;
    std::string lobby_event; uint8_t host_phase = 0;
    bool guest_ready = false;
    // common event state
    uint32_t event_id = 0, waiting_event = 0;
    SlotMask event_guest_mask;
    int event_ai_count = -1;
    bool pending_start = false; StartInfo start_info;
    std::string event_name, track;
    bool have_track = false;
    uint32_t my_vehicle = 0; std::string my_vname;
    bool car_done = false;
    std::vector<RosterSlot> roster; bool have_roster = false;
    bool go = false, loaded_sent = false;
    uint32_t grid_event = 0, applied_grid_event = 0;
    std::vector<netplay_car::State> initial_grid;
    uint32_t grid_rx_event = 0;
    uint8_t grid_rx_total = 0;
    std::vector<netplay_car::State> grid_rx_buf;
    SlotMask grid_rx_mask;
    void reset_grid_rx() { grid_rx_event = 0; grid_rx_total = 0; grid_rx_buf.clear(); grid_rx_mask.reset(); }
    std::map<uint8_t, uint32_t> grid_acks;
    bool event_has_mutator = false;
    uint32_t mutator_applied_event = 0;
    std::map<uint8_t, uint32_t> mutator_acks;
    std::map<uint8_t, uint32_t> mutator_round_acks;
    uint64_t last_mutator_round_send = 0;
    uint64_t last_mutator_trigger_send = 0;
    uint8_t gametype_preset = mutator::PRESET_STANDARD;
    uint8_t lobby_gametype_preset = mutator::PRESET_STANDARD;
    game_frontend::MutatorDraft host_mutator_draft{};
    bool has_host_mutator_draft = false;
    uint32_t host_mutator_serial = 0;
    PendingOfflineMatch last_offline_match{};
    uint8_t my_phase = P_LOBBY;
    uint64_t last_menu_tick = 0;
    bool in_menu = false; uint32_t inject_count = 0;
    std::string strip;       // "Waiting for ..." shown over the game while players choose
    BattleFrame battle, received_battle, battle_rx_buf;
    uint32_t battle_rx_tick = 0, battle_rx_pages_mask = 0;
    void reset_battle_rx() { battle_rx_buf = {}; battle_rx_tick = 0; battle_rx_pages_mask = 0; }
    ChickenChannel host_chickens; // guest's channel to its host
    std::array<uint32_t, kMaxPlayers> chicken_serial{}, chicken_flying{}, chicken_last_blast{};
    uint32_t prop_wait_tick = 0;
    std::array<Bodywork, kMaxPlayers> bodywork{};
    uint64_t next_bodywork_sample = 0;
    uint64_t last_battle_state = 0, last_respawn_request = 0;
    uint32_t respawn_request = 0;
    uint32_t tick = 0;       // world steps since GO
    int my_slot = -1; int my_slot_p2 = -1; bool bound = false;
    bool local_split_p2 = false;  // lobby P2 seat (Unified UI roster row)
    // host admission gates and kick bans (UI flags only; K_REFUSE 3 = full, 8 = locked, 9 = removed before, 2 = event running)
    bool room_locked = false, late_join = true;
    bool public_lobby = false;          // listed for everyone
    uint64_t last_described = 0;
    // ---- host swap: the lobby survives its host. See Succession (netplay_lobby_browser.h).
    Succession succession;              // host: what guests are told; guest: what the host said last
    uint64_t last_succession = 0, swap_at = 0;
    struct Move {                       // this player is on the way to the lobby's new host
        bool active = false, tried = false;
        std::vector<Heir> stops;        // id 0 = the old host again, after a lost connection
        size_t stop = 0;
        uint64_t deadline = 0;
        uint8_t me = 0;
        std::string track, event, map_hash;
        uint8_t preset = 0, rules = 0;
        std::array<uint8_t, netplay_hooks::TuneCount> tuning{};
        int ai = 0;
        unsigned capacity = kMaxPlayers;
        match_rules::Rules match{};
        bool listed = false, friends_only = false, locked = false;
        std::string password;
    } move;
    std::string forced_code;
    // ---- between races: waiting race, countdown, online Eve (netplay_eve.h). On a guest: what the host sent.
    eve::Host evening;
    eve::State evening_told;                // host: the state behind evening_blob
    std::vector<uint8_t> evening_blob;
    uint32_t evening_serial = 0;
    eve::Pages evening_pages;
    std::optional<eve::Event> evening_applied;   // the event the lobby was set to
    uint8_t my_vote = eve::kNoVote; uint32_t vote_event = 0;
    uint64_t vote_next = 0, live_next = 0;
    bool names_done = false;                // this race's computer drivers have the names of the Eve
    SlotMask told_out;                      // seats whose wreck the chat has reported
    struct Live { uint32_t event = 0; uint8_t cars = 0, laps = 0; std::vector<game_frontend::Evening::Car> rows; } live;
    uint64_t people_done = 0;               // host: since when no person drives any more
    std::string lobby_name, password, join_password, kept_password;   // kept_password: the key of the old host's password
    std::string wanted_password() const { return password.empty() ? kept_password : password_key(password); }
    uint64_t moved_until = 0;               // host: the people of the old lobby are still on their way here
    uint64_t start_wait = 0;                // host: since when the next race waits for slow players
    bool friends_only = false, wants_password = false;
    static std::string password_key(const std::string &word) {
        if (word.empty()) return {};
        std::string same = word;   // capitals do not matter: many type it with a controller
        for (char &c : same) c = char(std::tolower(static_cast<unsigned char>(c)));
        const auto sum = netplay_online::sha1("eod lobby " + same);
        return netplay_online::hex(sum.data(), sum.size());
    }
    void put_join(Writer &w, bool attempt) const {
        w.str(checked_content.value, 16);
        const std::string key = !join_password.empty() ? password_key(join_password) : move.active ? move.password : std::string();   // on the move: was inside already
        if (attempt || !key.empty()) w.str(attempt ? join_attempt : std::string(), 32);
        if (!key.empty()) w.str(key, 40);
    }
    void system_chat(const std::string &text) { if (role == Role::Host) host_chat(kSystemChat, text); }
    eve::Event lobby_event_now() const { return {track_name, mode_name(), gametype_preset, static_cast<uint8_t>(ai_count), match}; }
    void follow_plan();
    std::vector<eve::Event> other_events(const eve::Event &planned, size_t count) const;
    bool able(const Peer &p) const {
        const auto *mst = host_mods.peer_state(p.id);
        return (mst && mst->skipped) || (p.at_menu && p.verified_map == maps.offer.hash && host_mods.peer_ready_for_start(p.id) &&
                                         session_catalog::online_vehicle_is_drivable(p.vehicle));
    }
    void evening_command(const std::string &text, uint64_t now);
    void send_evening(uint64_t t);
    void send_live(uint64_t t);
    void keep_driver_names();
    void report_wrecks();
    void describe_evening(game_frontend::Evening &out, bool in_event) const;
    // ---- lobby chat
    std::deque<game_frontend::ChatLine> chat;
    uint32_t chat_serial = 0;
    struct ChatSend { std::vector<uint8_t> body; int left = 3; uint64_t next = 0; };
    std::vector<ChatSend> chat_out;
    std::vector<std::pair<uint32_t, std::string>> banned;  // (IPv4, requested name) removed by the host
    std::map<int, netplay_car::Remote> remote;
    struct FieldCar { snapshot::Record record{}; float position[3] = {}; bool valid = false; };
    std::array<FieldCar, kMaxPlayers> field{};
    std::map<int, netplay_car::State> shown;
    uint32_t impact_received = 0, impact_applied = 0;
    DamageFeedback impact_feedback;
    netplay_car::Easing impact_easing;
    uint32_t predicted_impact_at = 0, last_impact_resolution = 0, last_verdict = 0;
    uint64_t prediction_deadline = 0;
    netplay_car::State before_contact;
    std::array<netplay_car::State, kMaxPlayers> stood;   // the other cars before they were placed for this step
    // Host: a player's car as the guests are told of it, from his own reports or, in a crash, from this computer's physics.
    // The two are never quite in the same place: the difference runs out instead of showing as a leap.
    struct Told { netplay_car::State state; uint32_t tick = 0; bool body = false; netplay_car::Easing glide; };
    std::map<uint32_t, Told> told;
    std::map<int, uint32_t> loose;           // guest: cars the own one just hit run in this game's physics until this tick
    std::vector<hit::Claim> felt, telling;   // guest: this step's crashes of the own car; those the host is being told
    netplay_car::State impact_state;
    std::map<int, uint32_t> puppet_cars;
    std::map<std::string, LanEntry> lan;
    bool discovering = false;
    bool abort_requested = false;
    EventCompletionMode completion_mode = EventCompletionMode::Native;
    EventCompletion completion;
    EventFinishState local_finish = EventFinishState::Active;
    uint64_t finish_countdown = 0, result_until = 0, last_outcome_send = 0;
    uint64_t event_started_at = 0, last_clock_probe = 0;
    uint32_t local_terminal_ms = 0;
    uint32_t saved_auto_driver = 0;
    bool native_lap_driver = false;
    bool logged_racing_contact = false;
    EventHostClock host_clock;
    float host_lead = 0;   // steps the host's world is ahead of ours right now
    uint32_t result_event = 0;
    std::array<uint8_t, EventCompletion::kSlots> official_places(const BattleStandings &battle) const;
    void watch(int step);
    uint32_t results_rx_event = 0;
    uint8_t results_rx_total = 0;
    uint32_t results_rx_pages_mask = 0;
    std::vector<std::vector<EventResultRow>> results_rx_pages;
    void reset_results_rx() { results_rx_event = 0; results_rx_total = 0; results_rx_pages_mask = 0; results_rx_pages.clear(); }
    float mode_deadline = 0;
    uint64_t stragglers_until = 0;             // host: the race ends then; set by cars that crossed the line
    size_t cars_home = 0;
    std::vector<EventResultRow> result_rows;
    std::map<uint8_t, Standing> crossed;       // host: cars over the line, with the time their own computer measured
    std::vector<Standing> standings;           // the host's running order, first car first (races)
    uint32_t standings_serial = 0;
    uint64_t last_standings_send = 0;
    std::vector<uint8_t> out_order;            // host, Last Man: cars that are out, first one first
    std::vector<netplay_towed::Link> towed;    // what hangs behind the cars of this event
    netplay_towed::Follower towed_follower;
    std::vector<RosterSlot> towed_cars;        // host: the pulled half of a chain race, sent behind the drivers
    uint32_t towed_sent = 0; size_t towed_next = 0;
    void towed_place(); void towed_send();
    netplay_referee::Sender referee_sender;
    netplay_referee::Follower referee;
    struct RefereePage { uint32_t tick; size_t first; std::vector<uint32_t> words; };
    std::vector<RefereePage> referee_pages;    // guest: arrived since the last step
    std::array<std::pair<uint32_t, netplay_car::State>, 64> ball_seen{};
    uint32_t ball_tick = 0, referee_sent = 0;
    uint32_t ball_logged = 0;
    float ball_worst = 0;                      // metres between the two balls at the same moment
    std::optional<std::pair<uint32_t, netplay_car::State>> host_ball;
    void referee_step();
    bool ranks_on_track() const { return completion_mode == EventCompletionMode::Race || completion_mode == EventCompletionMode::LastMan; }
    void note_out(int slot) { if (std::find(out_order.begin(), out_order.end(), slot) == out_order.end()) out_order.push_back(static_cast<uint8_t>(slot)); }
    EventFinishState standing_state(size_t slot) const {
        for (const auto &car : standings) if (car.slot == slot) return car.state;
        return EventFinishState::Active;
    }
    // Races have the host's order; a derby or an arena only has the cars themselves.
    bool drives(size_t slot) const { return standings.empty() ? native_outcome(uint32_t(slot), completion_mode) == EventFinishState::Active : standing_state(slot) == EventFinishState::Active; }
    Standing local_crossing;
    bool skip_results = false;                 // the player here has seen enough
    uint8_t skip_votes = 0, skip_needed = 0;
    bool results_official(size_t cars) const { return result_event && result_event == event_id && result_rows.size() == cars; }
    void count_skips() {
        unsigned votes = skip_results, all = 1;
        for (const auto &kv : peers) if (kv.second.alive && kv.second.seen_event == event_id && kv.second.phase != P_LOBBY) { ++all; votes += kv.second.skip_results; }
        skip_votes = static_cast<uint8_t>(votes); skip_needed = static_cast<uint8_t>(all);
    }
    std::set<uint64_t> muted;                  // players silenced here only, by identity (host) or slot (guest)
    void log_motion(uint64_t t, bool last);
    uint64_t motion_logged_at = 0;
    std::string last_error;
    bool retryable_loss = false;
    std::string content_note;
    ContentFingerprint checked_content;
    std::optional<game_frontend::Command> guest_invite;
    struct ProfileCheck {
        std::mutex mutex;
        bool done = false;
        std::optional<std::string> match;   // empty path means the original disc
    };
    std::shared_ptr<ProfileCheck> profile_check;
    void content_mismatch(const ContentFingerprint &required) {
        std::string message = "The host uses " + std::string(profile_name(required.profile.source)) +
                              ". Your game files differ. ";
        if (!required.profile.packages.empty()) {
            message += "Host packages: ";
            for (size_t i = 0; i < required.profile.packages.size(); ++i)
                message += (i ? ", " : "") + required.profile.packages[i];
            message += required.profile.more_packages ? " and more. " : ". ";
        }
        if (required.profile.source == ContentSource::Custom)
            message += "Use the same gameplay packages and versions in World Studio's Mod Manager, then relaunch.";
        else if (required.profile.source == ContentSource::Integrated)
            message += "Use the same integrated pack and game release as the host.";
        else
            message += checked_content.profile.source == ContentSource::Disc
                ? "Use the same supported disc release. Reimport your disc if its files were changed."
                : "Use your supported disc installation without extra gameplay content.";
        std::fprintf(stderr, "[netplay] %s\n", message.c_str());
        fail_guest_join(std::move(message));
        // Only search local startup locations. Untrusted network packets never supply paths or downloads.
        auto job = std::make_shared<ProfileCheck>();
        profile_check = job;
        const char *active = std::getenv("EOD_MOD_DIR");
        std::thread([job, wanted = required.value, type = required.profile.source,
                     disc = g_game_root, current = std::string(active ? active : "")] {
            std::optional<std::string> match;
            try {
                auto candidates = online_profile::installed_overlays();
                if (type == ContentSource::Disc) candidates.insert(candidates.begin(), "");
                else candidates.emplace_back();
                for (const auto &candidate : candidates) {
                    if (job.use_count() == 1) break;
                    if (candidate == current) continue;
                    auto result = content_fingerprint(disc, candidate);
                    if (result.error.empty() && result.value == wanted) { match = candidate; break; }
                }
            } catch (const std::filesystem::filesystem_error &) { }
            if (job.use_count() > 1 && std::getenv("EOD_NETPLAY_LIFECYCLE"))
                std::fprintf(stderr, "[netplay] installed profile match %s\n", match ? "available" : "unavailable");
            std::lock_guard<std::mutex> lock(job->mutex);
            job->match = std::move(match);
            job->done = true;
        }).detach();
    }
    // Game-content check (hashes the whole DATA tree: seconds) runs off the game thread, which is the app's main
    // thread. It starts when the ONLINE tab comes on screen; HOST/JOIN pressed before it finishes waits for it.
    struct ContentJob { std::mutex m; bool done = false; netplay::ContentFingerprint result; uint64_t finished_us = 0; };
    std::shared_ptr<ContentJob> content_job;
    std::unique_ptr<game_frontend::Command> pending_join;   // HOST/JOIN waiting for the content check
    void start_content_check() {
        auto job = std::make_shared<ContentJob>();
        content_job = job;
        const char *overlay = std::getenv("EOD_MOD_DIR");
        std::thread([job, root = g_game_root, ov = std::string(overlay ? overlay : "")] {
            auto r = netplay::content_fingerprint(root, ov);
            std::lock_guard<std::mutex> l(job->m);
            job->result = r; job->done = true; job->finished_us = now_us();
        }).detach();
    }
    bool content_ready(netplay::ContentFingerprint &out) {
        if (!content_job) return false;
        std::lock_guard<std::mutex> l(content_job->m);
        if (!content_job->done) return false;
        out = content_job->result;
        return true;
    }
    // Re-check on each visit to the tab (content can change between sessions), at most every 30 s.
    void refresh_content_check() {
        bool stale = !content_job;
        if (!stale) {
            std::lock_guard<std::mutex> l(content_job->m);
            stale = content_job->done && now_us() - content_job->finished_us > 30000000;
        }
        if (stale) start_content_check();
    }
    // ---- internet (Garage Code), see docs/NETPLAY_INTERNET.md
    netplay_online::Online online;
    GarageRelay relay;
    std::string join_attempt;
    uint64_t relay_presence_at = 0;
    bool online_on = false;
    std::string code;                          // host: the code to share; guest: the code being joined
    std::string join_secret;                   // guest: secret (code or friend secret) the rendezvous runs on
    uint32_t join_tag = 0;
    std::vector<Friend> friends; bool friends_loaded = false;
    std::vector<sockaddr_in> targets;          // guest: host candidates from the rendezvous (JOIN is sent to all)
    std::vector<sockaddr_in> punch_targets;    // host: joiners found at the trackers (we send them a punch)
    uint64_t join_started = 0, handshake_started = 0, last_punch = 0, last_probe = 0, last_remember = 0;
    std::atomic<uint64_t> ui_seen{0};   // last frame the ONLINE tab was on screen (viewing_online)
    bool joining_online = false, remembered = false;
    std::string join_note;
    std::map<std::string, CrewHost> crew;      // remembered friends currently hosting, by secret
    std::string route_text;
    // ---- voice chat (Opus 48 kHz mono + Halo HUD indicator)
    netplay::voice::Session voice;
    bool mic_enabled = false, muted_all = false, deafened = false, mic_open = false;
    std::string host_address;
    uint64_t mic_retry_at = 0;
    uint64_t speaking_until[kMaxPlayers] = {};
    uint64_t last_voice_playout = 0;
    mutable std::mutex voice_mtx;
    std::vector<int16_t> voice_out;
    size_t voice_pos = 0;
    netplay::voice::StereoMixer voice_mixer;
    uint32_t voice_dbg_tx = 0, voice_dbg_rx_ok = 0, voice_dbg_rx_rej = 0;
    int voice_dbg_last_rej = 0;
    uint32_t voice_dbg_decoded = 0, voice_dbg_speaking = 0, voice_dbg_queued = 0, voice_dbg_mixed = 0;
    uint64_t voice_dbg_at = 0;

    // The host knows a player by identity, so a newcomer in the same place is heard. A guest knows the place only.
    uint64_t mute_key(uint8_t id) const {
        if (role != Role::Host) return id;
        const auto it = peers.find(id);
        return it != peers.end() ? it->second.identity : 0;
    }
    uint32_t watch_wanted = 0; uint64_t watch_next_ask = 0, watch_until = 0;   // guest in the lobby: asked for this event
    bool spectator = false;                     // guest: in the event without a car (my_slot stays -1)
    SlotMask event_rear_mask;                   // host: people in the second car of a chain
    struct Rear { netplay_towed::Pedals pedals; uint32_t tick = 0; uint64_t at = 0; };
    std::map<uint8_t, Rear> rear_pedals;        // by the front car's seat
    float rear_steer = 0;
    int rear_slot() const {                     // guest: the front car's seat, while this player drives the one behind
        if (spectator) for (size_t i = 0; i < roster.size(); ++i) if (roster[i].rear == my_id) return int(i);
        return -1;
    }
    bool drives_rear() const { const int front = rear_slot(); return front >= 0 && drives(size_t(front)); }
    void rear_step();
    void hear_chain(uint8_t kind, Reader &r, uint8_t sender, uint64_t t, bool in_event);
    bool rear_drives(uint32_t car);
    uint32_t watch_tick = 0; float watch_clock = 0;   // the host's race when it let us in
    int seat = -1;                              // the car on this computer's controller: my_slot, or the host's for a watcher
    uint8_t local_owner() const { return role == Role::Host || spectator ? 0 : my_id; }
    int watch_step = 0; uint64_t watch_moved = 0;
    int watching = -1;   // the car the camera follows after the finish
    bool can_ask_to_watch(bool in_event) const { return role == Role::Guest && !in_event && !pending_start && !abort_requested && waiting_event && waiting_event == event_id && !watch_wanted && maps.offer.hash == maps.verified && guest_mods.ready(); }
    bool can_watch(bool in_event) const { return in_event && bound && go && !abort_requested && !result_until && local_finish != EventFinishState::Active && !drives_rear(); }
    bool phase_ending(bool in_event) const { return in_event && bound && go; }
    void describe_ending(game_frontend::Ending &out) const;
    void sync_voice() {
        const bool connected = (role == Role::Host) || (role == Role::Guest && lobby_received);
        const uint8_t local_id = role == Role::Host ? 0 : my_id;
        if (connected && local_id < netplay::voice::MaxPeers) {
            if (!voice.active()) voice.start(0x454F44564F494345ull, 1, local_id);
            voice.set_transmit_enabled(mic_enabled && !deafened);
            voice.set_microphone_muted(!mic_enabled || deafened);
            voice.set_deafened(deafened || muted_all);
            for (unsigned id = 0; id < netplay::voice::MaxPeers; ++id)
                if (id != local_id) voice.set_peer_muted(static_cast<uint8_t>(id), muted.count(mute_key(static_cast<uint8_t>(id))));
            if (deafened || muted_all) {
                std::lock_guard<std::mutex> lock(voice_mtx);
                voice_out.clear();
                voice_pos = 0;
                voice_mixer = {};
            }
        } else {
            if (voice.active()) voice.stop();
            std::fill(std::begin(speaking_until), std::end(speaking_until), 0);
            std::lock_guard<std::mutex> lock(voice_mtx);
            voice_out.clear();
            voice_pos = 0;
            voice_mixer = {};
            last_voice_playout = 0;
        }
        const bool want_mic = connected && voice.active() && mic_enabled && !deafened;
        if (want_mic && !mic_open) {
            mic_open = platform_mic_open((int)netplay::voice::SampleRate);
            mic_retry_at = now_us() + 3000000;
        } else if (!want_mic && mic_open) {
            platform_mic_close();
            mic_open = false;
        }
    }
    void poll_voice(uint64_t t) {
        const uint8_t local_id = (role == Role::Guest && welcomed) ? my_id : 0;
        // Explicit diagnostic source exercises the real codec and transport without
        // requesting a physical microphone or producing speaker output.
        static const bool test_voice = std::getenv("EOD_NETPLAY_TEST_VOICE") != nullptr;
        static uint64_t next_test_frame = 0;
        if (test_voice && voice.active()) {
            voice.set_transmit_enabled(true);
            voice.set_microphone_muted(false);
            if (t >= next_test_frame) {
                next_test_frame = t + 20000;
                netplay::voice::Frame pcm{};
                static uint64_t frame = 0;
                // Include a long silence to exercise resume after inactivity.
                if ((frame++ % 150) < 50)
                    for (size_t i=0;i<pcm.size();++i) pcm[i] = (int16_t)(5000 * std::sin(i * (local_id ? 0.087 : 0.0576)));
                netplay::voice::Packet pkt;
                if (voice.encode(pcm,pkt)) {
                    Writer w; w.b.assign(pkt.bytes.data(),pkt.bytes.data()+pkt.size);
                    if (role == Role::Host) for (auto &kv : peers) { if (kv.second.alive) send_to(kv.second.addr,K_VOICE,0,w); }
                    else if (welcomed) send_to(host_addr,K_VOICE,my_id,w);
                }
            }
        }
        if (voice.active() && mic_enabled && !deafened) {
            if (!mic_open && t >= mic_retry_at) {
                mic_open = platform_mic_open((int)netplay::voice::SampleRate);
                mic_retry_at = t + 3000000;
            }
            netplay::voice::Frame frame{};
            int batches = 0;
            while (mic_open && batches++ < 4) {
                const int samples = platform_mic_read(frame.data(), (int)netplay::voice::FrameSamples);
                if (samples < 0) {
                    platform_mic_close();
                    mic_open = false;
                    mic_retry_at = t + 3000000;
                    break;
                }
                if (samples != (int)netplay::voice::FrameSamples) break;
                int peak = 0;
                for (int16_t s : frame) peak = std::max(peak, std::abs((int)s));
                if (std::getenv("EOD_NETPLAY_TEST_MICROPHONE")) {
                    static uint64_t last_log=0, captured=0;
                    captured += frame.size();
                    if(t-last_log>1000000) {
                        last_log=t;
                        std::fprintf(stderr,"[physical-mic] samples=%llu peak=%d role=%d device_open=%d\n",
                                     (unsigned long long)captured,peak,(int)role,(int)mic_open);
                    }
                }
                if (peak > 500 && local_id < kMaxPlayers) speaking_until[local_id] = t + 300000;
                if ((role != Role::Host || alive_count() > 0) && local_id < kMaxPlayers) {
                    netplay::voice::Packet pkt;
                    if (voice.encode(frame, pkt) && pkt.size > 0) {
                        Writer w;
                        w.b.assign(pkt.bytes.data(), pkt.bytes.data() + pkt.size);
                        if (role == Role::Host) {
                            for (auto &kv : peers) if (kv.second.alive) { send_to(kv.second.addr, K_VOICE, 0, w); ++voice_dbg_tx; }
                        } else if (role == Role::Guest && welcomed) {
                            send_to(host_addr, K_VOICE, my_id, w);
                            ++voice_dbg_tx;
                        }
                    }
                }
            }
        }
        if (!voice.active() || (role == Role::Host && alive_count() == 0)) { last_voice_playout = t; return; }
        if (!last_voice_playout || t - last_voice_playout > 100000) last_voice_playout = t - 20000;
        while (t - last_voice_playout >= 20000) {
            last_voice_playout += 20000;
            int32_t mixed[netplay::voice::FrameSamples] = {};
            bool any = false;
            for (uint8_t peer = 0; peer < netplay::voice::MaxPeers; ++peer) {
                if (peer == local_id) continue;
                netplay::voice::Frame pf;
                bool speaking = false;
                auto res = voice.playout(peer, pf, &speaking);
                if (speaking) { speaking_until[peer] = t + 300000; ++voice_dbg_speaking; }
                if (res == netplay::voice::Playback::Decoded) ++voice_dbg_decoded;
                if (res == netplay::voice::Playback::Decoded || res == netplay::voice::Playback::Concealed) {
                    for (size_t i = 0; i < netplay::voice::FrameSamples; ++i) {
                        if (pf[i] != 0) any = true;
                        mixed[i] += pf[i];
                    }
                }
            }
            if (any && !deafened && !muted_all) {
                std::lock_guard<std::mutex> lk(voice_mtx);
                if (voice_pos > 0 && voice_pos >= voice_out.size()) { voice_out.clear(); voice_pos = 0; }
                else if (voice_pos >= 4800) { voice_out.erase(voice_out.begin(), voice_out.begin() + (ptrdiff_t)voice_pos); voice_pos = 0; }
                if (voice_out.size() - voice_pos < 9600) {
                    for (size_t i = 0; i < netplay::voice::FrameSamples; ++i)
                        voice_out.push_back((int16_t)std::clamp(mixed[i], -32768, 32767));
                    voice_dbg_queued += (uint32_t)netplay::voice::FrameSamples;
                }
            }
        }
        if (std::getenv("EOD_NETPLAY_DEBUG") && t - voice_dbg_at >= 2000000) {
            voice_dbg_at = t;
            if (voice_dbg_tx || voice_dbg_rx_ok || voice_dbg_rx_rej || voice_dbg_decoded || voice_dbg_mixed) {
                std::fprintf(stderr,
                    "[netplay-voice] role=%d active=%d mic=%d open=%d tx=%u rx_ok=%u rx_rej=%u(last=%d) dec=%u spk=%u q=%u mix=%u vol=%d vvol=%d route=%s\n",
                    (int)role, (int)voice.active(), (int)mic_enabled, (int)mic_open,
                    voice_dbg_tx, voice_dbg_rx_ok, voice_dbg_rx_rej, voice_dbg_last_rej,
                    voice_dbg_decoded, voice_dbg_speaking, voice_dbg_queued, voice_dbg_mixed,
                    g_config.volume, g_config.voice_volume, route_text.c_str());
                voice_dbg_tx = voice_dbg_rx_ok = voice_dbg_rx_rej = 0;
                voice_dbg_decoded = voice_dbg_speaking = voice_dbg_queued = voice_dbg_mixed = 0;
            }
        }
    }

    // ---------------------------------------------------------------- friends file (next to eod.ini)
    std::string friends_path() const {
        std::string p = g_config_path;
        size_t sl = p.find_last_of("/\\");
        return (sl == std::string::npos ? std::string() : p.substr(0, sl + 1)) + "friends.txt";
    }
    void load_friends() {
        if (friends_loaded) return;
        friends_loaded = true;
        std::ifstream in(friends_path());
        std::string line;
        while (std::getline(in, line)) {
            size_t t = line.find('\t');
            if (t == std::string::npos) continue;
            Friend f{line.substr(0, t), line.substr(t + 1)};
            std::vector<uint8_t> raw;
            if (!netplay_online::unhex(f.secret, raw) || raw.size() != 16 || f.name.empty()) continue;
            friends.push_back(f);
        }
    }
    void save_friends() {
        std::ofstream out(friends_path(), std::ios::trunc);
        for (auto &f : friends) out << f.secret << '\t' << f.name << '\n';
    }
    std::string available_name(std::string preferred, uint8_t slot) const {
        preferred = clean_name(preferred);
        if (preferred.empty()) preferred = "Driver";
        for (unsigned i = 0;; ++i) {
            const std::string suffix = i ? " (" + std::to_string(i) + ")" : "";
            const std::string candidate = preferred.substr(0, 16 - suffix.size()) + suffix;
            bool used = slot != 0 && name == candidate;
            for (const auto &kv : peers)
                if (kv.first != slot && kv.second.alive && kv.second.name == candidate && !kv.second.activity.quiet()) used = true;   // quiet: most likely the same player, back after a crash
            if (!used) return candidate;
        }
    }
    void remember(const std::string &friend_name, const std::string &secret) {
        load_friends();
        if (friend_name.empty() || secret.size() != 32) return;
        friends.erase(std::remove_if(friends.begin(), friends.end(), [&](const Friend &f) { return f.name == friend_name || f.secret == secret; }), friends.end());
        friends.insert(friends.begin(), Friend{secret, friend_name});
        if (friends.size() > 12) friends.resize(12);
        save_friends();
        std::fprintf(stderr, "[netplay] remembered friend '%s'\n", friend_name.c_str());
    }
    static std::string new_secret() { uint8_t b[16]; std::random_device rd; for (auto &x : b) x = (uint8_t)rd(); return netplay_online::hex(b, 16); }
    static std::string new_code() { uint8_t b[5]; std::random_device rd; for (auto &x : b) x = (uint8_t)rd(); return netplay_online::code_from_bytes(b, 5); }
    // The secret a JOIN tag belongs to ("" when it matches nothing we know).
    bool tag_known(uint32_t tag, std::string *secret) const {
        if (!code.empty() && tag == netplay_online::join_tag(code)) { if (secret) secret->clear(); return true; }
        for (auto &f : friends) if (tag == netplay_online::join_tag(f.secret)) { if (secret) *secret = f.secret; return true; }
        return false;
    }

    // ---------------------------------------------------------------- internet jobs
    static sockaddr_in to_sockaddr(const netplay_online::Addr &a) { sockaddr_in s{}; s.sin_family = AF_INET; s.sin_addr.s_addr = htonl(a.ip); s.sin_port = htons(a.port); return s; }
    void online_start(bool want_mapping) {
        if (online_on || fd < 0) return;
        online.start(fd, port, want_mapping);
        online_on = true;
    }
    void online_stop() {
        if (!online_on) return;
        online.stop();
        online_on = false; targets.clear(); punch_targets.clear(); crew.clear();
    }
    void host_jobs() {
        using namespace netplay_online;
        std::vector<Job> jobs;
        jobs.push_back({"code", rendezvous_hash('H', code), true, false, false, 5000});
        jobs.push_back({"joiners", rendezvous_hash('J', code), false, false, true, 4000});
        for (auto &f : friends) {
            jobs.push_back({"ch:" + f.secret, rendezvous_hash('H', f.secret), true, false, false, 5000});
            jobs.push_back({"cj:" + f.secret, rendezvous_hash('J', f.secret), false, false, true, 8000});
        }
        online.set_jobs(jobs);
    }
    void guest_jobs(const std::string &secret) {
        using namespace netplay_online;
        std::vector<Job> jobs;
        jobs.push_back({"me", rendezvous_hash('J', secret), true, true, false, 5000});
        jobs.push_back({"hosts", rendezvous_hash('H', secret), false, false, true, 3000});
        online.set_jobs(jobs);
    }
    void watch_jobs() {   // ONLINE tab open, not in a game: look for remembered friends who are hosting
        using namespace netplay_online;
        std::vector<Job> jobs;
        for (auto &f : friends) {
            jobs.push_back({"w:" + f.secret, rendezvous_hash('J', f.secret), true, true, false, 5000});
            jobs.push_back({"ch:" + f.secret, rendezvous_hash('H', f.secret), false, false, true, 8000});
        }
        online.set_jobs(jobs);
    }
    std::string route_description(const netplay_online::Report &r) const {
        if (!r.stun_done) return "Looking for the best route...";
        if (!r.stun_ok && r.trackers_ok == 0) return "No internet link found. Friends on your network can still join.";
        if (r.mapped) return "Internet play ready (router port opened by " + r.map_kind + ")";
        if (r.symmetric) return "Internet play limited: your connection is strict, friends may not be able to connect";
        return "Internet play ready";
    }

    // ---------------------------------------------------------------- sockets
    bool open(uint16_t want_port, bool listen_range) {
        close_game();
        for (uint16_t p = want_port; p < want_port + (listen_range ? 16 : 1); ++p) if (bind_port(p)) return true;
        return false;
    }
    bool bind_port(uint16_t p) {
        goodbye.finish();  // it may hold this very port
        fd = (int)socket(AF_INET, SOCK_DGRAM, 0);
        if (fd < 0) return false;
        set_nonblock(fd);
        int one = 1; setsockopt(fd, SOL_SOCKET, SO_BROADCAST, (const char *)&one, sizeof one);
        // Room for a full field's packets while a frame is being drawn (Windows defaults to 64 KB).
        for (int bytes = 4 << 20; bytes >= 256 << 10 && setsockopt(fd, SOL_SOCKET, SO_RCVBUF, (const char *)&bytes, sizeof bytes) != 0;) bytes /= 2;
        for (int bytes = 2 << 20; bytes >= 256 << 10 && setsockopt(fd, SOL_SOCKET, SO_SNDBUF, (const char *)&bytes, sizeof bytes) != 0;) bytes /= 2;
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_ANY); a.sin_port = htons(p);
        if (bind(fd, (sockaddr *)&a, sizeof a) == 0) {
            port = p;
            if (!port) { sockaddr_in me{}; socklen_t ml = sizeof me; if (getsockname(fd, (sockaddr *)&me, &ml) == 0) port = ntohs(me.sin_port); }
            return true;
        }
        EOD_CLOSESOCK(fd); fd = -1;
        return false;
    }
    // Another port for a lobby nobody has joined yet; everything else about it stays.
    bool move_port() {
        const int old_fd = std::exchange(fd, -1); const auto old_port = port;
        for (uint16_t p = static_cast<uint16_t>(old_port + 1); p < old_port + 16; ++p) if (bind_port(p)) { EOD_CLOSESOCK(old_fd); return true; }
        fd = old_fd; port = old_port;
        return false;
    }
    void clear_appearance_bindings() {
        for (const auto& [owner,id]:appearance_bindings) native_garage::set_remote_appearance(owner,0);
        appearance_bindings.clear();
        for(auto id:appearance_textures){native::clear_livery_texture(id);paint_studio::clear_part_liveries(id);}
        appearance_textures.clear();
    }
    void close_game() {
        clear_design_transfers();design_inbox.clear();design_pending.clear();design_recent_requests.clear();design_next_request.clear();design_next_local=0;
        clear_appearance_bindings();
        appearance_downloads.clear(); pinned_appearances.clear(); appearance_layouts.clear();
        local_appearance={}; appearance_local_checked=false; appearance_event=0; next_appearance_local=next_appearance_offer=next_appearance_request=0;
        appearance_budget=0; appearance_budget_tick=0; appearance_cursor=appearance_offer_cursor=0;

        eod::mods::set_online_session_active(false);  // leaving: the player's own local mods come back
        maps.clear();
        host_mods.clear();
        guest_mods.reset();
        eod::vfs::global_vfs().unmount(eod::vfs::Layer::ServerSession);
        eod::vfs::global_vfs().unmount(eod::vfs::Layer::ServerSessionCars);
        relay.stop(fd);
        relay_presence_at = 0;
        online_stop();
        if (fd >= 0) EOD_CLOSESOCK(fd);
        fd = -1;
    }
    // ---------------------------------------------------------------- host swap
    void refresh_succession() {
        const auto alive = [&](uint8_t id) { const auto p = peers.find(id); return p != peers.end() && p->second.alive && p->second.lobby_heartbeat_received; };
        std::erase_if(succession.heirs, [&](const Heir &h) { return !alive(h.id); });
        while (succession.heirs.size() < kMaxHeirs) {
            const Peer *best = nullptr;   // lowest ping to the present host
            for (const auto &[id, p] : peers) {
                if (!alive(id) || std::any_of(succession.heirs.begin(), succession.heirs.end(), [&](const Heir &h) { return h.id == id; })) continue;
                if (!best || p.ping_ms < best->ping_ms) best = &p;
            }
            if (!best) break;
            succession.heirs.push_back(heir(*best));
        }
        succession.listed = public_lobby; succession.friends_only = friends_only; succession.locked = room_locked; succession.password = wanted_password();
    }
    static Heir heir(const Peer &p) {
        return {p.id, new_code(), GarageRelay::relayed(p.addr) ? 0 : ntohl(p.addr.sin_addr.s_addr)};
    }
    void send_succession() {
        Writer w; put_succession(w, succession);
        for (const auto &[id, p] : peers) if (p.alive) send_to(p.addr, K_SUCCESSION, 0, w);
    }
    std::string driver_name_of(uint8_t slot) const {
        if (slot >= roster.size()) return {};
        const auto owner = roster[slot].owner;
        if (owner == 0xFF) {   // the computer drivers have names of their own
            for (const auto &e : race_results::collect(0, true).entries) if (e.slot == slot && !e.driver.empty()) return e.driver;
            return "AI Driver " + std::to_string(slot + 1);
        }
        const std::string front = person(owner), behind = roster[slot].rear == 0xFF ? std::string{} : person(roster[slot].rear);
        return behind.empty() ? front : front.empty() ? behind : front + " + " + behind;   // the one in front left
    }
    std::string person(uint8_t id) const {
        if (role == Role::Host) { if (!id) return name; const auto it = peers.find(id); return it != peers.end() ? it->second.name : std::string{}; }
        for (const auto &p : lobby_players) if (p.id == id) return p.name;
        return {};
    }
    // The host went away in the middle of a race: the order at that moment goes into the lobby chat, which moves along.
    void note_stopped_race() {
        if (role != Role::Guest || !go || result_until || standings.empty()) return;
        std::string text;
        for (size_t i = 0; i < standings.size(); ++i) {
            const bool mine = standings[i].slot == my_slot;
            if (i >= 3 && !mine) continue;
            text += (text.empty() ? "" : ", ") + std::to_string(i + 1) + " " + (mine ? std::string("you") : driver_name_of(standings[i].slot));
        }
        add_chat((chat.empty() ? 0 : chat.back().serial) + 1, kMaxPlayers, "Race stopped", text);
    }
    // Leave this lobby for its next host. Called with the old lobby still intact.
    void begin_move(bool try_old_host) {
        Move m;
        m.active = true; m.me = role == Role::Guest ? my_id : 0;
        if (try_old_host && !code.empty()) m.stops.push_back({0, code, 0});
        for (const Heir &h : succession.heirs) m.stops.push_back(h);
        const bool host = role == Role::Host;
        m.track = host ? track_name : lobby_track; m.event = host ? event_pick : lobby_event;
        m.preset = host ? gametype_preset : lobby_gametype_preset;
        m.ai = host ? ai_count : lobby_ai_count; m.capacity = host ? host_capacity : lobby_capacity;
        m.match = host ? match : lobby_match;
        m.rules = rules; std::copy(std::begin(tuning), std::end(tuning), m.tuning.begin());
        m.map_hash = maps.offer.hash; m.listed = succession.listed; m.friends_only = succession.friends_only; m.locked = succession.locked; m.password = succession.password;
        move = std::move(m);
        for (auto &kv : puppet_cars) netplay_car::set_puppet(kv.second, false);
        puppet_cars.clear(); remote.clear(); shown.clear();
        pending_start = false; event_guest_mask.reset(); event_ai_count = -1;
        role = Role::None; peers.clear(); close_game();
        welcomed = lobby_received = joining_online = false; lobby_players.clear(); reset_lobby_rx();
        succession = {}; swap_at = 0; code.clear(); route_text.clear(); crew.clear();
        sync_voice();
        std::fprintf(stderr, "[netplay] moving to the next host, %zu choice(s)\n", move.stops.size());
    }
    // ---------------------------------------------------------------- chat
    void add_chat(uint32_t serial, unsigned slot, std::string who, std::string text) {
        const auto at = std::find_if(chat.begin(), chat.end(), [&](const auto &line) { return line.serial >= serial; });
        if (at != chat.end() && at->serial == serial) return;
        if (chat.size() >= kChatLog && at == chat.begin()) return;
        chat.insert(at, {serial, slot, std::move(who), std::move(text)});
        if (chat.size() > kChatLog) chat.pop_front();
    }
    void host_chat(uint8_t slot, const std::string &text) {
        const uint32_t serial = ++chat_serial;
        const auto peer = peers.find(slot);
        add_chat(serial, slot, slot ? (peer == peers.end() ? "" : peer->second.name) : name, text);
        std::fprintf(stderr, "[chat] %u: %s\n", slot, text.c_str());
        Writer w; w.u32(serial); w.u8(slot); w.str(text, kMaxChatBytes);
        chat_out.push_back({std::move(w.b)});
    }
    void poll_chat(uint64_t t) {
        for (auto &line : chat_out) {
            if (t < line.next) continue;
            line.next = t + 150000; --line.left;
            Writer w; w.b = line.body;
            if (role == Role::Host) { for (const auto &[id, p] : peers) if (p.alive) send_to(p.addr, K_CHAT, 0, w); }
            else if (role == Role::Guest && welcomed) send_to(host_addr, K_CHAT, my_id, w);
        }
        std::erase_if(chat_out, [](const ChatSend &line) { return line.left <= 0; });
    }
    void fail_guest_join(std::string message) {
        if (welcomed) say_goodbye({{host_addr, framed(K_LEAVE, my_id, {})}});
        last_error = std::move(message);
        role = Role::None;
        event_guest_mask.reset();
        event_ai_count = -1;
        welcomed = lobby_received = joining_online = false;
        lobby_players.clear();
        reset_lobby_rx();
        route_text.clear();
        close_game();
        sync_voice();
    }
    void ensure_discovery() {
        if (discovering || std::getenv("EOD_NETPLAY_NO_LAN")) return;   // NO_LAN: developer switch that forces the internet path
        discovering = true;
        disc_fd = (int)socket(AF_INET, SOCK_DGRAM, 0);
        if (disc_fd < 0) return;
        int one = 1;
        setsockopt(disc_fd, SOL_SOCKET, SO_REUSEADDR, (const char *)&one, sizeof one);
#ifdef SO_REUSEPORT
        setsockopt(disc_fd, SOL_SOCKET, SO_REUSEPORT, (const char *)&one, sizeof one);
#endif
        set_nonblock(disc_fd);
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_ANY); a.sin_port = htons(kDiscoveryPort);
        if (bind(disc_fd, (sockaddr *)&a, sizeof a) != 0) { EOD_CLOSESOCK(disc_fd); disc_fd = -1; }
    }
    void send_to(const sockaddr_in &to, uint8_t kind, uint8_t from, const Writer &body) {
        if (fd >= 0) send_bytes(fd, relay, to, framed(kind, from, body));
    }
    static std::vector<uint8_t> framed(uint8_t kind, uint8_t from, const Writer &body) {
        Writer w; w.u16(kMagic); w.u8(kind); w.u8(from);
        w.b.insert(w.b.end(), body.b.begin(), body.b.end());
        return std::move(w.b);
    }
    static void send_bytes(int fd, const GarageRelay &relay, const sockaddr_in &to, const std::vector<uint8_t> &bytes) {
        if (GarageRelay::relayed(to)) relay.send(fd, to, bytes);
        else sendto(fd, (const char *)bytes.data(), (int)bytes.size(), 0, (const sockaddr *)&to, sizeof to);
    }
    // The last words to a lobby. The socket and the relay seat outlive the lobby by 0.3 s to repeat them: said once, they
    // got lost, or the relay heard "I am gone" first and threw them away, and the others waited 5 s for a "lost connection".
    struct Goodbye {
        int fd = -1, left = 0;
        GarageRelay relay;
        std::vector<std::pair<sockaddr_in, std::vector<uint8_t>>> words;
        uint64_t next = 0;
        void poll(uint64_t t) {
            if (fd < 0 || t < next) return;
            if (left-- <= 0) return finish();
            next = t + 60000;
            for (const auto &[to, bytes] : words) send_bytes(fd, relay, to, bytes);
        }
        void finish() {
            if (fd < 0) return;
            relay.stop(fd);
            EOD_CLOSESOCK(fd);
            fd = -1; words.clear();
        }
    } goodbye;
    void say_goodbye(std::vector<std::pair<sockaddr_in, std::vector<uint8_t>>> words) {  // close_game() comes next
        goodbye.finish();
        if (fd < 0) return;
        goodbye.fd = std::exchange(fd, -1); goodbye.relay = std::exchange(relay, GarageRelay{});
        goodbye.words = std::move(words); goodbye.left = 5; goodbye.next = 0;
        goodbye.poll(now_us());
    }
    std::string appearance_stem(uint32_t vehicle) const {
        for(const auto& item:session_catalog::vehicles()) if(item.number==vehicle) return item.name;
        return {};
    }
    size_t appearance_transport_limit() const {return relay.active()?paint_network_raster::relay_budget:paint_network_raster::direct_budget;}
    bool appearance_compatible(const livery::Offer& offer) {
        if(!offer.valid(appearance_transport_limit()))return false;
        if(offer.stock()) return true;
        const auto stem=appearance_stem(offer.vehicle);
        if(stem.empty()) return false;
        auto it=appearance_layouts.find(stem);
        if(it==appearance_layouts.end()) {
            if(appearance_layouts.size()>=kMaxPlayers) return false;
            auto layout=paint_studio::Studio::instance().network_layout(stem);
            if(layout.empty()) return false; // never cache a failed read: it would reject this car's paint all session
            it=appearance_layouts.emplace(stem,std::move(layout)).first;
        }
        return it->second==offer.layout;
    }
    void receive_appearance_offer(const livery::Offer& offer) {
        if(!offer.stock()) {
            size_t bytes=0; // local appearance retains its separate per-transport budget
            size_t decoded=0;
            for(const auto& [id,download]:appearance_downloads) {
                if(id==offer.owner)continue;
                const auto& other=download.asset().offer;
                if(!download.failed()){bytes+=other.size;decoded+=other.decoded_size()*2;}
            }
            if(bytes+offer.size>livery::kRoomEncodedBudget||decoded+offer.decoded_size()*2>livery::kRoomDecodedBudget) {
                // Never retain a previous car's paint when the replacement exceeds the room budget.
                appearance_downloads[offer.owner].offer({offer.owner,offer.event,offer.vehicle,{},{}});
                return;
            }
        }
        appearance_downloads[offer.owner].offer(offer);
    }
    void take_loaded_appearance(bool wait) {
        if(!appearance_loading.valid()||(!wait&&appearance_loading.wait_for(std::chrono::seconds(0))!=std::future_status::ready))return;
        auto loaded=appearance_loading.get();
        if(!loaded.car_layout.empty()&&appearance_layouts.size()<kMaxPlayers)appearance_layouts.emplace(loaded.stem,loaded.car_layout);
        const auto owner=role==Role::Host?uint8_t(0):my_id;
        // Another car, seat or connection since: read it again.
        if(loaded.asset.offer.vehicle!=my_vehicle||loaded.asset.offer.owner!=owner||loaded.budget!=appearance_local_budget){appearance_local_checked=false;return;}
        if(appearance_compatible(loaded.asset.offer))local_appearance=std::move(loaded.asset);
    }
    void refresh_local_appearance(uint64_t now) {
        take_loaded_appearance(false);
        if(appearance_loading.valid())return;
        if(now<next_appearance_local || paint_studio::Studio::instance().is_open()) return;
        next_appearance_local=now+250000;
        std::error_code ec;
        const auto binding=host_path(paint_studio::Studio::instance().user_data_root())/"liveries"/"garage_bindings.json";
        const auto stamp=std::filesystem::last_write_time(binding,ec);
        const bool present=!ec;
        const auto budget=appearance_transport_limit();
        const auto owner=role==Role::Host?uint8_t(0):my_id;
        if(appearance_local_checked&&local_appearance.offer.vehicle==my_vehicle&&local_appearance.offer.owner==owner&&
           appearance_binding_present==present&&appearance_local_budget==budget&&(!present||appearance_binding_stamp==stamp))return;
        appearance_local_checked=true;appearance_binding_present=present;appearance_binding_stamp=stamp;appearance_local_budget=budget;
        const auto stem=appearance_stem(my_vehicle);
        local_appearance={livery::Offer{owner,0,my_vehicle,{},{}},{}};
        if(stem.empty())return;
        const auto known=appearance_layouts.find(stem);
        appearance_loading=std::async(std::launch::async,[owner,budget,stem,vehicle=my_vehicle,car_layout=known==appearance_layouts.end()?std::string{}:known->second]{
            const auto& studio=paint_studio::Studio::instance();
            LoadedPaint out{{livery::Offer{owner,0,vehicle,{},{}},{}},stem,car_layout,budget};
            std::vector<uint8_t> bytes;std::string layout;uint32_t width=0,height=0,source_width=0,source_height=0;
            if(studio.read_network_appearance(vehicle,-7,stem,layout,bytes,budget,width,height,source_width,source_height)){
                out.asset=livery::make_asset(owner,vehicle,layout,std::move(bytes),width,height,source_width,source_height);
                if(out.car_layout.empty())out.car_layout=studio.network_layout(stem);
            }
            return out;
        });
    }
    livery::Asset available_appearance(uint8_t owner,bool pinned) const {
        if(pinned){const auto it=pinned_appearances.find(owner);return it==pinned_appearances.end()?livery::Asset{}:it->second;}
        if(owner==0&&role==Role::Host)return local_appearance;
        auto it=appearance_downloads.find(owner);
        if(it==appearance_downloads.end())return {};
        auto a=it->second.asset();
        if(it->second.failed())a={livery::Offer{a.offer.owner,a.offer.event,a.offer.vehicle,{},{}},{}};
        if(role==Role::Host){auto p=peers.find(owner);if(p==peers.end()||!p->second.alive||p->second.vehicle!=a.offer.vehicle)return {};}
        return a;
    }
    game_frontend::WornPaint worn_paint(uint8_t owner,uint32_t vehicle) const {
        const auto a=owner==(role==Role::Host?uint8_t(0):my_id)?local_appearance:available_appearance(owner,false);
        if(!a.verified()||a.offer.vehicle!=vehicle)return {};
        return {vehicle,a.offer.width,a.offer.height,a.bytes};
    }
    std::string appearance_label(uint8_t owner) const {
        const auto me=role==Role::Host?uint8_t(0):my_id;
        const auto a=owner==me?local_appearance:available_appearance(owner,false);
        return a.offer.stock()?"  / STOCK":a.verified()?(a.offer.reduced()?"  / CUSTOM PREVIEW":"  / CUSTOM"):"  / PAINT SYNC";
    }
    void reply_appearance(const sockaddr_in& address,const livery::Request& q,const livery::Asset& asset,uint64_t now) {
        if(!asset.verified()||asset.offer.hash!=q.hash||asset.offer.event!=q.event||asset.offer.owner!=q.owner)return;
        // About 1.6 MB a second in the lobby over a direct connection, a third of that beside a race or on the relay.
        if(now-appearance_budget_tick>=100000){appearance_budget_tick=now;appearance_budget=appearance_event||relay.active()?48:160;}
        for(unsigned i=0;i<livery::kWindow&&q.first+i<asset.offer.chunks()&&appearance_budget;++i){
            if(!(q.missing&(1u<<i)))continue;
            Writer packet;livery::put_chunk(packet,asset,q.first+i);--appearance_budget;
            send_to(address,livery::kChunkMessage,role==Role::Host?0:my_id,packet);
        }
    }
    void poll_appearance(uint64_t now,bool active_event) {
        if(role==Role::None||(role==Role::Guest&&!welcomed))return;
        const uint32_t epoch=active_event?event_id:0;
        if(epoch!=appearance_event){
            clear_appearance_bindings();pinned_appearances.clear();
            if(epoch){next_appearance_local=0;refresh_local_appearance(now);take_loaded_appearance(true);}  // the race wears it from the start
            if(epoch&&role==Role::Host){
                for(unsigned i=0;i<kMaxPlayers;++i){auto a=available_appearance(static_cast<uint8_t>(i),false);if(a.verified()){a.offer.event=epoch;pinned_appearances[static_cast<uint8_t>(i)]=std::move(a);}}
            }
            appearance_event=epoch;next_appearance_offer=0;next_appearance_request=0;
        }
        if(!epoch)refresh_local_appearance(now);
        // Paint that was still on its way at the start joins the race when it is complete.
        if(epoch&&role==Role::Host)for(const auto& [id,download]:appearance_downloads)if(!pinned_appearances.count(id)&&download.asset().verified()){
            auto a=available_appearance(id,false);if(a.verified()){a.offer.event=epoch;pinned_appearances[id]=std::move(a);}
        }
        if(role==Role::Host&&now>=next_appearance_offer){
            next_appearance_offer=now+150000;
            {
                // Round-robin active occupants, capped per poll instead of sending
                // a potentially large room's entire manifest in one datagram burst.
                std::vector<uint8_t> owners{0};for(const auto& [id,p]:peers)if(p.alive)owners.push_back(id);
                if(owners.size()>1){
                    const size_t pairs=owners.size()*(owners.size()-1);
                    // One recipient per entry keeps even 128-player rooms inside
                    // a fixed announcement budget (no N² send burst per poll).
                    for(size_t count=0;count<std::min<size_t>(24,pairs);++count){
                        const size_t pair=appearance_offer_cursor++%pairs;
                        const auto recipient=owners[1+pair/owners.size()];
                        const auto id=owners[pair%owners.size()];
                        if(id==recipient)continue;
                        auto a=available_appearance(id,epoch!=0);
                        if(const auto it=appearance_downloads.find(id);epoch&&!a.verified()&&it!=appearance_downloads.end()&&it->second.pending())continue;  // a race's paint is announced once
                        if((epoch&&!a.verified())||a.offer.owner!=id||(!epoch&&a.offer.vehicle!=(id==0?my_vehicle:peers.at(id).vehicle)))
                            a.offer={id,epoch,id==0?my_vehicle:peers.at(id).vehicle,{},{}};
                        Writer w;livery::put_offer(w,a.offer);send_to(peers.at(recipient).addr,livery::kOffer,0,w);
                    }
                }
            }
        }
        if(now<next_appearance_request)return;
        next_appearance_request=now+30000;
        for(unsigned n=0;n<kMaxPlayers;++n){
            const auto id=static_cast<uint8_t>(appearance_cursor++%kMaxPlayers);
            auto it=appearance_downloads.find(id);if(it==appearance_downloads.end())continue;
            if(it->second.asset().offer.event!=(role==Role::Host?0:epoch)||!it->second.pending())continue;
            sockaddr_in target=host_addr;
            if(role==Role::Host){auto p=peers.find(id);if(p==peers.end()||!p->second.alive||p->second.vehicle!=it->second.asset().offer.vehicle)continue;target=p->second.addr;}
            livery::Request q;bool asked=false;
            for(unsigned windows=epoch||relay.active()?2:6;windows&&it->second.next(q,now);--windows){
                Writer w;livery::put_request(w,q);send_to(target,livery::kRequest,role==Role::Host?0:my_id,w);asked=true;
            }
            if(asked)break;
        }
    }
    void bind_remote_appearances() {
        const uint8_t me=role==Role::Host?0:my_id;
        std::map<uint32_t,uint64_t> desired;
        for(size_t slot=0;slot<roster.size();++slot){
            const auto owner=roster[slot].owner;
            if(owner==me||owner==0xff)continue;
            auto a=available_appearance(owner,role==Role::Host);
            if(!a.verified()||a.offer.event!=event_id||a.offer.vehicle!=roster[slot].vehicle)continue;
            const auto car=netplay_car::car_of_slot(static_cast<uint32_t>(slot));
            if(!car||ee_r32(car+0x24C)!=a.offer.vehicle)continue;
            const auto id=livery::gpu_id(a.offer.hash);
            if(std::find(appearance_textures.begin(),appearance_textures.end(),id)==appearance_textures.end()){
                const auto& b=*a.bytes;
                std::vector<uint8_t> rgba,material_map;paint_network_raster::Parts parts;
                if(!paint_network_raster::decode(b,a.offer.width,a.offer.height,&rgba,&material_map,&parts))continue;
                native::upload_livery_texture(id,a.offer.width,a.offer.height,rgba.data());
                native::upload_livery_material_map(id,a.offer.width,a.offer.height,material_map.empty()?nullptr:material_map.data());
                native::set_livery_material(id,b[0]!=0,b[1]/255.f,b[2]/255.f,b[3]/255.f,b[0] ? b[0]-1 : 0);
                paint_studio::publish_part_liveries(id,paint_studio::network_part_images(std::move(parts)),paint_studio::Studio::instance().game_data_root());
                appearance_textures.push_back(id);
            }
            desired[car]=id;
        }
        for(const auto& [car,id]:appearance_bindings)if(!desired.count(car))native_garage::set_remote_appearance(car,0);
        for(const auto& [car,id]:desired)if(!appearance_bindings.count(car)||appearance_bindings[car]!=id)native_garage::set_remote_appearance(car,id);
        appearance_bindings=std::move(desired);
    }
    bool chickens_enabled() const {
        return bound && go && !abort_requested && !result_until &&
               (completion_mode == EventCompletionMode::Battle || (rules & netplay_hooks::Chickens));
    }
    uint32_t chicken_life(size_t slot) const {
        return completion_mode == EventCompletionMode::Battle ? battle.seats[slot].spawn_tick : 0;
    }
    void trace_chicken(const char *verb, const ChickenEvent &e) const {
        if (std::getenv("EOD_NETPLAY_DEBUG") || std::getenv("EOD_NETPLAY_TEST_CHICKEN"))
            std::fprintf(stderr, "[netplay-chicken] %s event=%u slot=%u life=%u shot=%u tick=%u pos=%.3f,%.3f,%.3f vel=%.3f,%.3f,%.3f\n",
                         verb, event_id, e.slot, e.life, e.shot, tick, e.position[0], e.position[1],
                         e.position[2], e.velocity[0], e.velocity[1], e.velocity[2]);
    }
    void send_chickens(ChickenChannel &channel, const sockaddr_in &to) {
        channel.transmit(now_us(), [&](uint32_t serial, const ChickenEvent &e) {
            Writer w; w.u32(event_id); w.u32(serial); put_chicken(w, e);
            send_to(to, K_CHICKEN, my_id, w);
        });
    }
    void queue_chicken(Peer &peer, const ChickenEvent &e) {
        if (!peer.chickens.queue(e)) {
            // Even at the shortest cooldown a healthy link clears this queue
            // in a fraction of its capacity. End only this unresponsive link.
            Writer reason; reason.str("Event updates stopped reaching your game. Rejoin the lobby.", 96);
            send_to(peer.addr, K_KICK, 0, reason);
            peer.alive = false;
            release_driver(peer);
            return;
        }
        send_chickens(peer.chickens, peer.addr);
    }
    void broadcast_chicken(const ChickenEvent &e) {
        for (auto &[id, peer] : peers)
            if (sees(peer)) queue_chicken(peer, e);
    }
    void ack_chickens(const ChickenChannel &channel, const sockaddr_in &to) {
        Writer w; w.u32(event_id); w.u32(channel.received());
        send_to(to, K_CHICKEN_ACK, my_id, w);
    }
    void read_chicken(Reader &r, uint8_t kind, ChickenChannel &channel, const sockaddr_in &from,
                      uint8_t owner) {
        const uint32_t id = r.u32(), serial = r.u32();
        if (!r.ok || id != event_id || !serial || !chickens_enabled()) return;
        if (kind == K_CHICKEN_ACK) {
            if (r.p == r.e) channel.acknowledge(serial);
            return;
        }
        ChickenEvent e;
        if (!get_chicken(r, e) || e.slot >= roster.size() ||
            (role == Role::Host && (e.action != ChickenAction::Launch || roster[e.slot].owner != owner))) return;
        channel.receive(serial, e);
        if (serial <= channel.received()) ack_chickens(channel, from);
    }
    void apply_chickens(ChickenChannel &channel, const sockaddr_in &to, Peer *peer) {
        const uint32_t previous = channel.received();
        channel.apply([&](ChickenEvent e) {
            const uint32_t life = chicken_life(e.slot);
            if (e.life != life) {
                // A host shot can outrun the separate Battle respawn packet.
                // The next seat update releases it. Old-life FX are discarded.
                if (e.action == ChickenAction::Prop && e.life < life) prop_wait_tick = 0;
                return peer || e.life < life;
            }
            auto &serial = chicken_serial[e.slot];
            auto &flying = chicken_flying[e.slot];
            if (peer) {
                if (e.shot <= serial) return true;
                serial = e.shot;
                if ((completion_mode != EventCompletionMode::Battle || !battle.seats[e.slot].dead) &&
                    battle_chicken_replay_launch(e.slot, e.position.data(), e.velocity.data())) {
                    flying = e.shot;
                    trace_chicken("launch", e);
                    broadcast_chicken(e);
                } else {
                    e.action = ChickenAction::Cancel;
                    trace_chicken("reject", e);
                    queue_chicken(*peer, e);
                }
                return true;
            }
            if (e.action == ChickenAction::Launch) {
                if (static_cast<int>(e.slot) == my_slot) {
                    trace_chicken("echo-launch", e); // local shot already used the native muzzle
                    return true;
                }
                if (e.shot <= serial) return true;
                if (!battle_chicken_replay_launch(e.slot, e.position.data(), e.velocity.data())) return false;
                serial = flying = e.shot;
                trace_chicken("replay-launch", e);
            } else if (e.action == ChickenAction::Prop) {
                if (e.shot != chicken_last_blast[e.slot]) { prop_wait_tick = 0; return true; }
                const auto &hit = e.prop;
                const bool debris = hit.type != chicken_prop::Type::Wobble;
                if (debris && (hit.object >= roster.size() || chicken_life(hit.object) > hit.donor_life)) {
                    prop_wait_tick = 0;
                    return true;
                }
                if ((debris && chicken_life(hit.object) < hit.donor_life) || !chicken_prop::apply(e.slot, hit)) {
                    // Bodywork and weapons arrive independently. Allow the donor's
                    // detached part to spawn, then expire a missing/recycled part.
                    if (!prop_wait_tick) prop_wait_tick = tick;
                    if (tick - prop_wait_tick < 30) return false;
                } else trace_chicken("replay-prop", e);
                prop_wait_tick = 0;
            } else if (e.shot == flying) {
                if (e.action == ChickenAction::Blast) {
                    if (!battle_chicken_replay_blast(e.slot, e.position.data())) return false;
                    chicken_last_blast[e.slot] = e.shot;
                    trace_chicken("replay-blast", e);
                } else {
                    battle_chicken_cancel(e.slot);
                    trace_chicken("cancel", e);
                }
                flying = 0;
            }
            return true;
        });
        if (previous != channel.received()) ack_chickens(channel, to);
        send_chickens(channel, to);
    }
    void sync_chickens() {
        if (!chickens_enabled()) return;
        if (role == Role::Guest) apply_chickens(host_chickens, host_addr, nullptr);
        else for (auto &[id, peer] : peers)
            if (peer.alive && peer.waiting_event != event_id) apply_chickens(peer.chickens, peer.addr, &peer);
    }
    void sync_bodywork() {
        const uint64_t now = now_us();
        if (role == Role::Host && now < next_bodywork_sample) return;
        if (role == Role::Host) next_bodywork_sample = now + 125000;
        for (size_t i = 0; i < roster.size(); ++i) {
            auto &shape = bodywork[i];
            const uint32_t spawn = completion_mode == EventCompletionMode::Battle && i < battle.seats.size() ? battle.seats[i].spawn_tick : 0;
            if (role == Role::Guest) {
                if (shape.revision <= shape.applied || shape.spawn != spawn) continue;
                if (netplay_damage::apply(netplay_car::car_of_slot(i), shape.detail)) {
                    shape.applied = shape.revision;
                    Writer ack; ack.u32(event_id); ack.u8(i); ack.u32(shape.revision);
                    send_to(host_addr, K_DAMAGE_DETAIL_ACK, my_id, ack);
                }
                continue;
            }
            if (shape.spawn != spawn) {
                shape = {};
                shape.spawn = spawn;
            }
            // The host owns car-to-car impacts. Outside that contact window a driver
            // can scrape a wall locally without an old host checkpoint repairing it.
            if (shape.capture_until) {
                const bool settled = tick >= shape.capture_until;
                auto detail = netplay_damage::capture(netplay_car::car_of_slot(i));
                if (!detail.empty() && (settled || detail != shape.detail)) {
                    shape.detail = std::move(detail);
                    shape.encoded = netplay_damage::pack(shape.detail);
                    shape.revision = tick + 1;
                    shape.next_retry = 0;
                }
                if (settled) shape.capture_until = 0;
            }
            if (!shape.revision || now < shape.next_retry) continue;
            shape.next_retry = now + 250000;
            Writer w;
            for (const auto &kv : peers) {
                const Peer &p = kv.second;
                if (!sees(p) || p.bodywork_acks[i] == shape.revision) continue;
                if (w.b.empty()) {
                    w.u32(event_id); w.u8(i); w.u32(shape.revision); w.u32(spawn);
                    w.b.insert(w.b.end(), shape.encoded.begin(), shape.encoded.end());
                }
                send_to(p.addr, K_DAMAGE_DETAIL, 0, w);
            }
        }
    }
    sockaddr_in addr_of(uint32_t ip_host, uint16_t p) { sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(ip_host); a.sin_port = htons(p); return a; }

    static void populate_draft_from_config(game_frontend::MutatorDraft &out, const mutator::GametypeConfig &cfg, uint8_t preset_id) {
        out = game_frontend::MutatorDraft{};
        out.preset_id = preset_id;
        out.id = cfg.id;
        out.name = cfg.name;
        out.rule_flags = cfg.base_rule_flags;
        out.feat_bits = cfg.base_feats;
        out.tips_fuse_sec = cfg.tips_fuse_sec;
        out.fiesta_interval_sec = cfg.fiesta_interval_sec;
        out.shuffle_rounds = cfg.shuffle_rounds;
        out.rounds_to_win = cfg.rounds_to_win;
        out.gravity_scale = cfg.base_traits.gravity_scale;
        out.mass_scale = cfg.base_traits.mass_scale;
        out.grip_scale = cfg.base_traits.grip_scale;
        out.torque_scale = cfg.base_traits.torque_scale;
        out.top_speed_scale = cfg.base_traits.top_speed_scale;
        out.damage_taken_scale = cfg.base_traits.damage_taken_scale;
        out.chicken_force_scale = cfg.base_traits.chicken_force_scale;
        out.chicken_radius_scale = cfg.base_traits.chicken_radius_scale;
        out.chicken_reload_sec = cfg.base_traits.chicken_reload_sec;
        out.uses_weapons = mutator::config_uses_weapons(cfg);
        for (const auto &tr : cfg.base_triggers) {
            if (tr.kind == mutator::TriggerKind::RingOut) {
                out.storm_radius_m = tr.extents[0];
                out.storm_shrink_mps = tr.shrink_rate_mps;
                out.storm_dps = tr.dps_outside;
                break;
            }
        }
        out.custom_json = mutator::serialize_gametype_json(cfg);
        out.summary_lines.push_back(preset_id < mutator::preset_count() ? mutator::preset_description(preset_id) : "Your own rules.");
        if (!out.uses_weapons) out.summary_lines.push_back("Weapons: OFF (Mode Enforced)");
        else if (out.feat_bits & (mutator::FB_CHICKEN_STRAIGHT | mutator::FB_CHICKEN_MORTAR))
            out.summary_lines.push_back("Weapons: Chickens ON");
        if (out.rule_flags & mutator::RF_TIPS_TAG) {
            char buf[64];
            std::snprintf(buf, sizeof buf, "Personal Fuse: %.0fs | Immunity: 3.5s", out.tips_fuse_sec);
            out.summary_lines.push_back(buf);
        }
    }
    void send_lobby_mutator_draft(const sockaddr_in *single_peer = nullptr) {
        if (role != Role::Host) return;
        mutator::GametypeConfig cfg;
        std::string err;
        bool ok = false;
        if (has_host_mutator_draft && !host_mutator_draft.custom_json.empty()) {
            ok = mutator::parse_gametype_json(host_mutator_draft.custom_json, cfg, err);
        } else if (gametype_preset != mutator::PRESET_STANDARD) {
            ok = mutator::build_preset(gametype_preset, cfg);
        } else {
            cfg.id = "standard";
            cfg.name = "Standard";
            ok = true;
        }
        if (!ok) return;
        Writer mw;
        mw.u32(0); // event_id = 0 -> pre-start lobby draft sync
        mutator::put_mutator_config(mw, cfg);
        if (single_peer) {
            send_to(*single_peer, K_MUTATOR_CONFIG, 0, mw);
        } else {
            for (auto &kv : peers) {
                if (kv.second.alive) send_to(kv.second.addr, K_MUTATOR_CONFIG, 0, mw);
            }
        }
    }

    // ---- Wave 3 FR-LOB-2 / RT-3 / RT-21: Mod & Preset Lobby Streaming Helpers
    // INV-STREAM-SCOPE-CAP: Stream all enabled .car files in mods/cars/ (default ON,
    // skip .disabled) up to the 16 MB Sydney relay cap or 64 MB direct P2P/LAN cap.
    std::vector<std::filesystem::path> collect_active_custom_cars() const {
        std::vector<std::filesystem::path> cars;
        const std::filesystem::path cars_dir = mods_root() / "cars";
        std::error_code ec;
        const bool via_relay = relay.active();
        uint64_t total_bytes = 0;
        for (std::filesystem::directory_iterator it(cars_dir, ec), end; !ec && it != end; it.increment(ec)) {
            const auto &entry = *it;
            if (!std::filesystem::is_regular_file(entry.symlink_status(ec))) continue;
            auto ext = host_path_utf8(entry.path().extension());
            for (char &c : ext) if (c >= 'A' && c <= 'Z') c += 32;
            if (ext != ".car") continue;
            const std::string fname = host_path_utf8(entry.path().filename());
            if (fname.empty() || fname[0] == '.') continue;
            // Skip explicitly disabled mods (<name>.car.disabled).
            if (std::filesystem::exists(host_path_utf8(entry.path()) + ".disabled", ec)) continue;
            const uint64_t sz = std::filesystem::file_size(entry.path(), ec);
            if (ec || maps::exceeds_transport_cap(total_bytes + sz, via_relay)) {
                std::fprintf(stderr, "[netplay-mod] skipped %s (%llu bytes): exceeds %s cap\n",
                             fname.c_str(), (unsigned long long)sz, via_relay ? "16MB relay" : "64MB P2P");
                continue;
            }
            total_bytes += sz;
            cars.push_back(entry.path());
            if (cars.size() >= 8) break;
        }
        std::sort(cars.begin(), cars.end());
        return cars;
    }

    std::optional<mutator::GametypeConfig> active_host_preset_config() const {
        mutator::GametypeConfig cfg;
        std::string err;
        if (has_host_mutator_draft && !host_mutator_draft.custom_json.empty() &&
            mutator::parse_gametype_json(host_mutator_draft.custom_json, cfg, err)) {
            return cfg;
        }
        if (gametype_preset != mutator::PRESET_STANDARD && mutator::build_preset(gametype_preset, cfg)) {
            return cfg;
        }
        return std::nullopt;
    }

    void send_mod_manifest(const sockaddr_in *single_peer = nullptr) {
        if (role != Role::Host) return;
        Writer w;
        mod_stream::put_manifest(w, host_mods.manifest());
        if (single_peer) {
            send_to(*single_peer, mod_stream::wire::K_MOD_MANIFEST, 0, w);
        } else {
            for (auto &kv : peers) {
                if (kv.second.alive) send_to(kv.second.addr, mod_stream::wire::K_MOD_MANIFEST, 0, w);
            }
        }
    }

    // Added cars somebody in the lobby drives; the AI field takes the host's series.
    std::vector<const mod_cars::Series *> cars_in_use() const {
        std::vector<const mod_cars::Series *> out;
        for (const auto &s : mod_cars::list()) {
            bool used = mod_cars::series_of(my_vehicle) == &s;
            for (const auto &kv : peers) used = used || (kv.second.alive && mod_cars::series_of(kv.second.vehicle) == &s);
            if (used) out.push_back(&s);
        }
        return out;
    }
    std::string needed_mods_key() const {
        const auto *track = maps.id.empty() ? mod_tracks::find(track_name) : nullptr;
        std::string key = track ? track->key : std::string();
        for (const auto *s : cars_in_use()) key += "|" + s->package_sha256;
        return key;
    }
    void rebuild_host_mod_manifest() {
        if (role != Role::Host) return;
        host_mods.set_source_name(name);
        std::optional<std::filesystem::path> map_file;
        if (!maps.id.empty()) {
            const auto candidate = map_directory() / host_path(maps.id);
            std::error_code ec;
            if (std::filesystem::is_regular_file(candidate, ec)) map_file = candidate;
        }
        std::string err;
        const auto *added = maps.id.empty() ? mod_tracks::find(track_name) : nullptr;
        hosted_mods_key = needed_mods_key();
        std::vector<mod_stream::HostModStreamer::Package> packages;
        if (added) {
            if (auto file = eod::mods::session_package(added->mod_id, err); !file.empty()) packages.push_back({std::move(file), added->name});
            else { last_error = "Other players cannot get this track: " + err; std::fprintf(stderr, "[netplay-mod] %s\n", last_error.c_str()); }
        }
        for (const auto *series : cars_in_use()) {
            if (auto file = eod::mods::session_package(series->mod_id, err); !file.empty()) packages.push_back({std::move(file), series->name + " cars"});
            else { last_error = "Other players cannot get the " + series->name + " cars: " + err; std::fprintf(stderr, "[netplay-mod] %s\n", last_error.c_str()); }
        }
        host_mods.set_packages(std::move(packages));
        if (!host_mods.set_active_session(mods_root(), map_file, collect_active_custom_cars(),
                                          active_host_preset_config(), EOD_RELEASE_VERSION, err)) {
            if (!err.empty()) last_error = err;
            return;
        }
        std::fprintf(stderr, "[netplay-mod] host manifest items=%zu bytes=%llu hash=%s\n",
                     host_mods.manifest().items.size(),
                     (unsigned long long)mod_stream::manifest_total_bytes(host_mods.manifest()),
                     host_mods.manifest().manifest_hash.c_str());
        last_mod_manifest_send = 0;
        send_mod_manifest();
    }

    void send_guest_mod_status(const std::string &verified_hash, const std::string &active_hash,
                               uint8_t pct, uint32_t rx, uint32_t total,
                               bool failed, const std::string &error) {
        if (role != Role::Guest || !welcomed) return;
        Writer w;
        mod_stream::put_mod_status(w, verified_hash, active_hash, pct, rx, total, failed, error);
        send_to(host_addr, mod_stream::wire::K_MOD_STATUS, my_id, w);
    }

    void apply_guest_completed_mods() {
        if (guest_mods.active_preset().has_value()) {
            has_host_mutator_draft = true;
            populate_draft_from_config(host_mutator_draft, *guest_mods.active_preset(), lobby_gametype_preset);
        }
        // INV-VFS-COEXIST: Mount guest's streamed car overlay on its dedicated
        // ServerSessionCars layer so streamed custom maps and cars coexist cleanly.
        if (!guest_mods.session_overlay_dir().empty()) {
            const auto car_dir = guest_mods.session_overlay_dir() / "DATA" / "CAR";
            std::error_code ec;
            if (std::filesystem::is_directory(car_dir, ec)) {
                eod::vfs::global_vfs().mount(eod::vfs::Layer::ServerSessionCars,
                                             host_path_utf8(guest_mods.session_overlay_dir()),
                                             "mod_stream_cars");
                std::fprintf(stderr, "[netplay-mod] guest mounted streamed cars overlay=%s items=%zu\n",
                             host_path_utf8(guest_mods.session_overlay_dir()).c_str(),
                             guest_mods.persisted_assets().size());
            }
        }
        catalog_cache::global().refresh(host_path_utf8(mods_root()));
    }

    // ---------------------------------------------------------------- lobby helpers
    std::string mode_name() const { return event_pick; }
    std::string mode_display_name() const {
        const uint8_t preset = (role == Role::Host) ? gametype_preset : lobby_gametype_preset;
        if (preset != mutator::PRESET_STANDARD) return mutator::preset_label(preset);
        return (role == Role::Host) ? event_pick : lobby_event;
    }
    // The lobby itself shows a saved mode by the name its host gave it; the public list does not.
    std::string mode_in_lobby() const {
        const bool own = (role == Role::Host ? gametype_preset : lobby_gametype_preset) == mutator::PRESET_CUSTOM_JSON;
        return own && !host_mutator_draft.name.empty() ? host_mutator_draft.name : mode_display_name();
    }
    std::string battle_event_for_track(const session_catalog::Track *t) const {
        if (!t) return {};
        if (!maps.id.empty()) return t->human_battle_contest;
        std::string fallback;
        for (size_t i = 0; i < t->events.size() && i < t->event_types.size(); ++i) {
            if (t->event_types[i] != 0x18000224u) continue;
            if (t->events[i] != session_catalog::kHumanBattle) return t->events[i];
            if (fallback.empty()) fallback = t->events[i];
        }
        return !fallback.empty() ? fallback : t->human_battle_contest;
    }
    bool human_battle() const {
        return gametype_preset == mutator::PRESET_STANDARD && event_pick == session_catalog::kHumanBattle;
    }
    static uint32_t event_type_of(const session_catalog::Track *track, const std::string &event) {
        if (!track) return 0;
        const auto at = std::find(track->events.begin(), track->events.end(), event);
        const size_t i = static_cast<size_t>(at - track->events.begin());
        return i < track->event_types.size() ? track->event_types[i] : 0;
    }
    // The host's pick. A dare keeps its own rules, so it counts as a plain race here.
    match_rules::ModeRuleGroup online_mode_group() const {
        if (dares::find(event_pick)) return match_rules::ModeRuleGroup::Race;
        const auto event = special_events::plain_name(event_pick);
        return match_rules::classify_mode(event, event_type_of(find_track(track_name), event), gametype_preset);
    }
    unsigned capacity() const { return human_battle() ? 2 : host_capacity; }
    const char *human_battle_wait() const {
        if (!human_battle() || alive_count() == 1) return nullptr;
        return alive_count() == 0 ? "Waiting for a second driver" :
               "Choose a larger event or reduce the lobby to two drivers";
    }
    // ---- catalog-backed picks (guest context fills the catalog; see Session::menu_buttons)
    const session_catalog::Track *find_track(const std::string &name) const {
        for (const auto &track : session_catalog::tracks())
            if (track.name == name) return &track;
        if (!maps.base_arena.empty()) {
            const auto *canvas = session_catalog::track_for_arena(maps.base_arena);
            if (canvas && canvas->name == name) return canvas;
        }
        return nullptr;
    }
    // The host's page lists this player without a car: the host lacks its mod, and nobody could start the race.
    // Take the host's car, or one from the disc when the host's own mod is not here yet.
    void swap_missing_car() {
        if (!session_catalog::ready() || !my_vehicle) return;
        const auto entry = [&](unsigned id) { return std::find_if(lobby_players.begin(), lobby_players.end(), [id](const auto &p) { return p.id == id; }); };
        const auto me = entry(my_id), host = entry(0);
        // The name must match: a page sent before the last change says nothing about the car picked now.
        if (me == lobby_players.end() || me->vehicle || me->vname != my_vname) return;
        const std::string had = my_vname;
        const uint32_t want = host != lobby_players.end() && host->vehicle != my_vehicle ? host->vehicle : 0;
        const session_catalog::Vehicle *pick = nullptr;
        for (const auto &v : session_catalog::vehicles()) {
            if (!session_catalog::is_online_driver_choice(v)) continue;
            if (v.number == want) { pick = &v; break; }
            if (!pick && added_car::label(v.number).empty()) pick = &v;
        }
        if (!pick) return;
        const auto paints = session_catalog::paints(pick->name);
        my_model = pick->name;
        my_paint = static_cast<int>(std::find(paints.begin(), paints.end(), pick->number) - paints.begin());
        ensure_defaults();
        last_error = "The host does not have " + had + ". You drive " + my_vname + " here.";
        std::fprintf(stderr, "[netplay] %s\n", last_error.c_str());
    }
    void ensure_defaults() {
        if (!session_catalog::ready()) return;
        if (!find_track(track_name)) {
            const char *want = std::getenv("EOD_NETPLAY_TRACK");
            const session_catalog::Track *t = want ? find_track(want) : nullptr;
            if (!t) t = find_track("Anoka");
            if (!t) t = &session_catalog::tracks()[0];
            track_name = t->name; event_pick.clear();
        }
        const session_catalog::Track *t = find_track(track_name);
        if (t && role == Role::Host && !maps.id.empty()) {
            event_pick = t->human_battle_contest;
        } else if (t && role == Role::Host && gametype_preset != mutator::PRESET_STANDARD) {
            const std::string bev = battle_event_for_track(t);
            if (!bev.empty()) {
                event_pick = bev;
            } else {
                gametype_preset = mutator::PRESET_STANDARD;
                event_pick = t->events.empty() ? std::string() : t->events[0];
            }
        } else if (const dares::Dare *dare = dares::find(event_pick); dare && t && t->name == dare->track) {
            // the lobby plays a dare
        } else if (t && std::find(t->events.begin(), t->events.end(), event_pick) == t->events.end()) {
            const int idx = std::getenv("EOD_NETPLAY_MODE") ? std::atoi(std::getenv("EOD_NETPLAY_MODE")) % 3 : 0;
            const char *fixture = netplay_impact_fixture::test_session() ? std::getenv("EOD_NETPLAY_TEST_EVENT") : nullptr;
            const auto wanted = fixture ? fixture : kDefaultEvents[idx];
            event_pick = std::find(t->events.begin(), t->events.end(), wanted) != t->events.end() ? wanted : t->events[0];
        }
        auto models = session_catalog::models();
        if (!models.empty() && std::find(models.begin(), models.end(), my_model) == models.end()) {
            const char *want = std::getenv("EOD_NETPLAY_CAR");
            my_model = want && std::find(models.begin(), models.end(), want) != models.end() ? want : models[0];
            my_paint = 0;
        }
        apply_car();
    }
    // The painted Career cars, read again only when a design was applied.
    std::vector<game_frontend::CarEntry> career_cars_;
    std::filesystem::file_time_type career_cars_stamp_{};
    uint64_t career_cars_next_ = 0;
    size_t career_cars_catalog_ = 0;
    const std::vector<game_frontend::CarEntry> &painted_career_cars() {
        const auto now = now_us();
        if (now < career_cars_next_ || !session_catalog::ready()) return career_cars_;
        career_cars_next_ = now + 1000000;
        const auto root = paint_studio::Studio::instance().user_data_root();
        std::error_code ec;
        const auto stamp = std::filesystem::last_write_time(host_path(root) / "liveries" / "garage_bindings.json", ec);
        if (ec) { career_cars_.clear(); career_cars_catalog_ = 0; return career_cars_; }
        if (stamp == career_cars_stamp_ && career_cars_catalog_ == session_catalog::vehicles().size()) return career_cars_;
        career_cars_stamp_ = stamp;
        career_cars_catalog_ = session_catalog::vehicles().size();
        career_cars_.clear();
        for (const auto &car : paint_studio::Studio::career_cars(root))
            for (const auto &v : session_catalog::vehicles()) {
                if (v.number != car.vehicle || !session_catalog::is_online_driver_choice(v)) continue;
                const auto paints = session_catalog::paints(v.name);
                game_frontend::CarEntry e;
                e.model = v.name;
                e.category = "CAREER";
                e.car_class = v.car_class;
                e.vehicle_num = v.number;
                e.paint = static_cast<int>(std::find(paints.begin(), paints.end(), v.number) - paints.begin());
                career_cars_.push_back(std::move(e));
                break;
            }
        return career_cars_;
    }
    void apply_car() {
        auto paints = session_catalog::paints(my_model);
        if (paints.empty()) {
            my_vehicle = 0;
            my_vname.clear();
            return;
        }
        my_paint = ((my_paint % (int)paints.size()) + (int)paints.size()) % (int)paints.size();
        my_vehicle = paints[(size_t)my_paint];
        my_vname = vehicle_label(my_model, my_paint, paints.size(), my_vehicle);
    }
    static constexpr struct RuleOption { const char *id, *label; uint8_t bit; } rule_options[] = {
        {"rule_turbo","TURBO BOOST",netplay_hooks::Turbo}, {"rule_chicken","CHICKEN FIGHT",netplay_hooks::Chickens},
        {"rule_damage","INVINCIBILITY",netplay_hooks::Invincible}, {"rule_durability","CAR DURABILITY",netplay_hooks::Durability},
        {"rule_recovery","MANUAL RECOVERY",netplay_hooks::ManualRecovery}
    };
    static constexpr struct TuneOption { const char *id, *label, *unit; netplay_hooks::Tune tune; } tune_options[] = {
        {"tune_turbo","TURBO STRENGTH","X",netplay_hooks::TurboStrength}, {"tune_reload","CHICKEN RELOAD"," S",netplay_hooks::ChickenReload},
        {"tune_force","CHICKEN BLAST FORCE","X",netplay_hooks::ChickenForce}, {"tune_size","CHICKEN BLAST SIZE","X",netplay_hooks::ChickenSize}
    };
    // A dare gives every player its car; anyone may still pick another.
    std::string dare_car_for;
    void take_dare_car() {
        const std::string &event = role == Role::Host ? event_pick : lobby_event;
        if (event == dare_car_for || !session_catalog::ready()) return;
        dare_car_for = event;
        const dares::Dare *dare = dares::find(event);
        if (!dare) return;
        const auto paints = session_catalog::paints(dare->car);
        my_model = dare->car;
        my_paint = std::max(0, int(std::find(paints.begin(), paints.end(), uint32_t(dare->vehicle)) - paints.begin()));
        apply_car();
        guest_ready = false;
        last_hb = 0;
    }
    // "event:Gilroy|Dare 10: Flagpole Race": the host picks a track and its event together, with their own settings.
    void pick_event(const std::string &text) {
        const size_t bar = text.find('|');
        if (role != Role::Host || bar == std::string::npos || !session_catalog::ready()) return;
        maps.clear();
        track_name = text.substr(0, bar);
        event_pick = text.substr(bar + 1);
        gametype_preset = mutator::PRESET_STANDARD;
        has_host_mutator_draft = false;
        host_mutator_draft = {};
        send_lobby_mutator_draft();
        match = {.difficulty = match.difficulty};
        ai_count = LobbyInvariants::kAiGameDefault;
        dare_car_for.clear();
        ensure_defaults();
        take_dare_car();
    }
    void play_mode(uint8_t preset, const std::string &contest) {
        gametype_preset = preset;
        event_pick = contest;
        mutator::GametypeConfig cfg;
        if (preset == mutator::PRESET_CUSTOM_JSON && has_host_mutator_draft && host_mutator_draft.preset_id == preset && !host_mutator_draft.custom_json.empty()) {
            send_lobby_mutator_draft();   // the host's own mode came just before, as a draft
            return;
        }
        has_host_mutator_draft = preset != mutator::PRESET_STANDARD && mutator::build_preset(preset, cfg);
        host_mutator_draft = {};
        if (has_host_mutator_draft) populate_draft_from_config(host_mutator_draft, cfg, preset);
        send_lobby_mutator_draft();
    }
    // "set:laps:5" from the lobby screen: one exact value instead of a step. Text: "id:value".
    void set_option(const std::string &text) {
        const size_t colon = text.find(':');
        if (colon == std::string::npos) return;
        const std::string what = text.substr(0, colon), value = text.substr(colon + 1);
        const int n = static_cast<int>(std::strtol(value.c_str(), nullptr, 10));
        if (what == "paint") { my_paint = std::max(0, n); ensure_defaults(); return; }
        if (role != Role::Host) return;
        if (what == "lobby_name") { lobby_name = value.substr(0, 24); std::erase_if(lobby_name, [](unsigned char ch) { return ch < 32 || ch > 126; }); last_described = 0; return; }
        if (what == "password") { password = value.substr(0, 24); kept_password.clear(); last_described = 0; return; }
        if (what == "who") { public_lobby = value == "public"; friends_only = value == "friends"; last_described = 0; return; }
        if (what == "ai_bots") { if (!human_battle()) ai_count = std::clamp(n, 0, int(LobbyInvariants::kAiGameDefault)); return; }
        if (what == "players") { if (!human_battle()) host_capacity = clamp_lobby_capacity(n, alive_count(), kMaxPlayers); return; }
        for (const auto &[id, field] : {std::pair{"laps", &match_rules::Rules::laps}, {"kills", &match_rules::Rules::kills}, {"flags", &match_rules::Rules::flags},
                                        {"time_limit", &match_rules::Rules::time_limit_s}, {"targets", &match_rules::Rules::targets}, {"difficulty", &match_rules::Rules::difficulty},
                                        {"role", &match_rules::Rules::role}, {"hunted_car", &match_rules::Rules::hunted_car}, {"other_car", &match_rules::Rules::other_car}, {"hunt", &match_rules::Rules::hunt}, {"pairs", &match_rules::Rules::pairs}})
            if (what == id) { match.*field = n; match = match_rules::clamp(match); return; }
        if (!session_catalog::ready()) return;
        if (what == "track") {
            if (!maps.id.empty() || !find_track(value)) return;
            track_name = value;   // ensure_defaults keeps the mode when this track has it
        } else if (const size_t bar = value.find('|'); what == "mode" && bar != std::string::npos) {
            const session_catalog::Track *t = find_track(track_name);
            if (!t || !mutator::preset_offered(n)) return;
            const std::string contest = value.substr(bar + 1), battle = battle_event_for_track(t);
            if (n == mutator::PRESET_STANDARD && contest != battle && std::find(t->events.begin(), t->events.end(), contest) == t->events.end()) return;
            if (n != mutator::PRESET_STANDARD && battle.empty()) return;
            play_mode(static_cast<uint8_t>(n), n == mutator::PRESET_STANDARD ? contest : battle);
        }
        ensure_defaults();
    }
    void cycle(const std::string &what, int dir) {
        if (what.rfind("set:", 0) == 0) { set_option(what.substr(4)); return; }
        if (what == "difficulty") { if (role == Role::Host) match.difficulty = (std::max(match.difficulty, 1) + (dir >= 0 ? 0 : 3)) % 5 + 1; return; }
        if (!maps.id.empty() && what == "track") return;
        if (what == "players" && role == Role::Host && !human_battle()) {
            host_capacity = clamp_lobby_capacity((int)host_capacity + (dir >= 0 ? 1 : -1), alive_count(), kMaxPlayers);
            return;
        }
        if (what == "public_lobby" && role == Role::Host) { public_lobby = !public_lobby; last_described = 0; return; }
        if (what == "driver_names" && role == Role::Host) {
            rules ^= names::toggle_bit(mode_name());
            return;
        }
        if (what == "kills" && role == Role::Host) { match.kills = match_rules::step_kills(match.kills, dir); return; }
        if (what == "time_limit" && role == Role::Host) { match.time_limit_s = match_rules::step_time(match.time_limit_s, dir); return; }
        if (what == "laps" && role == Role::Host) { match.laps = match_rules::step_laps(match.laps, dir); return; }
        if (what == "drivers" && role == Role::Host) { match.drivers = (match.drivers + 1 + (dir >= 0 ? 1 : 2)) % 3 - 1; return; }
        if (what == "flags" && role == Role::Host) { match.flags = match_rules::step_flags(match.flags, dir); return; }
        if (what == "targets" && role == Role::Host) { match.targets = match_rules::step_targets(match.targets, dir); return; }
        if (what == "ai_bots" && role == Role::Host && !human_battle()) {
            ai_count = (ai_count + (dir >= 0 ? 1 : LobbyInvariants::kAiGameDefault)) % (LobbyInvariants::kAiGameDefault + 1);
            return;
        }
        for (const auto &opt : rule_options) if (what == opt.id) {
            if (role == Role::Host) rules ^= opt.bit;
            return;
        }
        for (const auto &opt : tune_options) if (what == opt.id) {
            const auto range = netplay_hooks::tune_ranges[opt.tune];
            if (role == Role::Host) tuning[opt.tune] = (uint8_t)std::clamp<int>(tuning[opt.tune] + (dir >= 0 ? 1 : -1), range.lo, range.hi);
            return;
        }
        if (!session_catalog::ready()) return;
        auto step = [&](size_t n, size_t cur) { return (cur + (dir >= 0 ? 1 : n - 1)) % n; };
        if (what == "track" && role == Role::Host) {
            auto &ts = session_catalog::tracks(); size_t cur = 0;
            for (size_t i = 0; i < ts.size(); ++i) if (ts[i].name == track_name) cur = i;
            track_name = ts[step(ts.size(), cur)].name;
        } else if (what == "mode" && role == Role::Host) {
            const session_catalog::Track *t = find_track(track_name);
            if (t) {
                struct ModeEntry { uint8_t preset; std::string contest; };
                std::vector<ModeEntry> entries;
                const std::string bev = battle_event_for_track(t);
                if (!maps.id.empty()) {
                    if (!bev.empty()) entries.push_back({mutator::PRESET_STANDARD, bev});
                } else {
                    for (const auto &ev : t->events) entries.push_back({mutator::PRESET_STANDARD, ev});
                }
                if (!bev.empty()) {
                    for (uint8_t p = 1; p < mutator::preset_count(); ++p) {
                        if (mutator::preset_offered(p) && (p != mutator::PRESET_CUSTOM_JSON || gametype_preset == p)) entries.push_back({p, bev});
                    }
                }
                if (!entries.empty()) {
                    size_t cur = 0;
                    for (size_t i = 0; i < entries.size(); ++i) {
                        if (entries[i].preset == gametype_preset &&
                            (gametype_preset != mutator::PRESET_STANDARD || entries[i].contest == event_pick)) {
                            cur = i;
                            break;
                        }
                    }
                    const auto &next = entries[step(entries.size(), cur)];
                    play_mode(next.preset, next.contest);
                }
            }
        } else if (what.compare(0, 10, "car_model:") == 0) {
            const std::string want = what.substr(10);
            auto models = session_catalog::models();
            if (std::find(models.begin(), models.end(), want) != models.end()) {
                my_model = want;
                my_paint = 0;
            } else if (role != Role::None) last_error = want.rfind("Trailer", 0) == 0 ? "Trailers cannot be driven online. Pick another car." : want + " cannot be driven online. Pick another car.";
        } else if (what.compare(0, 12, "car_vehicle:") == 0) {
            const auto number = static_cast<uint32_t>(std::strtoul(what.c_str() + 12, nullptr, 10));
            for (const auto &v : session_catalog::vehicles()) {
                if (v.number != number || !session_catalog::is_online_driver_choice(v)) continue;
                const auto paints = session_catalog::paints(v.name);
                my_model = v.name;
                my_paint = static_cast<int>(std::find(paints.begin(), paints.end(), number) - paints.begin());
                break;
            }
        } else if (what == "car") {
            auto models = session_catalog::models(); size_t cur = 0;
            for (size_t i = 0; i < models.size(); ++i) if (models[i] == my_model) cur = i;
            if (!models.empty()) { my_model = models[step(models.size(), cur)]; my_paint = 0; }
        } else if (what == "paint") my_paint += dir >= 0 ? 1 : -1;
        ensure_defaults();
    }
    // Only the host streams mods, so a player's own added car works here when the host has it too.
    static bool missing_car(const Peer &p) {
        return p.lobby_heartbeat_received && p.vehicle && session_catalog::ready() && !session_catalog::online_vehicle_is_drivable(p.vehicle);
    }
    uint8_t download_pct() const {
        if (maps.verified != maps.offer.hash && maps.offer.size > 0)
            return static_cast<uint8_t>(std::min<uint64_t>(99, 100ull * maps.download.received_bytes() / maps.offer.size));
        const auto mods = guest_mods.progress();
        return mods.active ? static_cast<uint8_t>(std::clamp(mods.percent(), 0, 99)) : 100;
    }
    std::vector<LobbyPlayer> make_lobby() const {
        std::vector<LobbyPlayer> v;
        v.push_back({0, name, true, my_vname, 0, false, my_vehicle, 100});
        for (const auto &kv : peers) if (kv.second.alive) v.push_back({kv.first, kv.second.name, kv.second.ready && !missing_car(kv.second), kv.second.vname, (uint16_t)kv.second.ping_ms, event_id && kv.second.waiting_event == event_id && (go || pending_start || my_phase != P_LOBBY), missing_car(kv.second) ? 0u : kv.second.vehicle, kv.second.download_pct});
        return v;
    }
    void put_lobby_page(Writer &w, const std::vector<LobbyPlayer> &v, uint8_t page, uint32_t ts, bool round_active, bool waiting) {
        w.u32(ts); w.u32(event_id); w.u8(my_phase | (round_active ? 0x40 : 0) | (waiting ? 0x80 : 0)); w.str(mode_name(), 40); w.u8((uint32_t)ai_count);
        put_lobby_players_page(w, v, page);
        w.str(track_name, 40); w.u8(rules); w.u8(capacity());
        for (uint8_t q : tuning) w.u8(q);
        w.str(maps.offer.hash, 64); w.u32(maps.offer.size); w.str(maps.offer.title, 160);
        w.u8(gametype_preset);
        put_rules(w, match);
    }
    template <typename Predicate> bool all_peers(Predicate pred) const { for (auto &kv : peers) if (kv.second.alive && !pred(kv.second)) return false; return true; }
    void hits_felt();
    void tell_hits(const netplay_car::State &own);
    void judge_hits();
    int seat_of(uint8_t id) const { for (size_t i = 0; i < roster.size(); ++i) if (roster[i].owner == id) return int(i); return -1; }
    void release_driver(Peer &peer) {
        peer.has_latest = false;
        peer.impact_through = peer.impact_revision = 0;
        // Keep a departed duel opponent under network control until event teardown.
        if (event_name == session_catalog::kHumanBattle && go && slot_in(event_guest_mask, peer.id)) {
            if (!result_until && !abort_requested) {
                abort_requested = true;
                strip = "Opponent left the 1v1 Battle. Returning to lobby.";
                session_abort_event();
            }
            return;
        }
        auto car = puppet_cars.find(peer.id);
        if (car != puppet_cars.end()) {
            netplay_car::set_puppet(car->second, false);
            puppet_cars.erase(car);
        }
        for (size_t slot = 0; slot < roster.size(); ++slot) {
            if (roster[slot].owner == peer.id) {
                remote.erase((int)slot);
                shown.erase((int)slot);
            }
        }
    }
    // This tick's field, encoded once and shared by every guest's snapshot.
    void encode_field(uint64_t t) {
        for (uint32_t i = 0; i < roster.size() && i < field.size(); ++i) {
            FieldCar &out = field[i];
            out.valid = false;
            netplay_car::State s; uint32_t age = 0;
            const uint8_t owner = roster[i].owner;
            const auto it = peers.find(owner);
            const bool driven = owner != 0xFF && owner != 0 && it != peers.end() && it->second.alive && it->second.waiting_event != event_id;
            const auto car = remote.find(static_cast<int>(i));
            if (driven && !it->second.impact_through && !(car != remote.end() && car->second.stalled())) {
                const Peer &p = it->second;
                const auto latest = p.driven.find(static_cast<uint8_t>(i));
                // Nothing for half a second: say nothing, so observers run their own stall handling.
                if (latest == p.driven.end() || t - p.latest_at > 500000) continue;
                s = latest->second.state; age = tick - std::min(tick, latest->second.host_tick);
            } else {
                if (!netplay_car::read(netplay_car::car_of_slot(i), s)) continue;
                // In a crash, or when nothing comes from him, the host has this car where its driver is now; his own reports are one trip old, and the others count on
                // that. Sent as it stands, the car leapt that far ahead for them (1.4 m at 100 km/h and a ping of 96) and back after.
                if (driven) s = netplay_car::extrapolate(s, -.0005f * float(std::min(it->second.route.ms(), 500u)));
            }
            if (driven) {
                const bool body = it->second.impact_through || (car != remote.end() && car->second.stalled());
                const uint32_t at = tick - age;
                const auto [last, fresh] = told.try_emplace(i);
                Told &was = last->second;
                if (!fresh && was.body != body && at + 5 >= was.tick && at < was.tick + 30 && was.state.warp_gen == s.warp_gen)
                    was.glide.begin(netplay_car::extrapolate(was.state, float(int32_t(at - was.tick)) / 60.f), s);
                if (was.glide.active()) { auto run_out = s; was.glide.step(run_out); s = was.glide.short_of(s); }
                was.state = s; was.tick = at; was.body = body;
            }
            for (int k = 0; k < 3; ++k) out.position[k] = s.pose[9 + k];
            out.record = snapshot::encode(static_cast<uint8_t>(i), age, s);
            out.valid = true;
        }
    }
    // Building a large grid or a mod track can hold a slow PC's network loop for many seconds.
    bool loading_event(bool in_event) const { return (pending_start || in_event) && !go; }
    // The field starts without players who never got ready; they return to the lobby for the next event.
    template <typename Ready> void leave_behind(Ready ready) {
        for (auto &[id, p] : peers) {
            if (!p.alive || p.waiting_event == event_id || ready(p)) continue;
            p.waiting_event = event_id;
            p.next_flow = 0;
            release_driver(p);
            std::fprintf(stderr, "[netplay] %s was not ready in time; event %u starts without them\n", p.name.c_str(), event_id);
        }
    }
    // Who gets the race itself: its drivers and its watchers.
    bool sees(const Peer &p) const { return p.alive && (p.waiting_event != event_id || p.watching == event_id); }
    bool guests_racing() const {
        return std::any_of(peers.begin(), peers.end(), [&](const auto &kv) { return kv.second.alive && kv.second.waiting_event != event_id; });
    }
    int alive_count() const { int n = 0; for (auto &kv : peers) n += kv.second.alive; return n; }
};

Session::Session() : d_(new Impl) {
    // Session teardown may release a mounted archive during process shutdown.
    (void)eod::vfs::global_vfs();
}
Session::~Session() { if (d_->mic_open) platform_mic_close(); d_->goodbye.finish(); d_->close_game(); if (d_->disc_fd >= 0) EOD_CLOSESOCK(d_->disc_fd); netplay_online::Online::wait_cleanup(2500); }

// ====================================================================== UI side
game_frontend::Snapshot Session::snapshot() const {
    Impl &d = *d_;
    Session *self = const_cast<Session *>(this);
    self->d_->ensure_discovery();
    using S = game_frontend::Snapshot;
    S s;
    s.direct_connect = true; s.internet_invites = true; s.native_race_sync = true;
    s.voice = netplay::voice::Session::available();
    s.microphone_enabled = d.mic_enabled;
    s.microphone_capture = d.mic_open;
    s.muted = d.muted_all;
    s.deafened = d.deafened;
    s.error = d.last_error;
    if (d.profile_check) {
        std::lock_guard<std::mutex> lock(d.profile_check->mutex);
        s.checking_installed_content = !d.profile_check->done;
        s.can_match_content = d.profile_check->match.has_value();
        if (s.can_match_content) s.error = "The host's " +
            std::string(d.profile_check->match->empty() ? "disc content" : "gameplay content") +
            " is already installed. Select Restart and Rejoin to use it for this session.";
    }
    s.retryable_error = d.retryable_loss;
    s.content_problem = d.content_note;
    s.is_host = d.role == Impl::Role::Host;
    s.chat.assign(d.chat.begin(), d.chat.end());
    std::erase_if(s.chat, [&](const auto &line) { return line.slot < unsigned(kMaxPlayers) && d.muted.count(d.mute_key(static_cast<uint8_t>(line.slot))); });
    s.wants_password = d.wants_password;
    s.public_lobby = d.role == Impl::Role::Host ? d.public_lobby : d.succession.listed;
    if (d.role != Impl::Role::None && !d.succession.heirs.empty()) s.next_host = d.succession.heirs.front().id;
    if (d.relay.watching()) {
        s.lobby_list = static_cast<S::LobbyList>(d.relay.list_state());
        for (const auto &l : d.relay.lobbies())
            s.public_lobbies.push_back({l.code, l.host, l.track, l.mode, l.players, l.capacity, l.ai, l.mods, l.ping_ms,
                                        l.locked, l.racing, l.late_join, l.protocol == kProtocol, l.password, l.waiting_race, l.event, l.events, l.name});
    } else if (!GarageRelay::configured() || std::getenv("EOD_NETPLAY_NO_INTERNET")) s.lobby_list = S::LobbyList::Unavailable;
    if (d.move.active && (d.role == Impl::Role::None || (d.role == Impl::Role::Guest && !d.lobby_received))) {
        s.phase = S::Phase::Connecting; s.can_cancel = true;
        s.status = d.move.stop < d.move.stops.size() && !d.move.stops[d.move.stop].id ? "The host stopped answering. Reconnecting" : "The host left. Moving to the new host";
    } else if (d.role == Impl::Role::None && d.pending_join && !in_event_) {
        s.phase = S::Phase::CheckingCompatibility; s.status = "Checking your game files"; s.can_cancel = true;
    } else if (d.role == Impl::Role::None) {
        s.phase = in_event_ ? S::Phase::Results : d.last_error.empty() ? S::Phase::Offline : S::Phase::Error;
        s.status = in_event_ ? "Leaving the match" : "Not connected";
        if (d.online_on) s.route = d.route_text;
        uint64_t t = now_us();
        for (auto &kv : d.crew)
            if (t - kv.second.seen < 9000000) s.crew.push_back({kv.second.name, kv.first, kv.second.players});
    } else if (d.role == Impl::Role::Guest && !d.lobby_received) {
        s.phase = S::Phase::Connecting;
        s.status = d.welcomed ? "Waiting for lobby details" : d.join_note.empty() ? "Contacting the host" : d.join_note;
        s.can_cancel = true;
        s.route = d.route_text;
    } else {
        s.phase = d.abort_requested || d.result_until ? S::Phase::Results : in_event_ && d.bound ? S::Phase::Racing :
                  (in_event_ || d.pending_start) ? S::Phase::Loading : S::Phase::Lobby;
        s.status = s.phase == S::Phase::Results ? "Returning to lobby" :
                   s.phase == S::Phase::Racing ? "Racing" :
                   s.phase == S::Phase::Loading ? "Loading race" : d.status;
        s.custom_map_id = d.maps.id;
        s.custom_map_title = d.maps.offer.title;
        s.lobby_ai_count = s.is_host ? d.ai_count : d.lobby_ai_count;
        s.lobby_capacity = s.is_host ? static_cast<int>(d.capacity()) : static_cast<int>(d.lobby_capacity);
        s.map_verified = (d.maps.verified == d.maps.offer.hash) &&
                         (d.role != Impl::Role::Guest || d.guest_mods.ready() || d.guest_mods.skipped_by_host());
        const auto mod_prog = d.guest_mods.progress();
        const bool map_dl = (d.role == Impl::Role::Guest && d.maps.verified != d.maps.offer.hash && d.maps.offer.size > 0);
        const bool mod_dl = (d.role == Impl::Role::Guest && mod_prog.active);
        s.map_downloading = map_dl || mod_dl;
        if (map_dl) {
            s.map_download_pct = static_cast<int>(std::min<uint64_t>(100, 100ULL * d.maps.download.received_bytes() / d.maps.offer.size));
        } else if (mod_dl) {
            s.map_download_pct = mod_prog.percent();
        } else {
            s.map_download_pct = s.map_verified ? 100 : 0;
        }
        if (d.role == Impl::Role::Host) s.custom_maps = d.maps.catalog;
        else if (map_dl)
            s.status = "Receiving " + d.maps.offer.title + " (" + std::to_string(s.map_download_pct) + "%)";
        else if (mod_dl)
            s.status = mod_prog.status_text();
        else if (d.role == Impl::Role::Guest && d.guest_mods.failed() && !d.guest_mods.last_error().empty())
            s.status = d.guest_mods.last_error();
        s.can_cancel = true;
        s.invite = d.role == Impl::Role::Host ? d.host_address : "";
        s.address = s.invite;
        s.code = d.role == Impl::Role::Host ? d.code : "";
        s.track_pic = d.role == Impl::Role::Host ? d.track_name : d.lobby_track; s.car_pic = d.my_vehicle;
        s.route = d.route_text;
        const auto *track = d.find_track(s.track_pic);
        d.take_dare_car();
        const std::string picked = s.is_host ? d.event_pick : d.lobby_event;
        const dares::Dare *dare = dares::find(picked);
        const std::string active_event = special_events::plain_name(picked);
        const uint8_t active_preset = s.is_host ? d.gametype_preset : d.lobby_gametype_preset;
        const uint32_t event_type_code = Impl::event_type_of(track, active_event);
        const bool detention = (event_type_code == kDetention) || (dare && active_event == "Detention");
        const auto mode_group = match_rules::classify_mode(active_event, event_type_code, active_preset);
        const match_rules::Rules &chosen_rules = s.is_host ? d.match : d.lobby_match;
        const auto model_of = [](int number) -> std::string {
            for (const auto &v : session_catalog::vehicles()) if (static_cast<int>(v.number) == number) return v.name;
            return {};
        };
        // Who drives the hunted car of Detention instead of their own.
        const auto drives_bus = [&](uint8_t id) { return detention && (chosen_rules.role == field_plan::kHunted || (chosen_rules.role == field_plan::kUsual && id == 0)); };
        const std::string bus_name = model_of(chosen_rules.hunted_car).empty() ? "School bus" : model_of(chosen_rules.hunted_car);
        const uint64_t t_now = now_us();
        s.local_split_p2 = d.local_split_p2;
        s.room_locked = d.room_locked;
        s.late_join = d.late_join;
        s.lobby_name = d.role == Impl::Role::Host ? d.lobby_name : d.evening.state.title; s.password = d.password; s.password_kept = !d.kept_password.empty(); s.friends_only = d.friends_only;
        d.describe_evening(s.evening, in_event_);
        s.can_watch = d.can_ask_to_watch(in_event_) && !s.evening.live.empty();
        s.watch_asked = d.watch_wanted != 0;
        const uint8_t local_id = d.role == Impl::Role::Host ? 0 : d.my_id;
        const auto describe = [&](const LobbyPlayer &p) {
            auto &out = s.players.back();
            out.driver = p.name; out.car = drives_bus(p.id) ? bus_name : p.vname; out.vehicle_num = p.vehicle;
            out.ping_ms = p.ping; out.is_host = p.id == 0; out.is_me = p.id == local_id; out.download_pct = p.download_pct;
            out.paint = d.worn_paint(p.id, p.vehicle);
        };
        if (d.phase_ending(in_event_)) d.describe_ending(s.ending);
        if (d.role == Impl::Role::Host) {
            for (auto &p : d.make_lobby()) {
                const bool spk = p.id < kMaxPlayers && t_now < d.speaking_until[p.id];
                const bool mtd = p.id != local_id && (d.muted_all || d.deafened || (p.id && d.muted.count(d.peers.at(p.id).identity)));
                s.players.push_back({p.id, p.name + (p.id == local_id ? " (YOU)  " : "  ") + (drives_bus(p.id) ? bus_name : p.vname) + (p.id ? "  " + std::to_string(p.ping) + "ms" : ""), p.ready, mtd, false, spk});
                s.players.back().name += d.appearance_label(p.id);
                describe(p);
                s.players.back().waiting = p.waiting;
                if (p.id) {
                    const Peer &peer = d.peers.at(p.id);
                    s.players.back().identity = peer.identity;
                    s.players.back().map_ready = (peer.verified_map == d.maps.offer.hash) &&
                                                 d.host_mods.peer_ready_for_start(p.id);
                }
            }
            const bool joining = d.relay.has_joining_guest(t_now);
            auto start_ok = [&](bool need_ready) {
                return s.phase == S::Phase::Lobby && !joining && !d.human_battle_wait() && d.in_menu && session_catalog::ready() &&
                       session_catalog::online_vehicle_is_drivable(d.my_vehicle) &&
                       d.all_peers([&](const Peer &p) {
                           const auto *mst = d.host_mods.peer_state(p.id);
                           if (mst && mst->skipped) return true;
                           return p.at_menu && (p.ready || !need_ready) && p.verified_map == d.maps.offer.hash &&
                                  d.host_mods.peer_ready_for_start(p.id) &&
                                  session_catalog::online_vehicle_is_drivable(p.vehicle);
                       });
            };
            s.can_start = start_ok(true);
            s.can_force_start = !s.can_start && start_ok(false);
            s.can_rematch = s.phase == S::Phase::Lobby && d.event_id != 0;
            if (!s.can_start && s.phase == S::Phase::Lobby) {
                const std::string mod_summary = d.host_mods.lobby_progress_summary();
                if (joining || !d.all_peers([](const Peer &p) { return p.lobby_heartbeat_received; }))
                    s.status = "Waiting for players to finish joining";
                else if (!mod_summary.empty()) s.status = mod_summary;
                else if (const char *reason = d.human_battle_wait()) s.status = reason;
                else if (const auto who = std::find_if(d.peers.begin(), d.peers.end(), [](const auto &kv) { return kv.second.alive && Impl::missing_car(kv.second); }); who != d.peers.end())
                    s.status = who->second.name + " picked a car you do not have";
                else s.status = d.in_menu ? "Waiting for game data or players to be ready" : "Waiting for the game main menu";
            }
            if (d.host_mods.first_stalled_peer().has_value()) {
                s.options.push_back({"skip_stuck", "SKIP STUCK DOWNLOADER", "SKIP", s.phase == S::Phase::Lobby,
                                     "Skip stalled mod downloads so ready players can start immediately."});
            }
            auto ai_label = [](int v) -> std::string {
                if (v < 0 || v >= LobbyInvariants::kAiGameDefault) return "GAME DEFAULT";
                if (v == 0) return "OFF";
                return std::to_string(v);
            };
            s.options.push_back({"players","MAX PLAYERS",std::to_string(d.capacity()),s.phase == S::Phase::Lobby && !d.human_battle(),"Includes the host. Race capacity depends on the event."});
            const bool lobby = s.phase == S::Phase::Lobby;
            if (match_rules::mode_uses_kills(mode_group, active_preset, d.host_mutator_draft.rule_flags))
                s.options.push_back({"kills","KILLS TO WIN",match_rules::kills_label(d.match.kills),lobby,"Battle: net kills a driver needs to win (1-" + std::to_string(match_rules::kMaxKills) + ")."});
            if (match_rules::mode_uses_laps(mode_group))
                s.options.push_back({"laps","LAPS",match_rules::laps_label(d.match.laps),lobby,"Races, Gauntlet and Detention: number of laps."});
            if (match_rules::mode_uses_time_limit(mode_group))
                s.options.push_back({"time_limit","TIME LIMIT",match_rules::time_label(d.match.time_limit_s),lobby,"Soccer, Capture the Flag and Wrangling: match length."});
            if (match_rules::mode_uses_flags(mode_group))
                s.options.push_back({"flags","FLAGS TO WIN",match_rules::flags_label(d.match.flags),lobby,"Capture the Flag: captures a driver needs to win."});
            if (match_rules::mode_uses_targets(mode_group))
                s.options.push_back({"targets","TARGETS",match_rules::targets_label(d.match.targets),lobby,"Hearses, buses, quarries or balls. GAME DEFAULT adds more as the field grows. ALL VS 1, or 2-" + std::to_string(match_rules::kMaxTargets) + "."});
            s.options.push_back({"ai_bots","CARS",ai_label(d.ai_count),s.phase == S::Phase::Lobby && !d.human_battle(),"All cars together, players included. OFF: players only."});
            s.options.push_back({"public_lobby", "WHO CAN JOIN", d.public_lobby ? "ANYONE" : "CODE ONLY", lobby, "ANYONE puts this lobby in the public lobby list. CODE ONLY needs your Garage Code."});
            s.options.push_back({"track", "TRACK", d.track_name.empty() ? "Loading game data..." : d.track_name, d.maps.id.empty(), ""});
            s.options.push_back({"mode", "MODE", d.mode_in_lobby(), s.phase == S::Phase::Lobby,
                                 d.gametype_preset != mutator::PRESET_STANDARD ? mutator::preset_description(d.gametype_preset) : ""});
        } else {
            for (auto &p : d.lobby_players) {
                const bool spk = p.id < kMaxPlayers && t_now < d.speaking_until[p.id];
                const bool mtd = p.id != local_id && (d.muted_all || d.deafened || d.muted.count(p.id));
                s.players.push_back({p.id, p.name + (p.id == local_id ? " (YOU)  " : "  ") + (drives_bus(p.id) ? bus_name : p.vname) + "  " + std::to_string(p.ping) + "ms", p.ready, mtd, false, spk});
                s.players.back().name += d.appearance_label(p.id);
                s.players.back().waiting = p.waiting;
                describe(p);
            }
            s.ready = d.guest_ready;
            s.can_rejoin_lobby = in_event_ && d.bound && d.go && !d.abort_requested && !d.result_until;
            if (s.phase == S::Phase::Lobby && d.waiting_event && d.waiting_event == d.event_id)
                s.status = "In lobby for the next event";
            else if (s.phase == S::Phase::Lobby && s.ready) {
                const auto me = std::find_if(d.lobby_players.begin(), d.lobby_players.end(), [&](const auto &p) { return p.id == d.my_id; });
                s.status = me != d.lobby_players.end() && !me->ready && !added_car::label(d.my_vehicle).empty()
                    ? "The host does not have your car. Pick another one" : "Waiting for host";
            }
            auto ai_label = [](int v) -> std::string {
                if (v < 0 || v >= LobbyInvariants::kAiGameDefault) return "GAME DEFAULT";
                if (v == 0) return "OFF";
                return std::to_string(v);
            };
            s.options.push_back({"players","MAX PLAYERS",std::to_string(d.lobby_capacity),false,"Host only."});
            if (match_rules::mode_uses_kills(mode_group, active_preset, d.host_mutator_draft.rule_flags))
                s.options.push_back({"kills","KILLS TO WIN",match_rules::kills_label(d.lobby_match.kills),false,"Host only."});
            if (match_rules::mode_uses_laps(mode_group))
                s.options.push_back({"laps","LAPS",match_rules::laps_label(d.lobby_match.laps),false,"Host only."});
            if (match_rules::mode_uses_time_limit(mode_group))
                s.options.push_back({"time_limit","TIME LIMIT",match_rules::time_label(d.lobby_match.time_limit_s),false,"Host only."});
            if (match_rules::mode_uses_flags(mode_group))
                s.options.push_back({"flags","FLAGS TO WIN",match_rules::flags_label(d.lobby_match.flags),false,"Host only."});
            if (match_rules::mode_uses_targets(mode_group))
                s.options.push_back({"targets","TARGETS",match_rules::targets_label(d.lobby_match.targets),false,"Host only."});
            s.options.push_back({"ai_bots","CARS",ai_label(d.lobby_ai_count),false,"Host only."});
            s.options.push_back({"track", "TRACK", d.lobby_track, false, "Host only."});
            s.options.push_back({"mode", "MODE", d.mode_in_lobby(), false,
                                 d.lobby_gametype_preset != mutator::PRESET_STANDARD ? mutator::preset_description(d.lobby_gametype_preset) : "Host only."});
        }
        if (dare) {
            const int drivers = s.is_host ? d.match.drivers : d.lobby_match.drivers;
            s.dare = dare->id;
            s.options.push_back({"drivers", "DRIVERS", drivers < 0 ? "EASIER" : drivers ? "HARDER" : "ORIGINAL", s.is_host && s.phase == S::Phase::Lobby, "How good the computer drivers are. A win counts unless they are easier."});
        }
        if (!dare)
            s.options.push_back({"difficulty", "DRIVERS", match_rules::kDifficulty[std::clamp((s.is_host ? d.match : d.lobby_match).difficulty, 1, 5) - 1],
                                 s.is_host && s.phase == S::Phase::Lobby, "How good the computer drivers are."});
        if (!dare && active_event == "Chain Race") s.options.push_back({"pairs", "DRIVERS PER CHAIN", std::to_string((s.is_host ? d.match : d.lobby_match).pairs), s.is_host && s.phase == S::Phase::Lobby, ""});
        if (!dare) s.options.push_back({"hunt", "HUNT THE LEADER", std::to_string((s.is_host ? d.match : d.lobby_match).hunt), s.is_host && s.phase == S::Phase::Lobby, ""});
        const bool my_bus = drives_bus(s.is_host ? uint8_t(0) : d.my_id);
        if (!dare) {
            const bool may = s.is_host && s.phase == S::Phase::Lobby;
            if (match_rules::mode_has_sides(mode_group)) {
                s.options.push_back({"role", "PLAYERS ARE", std::to_string(chosen_rules.role), may, match_rules::hunted_name(mode_group)});
                s.options.push_back({"hunted_car", "HUNTED CAR", model_of(chosen_rules.hunted_car), may, ""});
            }
            s.options.push_back({"other_car", "OTHER CARS", model_of(chosen_rules.other_car), may, ""});
        }
        if (my_bus) {
            s.options.push_back({"assigned_car", "YOUR CAR", bus_name, false, "Assigned by Detention."});
            s.car_pic = 0;
        } else {
            s.options.push_back({"car", "YOUR CAR", d.my_model.empty() ? "Loading game data..." : d.my_model, true, ""});
            s.options.push_back({"paint", "PAINT", d.my_model.empty() ? "-" : (added_car::label(d.my_vehicle).empty() ? "PAINT " + std::to_string(d.my_paint + 1) : added_car::label(d.my_vehicle)) + " OF " + std::to_string(std::max<size_t>(1, session_catalog::paints(d.my_model).size())), true, ""});
        }
        const auto &tag_mode = s.is_host ? d.event_pick : d.lobby_event;
        s.options.push_back({"driver_names", "PLAYER GAMERTAGS", names::enabled(tag_mode, d.rules) ? "ON" : "OFF",
                             s.is_host && s.phase == S::Phase::Lobby, "Show the names of human drivers above their cars."});
        for (const auto &opt : Impl::rule_options)
            s.options.push_back({opt.id,opt.label,(d.rules & opt.bit) ? "ON" : "OFF",s.is_host,
                                 "Applies to all players. Locked during the race."});
        const bool show_turbo_tune = (d.rules & netplay_hooks::Turbo) != 0;
        const bool show_chicken_tune = (d.rules & netplay_hooks::Chickens) != 0 ||
                                       (active_preset != mutator::PRESET_STANDARD && mutator::preset_uses_weapons(active_preset));
        for (const auto &opt : Impl::tune_options) {
            if (opt.tune == netplay_hooks::TurboStrength && !show_turbo_tune) continue;
            if ((opt.tune == netplay_hooks::ChickenReload || opt.tune == netplay_hooks::ChickenForce ||
                 opt.tune == netplay_hooks::ChickenSize) && !show_chicken_tune) continue;
            char value[24]; std::snprintf(value, sizeof value, "%.2f%s", d.tuning[opt.tune] * 0.25, opt.unit);
            s.options.push_back({opt.id, opt.label, value, s.is_host, "Applies to all players. Locked during the race."});
        }
    }
    if (s.phase != S::Phase::Lobby) for (auto &o : s.options) o.editable = false;
    uint64_t t = now_us();
    for (auto &kv : d.lan) if (t - kv.second.seen < 4000000) s.lan.push_back({kv.second.name, kv.first, kv.second.players});
    s.strip = d.strip;

    // Unified Front-End persistent catalog & live state (Phases 2-5)
    s.catalog_ready = session_catalog::ready();
    s.ee_state = static_cast<int>(session_ee_state());
    s.career_save_message = g_career_save_message;
    s.career_save_ok = g_career_save_ok;
    for (const auto &tr : session_catalog::tracks()) {
        s.retail_tracks.push_back(tr.name);
        s.retail_track_notes.push_back(tr.note);
        s.retail_track_events.push_back(tr.events);
        s.retail_track_event_types.push_back(tr.event_types);
    }
    s.retail_cars = session_catalog::models();
    // Build full class-sorted Car Catalog (Compact -> Midsize -> Muscle -> Special -> Trailers -> Modded)
    {
        auto class_order = [](const session_catalog::Vehicle &v) -> int {
            if (v.is_modded) return 5;
            if (v.is_trailer) return 4;
            switch (v.car_class) {
            case 0: return 0; // Compact
            case 1: return 1; // Midsize
            case 2: return 2; // Muscle
            default: return 3; // Special
            }
        };
        auto class_label = [](int ord) -> const char * {
            switch (ord) {
            case 0: return "COMPACT";
            case 1: return "MIDSIZE";
            case 2: return "MUSCLE";
            case 3: return "SPECIAL";
            case 4: return "TRAILERS";
            default: return "MODDED";
            }
        };
        std::map<std::string, size_t> seen;
        for (const auto &v : session_catalog::vehicles()) {
            if (v.name.empty() || !v.number) continue;
            auto it = seen.find(v.name);
            if (it != seen.end()) {
                s.car_catalog[it->second].paint_count++;
                s.car_catalog[it->second].numbers.push_back(v.number);
                continue;
            }
            const int ord = class_order(v);
            game_frontend::CarEntry ce;
            ce.model = v.name;
            ce.category = class_label(ord);
            ce.car_class = v.car_class;
            ce.vehicle_num = v.number;
            ce.paint_count = 1;
            ce.is_trailer = v.is_trailer;
            ce.is_modded = v.is_modded;
            ce.series = v.series;
            ce.numbers = {v.number};
            seen[v.name] = s.car_catalog.size();
            s.car_catalog.push_back(std::move(ce));
        }
        std::stable_sort(s.car_catalog.begin(), s.car_catalog.end(), [](const game_frontend::CarEntry &a, const game_frontend::CarEntry &b) {
            auto rank = [](const game_frontend::CarEntry &c) {
                if (c.is_modded) return 5;
                if (c.is_trailer) return 4;
                return (int)std::min<uint32_t>(c.car_class, 3);
            };
            const int ra = rank(a), rb = rank(b);
            if (ra != rb) return ra < rb;
            return a.model < b.model;
        });
    }
    s.career_cars = d.painted_career_cars();
    if (d.role == Impl::Role::None) {
        s.custom_maps.clear();
        for (const auto &cm : catalog_cache::global().maps()) {
            s.custom_maps.push_back({cm.filename, cm.title, cm.base_arena, cm.author});
        }
    }
    // Modes catalog: Retail + Party & Arena + Custom JSON
    for (uint8_t pid = 1; pid < mutator::PRESET_COUNT; ++pid) {
        if (!mutator::preset_offered(pid) || pid == mutator::PRESET_CUSTOM_JSON) continue;
        game_frontend::GameModeEntry me;
        me.id = "preset:" + std::to_string(pid);
        me.name = mutator::preset_label(pid);
        me.category = "PARTY & ARENA";
        me.description = mutator::preset_description(pid);
        me.preset_id = pid;
        me.uses_weapons = mutator::preset_uses_weapons(pid);
        me.featured = (pid == mutator::PRESET_TIPS_TAG || pid == mutator::PRESET_DESTRUCTIONWARE || pid == mutator::PRESET_CROWN_RUN || pid == mutator::PRESET_BURN_THE_HAY);
        s.modes.push_back(std::move(me));
    }
    for (const auto &cg : catalog_cache::global().gametypes()) {
        game_frontend::GameModeEntry me;
        me.id = cg.config.id;
        me.name = cg.config.name;
        me.category = "MY CUSTOM MODES";
        me.description = "Custom gametype from " + cg.filename;
        me.default_track = cg.config.default_track;
        me.is_custom_json = true;
        me.uses_weapons = mutator::config_uses_weapons(cg.config);
        s.modes.push_back(std::move(me));
    }
    // Career summary from EE RAM (0x003D9384 = CareerSaveInfo)
    if (g_ram) {
        const uint32_t save_ptr = ee_r32(0x003D9384);
        if (save_ptr && !(save_ptr & 3) && save_ptr <= EE_RAM_SIZE - 0xE7C && ee_r32(save_ptr) == 0x43726572u) {
            s.career.loaded = true;
            s.career.money = static_cast<int>(ee_r32(save_ptr + 0x80 + 0x08));
            s.career.garage_count = static_cast<int>(ee_r32(save_ptr + 0x80 + 0x10));
            s.career.garage_cap = g_config.career_garage_expansion ? 16 : 4;
            s.career.rank = static_cast<int>(ee_r32(save_ptr + 0xCE8));
            int done_eves = 0;
            for (uint32_t i = 0; i < 40; ++i) {
                if (ee_r8(save_ptr + 0xCE8 + 0x118 + i) != 0xFF) ++done_eves;
            }
            s.career.events_done = done_eves;
        }
    }
    if (d.has_host_mutator_draft) {
        s.mutator_draft = d.host_mutator_draft;
    } else if (d.role != Impl::Role::None) {
        const uint8_t active_preset = (d.role == Impl::Role::Host) ? d.gametype_preset : d.lobby_gametype_preset;
        mutator::GametypeConfig pcfg;
        if (active_preset != mutator::PRESET_STANDARD && mutator::build_preset(active_preset, pcfg)) {
            Impl::populate_draft_from_config(s.mutator_draft, pcfg, active_preset);
        }
    }
    // Fixed roster, one row per grid slot (kMaxPlayers = battle_layout::kMaxCars)
    s.roster_slots.resize(kMaxPlayers);
    for (int i = 0; i < kMaxPlayers; ++i) s.roster_slots[i].slot = static_cast<uint8_t>(i);
    for (const auto &pl : s.players) {
        if (pl.slot < kMaxPlayers) {
            auto &sl = s.roster_slots[pl.slot];
            sl.occupied = true;
            sl.is_ai = false;
            sl.is_host = (pl.slot == 0);
            sl.ready = pl.ready;
            sl.speaking = pl.speaking;
            sl.muted = pl.muted;
            sl.waiting = pl.waiting;
            sl.map_ready = pl.map_ready;
            sl.name = pl.name;
            sl.identity = pl.identity;
        }
    }
    if (mutator_hooks::active) {
        for (uint32_t i = 0; i < mutator::kMaxSlots; ++i) {
            if (!mutator_hooks::slots[i].active) continue;
            game_frontend::ScoreboardRow row;
            row.slot = i;
            row.name = (i < s.roster_slots.size() && s.roster_slots[i].occupied) ? s.roster_slots[i].name : ("CAR " + std::to_string(i + 1));
            row.role = mutator::role_id_name(mutator_hooks::slots[i].role);
            row.score = mutator_hooks::slots[i].score;
            row.alive = !netplay::slot_in(mutator_hooks::hud.eliminated_mask, i);
            row.is_tagger = (mutator_hooks::hud.tips_in_slot == i);
            row.fuse_sec = row.is_tagger ? mutator_hooks::hud.tips_fuse_sec : 0.0f;
            s.scoreboard.push_back(std::move(row));
        }
    }
    if(s.phase==S::Phase::Lobby&&!d.design_inbox.items().empty())
        s.status += " · " + std::to_string(d.design_inbox.items().size()) + " design offer(s) in Paint Shop > Design Library";
    return s;
}

void Session::viewing_online() {
    Impl &d = *d_;
    const uint64_t t = now_us();
    if (t - d.ui_seen >= 3000000) d.refresh_content_check();   // tab just came on screen
    d.ui_seen = t;
}

void Session::submit(game_frontend::Command c) {
    Impl &d = *d_;
    using K = game_frontend::Command::Kind;
    if (c.kind == K::MatchContent) {
        if (in_event_ || d.role != Impl::Role::None || !d.guest_invite || !d.profile_check) return;
        std::optional<std::string> match;
        { std::lock_guard<std::mutex> lock(d.profile_check->mutex); match = d.profile_check->match; }
        if (!match) return;
        std::fprintf(stderr, "[netplay] restarting with a matching installed profile\n");
        online_profile::restart_with(*match, *d.guest_invite);
        d.profile_check.reset();
        d.last_error = "Could not restart the game. Reopen it with the host's content and rejoin.";
        return;
    }
    if (c.kind == K::Cancel || c.kind == K::Disconnect) d.move = {};
    d.last_error.clear();
    d.retryable_loss = false;
    const bool joining = c.kind == K::Host || c.kind == K::JoinCode || c.kind == K::JoinAddress || c.kind == K::JoinCrew;
    if (joining) {
        if (in_event_ || d.role != Impl::Role::None) return;
        if (eod::vfs::global_vfs().is_mounted(eod::vfs::Layer::EphemeralPie) && eod::vfs::active_map()) {
            if (d.in_menu) {
                eod::vfs::global_vfs().unmount(eod::vfs::Layer::EphemeralPie);
            } else {
                d.last_error = "Leave the local map playtest before entering an online lobby.";
                return;
            }
        }
        d.profile_check.reset();
        if (c.kind != K::Host) d.guest_invite = c;
        else d.guest_invite.reset();
        netplay::ContentFingerprint content;
        if (!d.content_ready(content)) {   // never hash the game files on the game (main) thread
            if (!d.content_job) d.start_content_check();
            d.pending_join = std::make_unique<game_frontend::Command>(c);
            return;
        }
        d.pending_join.reset();
        d.welcomed = d.lobby_received = false;
        d.lobby_players.clear(); d.reset_lobby_rx();
        d.lobby_track.clear();
        d.lobby_event.clear();
        d.lobby_gametype_preset = mutator::PRESET_STANDARD;
        d.lobby_ai_count = LobbyInvariants::kAiGameDefault;
        d.last_host_ts = 0;
        d.heartbeat_serial = 0;
        d.handshake_started = 0;
        d.host_clock = {};
        d.last_clock_probe = 0;
        d.name = clean_name(g_config.nickname);
        if (d.name.empty()) d.name = default_name();
        if (!content.error.empty()) { d.content_job.reset(); d.last_error = "Could not check game compatibility: " + content.error; return; }
        d.checked_content = std::move(content);
        std::fprintf(stderr,"[netplay] content %s\n",d.checked_content.value.c_str());
        d.rules = 0;
        {   // a new lobby starts from the host's own tuning
            using namespace netplay_hooks;
            d.tuning[TurboStrength] = tune_quarters(TurboStrength, g_config.turbo_scale);
            d.tuning[ChickenForce] = tune_quarters(ChickenForce, g_config.chicken_force_scale);
            d.tuning[ChickenSize] = tune_quarters(ChickenSize, g_config.chicken_radius_scale);
            d.tuning[ChickenReload] = tune_quarters(ChickenReload, g_config.chicken_reload);
        }
        d.succession = {}; d.swap_at = 0; d.public_lobby = false; d.chat_out.clear();
        if (!d.move.active) { d.chat.clear(); d.evening = {}; d.password.clear(); d.kept_password.clear(); d.friends_only = false; }
        d.moved_until = 0;
        d.evening_told = {}; d.evening_blob.clear(); d.evening_serial = 0; d.evening_pages = {}; d.evening_applied.reset(); d.my_vote = eve::kNoVote; d.vote_event = 0; d.live = {};
        d.evening.others = [&d](const eve::Event &planned, size_t count) { return d.other_events(planned, count); };
        d.chat_serial = d.chat.empty() ? 0 : d.chat.back().serial;
        d.event_id = d.waiting_event = 0;
        d.event_guest_mask.reset();
        d.event_ai_count = -1;
        d.pending_start = false;
        d.abort_requested = false;
        d.inject_count = 0;
        d.my_phase = P_LOBBY;
    }
    switch (c.kind) {
    case K::Host: {
        if (d.role != Impl::Role::None) return;
        const bool ephemeral_port = netplay_impact_fixture::enabled() || std::getenv("EOD_NETPLAY_TEST_EPHEMERAL_PORT");
        if (!d.open(ephemeral_port ? 0 : kGamePort, !ephemeral_port)) { d.last_error = "Could not open the network port. Another copy of the game may already be hosting; close it and try again."; return; }
        d.load_friends();
        d.host_address = local_ip() + ":" + std::to_string(d.port);
        d.role = Impl::Role::Host; d.peers.clear(); d.ensure_defaults();
        eod::mods::set_online_session_active(true);  // online: the host's rules and session mods, never local ones
        d.status = "Waiting for friends"; d.my_phase = P_LOBBY;
        d.maps.inventory(d.map_directory());
        d.rebuild_host_mod_manifest();
        d.my_vehicle = d.my_vehicle ? d.my_vehicle : 0;
        d.code = !d.forced_code.empty() ? std::exchange(d.forced_code, {}) : std::getenv("EOD_NETPLAY_CODE") ? std::getenv("EOD_NETPLAY_CODE") : Impl::new_code();
        d.route_text = "Looking for the best route...";
        if (!std::getenv("EOD_NETPLAY_NO_INTERNET")) {
            if (GarageRelay::configured()) { d.join_started = now_us(); d.relay.start(d.code, true); }
            else { d.online_start(true); d.host_jobs(); }
        }
        d.sync_voice();
        std::fprintf(stderr, "[netplay] hosting on %s:%u, Garage Code %s\n", local_ip().c_str(), d.port, d.code.c_str());
        break;
    }
    case K::JoinAddress: {
        uint32_t ip; uint16_t port;
        if (!parse_endpoint(c.text, ip, port, kGamePort)) { d.last_error = "That address does not look right. Use the form 192.168.1.20 or 192.168.1.20:27015."; return; }
        if (d.role != Impl::Role::None) return;
        if (!d.open(0, false)) { d.last_error = "Could not open the network port."; return; }
        d.role = Impl::Role::Guest; d.host_addr = d.addr_of(ip, port); d.welcomed = false; d.last_join = 0;
        eod::mods::set_online_session_active(true);
        d.joining_online = false; d.join_tag = 0; d.targets.clear(); d.join_note.clear(); d.remembered = false; d.join_started = now_us();
        d.status = "Connecting..."; d.guest_ready = false;
        std::fprintf(stderr, "[netplay] joining %s from local port %d\n", c.text.c_str(), [&] { sockaddr_in me{}; socklen_t ml = sizeof me; getsockname(d.fd, (sockaddr *)&me, &ml); return (int)ntohs(me.sin_port); }());
        break;
    }
    case K::JoinCode: case K::JoinCrew: {
        if (d.role != Impl::Role::None) return;
        std::string secret, shown;
        d.load_friends();
        if (c.kind == K::JoinCode) {
            using netplay_online::CodeCheck;
            CodeCheck ck = netplay_online::normalize_code(c.text, secret);
            if (ck == CodeCheck::TooShort) { d.last_error = "A Garage Code has 5 characters, like K7QD2. Check the code your friend sent you."; return; }
            if (ck == CodeCheck::TooLong) { d.last_error = "That is longer than a Garage Code (5 characters, like K7QD2). Check what you pasted."; return; }
            if (ck == CodeCheck::BadChar) { d.last_error = "A Garage Code never contains 0, O, 1, I or L. Check the code your friend sent you."; return; }
            shown = secret;
        } else {
            for (auto &f : d.friends) if (f.secret == c.text) { secret = f.secret; shown = f.name; }
            if (secret.empty()) { d.last_error = "That friend is not in your list any more."; return; }
        }
        // keep the watcher's socket (its router mapping is what the host just opened a path to)
        if (d.fd < 0 && !d.open(0, false)) { d.last_error = "Could not open the network port."; return; }
        d.role = Impl::Role::Guest; d.welcomed = false; d.last_join = 0; d.host_addr = sockaddr_in{};
        eod::mods::set_online_session_active(true);
        d.code = c.kind == K::JoinCode ? secret : std::string();
        d.join_secret = secret; d.join_tag = netplay_online::join_tag(secret);
        d.joining_online = true; d.targets.clear(); d.remembered = false; d.join_started = now_us(); d.guest_ready = false;
        d.status = "Connecting..."; d.join_note = "Looking for " + (c.kind == K::JoinCode ? "game " + shown : shown + "'s game") + "...";
        d.route_text = "Looking for the best route...";
        if (GarageRelay::configured()) {
            d.relay.start(secret, false);
            d.join_attempt = d.relay.join_attempt();
        } else {
            d.online_start(false);
            d.guest_jobs(secret);
            d.online.poke();
        }
        std::fprintf(stderr, "[netplay] joining by %s %s\n", c.kind == K::JoinCode ? "code" : "friend", shown.c_str());
        break;
    }
    case K::Nickname: {
        g_config.nickname = clean_name(c.text);
        const auto requested = g_config.nickname.empty() ? default_name() : g_config.nickname;
        d.name = d.role == Impl::Role::Host ? d.available_name(requested, 0) : requested;
        break;
    }
    case K::SelectCustomMap: {
        if (d.role != Impl::Role::Host || d.pending_start || in_event_ || d.maps.id == c.text) return;
        if (!d.maps.select(c.text, d.last_error)) return;
        if (!c.text.empty()) {
            auto *track = session_catalog::track_for_arena(d.maps.base_arena);
            if (!track || track->human_battle_contest.empty()) {
                d.maps.clear();
                for (auto &entry : d.peers) entry.second.ready = false;
                d.last_lobby_send = 0;
                d.last_error = "This map needs an installed arena with a Battle event.";
                return;
            }
            d.track_name = track->name;
            d.ensure_defaults();
        }
        for (auto &entry : d.peers) entry.second.ready = false;
        d.rebuild_host_mod_manifest();
        d.last_lobby_send = 0;
        break;
    }
    case K::Ready:
        if (d.role == Impl::Role::Guest && d.lobby_received && !in_event_ && !d.pending_start) {
            if (c.enabled && d.maps.verified != d.maps.offer.hash) {
                d.last_error = "Waiting for the verified host map.";
                break;
            }
            if (c.enabled && !d.guest_mods.ready() && !d.guest_mods.skipped_by_host()) {
                d.last_error = d.guest_mods.failed()
                    ? ("Mod download failed: " + d.guest_mods.last_error())
                    : "Waiting for host session mods to finish downloading.";
                break;
            }
            if (c.enabled && !session_catalog::online_vehicle_is_drivable(d.my_vehicle)) {
                d.last_error = "Choose a drivable car before marking Ready.";
                break;
            }
            d.guest_ready = c.enabled;
            d.last_hb = 0;
        }
        break;
    case K::Start: {
        if (d.role != Impl::Role::Host || d.pending_start || in_event_) return;
        if (d.relay.has_joining_guest(now_us())) { d.last_error = "Waiting for players to finish joining"; return; }
        if (!d.in_menu) { d.last_error = "Go back to the game's main menu first (leave the current event), then press START."; return; }
        // A race that starts by itself does not wait for a slow download: that player drives the next one.
        const auto left_out = [&](const Peer &p) { return c.text == "evening" && !d.able(p); };
        for (auto &kv : d.peers) {
            const auto *mst = d.host_mods.peer_state(kv.first);
            if (kv.second.alive && !(mst && mst->skipped) && !left_out(kv.second) && !kv.second.at_menu) {
                d.last_error = kv.second.name + " is not at the main menu yet."; return;
            }
        }
        if (!d.all_peers([&](const Peer &p) {
            const auto *mst = d.host_mods.peer_state(p.id);
            if ((mst && mst->skipped) || left_out(p)) return true;
            return p.verified_map == d.maps.offer.hash && d.host_mods.peer_ready_for_start(p.id);
        })) {
            d.last_error = "Waiting for players to finish downloading session mods (or Skip/Kick stalled players).";
            return;
        }
        const bool waiting_race = c.text == "waiting";
        for (const auto &kv : d.peers) {
            const auto *mst = d.host_mods.peer_state(kv.first);
            if (kv.second.alive && !(mst && mst->skipped) && !kv.second.ready && !c.enabled) {
                d.last_error = kv.second.name + " is not ready."; return;
            }
        }
        if (!session_catalog::ready() || d.track_name.empty()) { d.last_error = "The game data is still loading. Wait a moment at the main menu, then press START."; return; }
        d.ensure_defaults();
        if (!d.maps.id.empty()) {
            const auto *arena = session_catalog::track_for_arena(d.maps.base_arena);
            if (!arena || arena->name != d.track_name || arena->human_battle_contest.empty() ||
                d.mode_name() != arena->human_battle_contest) {
                d.last_error = "The host map requires its original Battle arena.";
                return;
            }
        }
        if (const char *reason = d.human_battle_wait()) { d.last_error = reason; return; }
        if (!session_catalog::online_vehicle_is_drivable(d.my_vehicle)) {
            d.last_error = "Choose a drivable car before starting.";
            return;
        }
        for (const auto &kv : d.peers) {
            const Peer &peer = kv.second;
            const auto *mst = d.host_mods.peer_state(kv.first);
            if (peer.alive && !(mst && mst->skipped) && !left_out(peer) && !session_catalog::online_vehicle_is_drivable(peer.vehicle)) {
                d.last_error = peer.name + " picked a car you do not have. Install its mod, or ask them to pick another car.";
                return;
            }
        }
        const uint32_t next_event_id = d.event_id + 1;
        d.event_guest_mask.reset();
        for (auto &item : d.peers) {
            if (!item.second.alive) continue;
            const auto *mst = d.host_mods.peer_state(item.first);
            if (left_out(item.second)) {
                item.second.waiting_event = next_event_id;
                d.system_chat(item.second.name + " is still loading and drives the next race");
                continue;
            }
            if (mst && mst->skipped &&
                (item.second.verified_map != d.maps.offer.hash ||
                 mst->verified_manifest_hash != d.host_mods.manifest().manifest_hash)) {
                item.second.waiting_event = next_event_id;
                continue;
            }
            slot_set(d.event_guest_mask, item.first);
        }
        d.event_rear_mask.reset();
        for (auto &item : d.peers) item.second.rear = false;
        if (d.match.pairs && d.mode_name() == "Chain Race") {   // the host pulls the first guest, the second guest pulls the third, ...
            bool behind = true;
            for (auto &[id, p] : d.peers) {
                if (!p.alive || !slot_in(d.event_guest_mask, id)) continue;
                if (behind) { p.rear = true; p.waiting_event = p.watching = next_event_id; p.watch_loaded = false; slot_set(d.event_rear_mask, id); }
                behind = !behind;
            }
            d.event_guest_mask &= ~d.event_rear_mask;
        }
        d.event_ai_count = resolve_event_ai_count(
            d.human_battle(), d.ai_count,
            1u + static_cast<uint32_t>(d.event_guest_mask.count()));
        if (d.mode_name() == "Chain Race" && d.event_ai_count >= 0)   // every player pulls a car
            d.event_ai_count = std::max(d.event_ai_count, 1 + static_cast<int>(d.event_guest_mask.count()));
        if (d.mode_name() == "Soccer Match" && d.event_ai_count >= 0)   // two equal teams: the last of an odd number would be in none
            d.event_ai_count += (1 + d.event_ai_count + static_cast<int>(d.event_guest_mask.count())) & 1;
        d.event_id = next_event_id; d.start_info = {d.mode_name(), d.track_name, d.event_id, (uint32_t)now_us() ^ 0x5bd1e995u, d.my_vehicle, true};
        {
            const std::string_view own = mutator::preset_match(d.gametype_preset);   // not one of the engine's: it stays out of it
            if (!own.empty()) mutator::engine().clear_config();
            match_control::start_event(own);
            mutator::GametypeConfig preset_cfg;
            std::string draft_err;
            if (!own.empty()) {
            } else if (d.has_host_mutator_draft && !d.host_mutator_draft.custom_json.empty() &&
                mutator::parse_gametype_json(d.host_mutator_draft.custom_json, preset_cfg, draft_err)) {
                mutator::engine().set_config(preset_cfg);
            } else if (mutator::build_preset(d.gametype_preset, preset_cfg)) {
                mutator::engine().set_config(preset_cfg);
            } else {
                mutator::engine().clear_config();
                if (const char *env_path = std::getenv("EOD_GAMETYPE_JSON"); env_path && *env_path) {
                    std::string err;
                    if (!mutator::engine().load_file(env_path, err))
                        std::fprintf(stderr, "[netplay] failed to load EOD_GAMETYPE_JSON '%s': %s\n", env_path, err.c_str());
                }
            }
        }
        d.event_has_mutator = mutator::engine().has_config();
        d.mutator_applied_event = d.event_has_mutator ? d.event_id : 0;
        d.mutator_acks.clear();
        d.mutator_round_acks.clear();
        d.last_mutator_round_send = 0;
        d.last_mutator_trigger_send = 0;
        d.event_match = d.match;
        d.event_match.targets = match_rules::online_targets(d.match.targets, d.online_mode_group(),
            1 + static_cast<int>(d.event_guest_mask.count()) + std::max(0, d.event_ai_count));
        if (waiting_race) { d.event_match.laps = match_rules::kMaxLaps; d.event_match.kills = match_rules::kMaxKills; d.event_match.time_limit_s = match_rules::kMaxTime; d.event_match.flags = match_rules::kMaxFlags; }
        d.evening.started(!waiting_race);
        d.event_name = d.mode_name(); d.pending_start = true; d.have_track = false; d.have_roster = false; d.go = false; d.grid_event = d.applied_grid_event = 0; d.initial_grid.clear(); d.reset_grid_rx(); d.grid_acks.clear(); d.car_done = false; d.loaded_sent = false;
        for (auto &kv : d.peers) { Peer &p = kv.second; p.got_start = p.got_track = p.got_roster = p.got_go = p.car_done = false; p.seen_event = 0; p.phase = P_LOBBY; }
        d.status = "Starting event";
        if (overlay_menu_open()) overlay_toggle();
        break;
    }
    case K::RejoinLobby: {
        if (d.role != Impl::Role::Guest || !in_event_ || !d.bound || !d.go || d.result_until || d.abort_requested) return;
        d.waiting_event = d.event_id;
        d.guest_ready = false;
        d.last_hb = 0;
        d.abort_requested = true;
        d.strip = "Returning to the lobby. Other drivers will keep playing.";
        session_abort_event();
        break;
    }
    case K::EndEvent: {
        if (d.role != Impl::Role::Host || (!in_event_ && !d.pending_start)) return;
        Writer w; w.u32(d.event_id);
        for (auto &kv : d.peers) if (kv.second.alive) d.send_to(kv.second.addr, K_END, 0, w);
        if (d.pending_start) {
            d.pending_start = false;
            d.evening.ended(now_us());
            d.event_guest_mask.reset();
            d.event_ai_count = -1;
            d.status = "Back in the lobby";
            overlay_show_online();
            return;
        }
        d.strip = "Returning to lobby...";
        d.abort_requested = true;
        session_abort_event();
        break;
    }
    case K::Cancel: case K::Disconnect: {
        d.pending_join.reset(); d.guest_invite.reset(); d.profile_check.reset();
        if (d.role == Impl::Role::Guest && d.welcomed) d.say_goodbye({{d.host_addr, Impl::framed(K_LEAVE, d.my_id, {})}});
        if (d.role == Impl::Role::Host) {
            // The lobby goes on without its host. A guest that misses them all finds out when the host falls silent.
            d.refresh_succession();
            d.succession.now = true;
            Writer w; put_succession(w, d.succession);
            std::vector<std::pair<sockaddr_in, std::vector<uint8_t>>> words;
            for (const auto &[id, p] : d.peers) if (p.alive) words.emplace_back(p.addr, Impl::framed(K_SUCCESSION, 0, w));
            d.say_goodbye(std::move(words));
        }
        d.succession = {}; d.swap_at = 0; d.public_lobby = false; d.chat.clear(); d.chat_out.clear();
        d.evening = {};
        d.room_locked = false; d.late_join = true; d.banned.clear();
        for (auto &kv : d.puppet_cars) netplay_car::set_puppet(kv.second, false);
        d.puppet_cars.clear(); d.remote.clear(); d.shown.clear();
        if (in_event_) { d.abort_requested = true; session_abort_event(); }
        d.pending_start = false; d.event_guest_mask.reset(); d.event_ai_count = -1; d.role = Impl::Role::None; d.peers.clear(); d.close_game(); d.status.clear(); d.welcomed = d.lobby_received = false; d.lobby_players.clear(); d.reset_lobby_rx();
        d.joining_online = false; d.code.clear(); d.route_text.clear(); d.crew.clear(); d.content_note.clear();
        d.sync_voice();
        break;
    }
    case K::MakeHost: {
        if (d.role != Impl::Role::Host || in_event_ || d.pending_start || d.swap_at) return;
        char *rest = nullptr;
        const auto id = static_cast<uint8_t>(std::strtoul(c.text.c_str(), &rest, 10));
        const auto it = d.peers.find(id);
        if (!rest || *rest != ':' || !id || it == d.peers.end() || !it->second.alive || !it->second.lobby_heartbeat_received ||
            it->second.identity != std::strtoull(rest + 1, nullptr, 10)) return;
        d.refresh_succession();
        std::erase_if(d.succession.heirs, [&](const Heir &h) { return h.id == id; });
        d.succession.heirs.insert(d.succession.heirs.begin(), Impl::heir(it->second));
        if (d.succession.heirs.size() > kMaxHeirs) d.succession.heirs.pop_back();
        d.succession.now = true;
        d.swap_at = now_us() + 500000;   // told five times, then this player follows
        d.last_succession = 0;
        d.status = "Making " + it->second.name + " the host";
        break;
    }
    case K::Chat: {
        const std::string text = clean_chat(c.text);
        if (text.empty()) return;
        if (d.role == Impl::Role::Host) d.host_chat(0, text);
        else if (d.role == Impl::Role::Guest && d.lobby_received) {
            Writer w; w.u32(++d.chat_serial); w.u8(d.my_id); w.str(text, kMaxChatBytes);
            d.chat_out.push_back({std::move(w.b)});
        }
        break;
    }
    case K::Kick: {
        if (d.role != Impl::Role::Host) return;
        char *identity_text = nullptr;
        const auto id = (uint8_t)std::strtoul(c.text.c_str(), &identity_text, 10);
        if (!identity_text || *identity_text != ':') return;
        const uint64_t identity = std::strtoull(identity_text + 1, nullptr, 10);
        auto it = d.peers.find(id);
        if (id == 0 || it == d.peers.end() || !it->second.alive || it->second.identity != identity) return;
        Writer notice; notice.str("Removed from the lobby by the host.",80);
        d.send_to(it->second.addr,K_KICK,0,notice);
        d.banned.emplace_back(ntohl(it->second.addr.sin_addr.s_addr), it->second.requested_name);
        it->second.alive = false;
        d.evening.forget(id);
        d.system_chat(it->second.name + " was removed");
        std::erase_if(d.friends, [&](const auto &f) { return f.secret == it->second.secret || f.name == it->second.requested_name; });
        d.save_friends();
        d.host_mods.remove_peer(id);
        d.release_driver(it->second);
        d.status = it->second.name + " removed";
        break;
    }
    case K::Option: {
        if (d.role == Impl::Role::None || d.pending_start || in_event_) return;
        if (d.role == Impl::Role::Guest && !d.lobby_received) return;
        if (d.role == Impl::Role::Host && c.text == "skip_stuck") {
            if (auto pid = d.host_mods.first_stalled_peer()) {
                d.host_mods.set_peer_skipped(*pid, true);
                auto pit = d.peers.find(*pid);
                if (pit != d.peers.end() && pit->second.alive) {
                    Writer sw;
                    mod_stream::put_mod_skip(sw, true, "Host skipped stalled mod download; waiting in lobby.");
                    d.send_to(pit->second.addr, mod_stream::wire::K_MOD_SKIP, 0, sw);
                    d.status = "Skipped " + pit->second.name + "'s stalled download";
                }
            }
            return;
        }
        if (d.role == Impl::Role::Host && c.text.compare(0, 9, "skip_mod:") == 0) {
            const auto pid = static_cast<uint8_t>(std::strtoul(c.text.c_str() + 9, nullptr, 10));
            auto pit = d.peers.find(pid);
            if (pid != 0 && pit != d.peers.end() && pit->second.alive && d.host_mods.set_peer_skipped(pid, true)) {
                Writer sw;
                mod_stream::put_mod_skip(sw, true, "Host skipped stalled mod download; waiting in lobby.");
                d.send_to(pit->second.addr, mod_stream::wire::K_MOD_SKIP, 0, sw);
                d.status = "Skipped " + pit->second.name + "'s stalled download";
            }
            return;
        }
        if (d.role == Impl::Role::Guest && (c.text == "car" || c.text == "paint" || c.text.compare(0, 10, "car_model:") == 0 || c.text.compare(0, 12, "car_vehicle:") == 0)) {
            d.guest_ready = false;
            d.last_hb = 0;
        }
        if (d.role == Impl::Role::Host && c.text.compare(0, 6, "event:") == 0) {
            d.pick_event(c.text.substr(6));
            d.rebuild_host_mod_manifest();
            return;
        }
        if ((c.text == "track" || c.text == "mode") && !d.maps.id.empty()) return;
        d.cycle(c.text, c.value >= 0 ? 1 : -1);
        if (d.role == Impl::Role::Host) d.evening.touched(now_us());
        if (d.role == Impl::Role::Host && c.text == "mode") d.rebuild_host_mod_manifest();
        break;
    }
    case K::MicrophoneEnabled:
        d.mic_enabled = c.enabled;
        d.sync_voice();
        break;
    case K::Muted:
        d.muted_all = c.enabled;
        d.sync_voice();
        break;
    case K::MutePlayer: {
        char *end = nullptr;
        const auto id = static_cast<uint8_t>(std::strtoul(c.text.c_str(), &end, 10));
        const uint64_t key = d.mute_key(id);
        if (!key && id) break;
        if (c.enabled) d.muted.insert(key); else d.muted.erase(key);
        d.sync_voice();
        break;
    }
    case K::SkipResults:
        if (d.result_until) { d.skip_results = true; d.last_hb = 0; }
        break;
    case K::Watch:
        if (d.can_ask_to_watch(in_event_)) { d.watch_wanted = d.waiting_event; d.watch_next_ask = 0; d.watch_until = now_us() + 10000000; }
        break;
    case K::WatchNext:
        if (d.can_watch(in_event_)) d.watch_step = c.value < 0 ? -1 : 1;
        break;
    case K::Deafened:
        d.deafened = c.enabled;
        d.sync_voice();
        break;
    case K::LaunchTransition: {
        SessionTransition tr;
        tr.target = static_cast<TransitionTarget>(c.transition.target);
        tr.new_career = c.transition.new_career;
        tr.online_arg = c.transition.online_arg;
        tr.career_warp.active = (c.transition.career_place >= 0);
        tr.career_warp.target_place = c.transition.career_place;
        tr.career_warp.target_eve = c.transition.career_eve;
        tr.offline.active = (tr.target == TransitionTarget::Solo || tr.target == TransitionTarget::SplitScreen);
        tr.offline.track = c.transition.track;
        tr.offline.event = c.transition.event;
        tr.offline.custom_map_id = c.transition.custom_map_id;
        tr.offline.gametype_preset = c.transition.gametype_preset;
        tr.offline.has_custom_mutator = !c.transition.mutator_json.empty();
        tr.offline.mutator_json = c.transition.mutator_json;
        tr.offline.humans = c.transition.humans;
        tr.offline.ai_bots = c.transition.ai_bots;
        tr.offline.laps = c.transition.laps;
        tr.offline.dare_drivers = c.transition.drivers;
        tr.offline.rules = c.transition.rules;
        tr.offline.seat_vehicles = c.transition.seat_vehicles;
        tr.offline.seat_paints = c.transition.seat_paints;
        tr.offline.seat_cars = c.transition.seat_cars;
        if (tr.offline.active) d.last_offline_match = tr.offline;
        if (d.role != Impl::Role::None &&
            (tr.target == TransitionTarget::Hub || tr.target == TransitionTarget::Career ||
             tr.target == TransitionTarget::Solo || tr.target == TransitionTarget::SplitScreen)) {
            if (tr.target == TransitionTarget::Hub) {
                for (auto &kv : d.puppet_cars) netplay_car::set_puppet(kv.second, false);
                d.puppet_cars.clear(); d.remote.clear(); d.shown.clear();
                if (in_event_) { d.abort_requested = true; in_event_ = false; }
                d.pending_start = false; d.event_guest_mask.reset(); d.event_ai_count = -1;
                d.peers.clear(); d.status.clear(); d.welcomed = d.lobby_received = false;
                d.joining_online = false; d.code.clear(); d.route_text.clear(); d.content_note.clear();
            }
            d.role = Impl::Role::None;
            d.close_game();
            d.lobby_players.clear();
            d.reset_lobby_rx();
            d.sync_voice();
        }
        if (tr.target == TransitionTarget::Hub && tr.online_arg == "force_reset") {
            session_force_reset_to_hub();
            break;
        }
        session_request_transition(tr);
        break;
    }
    case K::UpdateMutatorDraft: {
        if (d.role == Impl::Role::Guest) return;
        d.host_mutator_draft = c.draft;
        d.has_host_mutator_draft = true;
        if (d.role == Impl::Role::Host && mutator::preset_offered(c.draft.preset_id)) {
            d.gametype_preset = c.draft.preset_id;
            d.ensure_defaults();
        }
        ++d.host_mutator_serial;
        if (d.role == Impl::Role::Host && !in_event_) {
            d.send_lobby_mutator_draft();
            d.rebuild_host_mod_manifest();
            d.last_lobby_send = 0;
        }
        break;
    }
    case K::SaveCustomGametype: {
        mutator::GametypeConfig cfg;
        std::string err, out_path;
        if (!c.draft.custom_json.empty() && mutator::parse_gametype_json(c.draft.custom_json, cfg, err)) {
            catalog_cache::global().save_gametype(overlay_platform_mods_root(), cfg, out_path, err);
        }
        break;
    }
    case K::CareerWarp: {
        career_warp_arm(static_cast<int>(c.value), -1, 2);
        career_leave_hub_menu();
        break;
    }
    case K::CareerExitEvent: {
        session_career_exit_event();
        break;
    }
    case K::CareerSaveNow: {
        const EEStateKind st = session_ee_state();
        if (st == EEStateKind::CareerEve) {
            g_career_save_ok = false;
            g_career_save_message = "Finish or quit the Eve before saving.";
        } else if (st != EEStateKind::CareerHub && st != EEStateKind::CareerRoam) {
            g_career_save_ok = false;
            g_career_save_message = "No Career is running.";
        } else {
            g_career_save_ok = career_save_now(g_career_save_message);
        }
        std::fprintf(stderr, "[CAREER] save: %s\n", g_career_save_message.c_str());
        break;
    }
    case K::NextRound: {
        std::fprintf(stderr, "[MUTATOR] Host requested Next Round\n");
        break;
    }
    case K::InstantRematch: {
        if (session_restart_offline_race()) break;
        if (d.last_offline_match.active) {
            SessionTransition tr;
            tr.target = d.last_offline_match.humans > 1 ? TransitionTarget::SplitScreen : TransitionTarget::Solo;
            tr.offline = d.last_offline_match;
            session_request_transition(tr);
        }
        break;
    }
    case K::Password: d.join_password = c.text.substr(0, 24); d.wants_password = false; break;
    case K::Evening: {
        const uint64_t now = now_us();
        if (c.text.rfind("vote:", 0) == 0) {
            const int choice = std::atoi(c.text.c_str() + 5);
            const auto next = static_cast<uint8_t>(choice < 0 || choice == d.my_vote ? eve::kNoVote : choice);
            if (d.role == Impl::Role::None || in_event_ || next == d.my_vote) return;
            d.my_vote = next; d.vote_event = d.event_id; d.vote_next = 0;
            if (d.role == Impl::Role::Host) d.evening.vote(0, next);
        } else if (d.role == Impl::Role::Host) d.evening_command(c.text, now);
        break;
    }
    case K::LockRoom: if (d.role == Impl::Role::Host) d.room_locked = c.enabled; break;
    case K::LateJoin: if (d.role == Impl::Role::Host) d.late_join = c.enabled; break;
    case K::ToggleSplitP2: {
        d.local_split_p2 = c.enabled;
        std::fprintf(stderr, "[netplay] 2P split-screen online %s\n", d.local_split_p2 ? "ENABLED (Pad 1 + Pad 2)" : "DISABLED");
        break;
    }
    default: break;
    }
}

// ====================================================================== network pump
// Developer/automation: EOD_NETPLAY_AUTO=host | join:<ip[:port]> drives the lobby without the menu
// (host presses START by itself once a guest is in and both are at the main menu).
void Session::auto_drive(uint64_t t) {
    Impl &d = *d_;
    Session &s = *this;
    static const char *mode = std::getenv("EOD_NETPLAY_AUTO");
    if (!mode || !*mode) return;
    static uint64_t t0 = t, ready_since = 0;
    using game_frontend::Command;
    if (d.role == Impl::Role::None && t - t0 > 8000000 && !d.event_id) {
        Command c{};
        if (!std::strcmp(mode, "host")) c.kind = Command::Kind::Host;
        else if (!std::strncmp(mode, "join:", 5)) { c.kind = Command::Kind::JoinAddress; c.text = mode + 5; }
        else if (!std::strncmp(mode, "joincode:", 9)) { c.kind = Command::Kind::JoinCode; c.text = mode + 9; }
        else if (!std::strncmp(mode, "joinfriend", 10)) {   // first remembered friend
            d.load_friends(); if (d.friends.empty()) return;
            c.kind = Command::Kind::JoinCrew; c.text = d.friends[0].secret;
        }
        else return;
        s.submit(c);
        t0 = t;
    }
    { static uint64_t lastp = 0; if (d.role == Impl::Role::Host && t - lastp > 3000000) { lastp = t; std::fprintf(stderr, "[netplay] auto: peers=%d in_menu=%d event=%u\n", d.alive_count(), (int)d.in_menu, d.event_id); } }
    if (d.role == Impl::Role::Guest && d.lobby_received && d.in_menu && !d.guest_ready && d.my_vehicle) {
        Command ready{}; ready.kind = Command::Kind::Ready; ready.enabled = true; s.submit(ready);
    }
    if (std::getenv("EOD_NETPLAY_TEST_MICROPHONE") && !d.mic_enabled && d.role != Impl::Role::None) {
        Command mic{}; mic.kind = Command::Kind::MicrophoneEnabled; mic.enabled = true; s.submit(mic);
    }
    // Opt-in actual-session probe. Script rows: sequence delay_ms action args.
    // Delays are relative to hosting; monotonically increasing sequences execute
    // once, so a test may append commands after observing UDP assertions.
    if (const char *path = std::getenv("EOD_NETPLAY_TEST_LOBBY")) {
        static uint64_t began = 0, checked = 0; static unsigned sequence = 0;
        const bool seated = d.role == Impl::Role::Host || (d.role == Impl::Role::Guest && d.lobby_received);
        if ((seated || d.profile_check) && !began) began = t;
        if (began && t - checked >= 100000) {
            checked = t; std::ifstream script(path); std::string line;
            while (std::getline(script, line)) {
                std::istringstream row(line); unsigned seq; uint64_t delay; std::string action;
                if (!(row >> seq >> delay >> action) || seq <= sequence || t - began < delay * 1000) continue;
                Command command{};
                if (action == "match_content" && d.profile_check && s.snapshot().can_match_content)
                    command.kind = Command::Kind::MatchContent;
                else if (action == "host" && d.role == Impl::Role::None && !in_event_) command.kind = Command::Kind::Host;
                else if (action == "join" && d.role == Impl::Role::None && !in_event_) { command.kind = Command::Kind::JoinAddress; if (!(row >> command.text)) continue; }
                else if (!seated) continue;
                else if (action == "start" && s.snapshot().can_start) command.kind = Command::Kind::Start;
                else if (action == "option") { command.kind = Command::Kind::Option; if (!(row >> command.text >> command.value)) continue; }
                else if (action == "withdraw") command.kind = Command::Kind::RejoinLobby;
                else if (action == "disconnect") command.kind = Command::Kind::Disconnect;
                else if (action == "end") command.kind = Command::Kind::EndEvent;
                else if (action == "nickname") { command.kind = Command::Kind::Nickname; std::getline(row >> std::ws, command.text); }
                else if (action == "kick") { command.kind = Command::Kind::Kick; if (!(row >> command.text)) continue; }
                else if (action == "kick_current") {
                    unsigned slot; if (!(row >> slot)) continue;
                    command.kind = Command::Kind::Kick;
                    const auto snapshot = s.snapshot();
                    for (const auto &player : snapshot.players) if (player.slot == slot)
                        command.text = std::to_string(slot) + ":" + std::to_string(player.identity);
                } else continue;
                s.submit(command); sequence = seq;
                std::fprintf(stderr, "[netplay-test] lobby seq=%u action=%s cap=%u rules=%u peers=%d\n",
                             seq, action.c_str(), d.capacity(), d.rules, d.alive_count());
            }
        }
    }
    if (in_event_ || d.pending_start) ready_since = 0; // give each rematch the same lobby action window
    const bool repeat = std::getenv("EOD_NETPLAY_TEST_REMATCH") != nullptr;
    const bool repeat_natural = std::getenv("EOD_NETPLAY_TEST_NATURAL_REMATCH") != nullptr;
    if (repeat && s.is_host() && in_event_ && !d.abort_requested && d.tick >= 120) {
        Command end{}; end.kind = Command::Kind::EndEvent; s.submit(end);
    }
    const auto *minimum = std::getenv("EOD_NETPLAY_TEST_PEERS");
    const int required = std::getenv("EOD_NETPLAY_TEST_SOLO") ? 0 : minimum ? std::clamp(std::atoi(minimum), 1, kMaxPlayers - 1) : 1;
    if (d.role == Impl::Role::Host && !s.event_active() && !d.pending_start &&
        (!d.event_id || ((repeat || repeat_natural) && d.event_id == 1)) && d.alive_count() >= required && d.in_menu) {
        if (!ready_since) ready_since = t;
        if (t - ready_since > 3000000) { ready_since = t; Command c{}; c.kind = Command::Kind::Start; s.submit(c); if (!d.last_error.empty()) { std::fprintf(stderr, "[netplay] start refused: %s\n", d.last_error.c_str()); ready_since = t; } }
    }
}

// Walk the list of next hosts until this player hosts the lobby or is back in it.
void Session::poll_move(uint64_t t) {
    Impl &d = *d_;
    Impl::Move &m = d.move;
    if (!m.active || in_event_ || d.pending_join) return;
    using K = game_frontend::Command::Kind;
    if (d.role == Impl::Role::Guest && d.lobby_received) {
        std::fprintf(stderr, "[netplay] back in the lobby\n");
        m = {};
        return;
    }
    if (m.tried && t < m.deadline) {
        if (d.role != Impl::Role::None || t < d.join_started + 1000000) return;   // still trying; a room that is not open yet is asked again
    } else {
        if (d.role != Impl::Role::None) d.fail_guest_join("");
        if (m.tried) ++m.stop;
        if (m.stop >= m.stops.size()) {
            m = {};
            d.last_error = "Lost connection to the host.";
            d.retryable_loss = true;
            overlay_show_online();
            return;
        }
        m.tried = true;
        m.deadline = t + (m.stops[m.stop].id ? 15000000 : 4000000);   // the old host was already silent for seconds: only a short second chance
        overlay_show_online();
    }
    const Heir next = m.stops[m.stop];
    if (next.id && next.id == m.me) {
        const Impl::Move carry = m;
        d.track_name = carry.track; d.event_pick = carry.event; d.gametype_preset = carry.preset; d.dare_car_for = carry.event;
        d.forced_code = next.code;
        submit({K::Host});
        if (d.role != Impl::Role::Host) { if (!d.pending_join) m.deadline = t; return; }
        d.ai_count = carry.ai; d.host_capacity = carry.capacity; d.match = carry.match; d.rules = carry.rules;
        std::copy(carry.tuning.begin(), carry.tuning.end(), d.tuning);
        d.public_lobby = carry.listed; d.friends_only = carry.friends_only; d.room_locked = carry.locked; d.kept_password = carry.password;
        d.moved_until = now_us() + 60000000;
        if (!carry.map_hash.empty())
            for (const auto &map : d.maps.catalog) {
                std::string error;
                if (eod::vfs::map_archive_sha256(d.map_directory() / host_path(map.id), error) != carry.map_hash) continue;
                submit({K::SelectCustomMap, map.id});
                break;
            }
        d.rebuild_host_mod_manifest();
        d.evening.adopt(d.evening.state, now_us());
        d.lobby_name = d.evening.state.title;
        d.system_chat(d.name + " is the host now");
        d.status = "The host left. You are the host now";
        d.move = {};
        return;
    }
    const bool direct = next.ip && (!GarageRelay::configured() || std::getenv("EOD_NETPLAY_NO_INTERNET"));
    if (direct) {
        in_addr ip{}; ip.s_addr = htonl(next.ip);   // on Windows the first member is a single byte
        char text[INET_ADDRSTRLEN] = {};
        inet_ntop(AF_INET, &ip, text, sizeof text);
        submit({K::JoinAddress, text});
    } else submit({K::JoinCode, next.code});
    d.join_started = t;
}

void Session::poll() {
    Impl &d = *d_;
    d.goodbye.poll(now_us());
    if (d.abort_requested && g_ram && ee_r32(0x00437BB8) != 0) {
        session_abort_event();
    }
    static const bool trace = std::getenv("EOD_NETPLAY_LIFECYCLE") != nullptr;
    if (trace) {
        static bool was_joining = false;
        const bool joining = d.role == Impl::Role::Host && d.relay.has_joining_guest(now_us());
        if (joining != was_joining) {
            std::fprintf(stderr, "[lifecycle] Garage Code join %s\n", joining ? "pending" : "cleared");
            was_joining = joining;
        }
        static std::string previous;
        const bool show_results = event_results() != nullptr;
        const char *state = d.abort_requested ? "returning" : show_results ? "results" : in_event_ ? (d.bound ? "racing" : "loading") :
                            d.pending_start ? "starting" : d.role == Impl::Role::None ? "offline" :
                            d.role == Impl::Role::Guest && !d.lobby_received ? "connecting" : "lobby";
        const std::string banner = strip();
        const char *hud = show_results ? "results" : banner.rfind("Totalled", 0) == 0 ? "totalled" :
                          banner.rfind("Finished", 0) == 0 ? "finished" :
                          banner.rfind("Finish the race", 0) == 0 ? "countdown" : "normal";
        const std::string key = std::string(state) + ":" + std::to_string(d.event_id) + ":" +
                                std::to_string(d.in_menu) + ":" + std::to_string((int)d.role) + ":" + hud;
        if (key != previous) {
            previous = key;
            std::fprintf(stderr, "[lifecycle] ms=%u role=%d event=%u state=%s native_main=%d peers=%d hud=%s\n",
                         now_ms(), (int)d.role, d.event_id, state, (int)d.in_menu, d.alive_count(), hud);
            if (d.role == Impl::Role::None && d.in_menu && !d.last_error.empty()) {
                const auto ui = snapshot();
                std::fprintf(stderr, "[lifecycle] offline retry=%d reason=%s\n", ui.retryable_error, ui.error.c_str());
            }
        }
    }
    if (auto invite = online_profile::take_invite()) {
        std::fprintf(stderr, "[netplay] rejoining the saved lobby with the selected local content\n");
        overlay_resume_join(*invite);
    }
    if (const std::string code = join_link::waiting(); !code.empty()) {   // an invite link: now, or as soon as the menu is back
        if (d.role != Impl::Role::None && d.code == code) join_link::done();
        else if (d.role == Impl::Role::None && d.in_menu && !in_event_ && !d.pending_join && !d.move.active && !session_transition_pending()) {
            join_link::done();
            overlay_resume_join({game_frontend::Command::Kind::JoinCode, code});
            overlay_show_online();
        }
    }
    auto_drive(now_us());
    if (d.pending_join) {   // HOST/JOIN pressed while the content check was running
        netplay::ContentFingerprint ready;
        if (d.content_ready(ready)) { const game_frontend::Command c = *d.pending_join; submit(c); }
    }
    const uint64_t t = now_us();
    { static uint64_t last = 0; static const bool dbg = std::getenv("EOD_NETPLAY_DEBUG") != nullptr; if (dbg && t - last > 20000000) { last = t; std::fprintf(stderr, "[netplay] poll role=%d fd=%d welcomed=%d\n", (int)d.role, d.fd, (int)d.welcomed); } }
    poll_move(t);
    // LAN discovery listener
    if (d.disc_fd >= 0) {
        uint8_t buf[256]; sockaddr_in from; socklen_t fl = sizeof from;
        for (int n; (n = (int)recvfrom(d.disc_fd, (char *)buf, sizeof buf, 0, (sockaddr *)&from, &fl)) > 0; fl = sizeof from) {
            Reader r(buf, (size_t)n);
            if (r.u16() != kMagic || r.u8() != K_BEACON) continue;
            r.u8(); uint32_t proto = r.u16(); uint16_t gp = (uint16_t)r.u16(); std::string nm = r.str(); uint8_t pc = (uint8_t)r.u8();
            if (!r.ok || proto != kProtocol) continue;
            sockaddr_in a = from; a.sin_port = htons(gp);
            if (d.role == Impl::Role::Host && d.fd >= 0) { sockaddr_in me{}; socklen_t ml = sizeof me; getsockname(d.fd, (sockaddr *)&me, &ml); if (gp == d.port && a.sin_addr.s_addr == htonl(INADDR_LOOPBACK)) continue; }
            d.lan[sockaddr_text(a)] = {a, nm, pc, t};
        }
    }
    // Remembered friends: keep LAN + Crew discovery live whenever idle (role == None)
    // across Unified Hub, Career, Solo, and Split-Screen. Only pause when hosting/joined.
    if (d.role == Impl::Role::None && !std::getenv("EOD_NETPLAY_NO_INTERNET")) {
        d.load_friends();
        const bool browsing = GarageRelay::configured() && !d.move.active && t - d.ui_seen < 5000000;
        if (!d.friends.empty() || browsing) {
            if (d.fd < 0) d.open(0, false);
            if (d.fd >= 0 && !d.online_on && !d.relay.active()) {
                if (GarageRelay::configured()) d.relay.start("", false);
                else { d.online_start(false); d.watch_jobs(); }
            }
        } else if (d.online_on || d.relay.active()) {
            d.close_game(); d.crew.clear(); d.route_text.clear();
        }
    }
    if (d.fd < 0) return;
    if (d.online_on) d.route_text = d.route_description(d.online.report());

    if (d.relay.active()) {
        d.relay.poll(d.fd, t);
        if (d.relay.watching() && t - d.ui_seen < 5000000) d.relay.browse(d.fd, t);
        if (d.role == Impl::Role::Host) {
            if (d.relay.error() == 'C') {
                d.code = Impl::new_code();
                d.relay.start(d.code, true);
            } else if (d.relay.error() == 'S' && d.peers.empty() && d.move_port()) {
                std::fprintf(stderr, "[netplay] an earlier game still holds this port on the room service; now hosting on %u\n", d.port);
                d.host_address = local_ip() + ":" + std::to_string(d.port);
                d.relay.start(d.code, true);
            }
            d.route_text = d.relay.ready() ? "Garage Code ready" :
                (d.relay.error() || t - d.join_started >= kOnlineHandshakeTimeoutUs)
                ? "Garage Code service unavailable. Retrying..." : "Opening your Garage Code...";
        }
        if (d.role == Impl::Role::Host && d.relay.ready() && t - d.last_described > 2000000) {
            d.last_described = t;
            std::vector<uint8_t> description;
            if (d.public_lobby && !d.track_name.empty()) {
                PublicLobby l;
                l.code = d.code; l.host = d.name; l.track = d.maps.offer.title.empty() ? d.track_name : d.maps.offer.title; l.mode = d.mode_display_name();
                for (std::string *text : {&l.track, &l.mode}) std::erase_if(*text, [](unsigned char ch) { return ch < 32 || ch > 126; });
                l.players = static_cast<uint8_t>(1 + d.alive_count()); l.capacity = static_cast<uint8_t>(d.capacity());
                l.ai = static_cast<uint8_t>(d.ai_count); l.locked = d.room_locked; l.late_join = d.late_join;
                l.racing = in_event_ || d.pending_start;
                l.name = d.lobby_name; l.password = !d.wanted_password().empty(); l.waiting_race = d.evening.waiting_race();
                if (const auto &evening = d.evening.state; evening.running) {
                    l.events = static_cast<uint8_t>(evening.plan.size());
                    l.event = static_cast<uint8_t>(std::min<size_t>(evening.next + 1, evening.plan.size()));
                }
                l.mods = static_cast<uint8_t>(std::min<size_t>(255, d.host_mods.manifest().items.size() + !d.maps.id.empty()));
                l.ping_ms = static_cast<uint16_t>(std::min<uint32_t>(9999, d.relay.server_ping_ms()));
                description = l.encode();
            }
            d.relay.describe(d.fd, description);
        }
        if (t - d.relay_presence_at > 2000000) {
            d.relay_presence_at = t;
            if (d.relay.watching()) {
                for (const auto &f : d.friends) d.relay.query(d.fd, f.secret);
            } else if (d.role == Impl::Role::Host && d.relay.ready()) {
                std::vector<std::string> secrets;
                for (const auto &f : d.friends) secrets.push_back(f.secret);
                d.relay.publish(d.fd, secrets, static_cast<uint8_t>(1 + d.alive_count()));
            }
        }
    }

    uint8_t buf[1528]; sockaddr_in from; socklen_t fl = sizeof from;
    for (int n; (n = (int)recvfrom(d.fd, (char *)buf, sizeof buf, 0, (sockaddr *)&from, &fl)) > 0; fl = sizeof from) {
        const auto source = from;
        if (d.relay.receive(source, buf, n, from, t) && n == 0) {
            sockaddr_in candidate{};
            if (d.relay.take_candidate(candidate)) {
                Writer w;
                if (d.role == Impl::Role::Host) d.send_to(candidate, K_PUNCH, 0, w);
                else if (d.role == Impl::Role::Guest && !d.welcomed && d.targets.empty()) {
                    w.u32(d.join_tag);
                    d.send_to(candidate, K_PROBE, 0, w);
                }
            }
            if (d.relay.watching()) for (const auto &f : d.friends) {
                uint8_t players;
                if (d.relay.presence(f.secret, players))
                    d.crew[f.secret] = CrewHost{{}, f.name, players, t};
            }
            continue;
        }
        if (d.online_on && netplay_online::looks_like_stun(buf, (size_t)n)) { d.online.feed_stun(buf, (size_t)n); continue; }
        Reader r(buf, (size_t)n);
        if (r.u16() != kMagic) continue;
        const uint8_t kind = (uint8_t)r.u8(), sender = (uint8_t)r.u8();
        if (!r.ok) continue;
        if (kind == K_PUNCH) continue;                      // its only job was to open our router for the sender
        if (kind == K_PROBE) {                              // a remembered friend asks whether we are hosting
            const uint32_t tag = r.u32();
            if (r.ok && d.role == Impl::Role::Host && d.tag_known(tag, nullptr)) {
                Writer w; w.u32(tag); w.str(d.name, 16); w.u8(1 + (uint32_t)d.alive_count());
                d.send_to(from, K_PROBE_REPLY, 0, w);
            }
            continue;
        }
        if (kind == K_PROBE_REPLY) {
            const uint32_t tag = r.u32(); std::string nm = r.str(); const uint32_t pc = r.u8();
            if (!r.ok) continue;
            if (d.role == Impl::Role::Guest && !d.welcomed && d.targets.empty() && tag == d.join_tag &&
                d.relay.matches_candidate(from)) d.targets.push_back(from);
            for (auto &f : d.friends)
                if (tag == netplay_online::join_tag(f.secret)) { CrewHost &c = d.crew[f.secret]; c.addr = from; c.name = f.name; c.players = (uint8_t)pc; c.seen = t; }
            continue;
        }
        if (d.role == Impl::Role::None) continue;
        static const bool dbg = std::getenv("EOD_NETPLAY_DEBUG") != nullptr;
        if (dbg && kind != K_SNAP && kind != K_HEARTBEAT && kind != K_LOBBY && kind != K_VOICE) std::fprintf(stderr, "[netplay] rx kind %u from %s (%d bytes)\n", kind, sockaddr_text(from).c_str(), n);
        if (d.role == Impl::Role::Host) {
            // ---- host receives
            if (kind == K_JOIN) {
                uint32_t proto = r.u16(); std::string nm = r.str(); const uint32_t tag = r.u32();
                if (!r.ok) continue;
                std::string friend_secret;
                if (tag != 0 && !d.tag_known(tag, &friend_secret)) continue;   // meant for another game: say nothing
                Peer *pp = nullptr;
                for (auto &kv : d.peers) if (kv.second.alive && same_addr(kv.second.addr, from)) pp = &kv.second;
                Writer w;
                if (proto != kProtocol) {
                    w.u8(1); w.u16(kProtocol); w.str(EOD_RELEASE_VERSION, 24);
                    d.send_to(from, K_REFUSE, 0, w);
                    continue;
                }
                const auto content = r.str();
                if (!r.ok) continue;
                const auto compat = evaluate_join_compatibility(kProtocol, static_cast<uint16_t>(proto),
                                                                d.checked_content.value, content);
                const auto attempt = r.p < r.e ? r.str() : std::string(), key = r.p < r.e ? r.str() : std::string();
                if (!r.ok || r.p != r.e || sender != 0 || (!attempt.empty() && attempt.size() != 32)) continue;
                if (pp && !attempt.empty() && !pp->join_attempt.empty() && pp->join_attempt != attempt) continue;
                if (!pp && !attempt.empty()) {
                    // A direct JOIN can reach the host even when its reply
                    // never reaches the guest. Move that pending seat once.
                    for (auto &entry : d.peers) {
                        Peer &existing = entry.second;
                        if (existing.alive && existing.join_attempt == attempt) { pp = &existing; break; }
                    }
                    if (pp) {
                        if (pp->lobby_heartbeat_received || GarageRelay::relayed(pp->addr) || !GarageRelay::relayed(from))
                            continue;
                        pp->addr = from;
                        std::fprintf(stderr, "[netplay] pending player %u continued through relay\n", pp->id);
                    }
                }
                if (!pp) {
                    const bool round_active = in_event_ || d.pending_start || d.abort_requested;
                    uint8_t id = 1;
                    while (id < kMaxPlayers && ((d.peers.count(id) && d.peers[id].alive) ||
                           (round_active && slot_in(d.event_guest_mask, id)))) ++id;
                    const bool banned = std::any_of(d.banned.begin(), d.banned.end(), [&](const auto &b) {
                        return b.first == ntohl(from.sin_addr.s_addr) && b.second == nm; });
                    if (const auto wanted = d.wanted_password(); !wanted.empty() && key != wanted) { w.u8(6); d.send_to(from, K_REFUSE, 0, w); continue; }
                    const bool known = std::any_of(d.friends.begin(), d.friends.end(), [&](const auto &f) { return f.name == nm; });   // came with the code this time
                    if (d.friends_only && !known && now_us() > d.moved_until && (friend_secret.empty() || friend_secret == d.code)) { w.u8(7); d.send_to(from, K_REFUSE, 0, w); continue; }
                    if (round_active && !d.late_join && !d.evening.waiting_race()) { w.u8(2); d.send_to(from, K_REFUSE, 0, w); continue; }
                    if (d.room_locked && now_us() > d.moved_until) { w.u8(8); d.send_to(from, K_REFUSE, 0, w); continue; }
                    if (banned) { w.u8(9); d.send_to(from, K_REFUSE, 0, w); continue; }
                    if (id >= kMaxPlayers || 1 + d.alive_count() >= (int)d.capacity()) { w.u8(3); d.send_to(from, K_REFUSE, 0, w); continue; }
                    Peer p; p.identity = ++d.next_peer_identity; p.addr = from; p.id = id; p.requested_name = nm; p.name = d.available_name(nm,id);
                    p.join_attempt = attempt;
                    p.waiting_event = round_active ? d.event_id : 0;
                    p.at_menu = false; // Wait for the guest's first lobby heartbeat.
                    p.secret = !friend_secret.empty() ? friend_secret : Impl::new_secret();
                    d.appearance_downloads.erase(id);
                    d.peers[id] = p; pp = &d.peers[id];
                    d.remember(nm, p.secret);
                    std::fprintf(stderr, "[netplay] %s joined from %s as player %u\n", nm.c_str(), sockaddr_text(from).c_str(), id);
                }
                pp->local_mods_differ = compat.local_mods_differ;
                if (compat.local_mods_differ) {
                    std::fprintf(stderr, "[netplay] %s joined with differing local offline mods (FR-LOB-1 admitted; streaming session mods in lobby)\n",
                                 pp->name.c_str());
                }
                w.u8(pp->id);
                { std::vector<uint8_t> raw; netplay_online::unhex(pp->secret, raw); for (uint8_t b : raw) w.u8(b); }
                w.str(d.checked_content.value,16);
                d.relay.admit(attempt, t);
                d.send_to(from, K_WELCOME, 0, w);
                d.host_mods.ensure_peer(pp->id, pp->name, t);
                if (!d.host_mods.manifest().empty()) d.send_mod_manifest(&from);
                if (!in_event_ && (d.has_host_mutator_draft || d.gametype_preset != mutator::PRESET_STANDARD)) {
                    d.send_lobby_mutator_draft(&from);
                }
                pp->activity.heard();
                d.status = std::to_string(1 + d.alive_count()) + " players in the lobby";
                continue;
            }
            auto it = d.peers.find(sender);
            if (it == d.peers.end() || !it->second.alive || !same_addr(it->second.addr, from)) continue;
            Peer &p = it->second;
            if (kind == K_TOWED || kind == K_PEDALS) {
                if (p.waiting_event != d.event_id || p.rear) d.hear_chain(kind, r, sender, t, in_event_);
            } else if(kind==design_offer::kRequest){
                design_offer::Offer offer;
                if(!in_event_&&!d.pending_start&&p.phase==P_LOBBY&&design_offer::get(r,offer)&&offer.sender==p.id)
                    d.enqueue_design_delivery(std::move(offer),p.identity,t);
            } else if(kind==design_offer::kPackageRequest){
                design_offer::PackageRequest q;
                if(!in_event_&&!d.pending_start&&p.phase==P_LOBBY&&design_offer::get(r,q))d.design_route_request(q,p.id,t);
            } else if(kind==design_offer::kPackageChunk){
                design_offer::PackageChunk c;
                if(!in_event_&&!d.pending_start&&p.phase==P_LOBBY&&design_offer::get(r,c))d.design_route_chunk(c,p.id,t);
            } else if(kind==design_offer::kPackageDone){
                design_offer::Route route;
                if(!in_event_&&!d.pending_start&&p.phase==P_LOBBY&&design_offer::get_route(r,route)&&r.p==r.e)d.design_route_receipt(route,p.id,t);
            } else if(kind==livery::kChunkMessage){
                livery::Chunk chunk;
                if(livery::get_chunk(r,chunk)&&chunk.owner==p.id&&chunk.event==0){auto it=d.appearance_downloads.find(p.id);if(it!=d.appearance_downloads.end())it->second.accept(chunk);}
            } else if(kind==livery::kRequest){
                livery::Request q;
                if(livery::get_request(r,q)&&q.owner!=p.id&&q.event==d.appearance_event)d.reply_appearance(p.addr,q,d.available_appearance(q.owner,q.event!=0),t);
            } else if (kind == K_MAP_REQUEST) {
                const auto hash = r.str();
                const uint32_t first = r.u32(), missing = r.u32();
                if (!r.ok || r.p != r.e || !missing || hash != d.maps.offer.hash ||
                    first >= d.maps.offer.chunks() || t < p.next_map_send) continue;
                p.next_map_send = t + 12000;
                for (uint32_t i = 0; i < maps::window_chunks; ++i) {
                    if (!(missing & (uint32_t(1) << i))) continue;
                    std::vector<uint8_t> data;
                    if (!d.maps.read_chunk(first + i, data)) continue;
                    Writer packet; packet.str(hash, 64); packet.u32(first + i);
                    packet.b.insert(packet.b.end(), data.begin(), data.end());
                    d.send_to(p.addr, K_MAP_CHUNK, 0, packet);
                }
            } else if (kind == mod_stream::wire::K_MOD_REQUEST) {
                std::string hash; uint32_t first = 0, missing = 0;
                if (!mod_stream::get_mod_request(r, hash, first, missing)) continue;
                if (t >= p.next_map_send) { p.next_map_send = t + 12000; p.mod_windows = 0; }
                if (p.mod_windows++ >= maps::window_blocks) continue;
                for (uint32_t i = 0; i < maps::window_chunks; ++i) {
                    if (!(missing & (uint32_t(1) << i))) continue;
                    std::vector<uint8_t> data;
                    if (!d.host_mods.read_chunk(hash, first + i, data)) continue;
                    Writer packet;
                    mod_stream::put_mod_chunk(packet, hash, first + i, data);
                    d.send_to(p.addr, mod_stream::wire::K_MOD_CHUNK, 0, packet);
                }
                d.host_mods.on_peer_chunk_served(p.id, t);
            } else if (kind == mod_stream::wire::K_MOD_STATUS) {
                std::string verified_hash, active_hash, err_msg;
                uint8_t pct = 0; uint32_t rx = 0, total = 0; bool failed = false;
                if (!mod_stream::get_mod_status(r, verified_hash, active_hash, pct, rx, total, failed, err_msg)) continue;
                d.host_mods.on_peer_status(p.id, verified_hash, active_hash, pct, rx, total, failed, err_msg, t);
                if (failed) p.ready = false;
            } else if (kind == K_HEARTBEAT) {
                const auto requested = clean_name(r.str());
                const bool ready = r.u8();
                const auto vehicle = r.u32();
                auto vehicle_name = r.str();
                const auto phase = r.u8();
                const auto seen_event = r.u32();
                const auto flags = r.u8(), echo = r.u32();
                const auto serial = r.u32();
                const auto download_pct = r.u8();
                const auto verified_map = r.p == r.e ? std::string() : r.str();
                livery::Offer heartbeat_appearance;const bool has_appearance=r.p!=r.e;
                if(has_appearance&&!livery::get_offer(r,heartbeat_appearance))continue;
                if (!r.ok || r.p != r.e || phase > P_DONE ||
                    (p.lobby_heartbeat_received && static_cast<int32_t>(serial - p.heartbeat_serial) <= 0)) continue;
                p.activity.heard();
                p.heartbeat_serial = serial;
                if (requested != p.requested_name) { p.requested_name = requested; p.name = d.available_name(requested, p.id); }
                p.lobby_heartbeat_received = true;
                if (!std::exchange(p.announced, true)) d.system_chat(p.name + " joined");
                p.verified_map = verified_map;
                p.download_pct = static_cast<uint8_t>(std::min(download_pct, 100u));
                p.skip_results = flags & 128;
                if(p.vehicle!=vehicle&&!in_event_&&!d.pending_start)d.appearance_downloads.erase(p.id);
                if(!in_event_&&!d.pending_start&&has_appearance&&heartbeat_appearance.owner==p.id&&heartbeat_appearance.event==0&&heartbeat_appearance.vehicle==vehicle){
                    if(d.appearance_compatible(heartbeat_appearance))d.receive_appearance_offer(heartbeat_appearance);
                    else d.receive_appearance_offer({p.id,0,vehicle,{},{}});
                }
                p.ready = ready && verified_map == d.maps.offer.hash && d.host_mods.peer_ready_for_start(p.id); p.vehicle = vehicle; p.vname = std::move(vehicle_name); p.phase = (uint8_t)phase; p.seen_event = seen_event;
                p.at_menu = flags & 1; p.got_track = flags & 2; p.got_roster = flags & 4; p.got_go = flags & 8; p.got_start = flags & 16; p.car_done = flags & 32;
                if (p.watching) {
                    if (p.phase != P_LOBBY) p.watch_loaded = true;
                    else if (p.watch_loaded || p.watching != d.event_id) p.watching = 0;
                }
                if ((flags & 64) && seen_event == d.event_id && in_event_ && d.go &&
                    p.waiting_event != d.event_id) {
                    p.waiting_event = d.event_id;
                    d.release_driver(p);
                    std::fprintf(stderr, "[netplay] player %u withdrew from event %u, staying in lobby\n", p.id, d.event_id);
                }
                if (echo && echo == p.last_ts_sent) {
                    // One echo also counts the wait for the guest's next HELLO; the shortest recent one is the ping.
                    p.route.observe(now_ms() - echo, now_ms());
                    p.ping_ms = uint32_t(p.route.ms());
                }
            } else if (kind == K_CHAT) {
                const uint32_t serial = r.u32(); r.u8();
                const std::string text = clean_chat(r.str());
                if (!r.ok || r.p != r.e || text.empty() || serial <= p.chat_serial) continue;
                p.chat_serial = serial;
                p.chat_credit = std::min(5.0f, p.chat_credit + static_cast<float>(t - p.chat_at) * 1e-6f);   // five at once, then one a second
                p.chat_at = t;
                if (p.chat_credit < 1) continue;
                p.chat_credit -= 1;
                d.host_chat(p.id, text);
            } else if (kind == K_WATCH) {
                const uint32_t id = r.u32(); const bool on = r.u8();
                if (!r.ok || r.p != r.e || id != d.event_id) continue;
                if (!on) { p.watching = 0; continue; }
                if (p.watching == id || p.waiting_event != id || p.phase != P_LOBBY || !in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until ||
                    p.verified_map != d.maps.offer.hash || !d.host_mods.peer_ready_for_start(p.id)) continue;
                p.watching = id; p.watch_loaded = false; p.next_flow = p.next_grid = 0;
                d.grid_acks.erase(p.id); d.mutator_acks.erase(p.id); d.mutator_round_acks.erase(p.id);
                p.chickens = {}; p.bodywork_acks.fill(0); p.schedule.reset(); p.driven.clear();
                p.has_latest = false; p.impact_through = p.impact_revision = 0;
                std::fprintf(stderr, "[netplay] player %u watches event %u\n", p.id, id);
            } else if (kind == K_VOTE) {
                const uint32_t serial = r.u32(), event = r.u32();
                const auto choice = static_cast<uint8_t>(r.u8());
                if (!r.ok || r.p != r.e) continue;
                p.evening_ack = serial;
                if (event == d.event_id) d.evening.vote(p.id, choice);
            } else if (kind == K_LEAVE) {
                p.alive = false;
                d.evening.forget(p.id);
                if (p.announced) d.system_chat(p.name + " left");
                std::fprintf(stderr, "[netplay] %s left\n", p.name.c_str());
                d.status = p.name + " left";
                d.host_mods.remove_peer(p.id);
                d.release_driver(p);
            } else if (kind == K_CHICKEN || kind == K_CHICKEN_ACK) {
                if (in_event_ && (kind == K_CHICKEN_ACK ? d.sees(p) : p.waiting_event != d.event_id))
                    d.read_chicken(r, kind, p.chickens, p.addr, p.id);
            } else if (kind == K_DAMAGE_DETAIL_ACK) {
                const uint32_t id = r.u32(), slot = r.u8(), revision = r.u32();
                if (r.ok && r.p == r.e && in_event_ && d.bound && id == d.event_id && slot < d.roster.size() &&
                    d.sees(p) && revision == d.bodywork[slot].revision) p.bodywork_acks[slot] = revision;
            } else if (kind == K_GRID_ACK) {
                const uint32_t id = r.u32();
                if (r.ok && id == d.event_id && d.grid_event == id) d.grid_acks[p.id] = id;
            } else if (kind == K_MUTATOR_CONFIG_ACK) {
                const uint32_t id = r.u32();
                if (r.ok && r.p == r.e && id == d.event_id && d.event_has_mutator) d.mutator_acks[p.id] = id;
            } else if (kind == K_MUTATOR_ROUND_ACK) {
                const uint32_t id = r.u32(), serial = r.u32();
                if (r.ok && r.p == r.e && id == d.event_id && serial > d.mutator_round_acks[p.id])
                    d.mutator_round_acks[p.id] = serial;
            } else if (kind == K_RESULT_CLOCK) {
                const auto sent = r.u32();
                if (!r.ok || r.p != r.e) continue;
                Writer w; w.u32(sent); w.u32(now_ms());
                d.send_to(p.addr, K_RESULT_CLOCK, 0, w);
            } else if (kind == K_BATTLE_RESPAWN) {
                const uint32_t id = r.u32(), deaths = r.u32();
                if (!r.ok || r.p != r.e || !deaths || id != d.event_id || !in_event_ ||
                    !d.go || !d.bound || d.abort_requested || d.result_until || p.waiting_event == id ||
                    d.completion_mode != EventCompletionMode::Battle) continue;
                for (size_t i = 0; i < d.roster.size(); ++i)
                    if (d.roster[i].owner == p.id && d.battle.seats[i].dead && d.battle.seats[i].deaths == deaths)
                        p.battle_respawn_requested = deaths;
            } else if (kind == K_FINISH_STATE) {
                const uint32_t id = r.u32();
                const auto state = static_cast<EventFinishState>(r.u8());
                const uint32_t observed_ms = r.u32();
                const uint32_t race_ms = r.u32(), best_ms = r.u32();
                if (!r.ok || r.p != r.e || id != d.event_id || !in_event_ || !d.bound || !d.go ||
                    d.abort_requested || d.result_event == id ||
                    (state != EventFinishState::Finished && state != EventFinishState::Totalled &&
                     !(state == EventFinishState::Completed && d.completion_mode == EventCompletionMode::Native))) continue;
                const auto seat = std::find_if(d.roster.begin(), d.roster.end(), [&](const RosterSlot &slot) {
                    return slot.owner == p.id;
                });
                if (seat == d.roster.end()) continue;
                const size_t slot = seat - d.roster.begin();
                if (state == EventFinishState::Totalled && p.impact_through &&
                    native_outcome(slot, d.completion_mode) != EventFinishState::Totalled) continue;
                const int32_t age_ms = static_cast<int32_t>(static_cast<uint32_t>(t / 1000) - observed_ms);
                const uint64_t elapsed = t - d.event_started_at;
                if (age_ms < -1000 || (age_ms > 0 && uint64_t(age_ms) * 1000 > elapsed + 1000000)) continue;
                const uint64_t age = std::min<uint64_t>(elapsed, std::max(0, age_ms) * 1000ull);
                if (p.waiting_event != d.event_id) {
                    d.completion.record(slot, state, t, t - age);
                    if (state == EventFinishState::Finished && d.completion.state(slot) == state) {
                        const uint32_t since_start = static_cast<uint32_t>((elapsed - age) / 1000);
                        d.crossed.try_emplace(static_cast<uint8_t>(slot), Standing{static_cast<uint8_t>(slot), state,
                            static_cast<uint8_t>(std::min(ee_r32(0x0048501C), 255u)), race_ms && race_ms < since_start + 2000 ? race_ms : since_start, best_ms});
                    }
                }
            } else if (kind == K_SNAP) {
                const uint32_t id = r.u32();
                if (!r.ok || id != d.event_id || !in_event_ || !d.bound || !d.go) continue;
                const uint32_t ack = r.u32();
                const uint32_t tick = r.u32(), count = r.u8();
                if (!r.ok || !count || count > 2 || size_t(r.e - r.p) < count * snapshot::kCarBytes) continue;
                struct Car { uint8_t slot; uint32_t age; netplay_car::State state; } cars[2];
                bool valid = p.waiting_event != d.event_id && (!p.has_latest || tick > p.latest_tick);
                for (uint32_t i = 0; i < count && valid; ++i, r.p += snapshot::kCarBytes)
                    valid = snapshot::decode(r.p, cars[i].slot, cars[i].age, cars[i].state) && cars[i].slot < d.roster.size() &&
                            d.roster[cars[i].slot].owner == p.id && cars[i].age <= tick && (!i || cars[i].slot != cars[0].slot);
                if (!valid) continue;
                const uint32_t life = d.completion_mode == EventCompletionMode::Battle ? r.u32() : 0;
                if (!r.ok || r.p != r.e ||
                    (d.completion_mode == EventCompletionMode::Battle && life != d.battle.seats[cars[0].slot].spawn_tick)) continue;
                if (netplay_impact_fixture::observation.started && netplay_impact_fixture::pair_slot(p.id) < netplay_impact_fixture::collider_count() &&
                    tick <= netplay_impact_fixture::kStartTick) continue;
                p.activity.heard();
                if (p.impact_through && p.impact_revision >= p.impact_through && ack == p.impact_revision) {
                    p.impact_through = 0;
                    netplay_car::State body;
                    if (netplay_car::read(netplay_car::car_of_slot(cars[0].slot), body)) d.remote[cars[0].slot].resume(body);
                    else d.remote[cars[0].slot].reset();
                }
                p.latest = cars[0].state; p.latest_tick = tick; p.latest_host_tick = d.tick; p.has_latest = true; p.latest_at = t;
                for (uint32_t i = 0; i < count; ++i) {
                    const auto slot = cars[i].slot;
                    const uint32_t car_tick = tick - cars[i].age;
                    auto &seen = p.driven[slot];
                    seen.state = cars[i].state; seen.host_tick = d.tick;
                    if (i == 0 && p.impact_through) continue;
                    d.remote[slot].push(car_tick, cars[i].state);
                    // Others get this car on its owner's steady clock, not on when it happened to arrive.
                    seen.host_tick = d.remote[slot].local_tick(car_tick, d.tick);
                    // A wall or terrain wreck can reach the host in the owner's
                    // normal snapshots before its separate finish report.
                    if (d.completion_mode == EventCompletionMode::Derby && cars[i].state.damage_stage >= 10)
                        d.completion.record(slot, EventFinishState::Totalled, t);
                }
            } else if (kind == K_HIT) {
                hit::Claim claim;
                if (r.u32() == d.event_id && in_event_ && d.bound && d.go && !d.abort_requested && p.waiting_event != d.event_id && hit::get(r, claim) &&
                    claim.slot < d.roster.size() && claim.partner < d.roster.size() && d.roster[claim.slot].owner == p.id &&
                    claim.tick <= d.tick + 60 && d.tick <= claim.tick + 120) p.hits.told(claim, d.tick);
            } else if (kind == K_VOICE) {
                const auto vr = d.voice.receive(sender, r.p, (size_t)(r.e - r.p));
                if (vr == netplay::voice::Receive::Accepted) ++d.voice_dbg_rx_ok;
                else { ++d.voice_dbg_rx_rej; d.voice_dbg_last_rej = (int)vr; }
                // Forward valid voice frames to other peers even if the host's own
                // jitter window rejected them (e.g., host stall or host deafened).
                if (vr == netplay::voice::Receive::Accepted ||
                    vr == netplay::voice::Receive::Stale ||
                    vr == netplay::voice::Receive::OutsideWindow) {
                    Writer w; w.b.assign(r.p, r.e);
                    for (auto &kv : d.peers)
                        if (kv.second.alive && kv.first != sender)
                            d.send_to(kv.second.addr, K_VOICE, sender, w);
                }
            }
        } else {
            // ---- guest receives (only from the host)
            if (!d.welcomed && d.joining_online && (kind == K_WELCOME || kind == K_REFUSE)) {
                for (auto &a : d.targets) if (same_addr(a, from)) { d.host_addr = from; break; }
            }
            if (!same_addr(from, d.host_addr)) { static int warned = 0; if (warned++ < 5) std::fprintf(stderr, "[netplay] ignoring packet kind %u from %s (host is %s)\n", kind, sockaddr_text(from).c_str(), sockaddr_text(d.host_addr).c_str()); continue; }
            if (kind == K_WELCOME) {
                if (d.welcomed || sender != 0) continue;
                const uint8_t assigned = (uint8_t)r.u8();
                uint8_t raw[16]; for (auto &b : raw) b = (uint8_t)r.u8();
                const auto content = r.str();
                if (!r.ok || r.p != r.e || assigned == 0 || assigned >= kMaxPlayers) continue;
                if (!content.empty() && content != d.checked_content.value) {
                    std::fprintf(stderr, "[netplay] admitted to host lobby with differing local offline mods (FR-LOB-1)\n");
                }
                d.host_activity.heard();
                d.my_id = assigned;
                d.welcomed = true;
                if (d.relay.active()) {
                    d.relay.welcomed(d.fd);
                    d.route_text = GarageRelay::relayed(from) ? "Connected through the relay" : "Connected directly";
                    std::fprintf(stderr, "[netplay] Garage Code route: %s\n", d.route_text.c_str());
                }
                d.join_secret = netplay_online::hex(raw,16);
            }
            else if(kind==design_offer::kDelivery&&d.welcomed&&d.lobby_received&&sender==0){
                design_offer::Offer offer;
                if(!in_event_&&!d.pending_start&&design_offer::get(r,offer))d.design_inbox.receive(offer,d.my_id,d.design_player_name(d.my_id));
            }
            else if(kind==design_offer::kPackageRequest&&d.welcomed&&sender==0){
                design_offer::PackageRequest q;
                if(!in_event_&&!d.pending_start&&design_offer::get(r,q)&&q.route.sender==d.my_id)d.design_serve_request(q,t);
            }else if(kind==design_offer::kPackageChunk&&d.welcomed&&sender==0){
                design_offer::PackageChunk c;
                if(!in_event_&&!d.pending_start&&design_offer::get(r,c)&&c.route.recipient==d.my_id)d.design_receive_chunk(c);
            }else if(kind==design_offer::kPackageDone&&d.welcomed&&sender==0){
                design_offer::Route route;
                if(!in_event_&&!d.pending_start&&design_offer::get_route(r,route)&&r.p==r.e&&route.sender==d.my_id)d.design_release_source(route);
            }
            else if (kind==livery::kOffer && d.welcomed && sender==0){
                livery::Offer o;
                const uint32_t expected=(in_event_||d.pending_start)?d.event_id:0;
                if(livery::get_offer(r,o)&&o.owner!=d.my_id&&o.event==expected&&d.appearance_compatible(o)){
                    auto& download=d.appearance_downloads[o.owner];
                    // Once an event revision is announced it cannot be swapped mid-race.
                    if(!expected||download.asset().offer.event!=expected)d.receive_appearance_offer(o);
                }
            } else if(kind==livery::kChunkMessage&&d.welcomed&&sender==0){
                livery::Chunk c;if(livery::get_chunk(r,c)&&c.owner!=d.my_id){auto it=d.appearance_downloads.find(c.owner);if(it!=d.appearance_downloads.end())it->second.accept(c);}
            } else if(kind==livery::kRequest&&d.welcomed&&sender==0){
                livery::Request q;if(livery::get_request(r,q)&&q.owner==d.my_id&&q.event==0)d.reply_appearance(d.host_addr,q,d.local_appearance,t);
            }
            else if (kind == K_REFUSE) {
                if (d.welcomed || sender != 0) continue;
                uint32_t why = r.u8();
                if (!r.ok) continue;
                if (why == 1) {
                    std::string message = "The host has a different game version. ";
                    if (r.p != r.e) {
                        const auto protocol = r.u16();
                        const auto version = r.str();
                        if (r.ok && r.p == r.e && !version.empty() && version.size() <= 24 &&
                            version.find_first_not_of("0123456789.") == std::string::npos)
                            message += "Host runs " + version + " (online " + std::to_string(protocol) + "). ";
                    }
                    message += "You run " EOD_RELEASE_VERSION " (online " + std::to_string(kProtocol) +
                               "). Install the same build and retry.";
                    d.fail_guest_join(std::move(message));
                } else {
                    d.wants_password = why == 6;
                    d.fail_guest_join(why == 6 ? (d.join_password.empty() ? "This lobby has a password." : "That is not the password.")
                                      : why == 7 ? "This lobby is for friends only."
                                      : why == 8 ? "The host has locked this lobby."
                                      : why == 9 ? "Removed from the lobby by the host."
                                      : why == 2 ? "An event is running. You can join when it ends."
                                               : why == 4 ? "The host is running an older lobby without mod streaming. Ask the host to update."
                                                          : "The game is full.");
                }
                return;
            } else if (kind == K_CHAT) {
                const uint32_t serial = r.u32(); const uint8_t slot = static_cast<uint8_t>(r.u8());
                const std::string text = clean_chat(r.str());
                if (!d.welcomed || sender != 0 || !r.ok || r.p != r.e || text.empty() || (slot >= kMaxPlayers && slot != kSystemChat)) continue;
                std::string who;
                for (const auto &pl : d.lobby_players) if (pl.id == slot) who = pl.name;
                d.add_chat(serial, slot, std::move(who), text);
            } else if (kind == K_EVENING) {
                const uint32_t serial = r.u32();
                const auto page = static_cast<uint8_t>(r.u8()), pages = static_cast<uint8_t>(r.u8());
                std::vector<uint8_t> whole;
                const auto offered = d.evening.state.choices;
                if (!d.lobby_received || sender != 0 || !r.ok || serial == d.evening_serial || r.p == r.e) continue;
                if (!d.evening_pages.take(serial, page, pages, r.p, static_cast<size_t>(r.e - r.p), whole) || !eve::decode(whole.data(), whole.size(), d.evening.state)) continue;
                d.evening_serial = serial; d.vote_next = 0;
                if (!(offered == d.evening.state.choices)) d.my_vote = eve::kNoVote;
            } else if (kind == K_LIVE) {
                Impl::Live next;
                next.event = r.u32(); next.cars = static_cast<uint8_t>(r.u8()); next.laps = static_cast<uint8_t>(r.u8());
                const size_t count = r.u8();
                if (!d.lobby_received || sender != 0 || !r.ok || count > kLiveRows || in_event_) continue;
                for (size_t i = 0; i < count; ++i) {
                    game_frontend::Evening::Car car; car.name = r.str(); car.laps = static_cast<int>(r.u8());
                    const auto state = static_cast<EventFinishState>(r.u8());
                    car.finished = state == EventFinishState::Finished; car.out = !car.finished && state != EventFinishState::Active;
                    next.rows.push_back(std::move(car));
                }
                if (r.ok && r.p == r.e) d.live = std::move(next);
            } else if (kind == K_SUCCESSION) {
                Succession next;
                if (!d.lobby_received || sender != 0 || !get_succession(r, next)) continue;
                d.succession = std::move(next);
                if (!d.succession.now) continue;
                if (in_event_) d.note_stopped_race();
                d.begin_move(false);
                if (in_event_) { d.abort_requested = true; session_abort_event(); }
                return;
            } else if (kind == K_KICK) {
                d.last_error = r.p != r.e ? r.str() : "The host closed the game.";
                for (auto &kv : d.puppet_cars) netplay_car::set_puppet(kv.second, false);
                d.puppet_cars.clear(); d.remote.clear(); d.shown.clear();
                if (in_event_) { d.abort_requested = true; session_abort_event(); }
                d.pending_start = false; d.role = Impl::Role::None; d.close_game(); d.lobby_players.clear(); d.reset_lobby_rx(); d.sync_voice();
                if (overlay_menu_open() || !in_event_) overlay_show_online();
                return;
            } else if (kind == K_LOBBY) {
                if (!d.welcomed || sender != 0) continue;
                const uint32_t stamp = r.u32();
                const uint32_t lobby_event_id = r.u32();
                const auto phase_flags = r.u8();
                const auto phase = phase_flags & 0x3f;
                std::string event = r.str();
                const uint32_t remote_ai = r.u8(); // all cars together (0 = players only, 1..kAiFillToMax, kAiGameDefault)
                uint8_t total_players = 0, page = 0, pages = 0;
                std::vector<LobbyPlayer> page_players;
                if (!r.ok || phase > P_DONE || remote_ai > static_cast<uint32_t>(LobbyInvariants::kAiGameDefault) ||
                    !get_lobby_players_page(r, total_players, page, pages, page_players)) continue;
                std::string track = r.str(); const uint8_t rules = r.u8(); const uint8_t capacity = r.u8();
                uint8_t tune[netplay_hooks::TuneCount]; for (uint8_t &q : tune) q = (uint8_t)r.u8();
                maps::Offer remote;
                uint8_t remote_preset = mutator::PRESET_STANDARD;
                match_rules::Rules remote_rules{};
                if (r.p != r.e) {
                    remote.hash = r.str(); remote.size = r.u32(); remote.title = r.str();
                    if (r.p != r.e) remote_preset = static_cast<uint8_t>(r.u8());
                    if (r.p != r.e) remote_rules = get_rules(r);
                }
                if (!r.ok || r.p != r.e || !remote.valid() || remote_preset >= mutator::preset_count() || capacity < total_players || capacity > kMaxPlayers) continue;
                if (d.lobby_received && static_cast<int32_t>(stamp - d.last_host_ts) < 0) continue;
                std::vector<LobbyPlayer> players;
                if (pages == 1) {
                    players = std::move(page_players);
                } else {
                    if (d.lobby_rx_ts && static_cast<int32_t>(stamp - d.lobby_rx_ts) < 0) continue;
                    if (d.lobby_rx_ts != stamp || d.lobby_rx_total != total_players || d.lobby_rx_pages.size() != pages) {
                        d.lobby_rx_ts = stamp;
                        d.lobby_rx_total = total_players;
                        d.lobby_rx_pages_mask = 0;
                        d.lobby_rx_pages.assign(pages, {});
                    }
                    d.lobby_rx_pages[page] = std::move(page_players);
                    d.lobby_rx_pages_mask |= (1u << page);
                    const uint32_t all_pages = (1u << pages) - 1u;
                    if (d.lobby_rx_pages_mask != all_pages) continue;
                    players.reserve(total_players);
                    for (auto &pg : d.lobby_rx_pages)
                        for (auto &pl : pg) players.push_back(std::move(pl));
                    d.reset_lobby_rx();
                }
                bool seen[kMaxPlayers] = {};
                bool players_ok = players.size() == total_players;
                for (const auto &pl : players) {
                    if (pl.id >= kMaxPlayers || seen[pl.id]) { players_ok = false; break; }
                    seen[pl.id] = true;
                }
                if (!players_ok || !seen[0] || !seen[d.my_id]) continue;
                if (!d.lobby_received || stamp != d.last_host_ts) d.host_activity.heard();
                if (remote.hash != d.maps.offer.hash) {
                    if (in_event_ || d.pending_start) continue;
                    d.guest_ready = false;
                    std::string error;
                    if (!d.maps.receive_offer(d.map_directory(), remote, error)) {
                        d.maps.clear();
                        d.last_error = "Host map unavailable: " + error;
                        d.status = d.last_error;
                        d.last_hb = 0;
                        continue;
                    }
                    d.maps.last_progress = now_us();
                    d.last_hb = 0;
                }
                d.last_host_ts = stamp;
                d.host_clock.anchor(stamp, static_cast<uint32_t>(t / 1000));
                d.host_phase = (uint8_t)phase;
                if (!in_event_ && !d.pending_start && lobby_event_id >= d.event_id) {
                    if (phase_flags & 0x80) {
                        if (d.waiting_event != lobby_event_id)
                            std::fprintf(stderr, "[netplay] joined lobby for next event during event %u\n", lobby_event_id);
                        d.event_id = d.waiting_event = lobby_event_id;
                    } else if (!(phase_flags & 0x40)) {
                        // Once the host is back in its lobby, a delayed START
                        // for that event must never launch a race on this guest.
                        d.event_id = lobby_event_id;
                        d.waiting_event = 0;
                    }
                }
                d.lobby_capacity = capacity;
                d.lobby_players = std::move(players);
                if (!in_event_ && !d.pending_start) d.swap_missing_car();
                d.lobby_event = std::move(event);
                d.lobby_track = std::move(track);
                d.lobby_gametype_preset = remote_preset;
                d.lobby_ai_count = static_cast<int>(remote_ai);
                d.lobby_match = remote_rules;
                if (!in_event_ && !d.pending_start) {
                    d.rules = rules;
                    for (int i = 0; i < netplay_hooks::TuneCount; ++i)
                        d.tuning[i] = std::clamp(tune[i], netplay_hooks::tune_ranges[i].lo, netplay_hooks::tune_ranges[i].hi);
                }
                if (!d.lobby_received) {
                    d.lobby_received = true;
                    d.status = "Connected";
                    d.ensure_defaults();
                    d.sync_voice();
                    std::fprintf(stderr, "[netplay] connected, player %u (via %s)\n", d.my_id, sockaddr_text(from).c_str());
                }
                if (!d.remembered && d.join_secret.size() == 32) {
                    d.remembered = true;
                    for (const LobbyPlayer &player : d.lobby_players)
                        if (player.id == 0) { d.remember(player.name, d.join_secret); break; }
                }
            } else if (kind == K_MAP_CHUNK) {
                if (!d.lobby_received || sender != 0 || d.maps.offer.hash == d.maps.verified) continue;
                const auto hash = r.str(); const auto index = r.u32();
                if (!r.ok || hash != d.maps.offer.hash) continue;
                std::string error;
                if (d.maps.download.accept(index, r.p, size_t(r.e - r.p), error)) {
                    d.maps.last_progress = now_us();
                    if (d.maps.download.complete() && d.maps.finish_download(error)) d.last_hb = 0;
                }
                if (!error.empty()) {
                    d.maps.clear();
                    d.guest_ready = false;
                    d.last_error = "Host map download failed: " + error + " Returned cleanly to lobby.";
                    d.status = d.last_error;
                    d.last_hb = 0;
                    continue;
                }
            } else if (kind == mod_stream::wire::K_MOD_MANIFEST) {
                if (!d.welcomed || sender != 0 || in_event_ || d.pending_start) continue;
                mod_stream::SessionManifest remote_manifest;
                if (!mod_stream::get_manifest(r, remote_manifest)) {
                    d.guest_ready = false;
                    d.last_error = "Host sent an invalid mod manifest. Returned cleanly to lobby.";
                    d.status = d.last_error;
                    d.send_guest_mod_status("", "", 0, 0, 0, true, d.last_error);
                    continue;
                }
                d.guest_mods.set_map_validator([](const std::filesystem::path &archive, std::string &err) {
                    return static_cast<bool>(eod::vfs::inspect_map(archive, err));
                });
                d.guest_mods.set_package_store({eod::mods::has_session_package, eod::mods::install_session_package});
                d.guest_mods.set_package_source([](const std::string &sha, uint64_t size, const std::filesystem::path &to) { return workshop::service().fetch_package(sha, size, to); });
                std::string mod_err;
                const bool ok = d.guest_mods.apply_manifest(d.mods_root(), remote_manifest, t, mod_err);
                if (!ok) {
                    d.guest_ready = false;
                    d.last_error = mod_err;
                    d.status = mod_err;
                    d.send_guest_mod_status("", "", 0, 0, 0, true, mod_err);
                    continue;
                }
                if (d.guest_mods.ready()) {
                    d.apply_guest_completed_mods();
                } else {
                    d.guest_ready = false;
                }
                const auto p = d.guest_mods.progress();
                d.send_guest_mod_status(d.guest_mods.verified_manifest_hash(), d.guest_mods.active_download_hash(),
                                        static_cast<uint8_t>(p.percent()),
                                        static_cast<uint32_t>(p.bytes_received),
                                        static_cast<uint32_t>(p.bytes_total), false, "");
                d.last_hb = 0;
            } else if (kind == mod_stream::wire::K_MOD_CHUNK) {
                if (!d.welcomed || sender != 0 || in_event_ || d.pending_start) continue;
                std::string hash; uint32_t index = 0; const uint8_t *chunk_data = nullptr; size_t chunk_len = 0;
                if (!mod_stream::get_mod_chunk(r, hash, index, chunk_data, chunk_len)) continue;
                d.guest_mods.accept_chunk(hash, index, chunk_data, chunk_len, t,
                    [&](const std::string &vh, const std::string &ah, uint8_t pct,
                        uint32_t rx, uint32_t total, bool failed, const std::string &err) {
                        d.send_guest_mod_status(vh, ah, pct, rx, total, failed, err);
                    });
                if (d.guest_mods.failed()) {
                    d.guest_ready = false;
                    d.last_error = d.guest_mods.last_error();
                    d.status = d.last_error;
                    d.last_hb = 0;
                } else if (d.guest_mods.ready()) {
                    d.apply_guest_completed_mods();
                    d.last_hb = 0;
                }
            } else if (kind == mod_stream::wire::K_MOD_SKIP) {
                if (!d.welcomed || sender != 0) continue;
                bool skipped = false; std::string reason;
                if (!mod_stream::get_mod_skip(r, skipped, reason)) continue;
                d.guest_mods.set_skipped_by_host(skipped);
                if (skipped) {
                    d.guest_ready = false;
                    d.status = reason.empty() ? "Waiting in lobby while mod downloads finish." : reason;
                }
            } else if (kind == K_START) {
                if (!d.lobby_received || sender != 0) continue;
                uint32_t id = r.u32(); std::string ev = r.str(); uint32_t seed = r.u32(); std::string tr = r.str(); uint8_t rules = r.u8();
                uint8_t tune[netplay_hooks::TuneCount]; for (uint8_t &q : tune) q = (uint8_t)r.u8();
                SlotMask participants;
                const bool participants_ok = get_slot_mask(r, participants);
                const auto event_map = r.p == r.e ? std::string() : r.str();
                const uint32_t has_mutator_byte = r.p == r.e ? 0u : r.u8();
                const uint32_t start_ai_byte = r.p == r.e ? LobbyInvariants::kStartAiLegacyFallback : r.u8();
                const match_rules::Rules start_rules = r.p == r.e ? match_rules::Rules{} : get_rules(r);
                SlotMask rears;
                const bool rears_ok = r.p == r.e || get_slot_mask(r, rears);
                const bool behind = rears_ok && slot_in(rears, d.my_id) && id >= d.event_id && !in_event_ && !d.pending_start;
                if (participants_ok && rears_ok && r.ok && r.p == r.e && has_mutator_byte <= 1u && valid_start_ai_byte(start_ai_byte) && event_map == d.maps.verified && event_map == d.maps.offer.hash && ((id > d.event_id && slot_in(participants, d.my_id)) || (id == d.watch_wanted && !in_event_ && !d.pending_start) || behind)) {
                    d.spectator = id == d.watch_wanted || behind; d.watch_wanted = 0;
                    if (!event_map.empty()) {
                        const auto map = eod::vfs::active_map();
                        auto *arena = map ? session_catalog::track_for_arena(map->base_arena) : nullptr;
                        if (!arena || arena->name != tr || arena->human_battle_contest.empty() ||
                            arena->human_battle_contest != ev) {
                            d.fail_guest_join("The host map and its Battle event do not match.");
                            return;
                        }
                    }
                    d.event_guest_mask = participants;
                    d.waiting_event = 0;
                    d.ensure_defaults();
                    for (int i = 0; i < netplay_hooks::TuneCount; ++i) d.tuning[i] = std::clamp(tune[i], netplay_hooks::tune_ranges[i].lo, netplay_hooks::tune_ranges[i].hi);
                    d.rules = rules; d.event_id = id; d.event_name = ev; d.pending_start = true; d.start_info = {ev, tr, id, seed, d.my_vehicle, false};
                    // Who only watches sits in the host's seat, so the game must build the host's car there.
                    if (d.spectator)
                        for (const auto &p : d.lobby_players) if (p.id == 0 && session_catalog::online_vehicle_is_drivable(p.vehicle)) d.start_info.car = p.vehicle;
                    d.event_ai_count = resolve_guest_start_ai_count(
                        start_ai_byte, d.event_name == session_catalog::kHumanBattle,
                        d.lobby_ai_count, participants);
                    d.event_has_mutator = (has_mutator_byte != 0);
                    d.event_match = start_rules;
                    d.mutator_applied_event = 0;
                    if (!d.event_has_mutator) mutator::engine().clear_config();
                    d.have_track = false; d.have_roster = false; d.go = false; d.grid_event = d.applied_grid_event = 0; d.initial_grid.clear(); d.reset_grid_rx(); d.reset_battle_rx(); d.reset_results_rx(); d.grid_acks.clear(); d.car_done = false; d.loaded_sent = false; d.my_phase = P_LOBBY;
                    if (overlay_menu_open()) overlay_toggle();
                }
            } else if (kind == K_TRACK) {
                if (sender != 0) continue;
                uint32_t id = r.u32(); std::string tr = r.str();
                if (r.ok && r.p == r.e && id == d.event_id) { d.track = tr; d.have_track = true; }
            } else if (kind == K_ROSTER) {
                if (sender != 0) continue;
                uint32_t id = r.u32(); uint32_t n = r.u8(); std::vector<RosterSlot> v;
                if (n == 0 || n > kMaxPlayers) continue;
                v.reserve(n);
                for (uint32_t i = 0; i < n && r.ok; ++i) { RosterSlot s; s.driver = r.u32(); s.vehicle = r.u32(); s.owner = (uint8_t)r.u8(); s.rear = (uint8_t)r.u8(); v.push_back(s); }
                if (r.ok && r.p == r.e && id == d.event_id && !d.have_roster && validate_guest_roster(v, d.spectator ? 0 : d.my_id, d.spectator)) { d.roster = std::move(v); d.have_roster = true; }
            } else if (kind == K_GRID) {
                if (sender != 0) continue;
                uint32_t id = 0; uint8_t total_cars = 0, page = 0, pages = 0;
                std::vector<std::pair<uint8_t, netplay_car::State>> page_cars;
                if (!get_grid_page(r, id, total_cars, page, pages, page_cars)) continue;
                if (id == d.event_id && !d.go && d.applied_grid_event != id && d.grid_event != id) {
                    if (d.grid_rx_event != id || d.grid_rx_total != total_cars) {
                        d.grid_rx_event = id;
                        d.grid_rx_total = total_cars;
                        d.grid_rx_buf.assign(total_cars, {});
                        d.grid_rx_mask.reset();
                    }
                    for (const auto &entry : page_cars) {
                        d.grid_rx_buf[entry.first] = entry.second;
                        slot_set(d.grid_rx_mask, entry.first);
                    }
                    if (d.grid_rx_mask.count() == total_cars) {
                        d.initial_grid = std::move(d.grid_rx_buf);
                        d.grid_event = id;
                        d.reset_grid_rx();
                    }
                }
                // A duplicate GRID can mean the ACK was lost. Never reapply it.
                if (id == d.event_id && d.applied_grid_event == id) {
                    Writer ack; ack.u32(id); d.send_to(d.host_addr, K_GRID_ACK, d.my_id, ack);
                }
            } else if (kind == K_MUTATOR_CONFIG) {
                const uint32_t id = r.u32();
                mutator::GametypeConfig cfg;
                if (r.ok && mutator::get_mutator_config(r, cfg) && r.p == r.e) {
                    if (id == 0 && !in_event_) {
                        // Pre-start lobby draft sync from Host -> Guest
                        d.has_host_mutator_draft = true;
                        Impl::populate_draft_from_config(d.host_mutator_draft, cfg, d.lobby_gametype_preset);
                    } else if (id == d.event_id && d.event_has_mutator) {
                        if (d.mutator_applied_event != id) {
                            mutator::engine().set_config(cfg);
                            d.mutator_applied_event = id;
                        }
                        Writer ack; ack.u32(id); d.send_to(d.host_addr, K_MUTATOR_CONFIG_ACK, d.my_id, ack);
                    }
                }
            } else if (kind == K_MUTATOR_ROUND) {
                const uint32_t id = r.u32();
                mutator::RoundPacket pkt;
                if (r.ok && id == d.event_id && in_event_ && d.bound && d.go &&
                    mutator::get_mutator_round(r, pkt) && r.p == r.e) {
                    const uint8_t prev_warp = mutator::engine().warp_gen();
                    if (mutator::engine().apply_remote_round(pkt, d.tick) && pkt.warp_gen != prev_warp) {
                        // Invalidate pre-warp impact checkpoints & puppet buffers
                        d.predicted_impact_at = 0;
                        d.impact_applied = d.impact_received;
                        for (auto &kv : d.remote) kv.second.reset();
                        d.shown.clear();
                    }
                    Writer ack; ack.u32(id); ack.u32(pkt.round_serial);
                    d.send_to(d.host_addr, K_MUTATOR_ROUND_ACK, d.my_id, ack);
                }
            } else if (kind == K_MATCH) {
                const uint32_t id = r.u32();
                if (r.ok && id == d.event_id && in_event_ && d.bound && d.go) match_control::receive(r);
            } else if (kind == K_MUTATOR_TRIGGER) {
                const uint32_t id = r.u32();
                mutator::TriggerSyncPacket pkt;
                if (r.ok && id == d.event_id && in_event_ && d.bound && d.go &&
                    mutator::get_mutator_triggers(r, pkt) && r.p == r.e) {
                    mutator::engine().apply_remote_triggers(pkt);
                }
            } else if (kind == K_GO) {
                uint32_t id = r.u32();
                if (r.ok && id == d.event_id && d.applied_grid_event == id &&
                    (!d.event_has_mutator || d.mutator_applied_event == id) && !d.go) {
                    if (d.spectator) { d.watch_tick = r.u32(); d.watch_clock = r.f32(); }
                    d.go = r.ok && (!d.spectator || std::isfinite(d.watch_clock));
                }
            } else if (kind == K_END) {
                uint32_t id = r.u32();
                if (r.ok && id == d.event_id && d.pending_start) {
                    d.pending_start = false;
                    d.status = "Back in the lobby";
                    overlay_show_online();
                } else if (r.ok && id == d.event_id && in_event_) {
                    d.strip = "Returning to lobby...";
                    if (in_event_) { d.abort_requested = true; session_abort_event(); }
                }
            } else if (kind == K_RESULT_CLOCK) {
                const uint32_t sent = r.u32(), host = r.u32();
                if (r.ok && r.p == r.e && d.last_clock_probe && sent == uint32_t(d.last_clock_probe / 1000))
                    d.host_clock.observe(sent, static_cast<uint32_t>(t / 1000), host);
            } else if (kind == K_FINISH_COUNTDOWN) {
                const uint32_t id = r.u32();
                const uint64_t remaining = r.u16() * 1000ull;
                if (!r.ok || r.p != r.e || id != d.event_id || !in_event_ || !d.bound || !d.go ||
                    d.abort_requested || d.result_event == id ||
                    (d.completion_mode != EventCompletionMode::Race && d.completion_mode != EventCompletionMode::Native) ||
                    remaining > EventCompletion::kCountdownUs) continue;
                const uint64_t deadline = t + remaining;
                if (!d.finish_countdown || deadline < d.finish_countdown) d.finish_countdown = deadline;
            } else if (kind == K_EVENT_RESULTS) {
                const uint32_t id = r.u32(), end_ms = r.u32();
                const auto votes = static_cast<uint8_t>(r.u8()), needed = static_cast<uint8_t>(r.u8());
                if (!r.ok || id != d.event_id || !in_event_ || !d.bound || !d.go || d.abort_requested) continue;
                // A late retry shares the host's return deadline. A guest that
                // missed the entire presentation still gets a brief results view.
                const int32_t left_ms = static_cast<int32_t>(end_ms - d.host_clock.host_ms(static_cast<uint32_t>(t / 1000)));
                const uint64_t end = t + std::clamp<int64_t>(int64_t(left_ms) * 1000, kReturningUs, kResultsLeadUs + kResultsDisplayUs);
                d.skip_votes = votes; d.skip_needed = needed;
                if (d.result_event == id) {   // everybody skipped: the host closes the results early
                    if (d.result_until && end < d.result_until) d.result_until = end;
                    continue;
                }
                uint8_t total_rows = 0, page = 0, pages = 0;
                std::vector<EventResultRow> page_rows;
                if (!get_event_results_page(r, total_rows, page, pages, page_rows)) continue;
                std::vector<EventResultRow> rows;
                if (pages == 1) {
                    rows = std::move(page_rows);
                } else {
                    if (d.results_rx_event != id || d.results_rx_total != total_rows || d.results_rx_pages.size() != pages) {
                        d.results_rx_event = id;
                        d.results_rx_total = total_rows;
                        d.results_rx_pages_mask = 0;
                        d.results_rx_pages.assign(pages, {});
                    }
                    d.results_rx_pages[page] = std::move(page_rows);
                    d.results_rx_pages_mask |= (1u << page);
                    if (d.results_rx_pages_mask != ((1u << pages) - 1u)) continue;
                    rows.reserve(total_rows);
                    for (auto &pg : d.results_rx_pages)
                        for (auto &row : pg) rows.push_back(std::move(row));
                    d.reset_results_rx();
                }
                if (!validate_assembled_event_results(rows)) continue;
                bool valid = true;
                for (const auto &row : rows) {
                    valid &= row.slot < d.roster.size();
                    if (row.state == EventFinishState::Finished) valid &= d.completion_mode == EventCompletionMode::Race;
                    if (row.state == EventFinishState::Survivor) valid &= d.completion_mode == EventCompletionMode::Derby || d.completion_mode == EventCompletionMode::LastMan;
                    if (row.state == EventFinishState::Eliminated) valid &= d.completion_mode == EventCompletionMode::LastMan || d.completion_mode == EventCompletionMode::Derby;
                    if (row.state == EventFinishState::Completed) valid &= d.completion_mode == EventCompletionMode::Native;
                    if (row.state == EventFinishState::BattleScore) valid &= d.completion_mode == EventCompletionMode::Battle;
                    if (d.completion_mode == EventCompletionMode::Battle)
                        valid &= row.state == EventFinishState::BattleScore || row.state == EventFinishState::Withdrawn ||
                                 row.state == EventFinishState::Disconnected;
                }
                if (!valid || rows.size() != d.roster.size()) continue;
                d.result_rows = std::move(rows);
                d.result_event = id;
                d.result_until = end;
                d.log_motion(t, true);
                d.finish_countdown = 0;
                std::fprintf(stderr, "[netplay] event %u standings received (%zu entries)\n", id, d.result_rows.size());
                trace_result_rows(d.result_rows);
            } else if (kind == K_STANDINGS) {
                const uint32_t id = r.u32(), serial = r.u32();
                std::vector<Standing> cars;
                if (!r.ok || id != d.event_id || !in_event_ || !d.bound || !d.go || !d.ranks_on_track() ||
                    static_cast<int32_t>(serial - d.standings_serial) <= 0 || !get_standings(r, d.roster.size(), cars)) continue;
                d.standings_serial = serial;
                d.standings = std::move(cars);
                // Who came in late has counted the laps only since then: the gauge shows the host's count.
                if (d.spectator && in_event_ && d.go) for (const auto &car : d.standings) {
                    const uint32_t driver = car.slot < battle_layout::kMaxCars ? ee_r32(battle_layout::kDriverTable + 4 * car.slot) : 0, laps = ee_r32(0x0048501C);
                    if (car.state != EventFinishState::Active || !driver || (driver & 3) || driver > EE_RAM_SIZE - 0x44 || car.laps >= laps) continue;
                    if (ee_r32(driver + 0x40) < car.laps + 1u) ee_w32(driver + 0x40, car.laps + 1u);
                }
            } else if (kind == K_TOWED || kind == K_PEDALS) {
                d.hear_chain(kind, r, sender, t, in_event_);
            } else if (kind == K_REFEREE) {
                const uint32_t id = r.u32(), tick = r.u32(), total = r.u16(), page = r.u8();
                if (!r.ok || sender != 0 || id != d.event_id || !in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until) continue;
                if (page == kBallPage) {
                    netplay_car::State s;
                    for (float &v : s.pose) v = r.f32();
                    for (float &v : s.vel) v = r.f32();
                    for (float &v : s.ang) v = r.f32();
                    if (r.ok && r.p == r.e && netplay_car::valid_state(s) && (!d.host_ball || tick > d.host_ball->first)) d.host_ball = {tick, s};
                    continue;
                }
                const size_t first = page * netplay_referee::kPageWords;
                if (first >= total || size_t(r.e - r.p) != 4 * std::min(netplay_referee::kPageWords, total - first) || d.referee_pages.size() > 32) continue;
                Impl::RefereePage in{tick, first, {}};
                while (r.p < r.e) in.words.push_back(r.u32());
                d.referee_pages.push_back(std::move(in));
            } else if (kind == K_BATTLE_STATE) {
                const uint32_t id = r.u32();
                BattleFramePage pg{};
                if (sender == 0 && id == d.event_id && in_event_ && d.bound && d.go &&
                    d.completion_mode == EventCompletionMode::Battle && !d.abort_requested && !d.result_until &&
                    get_battle_frame_page(r, d.roster.size(), pg) && pg.tick > d.received_battle.tick) {
                    if (pg.pages == 1) {
                        BattleFrame frame{};
                        frame.tick = pg.tick;
                        for (uint8_t k = 0; k < pg.count; ++k) frame.seats[pg.start + k] = pg.seats[k];
                        d.received_battle = frame;
                        d.reset_battle_rx();
                    } else if (pg.tick >= d.battle_rx_tick) {
                        if (pg.tick > d.battle_rx_tick) {
                            d.battle_rx_buf = {};
                            d.battle_rx_buf.tick = pg.tick;
                            d.battle_rx_tick = pg.tick;
                            d.battle_rx_pages_mask = 0;
                        }
                        for (uint8_t k = 0; k < pg.count; ++k) d.battle_rx_buf.seats[pg.start + k] = pg.seats[k];
                        d.battle_rx_pages_mask |= (1u << pg.page);
                        if (d.battle_rx_pages_mask == ((1u << pg.pages) - 1u)) {
                            d.received_battle = d.battle_rx_buf;
                            d.reset_battle_rx();
                        }
                    }
                }
            } else if (kind == K_CHICKEN || kind == K_CHICKEN_ACK) {
                if (sender == 0 && in_event_)
                    d.read_chicken(r, kind, d.host_chickens, d.host_addr, 0);
            } else if (kind == K_DAMAGE_DETAIL) {
                const uint32_t id = r.u32(), slot = r.u8(), revision = r.u32(), spawn = r.u32();
                if (!r.ok || sender != 0 || !in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until ||
                    id != d.event_id || slot >= d.roster.size() || !revision || spawn >= revision) continue;
                auto &shape = d.bodywork[slot];
                if (revision < shape.revision) continue;
                if (revision == shape.applied) {
                    Writer ack; ack.u32(id); ack.u8(slot); ack.u32(revision);
                    d.send_to(d.host_addr, K_DAMAGE_DETAIL_ACK, d.my_id, ack);
                } else if (revision > shape.revision) {
                    auto detail = netplay_damage::unpack(r.p, r.e - r.p);
                    if (detail.empty()) continue;
                    shape.detail = std::move(detail);
                    shape.revision = revision;
                    shape.spawn = spawn;
                }
            } else if (kind == K_IMPACT_STATE) {
                const uint32_t id = r.u32();
                uint8_t slot; uint32_t revision; netplay_car::State state;
                if (!in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until ||
                    id != d.event_id || !get_car(r, slot, revision, state) ||
                    slot != d.my_slot || revision <= d.impact_received) continue;
                const DamageFeedback feedback{r.u32(), r.f32(), r.f32()};
                const uint32_t life = d.completion_mode == EventCompletionMode::Battle ? r.u32() : 0;
                const uint32_t my_car = netplay_car::car_of_slot(slot);
                const bool stale_warp = my_car && state.warp_gen != mutator_hooks::warp_gen_for_car(my_car);
                if (sender != 0 || stale_warp || life != d.chicken_life(slot) || !r.ok || r.p != r.e || feedback.tick > revision ||
                    !(feedback.flash >= 0.f && feedback.flash <= .5f) ||
                    !(feedback.shake >= 0.f && feedback.shake <= .4f)) continue;
                d.impact_feedback = feedback;
                d.impact_received = revision;
                d.impact_state = state;
            } else if (kind == K_SNAP) {
                const uint32_t id = r.u32();
                if (!r.ok || id != d.event_id || !in_event_ || !d.bound || !d.go) continue;
                const uint32_t host_tick = r.u32(), n_cars = r.u8();
                if (sender != 0 || !r.ok || !n_cars || n_cars > d.roster.size() || size_t(r.e - r.p) != n_cars * snapshot::kCarBytes) continue;
                // The least delayed snapshots tell the truth, the rest only seem further back.
                const float lead = float(int64_t(host_tick) - int64_t(d.tick)) + std::min(d.host_clock.round_trip_ms(), 1000u) * .03f;
                d.host_lead += (lead - d.host_lead) * (lead > d.host_lead ? .3f : .02f);
                bool valid = true;
                for (uint32_t i = 0; i < n_cars; ++i, r.p += snapshot::kCarBytes) {
                    uint8_t slot; uint32_t age; netplay_car::State s;
                    if (!snapshot::decode(r.p, slot, age, s) || slot >= d.roster.size() || (d.roster[slot].owner == d.my_id && !d.spectator) || age > host_tick) {
                        valid = false;
                        break;
                    }
                    const uint32_t tick = host_tick - age;
                    if (netplay_impact_fixture::observation.started && slot < d.roster.size() &&
                        netplay_impact_fixture::pair_slot(d.roster[slot].owner) < netplay_impact_fixture::collider_count() && tick <= netplay_impact_fixture::kStartTick) continue;
                    if (d.completion_mode != EventCompletionMode::Battle || tick > d.battle.seats[slot].spawn_tick)
                        d.remote[slot].push(tick, s);
                }
                if (valid && r.ok && r.p == r.e) d.host_activity.heard();
            } else if (kind == K_VOICE) {
                const auto vr = d.voice.receive(sender, r.p, (size_t)(r.e - r.p));
                if (vr == netplay::voice::Receive::Accepted) ++d.voice_dbg_rx_ok;
                else { ++d.voice_dbg_rx_rej; d.voice_dbg_last_rej = (int)vr; }
            }
        }
    }

    // Run voice capture and playout AFTER draining incoming UDP packets so
    // newly arrived K_VOICE frames are queued before playout advances p.next.
    d.poll_design_offers(t,in_event_||d.pending_start);
    d.poll_chat(t);
    d.poll_appearance(t,in_event_||d.pending_start);
    d.poll_voice(t);
    if (std::getenv("EOD_NETPLAY_TEST_VOICE_PCM") && (std::getenv("EOD_HEADLESS") || std::getenv("EOD_MUTE"))) {
        int16_t stereo[1920]{};
        static uint64_t last = 0;
        if (t - last >= 20000) { last=t; mix_voice(stereo,960); }
    }

    if (d.role == Impl::Role::None) {
        // watching friends: ask every host the trackers know under a friend's key whether it is really hosting now
        if (d.online_on && t - d.last_probe > 1500000) {
            d.last_probe = t;
            for (auto &f : d.friends)
                for (auto &a : d.online.found("ch:" + f.secret)) {
                    Writer w; w.u32(netplay_online::join_tag(f.secret));
                    sockaddr_in to = Impl::to_sockaddr(a);
                    d.send_to(to, K_PROBE, 0, w);
                }
        }
        return;
    }
    if (d.role == Impl::Role::Host) {
        // internet: punch towards whoever registered as a joiner (opens our router for their JOIN)
        if (d.online_on && !in_event_ && t - d.last_punch > 400000) {
            d.last_punch = t;
            std::vector<netplay_online::Addr> addrs = d.online.found("joiners");
            for (auto &f : d.friends) { auto more = d.online.found("cj:" + f.secret); addrs.insert(addrs.end(), more.begin(), more.end()); }
            for (auto &a : addrs) { Writer w; sockaddr_in to = Impl::to_sockaddr(a); d.send_to(to, K_PUNCH, 0, w); }
        }
        // timeouts
        for (auto &kv : d.peers) {
            Peer &p = kv.second;
            if (p.alive && p.activity.expired(d.loading_event(in_event_))) {
                p.alive = false; d.status = p.name + " lost connection";
                d.evening.forget(p.id);
                if (p.announced) d.system_chat(p.name + " lost connection");
                std::fprintf(stderr, "[netplay] %s timed out\n", p.name.c_str());
                d.host_mods.remove_peer(p.id);
                d.release_driver(p);
            }
        }
        d.host_mods.poll_stalls(t);
        // During a race too: a late arrival's one copy can get lost, and they could neither watch nor get ready.
        if (!d.host_mods.manifest().empty() &&
            t - d.last_mod_manifest_send >= 500000) {
            d.last_mod_manifest_send = t;
            for (const auto &kv : d.peers) {
                const bool in_lobby = (!in_event_ && !d.pending_start) || kv.second.waiting_event == d.event_id;
                if (kv.second.alive && in_lobby && !d.host_mods.peer_ready_for_start(kv.first)) {
                    d.send_mod_manifest(&kv.second.addr);
                }
            }
        }
        if ((d.pending_start || in_event_) && !d.go && !d.abort_requested) {
            for (const auto &item : d.peers) {
                // The computer drives a lost player's car. Only a duel, or a race with nobody else left, ends.
                const bool others = std::any_of(d.peers.begin(), d.peers.end(), [&](const auto &kv) {
                    return kv.second.alive && kv.second.waiting_event != d.event_id && slot_in(d.event_guest_mask, kv.first); });
                if (slot_in(d.event_guest_mask, item.first) && !item.second.alive && (!others || d.human_battle())) {
                    submit({game_frontend::Command::Kind::EndEvent});
                    d.last_error = item.second.name + " left during loading. Start again with the remaining drivers.";
                    break;
                }
            }
        }
        // between races
        {
            const uint64_t now = now_us();
            eve::Facts facts;
            facts.now = now;
            facts.in_event = in_event_ || d.pending_start || d.abort_requested;
            facts.results = d.result_until != 0;
            size_t guests = 0, ready = 0;
            for (const auto &[id, p] : d.peers) if (p.alive && p.lobby_heartbeat_received) {
                ++facts.here;
                const bool racing = facts.in_event && slot_in(d.event_guest_mask, id) && p.waiting_event != d.event_id;
                if (!racing && !d.able(p)) continue;
                ++facts.people; ++guests; ready += p.ready || racing; facts.fresh += !racing;
            }
            facts.everyone_ready = guests && ready == guests;
            ++facts.here;
            // Slow players get ten seconds. After that they are in the race after this one.
            const bool all_able = d.all_peers([&](const Peer &p) { return d.able(p); });
            if (facts.in_event || d.evening.state.stage != eve::Stage::Starting) d.start_wait = 0;
            else if (!d.start_wait) d.start_wait = now;
            const bool enough_able = guests && d.start_wait && now - d.start_wait > 10000000 && !d.human_battle();
            facts.can_start = !facts.in_event && d.in_menu && !d.relay.has_joining_guest(now) && !d.human_battle_wait() && session_catalog::ready() &&
                              session_catalog::online_vehicle_is_drivable(d.my_vehicle) && (all_able || enough_able) && !d.swap_at;
            if (d.evening.state.start_at > d.capacity()) d.evening.state.start_at = static_cast<uint8_t>(std::max(eve::kLeastPeople, int(d.capacity())));
            if (!facts.in_event && session_catalog::ready()) d.follow_plan();
            switch (d.evening.step(facts)) {
            case eve::Do::StartWaiting: submit({.kind = game_frontend::Command::Kind::Start, .text = "waiting", .enabled = true}); break;
            case eve::Do::StartReal: submit({.kind = game_frontend::Command::Kind::Start, .text = "evening", .enabled = true}); break;
            case eve::Do::EndWaiting: submit({game_frontend::Command::Kind::EndEvent}); break;
            case eve::Do::Nothing: break;
            }
            d.send_evening(t);
            d.send_live(t);
        }
        // lobby state out
        // The picked track and cars decide which mods the lobby needs; picks change in many places.
        if (!in_event_ && !d.pending_start && d.needed_mods_key() != d.hosted_mods_key) d.rebuild_host_mod_manifest();
        const uint64_t period = in_event_ ? 500000 : 250000;
        if (t - d.last_lobby_send > period) {
            d.last_lobby_send = t;
            const auto lobby_list = d.make_lobby();
            const uint8_t lobby_pages = lobby_page_count(lobby_list.size());
            for (auto &kv : d.peers) {
                Peer &p = kv.second; if (!p.alive) continue;
                p.last_ts_sent = now_ms() ? now_ms() : 1;
                const bool round_active = in_event_ || d.pending_start;
                const bool waiting = round_active && p.waiting_event == d.event_id;
                for (uint8_t pg = 0; pg < lobby_pages; ++pg) {
                    Writer w;
                    d.put_lobby_page(w, lobby_list, pg, p.last_ts_sent, round_active, waiting);
                    d.send_to(p.addr, K_LOBBY, 0, w);
                }
            }
        }
        if (t - d.last_succession > (d.swap_at ? 100000u : 1000000u)) {
            d.last_succession = t;
            if (!d.swap_at) d.refresh_succession();
            d.send_succession();
            if (d.swap_at && t >= d.swap_at) { d.begin_move(false); return; }
        }
        // event flow: repeat until each guest confirms
        if (d.event_id && d.pending_start + in_event_ + (d.my_phase != P_LOBBY) > 0) {
            for (auto &kv : d.peers) {
                Peer &p = kv.second; if (!p.alive || t < p.next_flow) continue;
                // Repeats are spaced out by lobby size: a full field would otherwise flood the host's upload.
                const uint64_t crowd = 1 + static_cast<uint64_t>(d.alive_count()) / 8;
                p.next_flow = t + 40000 * crowd;
                if (!d.sees(p)) {   // left behind while loading: send them back to the lobby
                    if (p.seen_event == d.event_id && p.phase != P_LOBBY) { Writer end; end.u32(d.event_id); d.send_to(p.addr, K_END, 0, end); }
                    continue;
                }
                if (!p.got_start || p.seen_event != d.event_id) {
                    Writer w; w.u32(d.event_id); w.str(d.event_name, 40); w.u32(d.start_info.seed); w.str(d.start_info.track, 40); w.u8(d.rules); for (uint8_t q : d.tuning) w.u8(q); put_slot_mask(w, d.event_guest_mask); w.str(d.maps.offer.hash, 64); w.u8(d.event_has_mutator ? 1u : 0u); w.u8(d.event_ai_count < 0 ? 0xFFu : static_cast<uint32_t>(d.event_ai_count)); put_rules(w, d.event_match); put_slot_mask(w, d.event_rear_mask); d.send_to(p.addr, K_START, 0, w);
                }
                if (d.event_has_mutator && d.mutator_acks[p.id] != d.event_id) {
                    Writer mw; mw.u32(d.event_id); mutator::put_mutator_config(mw, mutator::engine().config());
                    d.send_to(p.addr, K_MUTATOR_CONFIG, 0, mw);
                }
                if (d.have_track && !p.got_track) { Writer w; w.u32(d.event_id); w.str(d.track, 40); d.send_to(p.addr, K_TRACK, 0, w); }
                if (d.have_roster && !p.got_roster) {
                    Writer w; w.u32(d.event_id); w.u8((uint32_t)(d.roster.size() + d.towed_cars.size()));
                    for (const auto *half : {&d.roster, &d.towed_cars}) for (auto &s : *half) { w.u32(s.driver); w.u32(s.vehicle); w.u8(s.owner); w.u8(s.rear); }
                    d.send_to(p.addr, K_ROSTER, 0, w);
                }
                if (d.grid_event == d.event_id && d.grid_acks[p.id] != d.event_id && t >= p.next_grid) {
                    p.next_grid = t + 150000 * crowd;
                    const uint8_t pages = grid_page_count(d.initial_grid.size());
                    for (uint8_t pg = 0; pg < pages; ++pg) {
                        Writer grid;
                        put_grid_page(grid, d.event_id, d.initial_grid, pg);
                        d.send_to(p.addr, K_GRID, 0, grid);
                    }
                }
                if (d.go && !p.got_go) { Writer w; w.u32(d.event_id); if (p.watching == d.event_id) { w.u32(d.tick); w.f32(native_float(kNativeRaceClock)); } d.send_to(p.addr, K_GO, 0, w); }
            }
        }
        // Replicate host-authoritative micro-round transitions & role changes reliably (10 Hz until acked)
        if (in_event_ && d.bound && d.go && d.event_has_mutator && mutator::engine().has_round_packet() &&
            t - d.last_mutator_round_send >= 100000) {
            const uint32_t serial = mutator::engine().round_serial();
            bool any_pending = false;
            for (const auto &kv : d.peers) {
                const Peer &p = kv.second;
                if (d.sees(p) && d.mutator_round_acks[p.id] < serial) {
                    any_pending = true; break;
                }
            }
            if (any_pending) {
                d.last_mutator_round_send = t;
                Writer rw; rw.u32(d.event_id); mutator::put_mutator_round(rw, mutator::engine().latest_round_packet());
                for (const auto &kv : d.peers) {
                    const Peer &p = kv.second;
                    if (d.sees(p) && d.mutator_round_acks[p.id] < serial) {
                        d.send_to(p.addr, K_MUTATOR_ROUND, 0, rw);
                    }
                }
            }
        }
        // Replicate live trigger zones, shrinking storm radius, flag carrier & chain tethers (10 Hz)
        if (in_event_ && d.bound && d.go && d.event_has_mutator &&
            mutator::engine().has_live_sync_state() && t - d.last_mutator_trigger_send >= 100000) {
            d.last_mutator_trigger_send = t;
            Writer tw; tw.u32(d.event_id);
            mutator::put_mutator_triggers(tw, mutator::engine().build_trigger_packet(d.tick));
            for (const auto &kv : d.peers) {
                const Peer &p = kv.second;
                if (d.sees(p)) {
                    d.send_to(p.addr, K_MUTATOR_TRIGGER, 0, tw);
                }
            }
        }
        // The match of a mode: rules, roles, scores (match_control.h).
        if (in_event_ && d.bound && d.go)
            for (const Writer &page : match_control::due(t)) {
                Writer w; w.u32(d.event_id); w.b.insert(w.b.end(), page.b.begin(), page.b.end());
                for (const auto &kv : d.peers) if (d.sees(kv.second)) d.send_to(kv.second.addr, K_MATCH, 0, w);
            }
        if (in_event_ && d.bound && d.go && !d.abort_requested && !d.result_until && !d.standings.empty() && t - d.last_standings_send >= 200000) {
            d.last_standings_send = t;
            Writer w; w.u32(d.event_id); w.u32(++d.standings_serial);
            put_standings(w, d.standings);
            for (const auto &kv : d.peers) if (d.sees(kv.second)) d.send_to(kv.second.addr, K_STANDINGS, 0, w);
        }
        if (in_event_ && d.result_until && !d.abort_requested) {
            d.count_skips();
            if (d.skip_votes >= d.skip_needed && d.result_until > t + kReturningUs) d.result_until = t + kReturningUs;
        }
        // Results survive teardown and are resent until each peer returns to the lobby.
        if (d.event_id && d.result_event == d.event_id && t - d.last_outcome_send >= 100000) {
            d.last_outcome_send = t;
            const uint8_t pages = event_results_page_count(d.result_rows.size());
            for (uint8_t pg = 0; pg < pages; ++pg) {
                Writer w; w.u32(d.event_id); w.u32(d.result_until ? static_cast<uint32_t>(d.result_until / 1000) : static_cast<uint32_t>(t / 1000));
                w.u8(d.skip_votes); w.u8(d.skip_needed);
                put_event_results_page(w, d.result_rows, pg);
                for (const auto &kv : d.peers) {
                    const Peer &p = kv.second;
                    if (p.alive && p.seen_event == d.event_id && p.phase != P_LOBBY)
                        d.send_to(p.addr, K_EVENT_RESULTS, 0, w);
                }
            }
        } else if (in_event_ && d.bound && !d.abort_requested && d.finish_countdown &&
                   t - d.last_outcome_send >= 100000) {
            d.last_outcome_send = t;
            const uint64_t ms = t < d.finish_countdown ? (d.finish_countdown - t) / 1000 : 0;
            Writer w; w.u32(d.event_id); w.u16(ms);
            for (const auto &kv : d.peers) if (kv.second.alive) d.send_to(kv.second.addr, K_FINISH_COUNTDOWN, 0, w);
        }
        // Manual exits and other event modes keep the original lobby acknowledgement.
        if (!in_event_ && !d.pending_start && d.event_id && d.result_event != d.event_id) {
            for (auto &kv : d.peers) {
                const Peer &p = kv.second;
                if (p.alive && p.seen_event == d.event_id && p.phase != P_LOBBY) {
                    Writer end; end.u32(d.event_id); d.send_to(p.addr, K_END, 0, end);
                }
            }
        }
        // LAN beacon
        if (!in_event_ && !std::getenv("EOD_NETPLAY_NO_LAN") && t - d.last_beacon > 1000000) {
            d.last_beacon = t;
            Writer w; w.u16(kProtocol); w.u16(d.port); w.str(d.name, 16); w.u8(1 + (uint32_t)d.alive_count());
            sockaddr_in b{}; b.sin_family = AF_INET; b.sin_addr.s_addr = htonl(INADDR_BROADCAST); b.sin_port = htons(kDiscoveryPort);
            d.send_to(b, K_BEACON, 0, w);
            sockaddr_in lo{}; lo.sin_family = AF_INET; lo.sin_addr.s_addr = htonl(INADDR_LOOPBACK); lo.sin_port = htons(kDiscoveryPort);
            d.send_to(lo, K_BEACON, 0, w);
        }
    } else if (d.role == Impl::Role::Guest) {
        if (d.lobby_received && d.maps.offer.hash != d.maps.verified) {
            if (t > d.maps.last_progress && t - d.maps.last_progress > 30000000) {
                d.maps.clear();
                d.guest_ready = false;
                d.last_error = "Host map transfer stalled. Returned cleanly to lobby.";
                d.status = d.last_error;
                d.last_hb = 0;
            } else {
                const auto window = d.maps.download.window();
                if (t >= d.maps.next_request || window.first >= d.maps.last_window + maps::window_chunks) {
                    Writer request; request.str(d.maps.offer.hash, 64); request.u32(window.first); request.u32(window.missing);
                    d.send_to(d.host_addr, K_MAP_REQUEST, d.my_id, request);
                    d.maps.last_window = window.first;
                    d.maps.next_request = t + 150000;
                }
            }
        }
        if (d.lobby_received && !in_event_ && !d.pending_start && !d.guest_mods.ready() && !d.guest_mods.failed()) {
            d.guest_mods.poll(t,
                [&](const std::string &hash, uint32_t first, uint32_t missing) {
                    Writer req;
                    mod_stream::put_mod_request(req, hash, first, missing);
                    d.send_to(d.host_addr, mod_stream::wire::K_MOD_REQUEST, d.my_id, req);
                },
                [&](const std::string &vh, const std::string &ah, uint8_t pct,
                    uint32_t rx, uint32_t total, bool failed, const std::string &err) {
                    d.send_guest_mod_status(vh, ah, pct, rx, total, failed, err);
                });
            // a package from the mod host completes here, not in K_MOD_CHUNK
            if (d.guest_mods.ready()) { d.apply_guest_completed_mods(); d.last_hb = 0; }
            else if (d.guest_mods.failed()) { d.guest_ready = false; d.status = d.last_error = d.guest_mods.last_error(); d.last_hb = 0; }
        }
        if (!d.lobby_received && d.relay.ready() && !d.targets.empty() && !GarageRelay::relayed(d.targets.front()) &&
            d.handshake_started && t - d.handshake_started >= 1500000) {
            d.targets.assign(1, d.relay.peer(1));
            d.host_addr = {};
            d.welcomed = false;
            d.handshake_started = t;
            d.last_join = 0;
            play_stats::count("join:relay_fallback");
            crash_flight_record(FlightEventKind::OnlineState, 1, "relay_fallback:direct_timeout_1.5s");
        }
        if (!d.lobby_received && d.welcomed) {
            const uint64_t deadline = d.joining_online
                ? std::min(d.handshake_started + kOnlineHandshakeTimeoutUs, d.join_started + (d.relay.active() ? kServiceAdmissionUs : kOnlineDiscoveryTimeoutUs))
                : d.join_started + kDirectJoinTimeoutUs;
            if (t >= deadline) {
                d.fail_guest_join("The host responded, but the lobby details did not arrive. Try again.");
            } else if (t - d.last_join > 400000) {
                // Reassert the admitted seat without sending a Ready heartbeat.
                d.last_join = t;
                Writer w;
                w.u16(kProtocol); w.str(d.name, 16); w.u32(d.join_tag);
                d.put_join(w, d.relay.active());
                d.send_to(d.host_addr, K_JOIN, 0, w);
            }
            return;
        }
        if (!d.welcomed && d.joining_online && d.relay.active()) {
            if (d.relay.choose_relay(t)) {
                if (d.targets.empty() || !GarageRelay::relayed(d.targets.front())) {
                    d.targets.assign(1, d.relay.peer(1));
                    d.host_addr = {};
                    play_stats::count("join:relay_fallback");
                    crash_flight_record(FlightEventKind::OnlineState, 2, "relay_fallback:choose_relay");
                }
            }
            if (!d.targets.empty()) {
                if (!d.handshake_started) d.handshake_started = t;
                d.join_note = "Room found. Joining the lobby...";
                if (t - d.last_join > 400000) {
                    d.last_join = t;
                    Writer w;
                    w.u16(kProtocol); w.str(d.name, 16); w.u32(d.join_tag);
                    d.put_join(w, true);
                    d.send_to(d.targets.front(), K_JOIN, 0, w);
                }
            }
            if (d.relay.error() == 'F' || d.relay.error() == 'U' ||
                (d.relay.error() == 'N' && t - d.join_started > 4000000) ||
                t - d.join_started >= kServiceAdmissionUs) {
                d.fail_guest_join(d.relay.error() == 'N' ? "Room not found. Check the code or ask your friend to host." :
                                  d.relay.error() == 'F' ? "The room service is full. Try again shortly." :
                                  "The room did not respond. Check your connection and try again.");
            }
            return;
        }
        if (!d.welcomed && d.joining_online) {
            // Garage Code / friend: JOIN goes to every address the rendezvous found for the host (hole punching: both sides send)
            const netplay_online::Report rep = d.online.report();
            d.route_text = d.route_description(rep);
            std::vector<sockaddr_in> cand;
            for (auto &a : d.online.found("hosts")) cand.push_back(Impl::to_sockaddr(a));
            if (!cand.empty() && cand.size() != d.targets.size()) std::fprintf(stderr, "[netplay] found %zu candidate address(es) for the host\n", cand.size());
            d.targets = cand;
            if (!d.targets.empty() && !d.handshake_started) d.handshake_started = t;
            if (t - d.last_join > 400000) {
                d.last_join = t;
                Writer w; w.u16(kProtocol); w.str(d.name, 16); w.u32(d.join_tag); d.put_join(w, false);
                for (auto &a : d.targets) d.send_to(a, K_JOIN, 0, w);
            }
            const std::string what = d.code.empty() ? "your friend's game" : "game " + d.code;
            d.join_note = !rep.stun_done ? "Looking for the best route..." : d.targets.empty() ? "Looking for " + what + "..." : "Found " + what + ", connecting...";
            const uint64_t elapsed = t - d.join_started;
            const bool handshake_timed_out = d.handshake_started &&
                (t - d.handshake_started >= kOnlineHandshakeTimeoutUs || elapsed >= kOnlineDiscoveryTimeoutUs);
            const bool discovery_timed_out = !d.handshake_started && (elapsed >= kOnlineDiscoveryTimeoutUs ||
                (elapsed >= 12000000 && rep.stun_done && !rep.internet()));
            if (handshake_timed_out || discovery_timed_out) {
                std::string message;
                if (handshake_timed_out) {
                    message = rep.symmetric ? "Lobby found, but this network could not connect directly. Try again from a different network."
                                            : "Lobby found, but the host did not respond. Try again.";
                } else if (!rep.internet()) {
                    message = "Could not reach the internet. Check your connection, then try again.";
                } else {
                    message = d.code.empty() ? "Your friend is not hosting right now. Ask them to host, then try again."
                                             : "Lobby not found. Check the Garage Code, then try again.";
                }
                std::fprintf(stderr, "[netplay] join failed: %s\n%s", message.c_str(), d.online.log_tail().c_str());
                d.fail_guest_join(std::move(message));
            }
            return;
        }
        if (!d.welcomed) {
            if (t - d.last_join > 400000) { d.last_join = t; Writer w; w.u16(kProtocol); w.str(d.name, 16); w.u32(0); d.put_join(w, false); d.send_to(d.host_addr, K_JOIN, 0, w); }
            if (t - d.join_started >= kDirectJoinTimeoutUs)
                d.fail_guest_join("Could not reach the host. Check the address and that both of you are on the same network.");
            return;
        }
        if (in_event_ && d.bound && d.go && !d.abort_requested && d.result_event != d.event_id &&
            !d.spectator && d.local_finish != EventFinishState::Active &&
            !(d.local_finish == EventFinishState::Totalled && d.predicted_impact_at) &&
            t - d.last_outcome_send >= 100000) {
            d.last_outcome_send = t;
            Writer w; w.u32(d.event_id); w.u8(static_cast<uint8_t>(d.local_finish)); w.u32(d.local_terminal_ms);
            w.u32(d.local_crossing.time_ms); w.u32(d.local_crossing.best_ms);
            d.send_to(d.host_addr, K_FINISH_STATE, d.my_id, w);
        }
        if (d.lobby_received && t - d.last_clock_probe >= 1000000) {
            d.last_clock_probe = t;
            Writer w; w.u32(static_cast<uint32_t>(t / 1000));
            d.send_to(d.host_addr, K_RESULT_CLOCK, d.my_id, w);
        }
        if (d.watch_wanted) {
            if (in_event_ || d.pending_start || d.waiting_event != d.watch_wanted || t > d.watch_until) {
                if (t > d.watch_until) d.status = "This race cannot be watched now";
                d.watch_wanted = 0;
            } else if (t >= d.watch_next_ask) {
                d.watch_next_ask = t + 400000;
                Writer w; w.u32(d.watch_wanted); w.u8(1);
                d.send_to(d.host_addr, K_WATCH, d.my_id, w);
            }
        }
        if (d.lobby_received && t >= d.vote_next) {
            d.vote_next = t + 1000000;
            Writer w; w.u32(d.evening_serial); w.u32(d.vote_event); w.u8(d.my_vote);
            d.send_to(d.host_addr, K_VOTE, d.my_id, w);
        }
        const uint64_t period = (in_event_ || d.my_phase != P_LOBBY) ? 100000 : 250000;
        if (t - d.last_hb > period) {
            d.last_hb = t;
            Writer w; w.str(d.name, 16); w.u8(d.guest_ready); w.u32(d.my_vehicle); w.str(d.my_vname, 48); w.u8(d.my_phase); w.u32(d.event_id);
            const bool at_menu = !in_event_ && !d.pending_start && d.in_menu;
            w.u8((at_menu ? 1 : 0) | (d.have_track ? 2 : 0) | (d.have_roster ? 4 : 0) | (d.go ? 8 : 0) | ((d.event_id && (d.pending_start || in_event_ || d.my_phase != P_LOBBY)) ? 16 : 0) | (d.car_done ? 32 : 0) | ((d.waiting_event && d.waiting_event == d.event_id) ? 64 : 0) | (d.skip_results ? 128 : 0));
            w.u32(d.last_host_ts);
            w.u32(++d.heartbeat_serial);
            w.u8(d.download_pct());
            w.str(d.maps.verified, 64);
            if(!in_event_&&!d.pending_start){
                auto offer=d.local_appearance.offer;
                if(offer.owner!=d.my_id||offer.vehicle!=d.my_vehicle)offer={d.my_id,0,d.my_vehicle,{},{}};
                livery::put_offer(w,offer);
            }
            d.send_to(d.host_addr, K_HEARTBEAT, d.my_id, w);
        }
        if (d.host_activity.expired(d.loading_event(in_event_))) {
            crash_context::problem("connection", {{"reason", "host stopped answering"}, {"step", d.loading_event(in_event_) ? "loading" : in_event_ ? "race" : d.lobby_received ? "lobby" : "joining"}});
            if (d.lobby_received) {     // rejoin, or gather at the next host
                if (in_event_) d.note_stopped_race();
                d.begin_move(true);
                if (in_event_) { d.abort_requested = true; session_abort_event(); }
                return;
            }
            d.last_error = "Lost connection to the host.";
            d.retryable_loss = true;
            for (auto &kv : d.puppet_cars) netplay_car::set_puppet(kv.second, false);
            d.puppet_cars.clear(); d.remote.clear(); d.shown.clear();
            if (in_event_) { d.abort_requested = true; session_abort_event(); }
            d.pending_start = false; d.role = Impl::Role::None; d.close_game(); d.lobby_players.clear(); d.reset_lobby_rx(); d.sync_voice();
            if (!in_event_) overlay_show_online();
        }
    }
}

bool Session::wait_until(const std::function<bool()> &done, int timeout_ms, const char *what) {
    const uint64_t t0 = now_us();
    d_->strip = what;
    bool ok = false;
    for (;;) {
        poll();
        if (d_->role == Impl::Role::None || d_->abort_requested) break;
        if (done()) { ok = true; break; }
        if ((int)((now_us() - t0) / 1000) > timeout_ms) break;
        if (!platform_pump()) break;
        overlay_frame();
        platform_sleep_us(4000);
    }
    d_->strip.clear();
    return ok;
}

// ====================================================================== game hooks
void Session::menu_enter() {
    d_->in_menu = true;
    if (active() && session_catalog::refresh()) d_->ensure_defaults();
    static bool once = false; if (!once) { once = true; std::fprintf(stderr, "[netplay] main menu reached\n"); }
}
void Session::menu_leave() { d_->in_menu = false; }
void Session::menu_held() { if (d_->in_menu) session_catalog::sync_added(); }  // the pad is not read while held
// The native main menu is a blocking loop with no hook to start a game from. When a lobby START is
// waiting, press the buttons that choose ACTION (the game's own single event path, which the
// online flow then drives through its native car and track screens).
uint16_t Session::menu_buttons() {
    Impl &d = *d_;
    if (netplay_hooks::title_screen && active()) return (d.inject_count++ % 12 < 3) ? 0x0008 : 0;
    if (d.in_menu && !session_catalog::ready()) { session_catalog::refresh(); d.ensure_defaults(); }
    if (d.in_menu) session_catalog::sync_added();
    // A fast rematch may be requested while the native menu is still opening.
    // Pulse Confirm until the main selection actually exits its input loop.
    if (!netplay_hooks::main_selection_active) return 0;
    // Unified PLAY Hub offline/Career launch while native Main Menu selection loop is already running:
    // pulse Confirm so port_00270C10() exits and caller 0x002A16D8 dispatches the armed transition.
    if (session_transition_pending()) {
        const uint32_t c = d.inject_count++;
        return ((c % 6) < 2) ? 0x4000 : 0;
    }
    if ((!d.pending_start && !in_event_) || d.abort_requested || d.role == Impl::Role::None) return 0;
    const uint32_t c = d.inject_count++;
    if ((c % 6) >= 2) return 0;
    StartInfo info;
    if (take_start(info) && netplay_hooks::arm) netplay_hooks::arm(info);
    return 0x4000;                             // CROSS
}
bool Session::take_start(StartInfo &out) {
    Impl &d = *d_;
    if (!d.pending_start || d.role == Impl::Role::None) return false;
    d.pending_start = false;
    out = d.start_info;
    out.rules = d.event_match;
    in_event_ = true;
    d.completion_mode = EventCompletionMode::Native;
    d.completion.reset(d.completion_mode, 0);
    d.local_finish = EventFinishState::Active;
    d.local_terminal_ms = 0;
    d.crossed.clear(); d.standings.clear(); d.standings_serial = 0; d.local_crossing = {}; d.out_order.clear();
    d.towed.clear(); d.towed_follower.reset(); d.towed_cars.clear(); d.towed_sent = 0; d.towed_next = 0; d.rear_pedals.clear(); d.rear_steer = 0;
    d.referee_sender = {}; d.referee = {}; d.referee_pages.clear(); d.ball_seen = {}; d.host_ball.reset(); d.ball_tick = d.referee_sent = 0;
    d.names_done = false; d.people_done = 0; d.told_out.reset(); d.my_vote = eve::kNoVote; d.live = {};
    d.skip_results = false; d.skip_votes = d.skip_needed = 0; d.watch_step = 0; d.watching = -1; d.motion_logged_at = 0;
    d.finish_countdown = d.result_until = d.last_outcome_send = 0;
    d.result_event = 0;
    d.reset_results_rx();
    d.mode_deadline = 0; d.stragglers_until = 0; d.cars_home = 0;
    d.result_rows.clear();
    d.name_geometry_ready = false;
    d.name_camera = {};
    names::on_world_view = nullptr;
    if (names::enabled(d.event_name, d.rules) || d.event_has_mutator) {
        names::on_world_view = [] {
            const names::Camera cam = names::read_world_camera();
            session().d_->name_camera = cam;
            auto &wc = mutator_hooks::world_camera;
            for (int i = 0; i < 3; ++i) {
                wc.position[i] = cam.position[i];
                for (int j = 0; j < 3; ++j) wc.axes[i][j] = cam.axes[i][j];
            }
            wc.horizontal_scale = cam.horizontal_scale;
            wc.vertical_scale = cam.vertical_scale;
            wc.width = cam.width;
            wc.height = cam.height;
            wc.valid = cam.width > 0.f && cam.height > 0.f;
        };
    }
    d.tag_sight = {};
    if (d.role == Impl::Role::Host) d.spectator = false;
    d.my_phase = P_STARTED; d.tick = 0; d.bound = false; d.my_slot = d.seat = -1; d.remote.clear(); d.puppet_cars.clear(); d.roster.clear(); d.have_roster = false;
    d.have_track = d.role == Impl::Role::Host ? false : false; d.strip.clear();
    std::fprintf(stderr, "[netplay] event %u '%s' starting (%s) rules=%u tuning=%u,%u,%u,%u\n", out.event_id, out.event.c_str(), out.host ? "host" : "guest",
                 d.rules, d.tuning[0], d.tuning[1], d.tuning[2], d.tuning[3]);
    return true;
}
void Session::car_chosen(uint32_t vehicle, const std::string &) {
    Impl &d = *d_;
    if (d.spectator) { d.car_done = true; d.my_phase = P_CAR_DONE; return; }  // the host's car, not the one picked here
    if (!session_catalog::online_vehicle_is_drivable(vehicle)) {
        error_ = d.last_error = "The selected vehicle cannot be driven in this online event. Choose a drivable car.";
        d.my_vehicle = 0;
        d.my_vname.clear();
        d.car_done = true;
        d.my_phase = P_CAR_DONE;
        return;
    }
    d.my_vehicle = vehicle;
    const std::string model = vehicle_name(vehicle);
    const auto paints = session_catalog::paints(model);
    const auto paint = std::find(paints.begin(), paints.end(), vehicle);
    d.my_vname = paint == paints.end() ? model : vehicle_label(model, paint - paints.begin(), paints.size(), vehicle);
    d.car_done = true; d.my_phase = P_CAR_DONE;
    std::fprintf(stderr, "[netplay] my car: %s (#%u)\n", d.my_vname.c_str(), vehicle);
}
void Session::track_chosen(const std::string &track) {
    Impl &d = *d_;
    d.track = track; d.have_track = true;
    std::fprintf(stderr, "[netplay] host picked track '%s'\n", track.c_str());
}
bool Session::wait_track(std::string &track) {
    Impl &d = *d_;
    if (!wait_until([&] { return d.have_track; }, 300000, "Waiting for the host to pick the track")) return false;
    track = d.track;
    return true;
}
std::vector<names::Tag> Session::driver_tags() {
    Impl &d = *d_;
    std::vector<names::Tag> tags;
    if (!in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until ||
        !names::enabled(d.event_name, d.rules)) return tags;
    static const bool trace = std::getenv("EOD_NETPLAY_TEST_NAMES") != nullptr;
    if (!d.name_geometry_ready) {
        d.name_occluders.load();
        d.name_geometry_ready = true;
        if (trace) std::fprintf(stderr, "[netplay-names] event=%u terrain=%zu boxes=%zu tubes=%zu\n", d.event_id,
                                d.name_occluders.terrain_count(), d.name_occluders.box_count(), d.name_occluders.tube_count());
    }
    const auto &camera = d.name_camera;
    static uint32_t traced_tick = 0;
    const bool sample = trace && (d.tick < traced_tick || d.tick - traced_tick >= 60);
    if (sample) traced_tick = d.tick;
    const uint8_t local_owner = d.spectator ? 0xFE : d.role == Impl::Role::Host ? 0 : d.my_id;
    for (size_t slot = 0; slot < d.roster.size(); ++slot) {
        const uint8_t owner = d.roster[slot].owner;
        if (owner == 0xFF || owner == local_owner) continue;
        const std::string *name = nullptr;
        if (d.role == Impl::Role::Host) {
            const auto peer = d.peers.find(owner);
            if (peer != d.peers.end() && peer->second.alive && peer->second.waiting_event != d.event_id)
                name = &peer->second.name;
        } else {
            for (const auto &driver : d.lobby_players)
                if (driver.id == owner && !driver.waiting) { name = &driver.name; break; }
        }
        const auto car = netplay_car::car_of_slot(static_cast<uint32_t>(slot));
        if (!name || !car) continue;
        const auto anchor = names::roof_anchor(car);
        names::Tag tag{};
        const bool on_screen = names::project(camera, anchor, tag);

        auto &sight = d.tag_sight[slot];
        // Stagger sightline checks across four simulation ticks while reprojecting every frame.
        if (on_screen && (!sight.known || d.tick >= sight.next_tick)) {
            const auto start = trace ? now_us() : 0;
            sight.clear = !d.name_occluders.blocked(camera.position, anchor);
            sight.known = true;
            sight.next_tick = d.tick + 1 + ((slot - d.tick - 1) & 3);
            if (trace && sample) std::fprintf(stderr, "[netplay-names] sightline_us=%llu\n",
                                               (unsigned long long)(now_us() - start));
        }
        if (sample)
            std::fprintf(stderr, "[netplay-names] event=%u tick=%u owner=%u name=%s screen=%d visible=%d x=%.3f y=%.3f distance=%.2f camera=%.2f,%.2f,%.2f anchor=%.2f,%.2f,%.2f\n",
                         d.event_id, d.tick, owner, name->c_str(), on_screen, on_screen && sight.clear, tag.x, tag.y, tag.distance,
                         camera.position[0], camera.position[1], camera.position[2], anchor[0], anchor[1], anchor[2]);
        if (on_screen && sight.clear) {
            tag.name = *name;
            tags.push_back(std::move(tag));
        }
    }
    names::deoverlap_tags(tags);
    return tags;
}

std::string Session::strip() const {
    if (in_event_ && d_->abort_requested)
        return d_->role == Impl::Role::None ? "Leaving the event..." : "Returning to the lobby...";
    if (!d_->strip.empty()) return d_->strip;
    if (!in_event_ || event_results()) return {};
    if (d_->drives_rear() && !d_->finish_countdown) return {};   // no car of his own, but he races
    if (const eve::State &s = d_->evening.state; d_->go && (s.stage == eve::Stage::Waiting || s.stage == eve::Stage::Starting)) {
        if (s.stage == eve::Stage::Starting) return "The race starts now";
        if (!s.deadline_ms) return "Waiting for players";
        const uint32_t clock = static_cast<uint32_t>(now_us() / 1000);
        const int32_t left = std::max<int32_t>(0, int32_t(s.deadline_ms - (d_->role == Impl::Role::Host ? clock : d_->host_clock.host_ms(clock))) + 999) / 1000;
        return "The race starts in 0:" + std::string(left < 10 ? "0" : "") + std::to_string(left);
    }
    const bool totalled = d_->local_finish == EventFinishState::Totalled;
    const bool finished = d_->local_finish == EventFinishState::Finished || d_->local_finish == EventFinishState::Completed;
    if (!d_->finish_countdown) {
        if (totalled) return "Totalled. Waiting for event results...";
        return finished ? "Finished. Waiting for event results..." : std::string{};
    }
    const auto now = now_us();
    const auto seconds = now < d_->finish_countdown ? (d_->finish_countdown - now + 999999) / 1000000 : 0;
    return std::string(totalled ? "Totalled. Race ends in 0:" : finished ? "Finished. Race ends in 0:" : "Finish the race in 0:") +
        (seconds < 10 ? "0" : "") + std::to_string(seconds);
}

// The one ranking of an online race. The host's: cars over the line by race time, then the others as they lie on the
// track. It replaces the order the game on each computer worked out for itself, before anything reads that.
bool Session::race_order(uint32_t *order, uint32_t cars) {
    Impl &d = *d_;
    if (!in_event_ || !d.bound || !d.go || !d.ranks_on_track() || cars != d.roster.size()) return false;
    if (d.results_official(cars)) {
        for (uint32_t i = 0; i < cars; ++i) order[i] = d.result_rows[i].slot;
        return true;
    }
    if (d.role == Impl::Role::Host) {
        SlotMask seen;
        d.standings.clear();
        for (uint32_t i = 0; i < cars; ++i) {
            const uint32_t slot = order[i];
            if (slot >= cars || seen[slot]) { d.standings.clear(); return false; }
            seen[slot] = true;
            const auto key = static_cast<uint8_t>(slot);
            auto it = d.crossed.find(key);
            Standing car = native_standing(slot, d.completion_mode);
            const auto owner = d.roster[slot].owner;
            // Another player's car crosses the line when its own computer says so.
            if (it == d.crossed.end() && car.state == EventFinishState::Finished && (owner == 0xFF || owner == 0)) it = d.crossed.emplace(key, car).first;
            if (it != d.crossed.end()) car = it->second;
            else if (car.state == EventFinishState::Finished) { car.state = EventFinishState::Active; car.time_ms = 0; }
            d.standings.push_back(car);
        }
        if (d.completion_mode == EventCompletionMode::LastMan) {
            for (const int slot : last_man::elimination_order()) d.note_out(slot);
            for (auto &car : d.standings) if (car.state == EventFinishState::Totalled) d.note_out(car.slot);
            const auto out = [&](const Standing &car) { return std::find(d.out_order.begin(), d.out_order.end(), car.slot) - d.out_order.begin(); };
            for (auto &car : d.standings) if (car.state == EventFinishState::Active && out(car) < std::ptrdiff_t(d.out_order.size())) car.state = EventFinishState::Eliminated;
            std::stable_sort(d.standings.begin(), d.standings.end(), [&](const Standing &a, const Standing &b) { return out(a) > out(b); });
        }
        rank_standings(d.standings);
    }
    if (d.standings.size() != cars) return false;
    for (uint32_t i = 0; i < cars; ++i) order[i] = d.standings[i].slot;
    return true;
}
// Places for every car, by slot. No two cars share one.
std::array<uint8_t, EventCompletion::kSlots> Session::Impl::official_places(const BattleStandings &battle) const {
    std::array<uint8_t, EventCompletion::kSlots> places{};
    std::vector<std::pair<int64_t, uint8_t>> order;   // smallest first
    std::map<int, int> native;
    std::vector<int> verdict;
    if (!standings.size() || events::running().referee == events::Referee::Trailer)   // a trailer race is won on points
        if (race_results::referee_places(verdict, static_cast<uint32_t>(roster.size())))
            for (size_t i = 0; i < verdict.size(); ++i) native[int(i)] = verdict[i] > 0 ? verdict[i] : 1000;
    std::vector<Standing> lying = standings;
    for (auto &car : lying) if (car.state == EventFinishState::Finished && completion.participates(car.slot) && completion.state(car.slot) != EventFinishState::Finished) car.state = EventFinishState::TimedOut;
    rank_standings(lying);
    for (size_t i = 0; i < roster.size(); ++i) {
        const auto slot = static_cast<uint8_t>(i);
        const auto state = completion.state(i);
        int64_t key = 0;
        switch (completion_mode) {
        case EventCompletionMode::Race:
        case EventCompletionMode::LastMan:
            key = std::find_if(lying.begin(), lying.end(), [&](const Standing &c) { return c.slot == slot; }) - lying.begin();
            if (native.count(slot)) key += int64_t(native[slot]) * 1000;
            break;
        case EventCompletionMode::Derby:   // won on points, as the screen says; without a referee the last one running wins
            key = native.count(slot) ? native[slot] : state == EventFinishState::Survivor ? -2 : state == EventFinishState::Totalled ? (int64_t(1) << 60) - int64_t(completion.observed_ms(i)) :
                  state == EventFinishState::TimedOut ? int64_t(std::clamp(native_float(netplay_car::car_of_slot(slot) + netplay_car::kDamage), 0.f, 1.f) * 1000) : int64_t(1) << 61;   // several still run: the least damaged first
            break;
        case EventCompletionMode::Battle:
            key = state == EventFinishState::BattleScore ? battle.place[i] : 1000;
            break;
        case EventCompletionMode::Native:
            key = native.count(slot) ? native[slot] : 1000;
            break;
        }
        order.push_back({key, slot});
    }
    std::stable_sort(order.begin(), order.end());
    for (size_t i = 0; i < order.size(); ++i) places[order[i].second] = static_cast<uint8_t>(i + 1);
    return places;
}
// Results, pause standings and dares read the same list.
void Session::official_results(unified_results::RaceResults &out) const {
    const Impl &d = *d_;
    if (!in_event_ || !d.bound || !d.go) return;
    // The game calls every person "player1".
    for (auto &e : out.entries)
        if (size_t(e.slot) < d.roster.size() && d.roster[e.slot].owner != 0xFF)
            if (auto who = d.driver_name_of(static_cast<uint8_t>(e.slot)); !who.empty()) e.driver = std::move(who);
    using unified_results::Status;
    std::map<int, std::pair<int, Standing>> cars;   // slot: place, state
    if (d.results_official(d.roster.size()))
        for (const auto &row : d.result_rows) cars[row.slot] = {row.rank, {row.slot, row.state, row.laps, row.time_ms, row.best_ms}};
    else
        for (const auto &car : d.standings) { const int place = static_cast<int>(cars.size()) + 1; cars[car.slot] = {place, car}; }
    if (cars.size() != out.entries.size()) return;
    for (auto &e : out.entries) {
        const auto it = cars.find(e.slot);
        if (it == cars.end()) return;
        const auto &[place, car] = it->second;
        e.place = place;
        const bool race = out.kind == unified_results::Kind::Race;
        e.status = car.state == EventFinishState::Totalled ? Status::Wrecked :
                   car.state == EventFinishState::Withdrawn || car.state == EventFinishState::Disconnected ? Status::Quit :
                   race && car.state != EventFinishState::Finished ? Status::Running : Status::Finished;
        if (!race) continue;
        e.laps = car.laps;
        e.time_s = car.time_ms ? car.time_ms / 1000.f : -1.f;
        if (car.best_ms) e.best_lap_s = car.best_ms / 1000.f;
    }
    std::stable_sort(out.entries.begin(), out.entries.end(), [](const auto &a, const auto &b) { return a.place < b.place; });
}
// The camera goes to the next car still racing, in running order, and in the end back to the player's own.
void Session::Impl::watch(int step) {
    std::vector<int> cars;
    if (my_slot >= 0) cars.push_back(my_slot);
    for (const auto &car : standings) if (car.state == EventFinishState::Active && car.slot != my_slot) cars.push_back(car.slot);
    if (standings.empty()) for (size_t i = 0; i < roster.size(); ++i) if (int(i) != my_slot && drives(i)) cars.push_back(int(i));
    const auto at = std::find(cars.begin(), cars.end(), watching < 0 ? my_slot : watching);
    if (cars.empty()) return;
    const int n = static_cast<int>(cars.size()), i = at == cars.end() ? step > 0 ? -1 : 0 : static_cast<int>(at - cars.begin());
    const int slot = cars[((i + step) % n + n) % n];
    watching = slot == my_slot ? -1 : slot;
    ee_w32(0x0048CB80 + 0x20, static_cast<uint32_t>(slot));   // the first view's car (0x1D4190)
}
// ---- between races (netplay_eve.h)
// The lobby shows the event that comes next, so everyone's mods and tracks are there in time. What the host changes by
// hand on the way goes into the plan.
void Session::Impl::follow_plan() {
    const eve::Event *next = evening.chosen();
    if (!next) { evening_applied.reset(); return; }
    if (evening_applied && !(lobby_event_now() == *evening_applied)) {
        evening.replace(lobby_event_now());
        evening_applied = lobby_event_now();
        return;
    }
    if (evening_applied && *evening_applied == *next) return;
    if (!maps.id.empty()) maps.clear();
    const eve::Event e = *next;
    track_name = e.track;
    play_mode(e.preset, e.contest);
    ai_count = e.ai; match = e.rules;
    ensure_defaults();
    rebuild_host_mod_manifest();
    evening_applied = lobby_event_now();
    if (!(*evening_applied == e)) evening.replace(*evening_applied);   // this computer does not have it: the nearest it has
}
std::vector<eve::Event> Session::Impl::other_events(const eve::Event &planned, size_t count) const {
    std::vector<eve::Event> out;
    std::vector<const session_catalog::Track *> tracks;
    for (const auto &t : session_catalog::tracks()) if (t.note.empty() && !t.events.empty()) tracks.push_back(&t);   // nothing anyone has to download first
    static std::mt19937 dice{std::random_device{}()};
    std::shuffle(tracks.begin(), tracks.end(), dice);
    for (const auto *t : tracks) {
        if (out.size() >= count) break;
        if (t->name == planned.track) continue;
        if (std::any_of(evening.state.plan.begin(), evening.state.plan.end(), [&](const auto &e) { return e.track == t->name; })) continue;
        std::vector<std::string> events;
        for (const auto &e : t->events) if (!dares::find(e) && e.size() <= 40 && e != session_catalog::kHumanBattle && e.find("Detention") == std::string::npos) events.push_back(e);   // no duel, and in Detention the host has the bus
        if (events.empty()) continue;
        const std::string contest = events[dice() % events.size()];
        if (std::any_of(out.begin(), out.end(), [&](const auto &e) { return e.contest == contest; }) && dice() % 4) continue;
        out.push_back({t->name, contest, mutator::PRESET_STANDARD, planned.ai, planned.rules});
    }
    return out;
}
void Session::Impl::evening_command(const std::string &text, uint64_t now) {
    std::istringstream words(text);
    std::string what, part;
    std::getline(words, what, ':');
    int a = -1, b = 0;
    if (std::getline(words, part, ':')) a = std::atoi(part.c_str());
    if (std::getline(words, part, ':')) b = std::atoi(part.c_str());
    auto &plan = evening.state.plan;
    const bool racing = pending_start || evening.state.stage == eve::Stage::Racing;
    // Events that are over, and the one on offer, stay where they are.
    const size_t fixed = evening.state.running ? size_t(evening.state.next) + 1 : 0;
    const bool open = a >= int(fixed) && a < int(plan.size());
    if (what == "wait") evening.wait();
    else if (what == "hold") evening.hold(now);
    else if (what == "skip") { evening.skip(now); my_vote = eve::kNoVote; }
    else if (what == "start") { if (!racing) evening.begin(now); }
    else if (what == "stop") evening.cancel();
    else if (what == "again") { evening.again(); evening.begin(now); }
    else if (what == "auto") { evening.state.auto_start = !evening.state.auto_start; evening.state.held = false; }
    else if (what == "votes") evening.state.vote = !evening.state.vote;
    else if (what == "start_at") evening.state.start_at = static_cast<uint8_t>(std::clamp(a, eve::kLeastPeople, eve::kMostPeople));
    else if (what == "clear") { if (!evening.state.running) { plan.clear(); evening.again(); } }
    else if (what == "add") { if (plan.size() < eve::kMostEvents && maps.id.empty() && !dares::find(event_pick) && !track_name.empty()) plan.push_back(lobby_event_now()); }
    else if (what == "mix") {
        if (evening.state.running) return;
        evening.again();
        plan.clear();
        for (int guard = 0; guard < 60 && int(plan.size()) < std::clamp(a, 1, int(eve::kMostEvents)); ++guard)
            for (auto &e : other_events(plan.empty() ? lobby_event_now() : plan.back(), 1))
                if (std::none_of(plan.begin(), plan.end(), [&](const auto &p) { return p.track == e.track || (p.contest == e.contest && guard < 40); })) plan.push_back(std::move(e));
    } else if (open && what == "remove") plan.erase(plan.begin() + a);
    else if (open && what == "up") { if (a > int(fixed)) std::swap(plan[a], plan[a - 1]); }
    else if (open && what == "laps") { plan[a].rules.laps = b; plan[a].rules = match_rules::clamp(plan[a].rules); }
    else if (open && what == "ai") plan[a].ai = static_cast<uint8_t>(std::clamp(b, 0, int(LobbyInvariants::kAiGameDefault)));
    last_described = 0;
}
void Session::Impl::send_evening(uint64_t t) {
    evening.state.title = lobby_name;
    if (!evening_serial || !(evening_told == evening.state)) {
        evening_told = evening.state;
        evening_blob = eve::encode(evening_told);
        ++evening_serial;
        for (auto &[id, p] : peers) p.evening_next = 0;
    }
    const size_t pages = (evening_blob.size() + eve::kPageBytes - 1) / eve::kPageBytes;
    for (auto &[id, p] : peers) {
        if (!p.alive || !p.lobby_heartbeat_received || p.evening_ack == evening_serial || t < p.evening_next) continue;
        p.evening_next = t + 250000;
        for (size_t page = 0; page < pages; ++page) {
            Writer w; w.u32(evening_serial); w.u8(uint32_t(page)); w.u8(uint32_t(pages));
            const size_t from = page * eve::kPageBytes, to = std::min(evening_blob.size(), from + eve::kPageBytes);
            w.b.insert(w.b.end(), evening_blob.begin() + long(from), evening_blob.begin() + long(to));
            send_to(p.addr, K_EVENING, 0, w);
        }
    }
}
// Who waits in the lobby sees how the race is going.
void Session::Impl::send_live(uint64_t t) {
    if (!go || !bound || t < live_next) return;
    live_next = t + 1000000;
    if (std::none_of(peers.begin(), peers.end(), [&](const auto &kv) { return kv.second.alive && kv.second.waiting_event == event_id; })) return;
    Writer w; w.u32(event_id); w.u8(uint32_t(roster.size())); w.u8(ranks_on_track() ? std::min(ee_r32(0x0048501C), 255u) : 0);
    // An event without places on the track has no order: people first, then who is still in. The list also lets them watch.
    std::vector<Standing> cars = standings;
    if (cars.empty()) {
        for (size_t i = 0; i < roster.size(); ++i) { Standing car{}; car.slot = uint8_t(i); car.state = native_outcome(uint32_t(i), completion_mode); cars.push_back(car); }
        std::stable_sort(cars.begin(), cars.end(), [&](const Standing &a, const Standing &b) {
            const auto key = [&](const Standing &c) { return (roster[c.slot].owner == 0xFF ? 2 : 0) + (c.state != EventFinishState::Active); };
            return key(a) < key(b);
        });
    }
    const size_t rows = std::min(cars.size(), kLiveRows);
    w.u8(uint32_t(rows));
    for (size_t i = 0; i < rows; ++i) { w.str(driver_name_of(cars[i].slot), kMaxResultName); w.u8(cars[i].laps); w.u8(uint32_t(cars[i].state)); }
    for (const auto &[id, p] : peers) if (p.alive && p.waiting_event == event_id) send_to(p.addr, K_LIVE, 0, w);
}
// The game gives the computer drivers new names for every race; an Eve keeps those of its first, on every screen.
void Session::Impl::keep_driver_names() {
    if (names_done || !evening.state.running) return;
    auto &names = evening.state.drivers;
    if (names.empty()) {
        if (role != Role::Host || tick < 60) return;
        for (size_t slot = 0; slot < roster.size(); ++slot) if (roster[slot].owner == 0xFF) {
            const std::string own = driver_name_of(static_cast<uint8_t>(slot)).substr(0, kMaxResultName - 3);
            std::string name = own;   // the points are kept by name
            for (int n = 2; std::find(names.begin(), names.end(), name) != names.end(); ++n) name = own + " " + std::to_string(n);
            names.push_back(std::move(name));
        }
        // and written below, like in every later race
    }
    const uint32_t info = ee_r32(0x00495D80);
    if (!info) return;
    size_t at = 0;
    for (size_t slot = 0; slot < roster.size(); ++slot) {
        if (roster[slot].owner != 0xFF) continue;
        const std::string &who = at < names.size() ? names[at] : std::string();
        ++at;
        if (who.empty()) continue;
        const uint32_t to = info + uint32_t(slot) * 0x12C + 0xB8;
        for (uint32_t i = 0; i <= who.size(); ++i) ee_w8(to + i, i < who.size() ? uint8_t(who[i]) : 0);
    }
    names_done = true;
}
void Session::Impl::report_wrecks() {
    if (role != Role::Host || evening.waiting_race() || result_until) return;
    for (size_t slot = 0; slot < roster.size(); ++slot) {
        if (roster[slot].owner == 0xFF || told_out[slot] || !completion.participates(slot)) continue;
        const auto state = completion.state(slot);
        if (state == EventFinishState::Active) continue;
        told_out[slot] = true;
        const std::string who = driver_name_of(static_cast<uint8_t>(slot));
        if (state == EventFinishState::Totalled) system_chat(who + " is wrecked");
        else if (state == EventFinishState::Eliminated) system_chat(who + " is out");
        else if (state == EventFinishState::Finished) system_chat(who + " finished");
    }
}
void Session::Impl::describe_evening(game_frontend::Evening &out, bool in_event) const {
    const eve::State &s = evening.state;
    out.stage = static_cast<game_frontend::Evening::Stage>(s.stage);
    out.running = s.running; out.held = s.held; out.auto_start = s.auto_start; out.vote = s.vote; out.waits = evening.waits();
    out.start_at = s.start_at; out.next = s.next;
    if (s.deadline_ms) {
        const uint32_t clock = static_cast<uint32_t>(now_us() / 1000);
        out.seconds_left = std::max(0.f, int32_t(s.deadline_ms - (role == Role::Host ? clock : host_clock.host_ms(clock))) / 1000.f);
    }
    const auto event = [&](const eve::Event &e) {
        const std::string mode = e.preset != mutator::PRESET_STANDARD ? std::string(mutator::preset_label(e.preset)) : special_events::plain_name(e.contest);
        return game_frontend::Evening::Event{e.track, mode, e.rules.laps, e.ai};
    };
    for (const auto &e : s.plan) out.plan.push_back(event(e));
    for (const auto &e : s.choices) out.choices.push_back(event(e));
    out.votes.assign(s.votes.begin(), s.votes.end());
    out.my_vote = my_vote < s.choices.size() ? my_vote : -1;
    std::string mine = name;
    if (role == Role::Guest) for (const auto &p : lobby_players) if (p.id == my_id) mine = p.name;
    for (const auto &row : s.table) out.table.push_back({row.name, row.person, row.person && row.name == mine, row.points, row.last, row.wins});
    if (!in_event && live.event && live.event == event_id && waiting_event == event_id) { out.live = live.rows; out.live_cars = live.cars; out.live_laps = live.laps; }
}
void Session::Impl::describe_ending(game_frontend::Ending &out) const {
    using Stage = game_frontend::Ending::Stage;
    const uint64_t now = now_us();
    out.total = static_cast<int>(roster.size());
    out.my_state = static_cast<int>(local_finish);
    if (local_crossing.time_ms) out.my_time_s = local_crossing.time_ms / 1000.f;
    const auto name_of = [&](uint8_t slot) { return driver_name_of(slot); };
    int place = 0;
    if (result_until) {
        for (const auto &row : result_rows) {
            if (row.slot == my_slot) out.my_place = row.rank;
            if (row.rank == 1) out.leader_name = row.name;
        }
    } else for (const auto &car : standings) {
        ++place;
        if (place == 1) out.leader_name = name_of(car.slot);
        if (car.slot == my_slot) out.my_place = place;
        out.still_racing += car.state == EventFinishState::Active;
    }
    if (standings.empty() && can_watch(true)) for (size_t i = 0; i < roster.size(); ++i) out.still_racing += drives(i);
    out.can_watch = can_watch(true);
    out.watching_slot = watching;
    out.watching_name = watching >= 0 ? driver_name_of(static_cast<uint8_t>(watching)) : std::string{};
    out.spectator = spectator;
    out.rear_of = drives_rear() ? rear_slot() : -1;
    out.skip_votes = skip_votes; out.skip_needed = skip_needed;
    const auto seconds = [&](uint64_t until) { return until > now ? (until - now) / 1e6f : 0.f; };
    if (abort_requested) out.stage = Stage::Returning;
    else if (result_until) {
        out.stage = result_until <= now + kReturningUs ? Stage::Returning : Stage::Results;
        out.seconds_left = seconds(result_until);
        out.next = "Back to the lobby";
    } else if (local_finish != EventFinishState::Active && !drives_rear()) {
        out.stage = Stage::IFinished;
        out.seconds_left = finish_countdown ? seconds(finish_countdown) : -1.f;
        out.next = "Results";
    } else if (finish_countdown) {
        out.stage = Stage::LeaderFinished;
        out.seconds_left = seconds(finish_countdown);
        out.next = "Results";
    }
}
// How the race looked on this computer, for reading afterwards: what a player calls jumping or shaking is in here.
void Session::Impl::log_motion(uint64_t t, bool last) {
    if (!motion_logged_at) { motion_logged_at = t; motion_watch::reset(); return; }
    if (!last && t - motion_logged_at < 10000000) return;
    motion_logged_at = t;
    uint32_t cars = 0, hops = 0, turns = 0, frozen = 0, placed = 0, worst = 0, worst_tick = 0, bad = 0, surges = 0, windows = 0;
    float surge = 0, surge_sum = 0;
    float hop = 0, turn = 0;
    for (uint32_t slot = 0; slot < roster.size(); ++slot) {
        const auto &c = motion_watch::car(slot);
        if (!c.remote) continue;
        ++cars; hops += c.hops; turns += c.turn_hops; frozen += c.frozen; placed += c.placed; bad += c.hops || c.turn_hops || c.frozen;
        if (c.worst_hop > hop) { hop = c.worst_hop; worst = slot; worst_tick = c.worst_tick; }
        turn = std::max(turn, c.worst_turn);
        surges += c.surges; windows += c.surge_steps; surge_sum += c.surge_sum; surge = std::max(surge, c.worst_surge);
    }
    float delay = 0, jitter = 0;
    for (const auto &kv : remote) { delay = std::max(delay, kv.second.delay_ticks(g_config.snapshot_buffer_ms)); jitter = std::max(jitter, kv.second.jitter()); }
    float ping = role == Role::Host ? 0.f : float(host_clock.round_trip_ms());
    if (role == Role::Host) for (const auto &kv : peers) if (kv.second.alive) ping = std::max(ping, float(kv.second.route.ms()));
    const auto clock = motion_watch::clock();
    std::fprintf(stderr, "[motion] event=%u protocol=%u track=\"%s\" mode=\"%s\" tick=%u %s cars=%u failing=%u | hop worst %.1f cm (slot %u tick %u) over limit %u | turn worst %.2f deg over limit %u | frozen %u placed %u | speed off mean %.1f%% worst %.0f%% over limit %u of %u | "
                         "steps %u late %u doubled %u skipped %u worst %.0f ms | ping %.0f ms arrival jitter %.1f steps shown behind %.1f steps clock gap %.1f steps world rate %.3f vblanks %llu\n",
                 event_id, unsigned(kProtocol), start_info.track.c_str(), start_info.event.c_str(), tick, role == Role::Host ? "host" : "guest", cars, bad, hop * 100.f, worst, worst_tick, hops, turn, turns, frozen, placed, windows ? surge_sum / windows : 0.f, surge, surges, windows,
                 clock.steps, clock.late, clock.doubled, clock.skipped, clock.worst_ms, ping, jitter, delay, host_lead, netplay_hooks::world_rate, static_cast<unsigned long long>(kernel_vblank_count()));
    motion_watch::reset();
}
bool Session::event_starting() const { return d_->pending_start; }
int Session::own_slot() const { return in_event_ ? d_->my_slot : -1; }
float Session::results_seconds_left() const { const uint64_t now = now_us(); return d_->result_until > now ? (d_->result_until - now) / 1e6f : 0.f; }
const std::vector<EventResultRow> *Session::event_results() const {
    return in_event_ && !d_->abort_requested && d_->result_until &&
           now_us() + kResultsDisplayUs >= d_->result_until ? &d_->result_rows : nullptr;
}
// The lobby's rules apply to the online event only; a lobby that is still waiting leaves the player's own settings in force.
int Session::online_rules() const { return in_event_ ? d_->rules : -1; }
const uint8_t *Session::online_tuning() const { return in_event_ ? d_->tuning : nullptr; }
bool Session::active() const { return in_event_ || d_->role != Impl::Role::None; }
bool Session::is_host() const { return d_->role == Impl::Role::Host; }
std::vector<design_offer::Target> Session::design_share_targets() const {
    std::vector<design_offer::Target> out;
    const Impl& d=*d_;if(in_event_||d.pending_start||!d.design_room_ready())return out;
    for(unsigned slot=0;slot<kMaxPlayers;++slot){
        const auto id=static_cast<uint8_t>(slot);if(id==d.design_local_id())continue;
        auto name=d.design_player_name(id);if(!name.empty())out.push_back({id,std::move(name)});
    }return out;
}
std::vector<DesignFriend> Session::design_friends() {
    auto& d=*d_;
    d.load_friends();
    std::vector<DesignFriend> result;
    for(const auto& f:d.friends) {
        if(f.secret.size()!=32||f.name.empty())continue;
        // Domain separation: the gallery never receives the rendezvous secret.
        result.push_back({f.name,eod::mods::sha256_hex("eod-livery-friend-v1:"+f.secret)});
    }
    return result;
}
bool Session::offer_design(const design_offer::Target& target,const std::string& revision,const std::string& title){
    Impl& d=*d_;const auto now=now_us();
    if(in_event_||d.pending_start||!d.design_room_ready()||d.design_player_name(target.id)!=target.name||now<d.design_next_local||d.design_pending.size()>=32)return false;
    if(++d.design_nonce==0)++d.design_nonce;
    design_offer::Offer offer{d.design_nonce,d.design_local_id(),target.id,d.design_player_name(d.design_local_id()),target.name,revision,title.substr(0,100)};
    if(!design_offer::valid(offer))return false;
    d.design_next_local=now+1000000;
    if(d.role==Impl::Role::Host)return d.enqueue_design_delivery(std::move(offer),0,now);
    d.design_pending.push_back({std::move(offer),0,now,0,true});return true;
}
bool Session::offer_local_design(const design_offer::Target& target,const std::string& revision,const std::string& package,std::string& error){
    Impl& d=*d_;const auto now=now_us();
    if(in_event_||d.pending_start||!d.design_room_ready()||d.design_player_name(target.id)!=target.name||now<d.design_next_local||d.design_pending.size()>=32||d.design_sources.size()>=2){error="The room or recipient is unavailable, or two gifts are already outstanding.";return false;}
    std::string bytes;
    if(!eod::mods::read_small_file(host_path(package),bytes,design_offer::kPackageLimit,error))return false;
    if(bytes.empty()){error="Package is empty. Export it again.";return false;}
    if(eod::mods::sha256_hex(bytes)!=revision){error="The exported package has changed. Export it again.";return false;}
    paint_library::SharedRevision verified;
    if(!paint_library::inspect_revision(package,revision,verified,error))return false;
    if(++d.design_nonce==0)++d.design_nonce;
    design_offer::Offer offer{d.design_nonce,d.design_local_id(),target.id,d.design_player_name(d.design_local_id()),target.name,revision,verified.metadata.title.substr(0,100),static_cast<uint32_t>(bytes.size())};
    if(!design_offer::valid(offer)){error="Invalid recipient or package metadata.";return false;}
    d.design_next_local=now+1000000;
    if(d.role==Impl::Role::Host){if(!d.enqueue_design_delivery(offer,0,now)){error="Room offer could not be queued.";return false;}}
    else d.design_pending.push_back({offer,0,now,0,true});
    d.design_sources.push_back({std::move(offer),std::move(bytes),now+design_offer::kTransferLifetime});return true;
}
bool Session::begin_design_download(const std::string& key){
    auto& d=*d_;if(in_event_||d.pending_start||!d.design_room_ready()||d.design_transfer.active)return false;
    for(const auto& offer:d.design_inbox.items())if(design_offer::key(offer)==key&&d.design_download.begin(offer)){
        d.design_transfer={key,{},0,offer.package_size,true,false};d.design_download_next=0;d.design_download_expires=now_us()+design_offer::kTransferLifetime;return true;
    }
    return false;
}
design_offer::TransferStatus Session::design_transfer_status() const{return d_->design_transfer;}
std::vector<design_offer::Offer> Session::design_offers() const{return d_->design_inbox.items();}
void Session::ignore_design_offer(const std::string& key){
    for(const auto& offer:d_->design_inbox.items())if(design_offer::key(offer)==key)d_->design_receipt(offer);
    d_->design_inbox.ignore(key);if(d_->design_transfer.key==key){d_->design_download={};d_->design_transfer={};}
}

uint32_t Session::remote_humans() const { return in_event_ ? static_cast<uint32_t>(d_->event_guest_mask.count()) : 0; }

void Session::mix_voice(int16_t *stereo, int frames) {
    Impl &d = *d_;
    std::lock_guard<std::mutex> lk(d.voice_mtx);
    const size_t count = std::min<size_t>(frames, d.voice_out.size() - d.voice_pos);
    if (const char *capture = std::getenv("EOD_NETPLAY_TEST_VOICE_PCM")) {
        static uint64_t samples_written = 0;
        if (count && samples_written < 48000 * 15) {
            FILE *f = std::fopen(capture, samples_written ? "ab" : "wb");
            if (f) {
                const size_t n = std::min<size_t>((size_t)frames, d.voice_out.size() - d.voice_pos);
                std::fwrite(d.voice_out.data()+d.voice_pos,sizeof(int16_t),n,f);
                samples_written += n;
                std::fclose(f);
            }
        }
    }
    d.voice_mixer.mix(stereo, frames, count ? d.voice_out.data() + d.voice_pos : nullptr,
                      count, g_config.volume, g_config.voice_volume, g_config.lower_game_during_voice);
    d.voice_pos += count;
    d.voice_dbg_mixed += (uint32_t)count;
    if (d.voice_pos >= d.voice_out.size()) {
        d.voice_out.clear();
        d.voice_pos = 0;
    }
}

std::vector<std::string> Session::speakers() const {
    const Impl &d = *d_;
    const uint64_t t = now_us();
    std::vector<std::string> out;
    if (d.role == Impl::Role::Host) {
        if (t < d.speaking_until[0]) out.push_back(d.name);
        for (const auto &kv : d.peers)
            if (kv.second.alive && kv.first < kMaxPlayers && t < d.speaking_until[kv.first])
                out.push_back(kv.second.name);
    } else if (d.role == Impl::Role::Guest && d.welcomed) {
        for (const auto &p : d.lobby_players)
            if (p.id < kMaxPlayers && t < d.speaking_until[p.id])
                out.push_back(p.name);
        if (out.empty() && d.my_id < kMaxPlayers && t < d.speaking_until[d.my_id])
            out.push_back(d.name);
    } else {
        if (t < d.speaking_until[0]) out.push_back(d.name);
    }
    return out;
}

void Session::roster_pre(uint32_t description) {
    Impl &d = *d_;
    d.content_note.clear();
    const uint32_t count = ee_r32(description + battle_layout::setup_off(0x98C));
    if (count == 0 || count > kMaxPlayers) {
        error_ = d.last_error = "The event reported an invalid starting grid size.";
        d.abort_requested = true;
        session_abort_event();
        return;
    }
    auto rec = [&](uint32_t i) { return description + 0x2C + i * 0x78; };
    if (d.role == Impl::Role::Host) {
        if (!session_catalog::online_vehicle_is_drivable(d.my_vehicle)) {
            error_ = d.last_error = "Choose a drivable car before starting.";
            d.abort_requested = true; session_abort_event(); return;
        }
        d.my_phase = P_CAR_DONE;
        // everyone needs to have picked a car before the grid is decided
        const auto chosen = [&](const Peer &p) { return p.car_done && p.seen_event == d.event_id; };
        if (!wait_until([&] { return d.all_peers([&](const Peer &p) { return p.waiting_event == d.event_id || chosen(p); }); },
                   90000, "Waiting for everyone to choose a car")) {
            if (d.abort_requested) return;
            if (!d.human_battle()) d.leave_behind(chosen);
            if (!d.guests_racing() || d.human_battle()) {
                error_ = d.last_error = "Not everyone finished choosing a car.";
                d.abort_requested = true; session_abort_event(); return;
            }
        }
        if (d.abort_requested) return;
        const uint32_t event_code = ee_r32(description + battle_layout::setup_off(0x9A4));
        const uint32_t seats = (event_code & netplay_towed::kChainRace) ? netplay_towed::chain_drivers(count) : count;
        if (seats < 1 + remote_humans()) {
            error_ = d.last_error = "This event has too few starting seats for everyone. Choose a larger event.";
            d.abort_requested = true; session_abort_event(); return;
        }
        // Reserve exactly one host seat, by native pad-zero identity. Duplicate
        // vehicle selections are valid and must not consume additional seats.
        // Events that give the humans a special chassis (Detention bus, Gauntlet hearse) seat the host on the
        // record that drives it: a filled grid repeats the host's selection on AI records with other chassis.
        uint32_t host_slot = count;
        for (int pass = 0; pass < 2 && host_slot == count; ++pass)
            for (uint32_t i = 0; i < count; ++i) {
                if (ee_r32(rec(i) + 0x68) == d.my_vehicle &&
                    (pass || special_chassis::drives(event_code, ee_r32(rec(i) + 0x6C)))) {
                    host_slot = i;
                    break;
                }
            }
        if (host_slot == count) {
            error_ = d.last_error = "The host's selected car is missing from the starting grid.";
            d.abort_requested = true; session_abort_event(); return;
        }
        if (host_slot >= seats || (d.event_rear_mask.any() && host_slot >= count / 2)) {   // the second half of a chain race is pulled: the host drives, and an odd car pulls nobody
            uint8_t a[0x78], b[0x78];
            for (uint32_t i = 0; i < 0x78; ++i) { a[i] = ee_r8(rec(0) + i); b[i] = ee_r8(rec(host_slot) + i); }
            for (uint32_t i = 0; i < 0x78; ++i) { ee_w8(rec(0) + i, b[i]); ee_w8(rec(host_slot) + i, a[i]); }
            host_slot = 0;
        }
        d.roster.assign(count, RosterSlot{});
        d.roster[host_slot].owner = 0;
        uint32_t seat = 0;
        for (auto &kv : d.peers) {
            Peer &p = kv.second; if (!p.alive || p.waiting_event == d.event_id) continue;
            while (seat < seats && d.roster[seat].owner != 0xFF) ++seat;
            if (seat == seats) { d.abort_requested = true; session_abort_event(); return; }
            uint32_t veh = p.vehicle;
            if (!session_catalog::online_vehicle_is_drivable(veh)) {
                d.content_note = p.name + " must select a drivable car installed on the host.";
                error_ = d.last_error = d.content_note; d.abort_requested = true; session_abort_event(); return;
            }
            ee_w32(rec(seat) + 0x68, veh); ee_w32(rec(seat) + 0x6C, veh);
            d.roster[seat].owner = p.id;
        }
        // Pairs, in the order they were dealt at the start; the car behind is the one its driver picked.
        if (d.event_rear_mask.any()) {
            uint8_t front = 0;
            for (auto &[id, p] : d.peers) {
                if (!p.alive) continue;
                if (!p.rear) { if (p.waiting_event != d.event_id) front = id; continue; }
                for (uint32_t i = 0; i < count / 2; ++i) if (d.roster[i].owner == front && d.roster[i].rear == 0xFF) {
                    d.roster[i].rear = id;
                    const uint32_t veh = p.vehicle, behind = seats + i;
                    if (behind < count && session_catalog::online_vehicle_is_drivable(veh)) { ee_w32(rec(behind) + 0x68, veh); ee_w32(rec(behind) + 0x6C, veh); }
                    break;
                }
            }
        }
    }
    if (d.role == Impl::Role::Guest) {
        d.my_phase = P_CAR_DONE;
        if (!wait_until([&] { return d.have_roster; }, 120000, "Waiting for the host to set the grid")) {
            if (d.abort_requested) return;
            error_ = d.last_error = "The host did not send the grid.";
            d.abort_requested = true; session_abort_event(); return;
        }
        if (d.roster.size() != count) { error_ = d.last_error = "The grid size does not match (different mods?)"; d.abort_requested = true; session_abort_event(); std::fprintf(stderr, "[netplay] roster size %zu != %u\n", d.roster.size(), count); return; }
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t drv = d.roster[i].driver, veh = d.roster[i].vehicle;
            if (d.roster[i].owner == 0xFF ? !vehicle_known(veh) :
                !session_catalog::online_vehicle_is_drivable(veh)) {
                d.content_note = "A grid vehicle is missing or a driver chose a non-drivable vehicle. Check the selected cars and installed mods.";
                error_ = d.last_error = d.content_note; d.abort_requested = true; session_abort_event(); return;
            }
            ee_w32(rec(i) + 0x68, drv); ee_w32(rec(i) + 0x6C, veh);
        }
    }
}
void Session::roster_post(uint32_t description) {
    Impl &d = *d_;
    const uint32_t count = ee_r32(description + battle_layout::setup_off(0x98C));
    if (count == 0 || count > kMaxPlayers) {
        error_ = d.last_error = "The event reported an invalid starting grid size.";
        d.abort_requested = true;
        session_abort_event();
        return;
    }
    auto rec = [&](uint32_t i) { return description + 0x2C + i * 0x78; };
    if (d.abort_requested) return;
    // 1116E0 appends one 0x56 trailer per driver for event types with the
    // trailer flag. These rows keep their native type and hitch partner.
    d.towed_cars.clear();
    if ((ee_r32(description + battle_layout::setup_off(0x9A4)) & netplay_towed::kChainRace) && d.roster.size() == count) {
        // The game made the second half of a chain race into pulled cars. They keep their type and have no driver.
        for (uint32_t i = netplay_towed::chain_drivers(count); i < count; ++i) {
            d.towed_cars.push_back(d.roster[i]);
            d.towed_cars.back().driver = ee_r32(rec(i) + 0x68); d.towed_cars.back().vehicle = ee_r32(rec(i) + 0x6C);
            ee_w8(rec(i) + 0x70, ee_r8(rec(i) + 0x70) & ~3u);
            ee_w8(rec(i) + 0x72, (uint8_t)i);
        }
        d.roster.resize(count - d.towed_cars.size());
    }
    const uint32_t drivers = static_cast<uint32_t>(d.roster.size());
    if (d.event_name == session_catalog::kHumanBattle &&
        (drivers != 2 || d.roster[0].owner == d.roster[1].owner ||
         d.roster[0].owner == 0xFF || d.roster[1].owner == 0xFF)) {
        error_ = d.last_error = "Both drivers must be connected to start a 1v1 Battle.";
        d.abort_requested = true; session_abort_event(); return;
    }
    bool trailer_grid = drivers && count == 2 * drivers && (ee_r32(description + battle_layout::setup_off(0x9A4)) & 0x800);
    for (uint32_t i = drivers; trailer_grid && i < count; ++i) {
        trailer_grid = ee_r32(rec(i)) == 0x56;
    }
    if (drivers + d.towed_cars.size() != count && !trailer_grid) {
        error_ = d.last_error = "The event changed the starting grid size. Choose another event.";
        d.abort_requested = true; session_abort_event(); return;
    }
    const uint8_t local_id = d.local_owner();
    d.my_slot = d.seat = -1;
    netplay_hooks::detention_bus_slot = -1;
    for (uint32_t i = 0; i < drivers; ++i) {
        if (d.role == Impl::Role::Host) {
            d.roster[i].driver = ee_r32(rec(i) + 0x68);
            d.roster[i].vehicle = ee_r32(rec(i) + 0x6C);
        }
        const bool mine = d.roster[i].owner == local_id;
        if (ee_r32(description + battle_layout::setup_off(0x9A4)) == kDetention && netplay_hooks::detention_bus_slot < 0 &&
            (field_plan::chosen() ? field_plan::hunted(static_cast<int>(i)) : d.roster[i].owner == 0))
            netplay_hooks::detention_bus_slot = static_cast<int>(i);
        if (mine && d.seat >= 0) {
            error_ = d.last_error = "The starting grid assigned your controller to more than one car.";
            d.abort_requested = true; session_abort_event(); return;
        }
        // 1116E0 assigns pad bits before we replace Human/AI types. The scene
        // constructor copies this byte to car+0x250; 177288 uses its low two
        // bits to populate pad -> participant. Each machine has one local pad.
        ee_w32(rec(i), mine ? 0x50 : 0x51);
        ee_w8(rec(i) + 0x70, ee_r8(rec(i) + 0x70) & ~3u);
        // 112408 swaps this native grid index by matching human driver IDs.
        // Identical cars make that machine-dependent: own the permutation here.
        ee_w8(rec(i) + 0x72, (uint8_t)i);
        if (mine) d.seat = (int)i;
    }
    if (!d.spectator) d.my_slot = d.seat;
    if (trailer_grid) {
        std::fprintf(stderr, "[netplay] native trailer grid drivers=%u trailers=%u\n", drivers, count - drivers);
    }
    if (d.seat < 0) {
        error_ = d.last_error = "The starting grid did not assign you a car.";
        d.abort_requested = true; session_abort_event(); return;
    }
    if (d.role == Impl::Role::Host) d.have_roster = true;
    std::fprintf(stderr, "[netplay] roster:");
    for (uint32_t i = 0; i < count; ++i) std::fprintf(stderr, " %u:%u/%x%s", i, ee_r32(rec(i) + 0x68), ee_r32(rec(i)), d.roster.size() > i && d.roster[i].owner != 0xFF ? "*" : "");
    std::fprintf(stderr, "\n");
}

void Session::event_ended() {
    names::on_world_view = nullptr;
    Impl &d = *d_;
    netplay_hooks::detention_bus_slot = -1;
    mutator::engine().reset_match();
    if (!in_event_) return;
    in_event_ = false;
    watch_camera::run(false, false);
    d.clear_appearance_bindings();
    d.abort_requested = false;
    d.finish_countdown = d.result_until = 0;
    if (d.native_lap_driver) {
        ee_w32(0x003CE55C, d.saved_auto_driver);
        d.native_lap_driver = false;
    }
        for (auto &kv : d.puppet_cars) netplay_car::set_puppet(kv.second, false);
        d.puppet_cars.clear(); d.remote.clear(); d.shown.clear(); d.bound = false; d.my_phase = P_DONE;
        eod_eve_set_online_slowmo_bypass(0);
    if (d.role == Impl::Role::Host && d.result_event != d.event_id) {
        Writer w; w.u32(d.event_id);
        for (auto &kv : d.peers) d.send_to(kv.second.addr, K_END, 0, w);
    }
    d.my_phase = P_LOBBY; d.go = false; d.strip.clear(); d.spectator = false; d.seat = -1;
    // Who comes back to watch the same event gets the grid again. Pages can overtake the start: the old grid must not confirm them.
    if (d.role == Impl::Role::Guest) d.grid_event = d.applied_grid_event = 0;
    for (auto &kv : d.peers) kv.second.watching = 0;
    if (d.role == Impl::Role::Host) d.evening.ended(now_us());
    d.event_guest_mask.reset();
    d.event_ai_count = -1;
    d.status = "Back in the lobby";
    d.guest_ready = false;
    std::fprintf(stderr, "[netplay] event ended\n");
    overlay_show_online();
}

void Session::race_frame() {
    Impl &d = *d_;
    if (d.bound && d.tick == 1 && std::getenv("EOD_NETPLAY_TEST_TERMINAL"))
        std::fprintf(stderr, "[netplay-test] frame gate type=%08x mode=%u quit=%u\n",
                     ee_r32(kNativeEventType), static_cast<unsigned>(d.completion_mode), ee_r32(kNativeRaceQuit));
    if (!in_event_ || !d.bound || !d.go || d.abort_requested || d.role == Impl::Role::None ||
        ee_r32(kNativeRaceQuit)) return;
    d.bind_remote_appearances();
    const uint64_t now = now_us();
    d.keep_driver_names();
    d.report_wrecks();
    if (!d.result_until) d.log_motion(now, false);
    if (const int front = d.rear_slot(); front >= 0 && d.drives(front)) {   // his own car, behind the others in the car table
        d.watch_step = 0; d.watching = front;
        for (const auto &link : d.towed) if (int(link.slot) == front) for (uint32_t k = 0; k < battle_layout::kParticipantWords; ++k)
            if (ee_r32(battle_layout::kParticipantTable + 4 * k) == link.car) {
                ee_w32(0x0048CB80 + 0x20, k);
                // His dashboard: laps, place, time and warnings (record +0xC to the name at +0xB8) are the pair's; a pulled car has none.
                if (const uint32_t info = ee_r32(0x00495D80)) for (uint32_t at = 0xC; at < 0xB8; at += 4) ee_w32(info + k * 0x12C + at, ee_r32(info + uint32_t(front) * 0x12C + at));
                break;
            }
    } else if (d.spectator && (d.watching < 0 || !d.drives(d.watching)) && !d.watch_step && now - d.watch_moved > 4000000) d.watch_step = 1;
    if (const int step = std::exchange(d.watch_step, 0)) { d.watch(step); d.watch_moved = now; }
    watch_camera::run(d.can_watch(true), d.spectator);
    if (d.result_until && now >= d.result_until) {
        session_online_event_over();  // before the cars go: a dare's place is read from them
        d.abort_requested = true;
        session_abort_event();
        return;
    }

    if (!d.result_until && d.completion_mode == EventCompletionMode::Battle) battle_frame(now);
    if (mutator_hooks::last_car_wins && d.local_finish == EventFinishState::Active && d.my_slot >= 0 && !d.spectator) {   // out for good: he may watch
        const uint32_t car = netplay_car::car_of_slot(d.my_slot);
        if (d.battle.seats[d.my_slot].dead || (car && ee_r32(car + 0x1BE8) >= 10)) { d.local_finish = EventFinishState::Totalled; d.local_terminal_ms = static_cast<uint32_t>(now / 1000); }
    }
    if (!d.result_until) test_terminal_records(d.event_id, d.tick, d.my_slot, d.roster, d.role == Impl::Role::Host);
    const bool native_end = ee_r32(kNativeRaceState) == 3;
    if (d.completion_mode != EventCompletionMode::Battle && d.local_finish == EventFinishState::Active &&
        (d.completion_mode != EventCompletionMode::Native || native_end)) {
        d.local_finish = native_outcome(d.my_slot, d.completion_mode);
        // Respawning modes can temporarily wreck an otherwise active player.
        // A special-mode vote requires the local controller's actual end flag.
        if (d.completion_mode == EventCompletionMode::Native && d.local_finish == EventFinishState::Active)
            d.local_finish = EventFinishState::Completed;
        if (d.completion_mode == EventCompletionMode::LastMan && d.local_finish == EventFinishState::Active)
            d.local_finish = d.standing_state(d.my_slot);
        if (d.local_finish != EventFinishState::Active) {
            if (d.native_lap_driver && d.local_finish == EventFinishState::Finished) {
                const auto driver = ee_r32(battle_layout::kDriverTable + 4 * d.my_slot);
                std::fprintf(stderr, "[netplay-test] native crossing event=%u slot=%d tick=%u lap=%u target=%u finished=%u\n",
                             d.event_id, d.my_slot, d.tick, ee_r32(driver + 0x40), ee_r32(0x0048501C), ee_r32(driver + 0x34));
            }
            const auto clock_ms = static_cast<uint32_t>(now / 1000);
            d.local_terminal_ms = d.role == Impl::Role::Host ? clock_ms : d.host_clock.host_ms(clock_ms);
            d.local_crossing = native_standing(d.my_slot, d.completion_mode);
        }
    }

    if (d.role == Impl::Role::Host && !d.result_until) {
        d.completion.record(d.my_slot, d.local_finish, now);
        for (size_t i = 0; i < d.roster.size(); ++i) {
            if (!d.completion.participates(i)) continue;
            const auto owner = d.roster[i].owner;
            if (owner == 0xFF) {
                d.completion.record(i, native_outcome(i, d.completion_mode), now);
            } else if (owner != 0) {
                const auto peer = d.peers.find(owner);
                if (peer == d.peers.end() || !peer->second.alive)
                    d.completion.record(i, EventFinishState::Disconnected, now);
                else if (peer->second.waiting_event == d.event_id)
                    d.completion.record(i, EventFinishState::Withdrawn, now);
                else if (d.completion_mode == EventCompletionMode::Derby && peer->second.impact_through &&
                         native_outcome(i, d.completion_mode) == EventFinishState::Totalled)
                    d.completion.record(i, EventFinishState::Totalled, now);
            }
        }
        // Native EventUpdate stores a finite event deadline, then replaces it
        // with a NaN sentinel when it expires (0x001B5EE4).
        bool mode_timeout = false;
        if (d.completion_mode != EventCompletionMode::Race) {
            const float deadline = native_float(kNativeEventDeadline);
            if (std::isfinite(deadline) && deadline > 0) d.mode_deadline = deadline;
            const float clock = native_float(kNativeRaceClock);
            mode_timeout = d.mode_deadline > 0 && clock >= d.mode_deadline;
            // Point-to-point has no clock of its own: as in any race, the first car home starts the countdown.
            if (!d.stragglers_until && netplay_referee::cars_home(ee_r32(kNativeEventType))) d.stragglers_until = now + EventCompletion::kCountdownUs;
            mode_timeout |= d.stragglers_until && now >= d.stragglers_until;
        } else if (!d.completion.deadline()) {
            // A person home starts the countdown. With only computer cars home, a damaged car must not hold the results up
            // for minutes: half a minute after the last of them crossed the line, the same countdown runs.
            if (d.crossed.size() != d.cars_home && (!d.stragglers_until || d.stragglers_until > now + EventCompletion::kCountdownUs)) { d.cars_home = d.crossed.size(); d.stragglers_until = now + 2 * EventCompletion::kCountdownUs; }
            mode_timeout = d.stragglers_until && now >= d.stragglers_until;
        } else d.stragglers_until = 0;
        // The host being out never stops the others. The referee, a real mode
        // timer or every driver being out closes the round.
        bool objective = false;
        if (d.completion_mode == EventCompletionMode::Native || d.completion_mode == EventCompletionMode::Derby) objective = events::over();
        if (d.completion_mode == EventCompletionMode::LastMan)
            for (const auto &car : d.standings) {
                d.completion.record(car.slot, car.state, now);
                objective |= car.laps && car.laps >= ee_r32(0x0048501C);
            }
        // Nobody watches the computer finish a waiting race.
        if (d.evening.waiting_race() && d.local_finish != EventFinishState::Active && !d.guests_racing()) objective = true;
        // Every person is home or out: the computer cars count as they lie, after a moment to see it.
        const bool driving = d.local_finish == EventFinishState::Active || std::any_of(d.peers.begin(), d.peers.end(), [&](const auto &kv) {
            if (!kv.second.alive || kv.second.waiting_event == d.event_id || !slot_in(d.event_guest_mask, kv.first)) return false;
            for (size_t i = 0; i < d.roster.size(); ++i) if (d.roster[i].owner == kv.first) return !d.completion.participates(i) || d.completion.state(i) == EventFinishState::Active;
            return false;
        });
        if (driving) d.people_done = 0;
        else if (!d.people_done) d.people_done = now;
        else if (d.completion_mode != EventCompletionMode::Native && d.completion_mode != EventCompletionMode::Battle && now - d.people_done > 8000000) objective = true;
        BattleStandings battle;
        const bool battle_finished = d.completion_mode == EventCompletionMode::Battle &&
                                     read_battle_standings(d.roster.size(), eligible_battle_slots(), battle);
        if (d.completion.update(now, mode_timeout, battle_finished || objective)) {
            const auto places = d.official_places(battle);
            std::vector<int> verdict;   // whole teams share a place
            if (d.completion_mode == EventCompletionMode::Native) race_results::referee_places(verdict, static_cast<uint32_t>(d.roster.size()));
            std::map<int, std::string> drivers;   // the computer drivers have names of their own
            for (auto &e : race_results::collect().entries) if (!e.driver.empty()) drivers[e.slot] = e.driver;
            for (size_t i = 0; i < d.roster.size(); ++i) {
                const auto owner = d.roster[i].owner;
                const auto peer = d.peers.find(owner);
                Standing car = native_standing(static_cast<uint32_t>(i), d.completion_mode);
                if (d.completion.participates(i)) car.state = d.completion.state(i);
                else if (const auto it = d.crossed.find(static_cast<uint8_t>(i)); it != d.crossed.end()) car = it->second;
                else if (car.state != EventFinishState::Totalled)
                    car.state = d.ranks_on_track() ? EventFinishState::TimedOut : EventFinishState::Completed;
                if (d.completion_mode == EventCompletionMode::Derby && car.state == EventFinishState::TimedOut && netplay_referee::out_of_derby(static_cast<uint32_t>(i))) car.state = EventFinishState::Eliminated;
                if (car.state == EventFinishState::Finished) { if (const auto it = d.crossed.find(static_cast<uint8_t>(i)); it != d.crossed.end()) car = it->second; }
                else car.time_ms = 0;
                std::string name = owner == 0 ? d.name :
                    owner == 0xFF ? (drivers.count(int(i)) ? drivers[int(i)] : "AI Driver " + std::to_string(i + 1)) :
                    peer != d.peers.end() ? peer->second.name : "Driver " + std::to_string(owner + 1);
                if (const auto behind = d.peers.find(d.roster[i].rear); behind != d.peers.end()) name += " + " + behind->second.name;
                d.result_rows.push_back({static_cast<uint8_t>(i), car.state, places[i], std::move(name),
                                         car.state == EventFinishState::BattleScore ? battle.points[i] : i < verdict.size() ? verdict[i] : 0, car.laps, car.time_ms, car.best_ms});
            }
            std::stable_sort(d.result_rows.begin(), d.result_rows.end(), [](const auto &left, const auto &right) {
                const auto order = [](uint8_t rank) { return rank ? rank : EventCompletion::kSlots + 1; };
                return order(left.rank) < order(right.rank);
            });
            // A referee's verdict is shared by a whole side: the cars of one side get one place and the same points.
            if (d.completion_mode == EventCompletionMode::Native) {
                const auto verdicts = d.result_rows;
                for (auto &row : d.result_rows)
                    if (row.score > 0) row.score = 1 + int(std::count_if(verdicts.begin(), verdicts.end(), [&](const auto &other) { return other.score > 0 && other.score < row.score; }));
            }
            d.finish_countdown = 0;
            d.result_event = d.event_id;
            d.result_until = now + kResultsLeadUs + kResultsDisplayUs;
            d.log_motion(now, true);
            d.last_outcome_send = 0;
            std::fprintf(stderr, "[netplay] event %u standings committed (%zu entries) ms=%u\n",
                         d.event_id, d.result_rows.size(), static_cast<uint32_t>(now / 1000));
            trace_result_rows(d.result_rows);
            std::vector<eve::Finish> finishes;
            for (const auto &row : d.result_rows) {
                const bool gone = row.state == EventFinishState::Withdrawn || row.state == EventFinishState::Disconnected;
                // A chained pair: each of the two gets the pair's place and points.
                const auto &seat = d.roster[row.slot];
                const auto behind = d.peers.find(seat.rear);
                const std::string front = behind == d.peers.end() ? row.name : d.person(seat.owner);
                const eve::Finish finish{front, seat.owner != 0xFF, gone ? 0 : row.rank, gone ? 0 : quick_eve::points_for(d.completion_mode == EventCompletionMode::Native && row.score > 0 ? int(row.score) : int(row.rank))};
                finishes.push_back(finish);
                if (behind != d.peers.end()) { finishes.push_back(finish); finishes.back().name = behind->second.name; }
                if (row.rank == 1 && !d.evening.waiting_race()) d.system_chat(row.name + " won at " + d.start_info.track);
            }
            d.evening.finished(finishes);
        } else {
            d.finish_countdown = d.stragglers_until ? (d.stragglers_until - now <= EventCompletion::kCountdownUs ? d.stragglers_until : 0) : d.completion.deadline();
        }
    }

    // RaceFrameLoop tests state 3 immediately after this frame. Each peer's
    // native controller knows only its local player, so its vote cannot end
    // the shared event. The online results timer requests the normal unwind.
    if (ee_r32(kNativeRaceState) == 3) ee_w32(kNativeRaceState, 1);
}

SlotMask Session::eligible_battle_slots() const {
    if (!in_event_ || !d_->bound || d_->completion_mode != EventCompletionMode::Battle) return SlotMask().set();
    if (d_->role != Impl::Role::Host) return {};
    SlotMask eligible;
    for (size_t i = 0; i < d_->roster.size(); ++i) {
        const uint8_t owner = d_->roster[i].owner;
        const auto peer = d_->peers.find(owner);
        if (owner == 0 || owner == 0xFF ||
            (peer != d_->peers.end() && peer->second.alive && peer->second.waiting_event != d_->event_id))
            slot_set(eligible, i);
    }
    return eligible;
}

bool Session::remote_driver_car(uint32_t car) const {
    if (!in_event_ || !car || (car & 3u) || car > EE_RAM_SIZE - 0x1C34 ||
        ee_r32(car + netplay_car::kType) != 0x51) return false;
    // The constructor copies the race description to car+0x1E0 before damage
    // setup. roster_post stamped +0x72 with the common grid seat.
    const auto slot = ee_r8(car + 0x252);
    return slot < d_->roster.size() && d_->roster[slot].owner != 0xFF &&
        d_->roster[slot].vehicle == ee_r32(car + 0x24C) && (!d_->bound || netplay_car::is_puppet(car));
}

// Native humans reach this request through the SELECT input path. The host
// alone accepts a new life and runs the track's native spawn rotation.
bool Session::battle_respawn(uint32_t master, uint32_t slot) {
    if (mutator_hooks::last_car_wins) return true;   // one life each, alone too
    Impl &d = *d_;
    if (!in_event_ || d.completion_mode != EventCompletionMode::Battle || !d.bound) return false;
    if (!d.go || d.abort_requested || d.result_until || !master || master != ee_r32(0x003CF194) ||
        master > EE_RAM_SIZE - battle_layout::kMasterSize || ee_r32(master) != battle_layout::kMasterVtable ||
        ee_r32(master + 4) != 1 || slot >= d.roster.size() || slot >= battle_layout::kCapacity) return true;
    const uint32_t record = master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride;
    if (!ee_r32(record + 4)) return true;
    if (d.role == Impl::Role::Guest) {
        if (static_cast<int>(slot) == d.my_slot && d.battle.seats[slot].dead) {
            if (!d.respawn_request)
                std::fprintf(stderr, "[netplay] Battle SELECT event=%u slot=%u death=%u\n", d.event_id, slot, d.battle.seats[slot].deaths);
            d.respawn_request = d.battle.seats[slot].deaths;
        }
        return true;
    }
    auto peer = d.peers.find(d.roster[slot].owner);
    if (peer != d.peers.end() && peer->second.alive && peer->second.waiting_event != d.event_id &&
        peer->second.battle_respawn_requested != ee_r32(record + 0x10)) return true;

    eod_battle_001671E8(); // native checks its two-second delay, then restores controls, panels and body
    if (!ee_r32(record + 4)) {
        auto &life = d.battle.seats[slot];
        if (netplay_car::read(netplay_car::car_of_slot(slot), life.spawn)) {
            life.spawn_tick = d.tick;
            if (d.chicken_flying[slot]) battle_chicken_cancel(slot);
            d.chicken_flying[slot] = 0;
            d.bodywork[slot] = {};
            d.bodywork[slot].spawn = life.spawn_tick;
            d.last_battle_state = 0;
            if (peer != d.peers.end()) {
                auto &p = peer->second;
                p.battle_respawn_requested = p.impact_through = p.impact_revision = 0;
                p.impact_feedback = {};
                p.has_latest = false;
                d.remote[slot].reset();
                d.shown.erase(slot); // the post-step puppet writer must discard its pre-respawn pose too
            }
            motion_watch::put_back(slot);
            std::fprintf(stderr, "[netplay] Battle respawn event=%u slot=%u death=%u stamp=%u damage=%.4f pos=%.2f,%.2f,%.2f\n",
                         d.event_id, slot, ee_r32(record + 0x10), life.spawn_tick, life.spawn.damage,
                         life.spawn.pose[9], life.spawn.pose[10], life.spawn.pose[11]);
        }
    }
    return true;
}

extern "C" void f_001671E8(void) {
    if (!session().battle_respawn(g_ee.r[4].uw[0], g_ee.r[5].uw[0])) eod_battle_001671E8();
}

void Session::battle_frame(uint64_t now) {
    Impl &d = *d_;
    const uint32_t master = ee_r32(0x003CF194);
    if (!master || master > EE_RAM_SIZE - battle_layout::kMasterSize ||
        ee_r32(master) != battle_layout::kMasterVtable || ee_r32(master + 4) != 1 ||
        ee_r32(master + battle_layout::kCount) != d.roster.size() ||
        d.roster.size() > battle_layout::kCapacity || !d.tick) return;
    if (d.role == Impl::Role::Guest) {
        if (d.received_battle.tick > d.battle.tick) {
            for (size_t i = 0; i < d.roster.size(); ++i) {
                const auto &host = d.received_battle.seats[i];
                const uint32_t record = master + battle_layout::kParticipants + i * battle_layout::kParticipantStride;
                if (host.spawn_tick > d.battle.seats[i].spawn_tick) {
                    if (d.chicken_flying[i]) battle_chicken_cancel(i);
                    d.chicken_flying[i] = 0;
                    // Invoke the complete native reset locally, then use the
                    // host's chosen transform. Each machine has its own RNG.
                    const EEState saved = g_ee;
                    g_ee.r[4].ud[0] = master; g_ee.r[5].ud[0] = i;
                    f_001675C0();
                    g_ee = saved;
                    const uint32_t car = netplay_car::car_of_slot(i);
                    netplay_car::write(car, host.spawn);
                    netplay_car::write_condition(car, host.spawn);
                    d.remote.erase(i); d.shown.erase(i);
                    if (static_cast<int>(i) == d.my_slot) {
                        d.impact_applied = std::max(d.impact_applied, host.spawn_tick);
                        d.impact_received = std::max(d.impact_received, d.impact_applied);
                        d.predicted_impact_at = 0; d.last_impact_resolution = d.tick; d.before_contact = host.spawn;
                        d.impact_easing.stop();
                        d.felt.clear(); d.telling.clear(); d.loose.clear();
                    }
                    motion_watch::put_back(static_cast<uint32_t>(i));
                    std::fprintf(stderr, "[netplay] Battle respawn applied event=%u slot=%zu death=%u stamp=%u damage=%.4f pos=%.2f,%.2f,%.2f\n",
                                 d.event_id, i, host.deaths, host.spawn_tick, host.spawn.damage,
                                 host.spawn.pose[9], host.spawn.pose[10], host.spawn.pose[11]);
                }
                if (host.dead && (!d.battle.seats[i].dead || host.deaths != d.battle.seats[i].deaths))
                    ee_w32(record + 8, ee_r32(0x003CDACC)); // native HUD uses its local race clock
                ee_w32(record + 4, host.dead);
                ee_w32(record + 0x0C, host.kills);
                ee_w32(record + 0x10, host.deaths);
                ee_w32(record + 0x14, host.penalties);
            }
            d.battle = d.received_battle;
        }
        if (d.my_slot < 0) return;
        const auto &life = d.battle.seats[d.my_slot];
        if (!life.dead || life.deaths != d.respawn_request) d.respawn_request = 0;
        if (d.respawn_request && now - d.last_respawn_request >= 100000) {
            Writer w; w.u32(d.event_id); w.u32(d.respawn_request);
            d.send_to(d.host_addr, K_BATTLE_RESPAWN, d.my_id, w);
            d.last_respawn_request = now;
        }
        return;
    }
    for (size_t i = 0; i < d.roster.size(); ++i) {
        auto &life = d.battle.seats[i];
        const uint32_t record = master + battle_layout::kParticipants + i * battle_layout::kParticipantStride;
        auto peer = d.peers.find(d.roster[i].owner);
        if (peer != d.peers.end() && peer->second.alive && peer->second.waiting_event != d.event_id &&
            peer->second.battle_respawn_requested && peer->second.battle_respawn_requested == ee_r32(record + 0x10)) {
            const EEState saved = g_ee;
            g_ee.r[4].ud[0] = master; g_ee.r[5].ud[0] = i;
            battle_respawn(master, static_cast<uint32_t>(i));
            g_ee = saved;
        }
        const bool dead = ee_r32(record + 4) != 0;
        if (dead != life.dead || ee_r32(record + 0x10) != life.deaths) d.last_battle_state = 0;
        life.dead = dead;
        life.kills = ee_r32(record + 0x0C); life.deaths = ee_r32(record + 0x10); life.penalties = ee_r32(record + 0x14);
    }
    if (now - d.last_battle_state < 250000) return;
    d.last_battle_state = now;
    d.battle.tick = d.tick;
    const uint8_t pages = battle_frame_page_count(d.roster.size());
    for (uint8_t pg = 0; pg < pages; ++pg) {
        Writer w; w.u32(d.event_id);
        put_battle_frame_page(w, d.battle, d.roster.size(), pg);
        for (auto &kv : d.peers) {
            const auto &p = kv.second;
            if (d.sees(p)) d.send_to(p.addr, K_BATTLE_STATE, 0, w);
        }
    }
}

int Session::chicken_authority() const {
    if (!in_event_ || d_->role == Impl::Role::None) return -1;
    return d_->role == Impl::Role::Host ? 1 : 0;
}

bool Session::chicken_player_slot(uint32_t slot) const {
    return in_event_ && slot < d_->roster.size() && d_->roster[slot].owner != 0xFF;
}

void Session::chicken_launch(uint32_t slot, const float position[3], const float velocity[3]) {
    auto &d = *d_;
    if (!in_event_ || !d.chickens_enabled() || slot >= d.roster.size()) return;
    const uint8_t owner = d.roster[slot].owner;
    const bool host = d.role == Impl::Role::Host;
    if (host ? (owner != 0 && owner != 0xFF) : (static_cast<int>(slot) != d.my_slot)) return;
    ChickenEvent e;
    e.slot = static_cast<uint8_t>(slot); e.life = d.chicken_life(slot);
    e.shot = ++d.chicken_serial[slot]; d.chicken_flying[slot] = e.shot;
    std::copy_n(position, 3, e.position.begin());
    std::copy_n(velocity, 3, e.velocity.begin());
    d.trace_chicken(host ? "launch" : "request", e);
    if (host) {
        d.broadcast_chicken(e);
    } else if (d.host_chickens.queue(e)) {
        d.send_chickens(d.host_chickens, d.host_addr);
    } else {
        d.last_error = "The host stopped receiving event updates.";
        d.abort_requested = true;
        session_abort_event();
    }
}

void Session::chicken_blast(uint32_t slot, const float position[3]) {
    auto &d = *d_;
    if (slot >= d.roster.size()) return;
    d.chicken_last_blast[slot] = 0;
    if (!in_event_ || !d.chickens_enabled() || d.role != Impl::Role::Host || !d.chicken_flying[slot]) return;
    ChickenEvent e;
    e.action = ChickenAction::Blast; e.slot = static_cast<uint8_t>(slot);
    e.life = d.chicken_life(slot); e.shot = d.chicken_flying[slot];
    d.chicken_flying[slot] = 0;
    std::copy_n(position, 3, e.position.begin());
    d.chicken_last_blast[slot] = e.shot;
    d.trace_chicken("blast", e);
    d.broadcast_chicken(e);
}

void Session::chicken_prop_contact(uint32_t shooter, uint32_t body, uint32_t point, uint32_t impulse) {
    auto &d = *d_;
    if (!in_event_ || d.role != Impl::Role::Host || shooter >= d.roster.size() || !d.chicken_last_blast[shooter]) return;
    ChickenEvent e;
    if (!chicken_prop::capture(body, point, impulse, e.prop)) return;
    if (e.prop.type != chicken_prop::Type::Wobble) {
        if (e.prop.object >= d.roster.size()) return;
        e.prop.donor_life = d.chicken_life(e.prop.object);
    }
    e.action = ChickenAction::Prop; e.slot = static_cast<uint8_t>(shooter);
    e.shot = d.chicken_last_blast[shooter]; e.life = d.chicken_life(shooter);
    d.trace_chicken("prop", e);
    d.broadcast_chicken(e);
}

void Session::chicken_victim(uint32_t slot) {
    auto &d = *d_;
    if (!in_event_ || !d.chickens_enabled() || d.role != Impl::Role::Host || slot >= d.roster.size()) return;
    if (std::getenv("EOD_NETPLAY_DEBUG") || std::getenv("EOD_NETPLAY_TEST_CHICKEN"))
        std::fprintf(stderr, "[netplay-chicken] victim event=%u slot=%u tick=%u\n", d.event_id, slot, d.tick);
    // A radial hit has no second car. Hold the recipient's host body through
    // the native impulse and damage callbacks, then send its owner's checkpoint.
    d.bodywork[slot].capture_until = d.tick + 36;
    const auto peer = d.peers.find(d.roster[slot].owner);
    if (peer != d.peers.end() && peer->second.alive && d.puppet_cars.count(peer->first))
        peer->second.hand_over(d.tick);
}

bool Session::car_contact(uint32_t victim, int32_t other_index, uint32_t other_car) {
    Impl &d = *d_;
    if (d.role == Impl::Role::None || !in_event_ || !d.bound || !d.go || d.abort_requested ||
        d.result_until || other_index < 0 || ee_r32(victim + 0x1DC) == (uint32_t)other_index) return false;
    // Confirm both participants are real cars in this event before taking over
    // their bodies. Native collision callbacks identify the other car by its
    // entity index, which can differ from its starting-grid slot.
    int victim_slot = -1, other_slot = -1;
    for (size_t i = 0; i < d.roster.size(); ++i) {
        const uint32_t car = netplay_car::car_of_slot(i);
        if (!car) continue;
        if (car == victim) victim_slot = static_cast<int>(i);
        if ((!other_car || car == other_car) && ee_r32(car + 0x1DC) == (uint32_t)other_index)
            other_slot = static_cast<int>(i);
    }
    if (victim_slot < 0 || other_slot < 0) return false;
    if (d.role == Impl::Role::Guest) {
        // Do not feed a locally predicted bounce back into the host's still
        // approaching pair. It would collide the host against a car which has
        // already recoiled on another timeline. Keep sending the last approach
        // until the host resolves the hit or this bounded prediction expires.
        if (!d.predicted_impact_at && d.tick > d.last_impact_resolution + 24 &&
            (victim_slot == d.my_slot || other_slot == d.my_slot)) {
            d.predicted_impact_at = d.tick;
            // One round trip for the host's answer. Longer, and the others see this car run on without its driver.
            d.prediction_deadline = now_us() + 60000 + hit::kWaitSteps * 16683 + std::min(d.host_clock.round_trip_ms(), 400u) * 1100;
        }
        return true;
    }
    if (d.native_lap_driver && !d.logged_racing_contact && d.tick >= 60) {
        const auto car_speed = [](uint32_t car) {
            netplay_car::State state;
            return netplay_car::read(car, state) ? std::hypot(state.vel[0], state.vel[2]) : 0.f;
        };
        const float first = car_speed(victim);
        const float second = car_speed(netplay_car::car_of_slot(other_slot));
        if (std::min(first, second) > 10.f) {
            d.logged_racing_contact = true;
            std::fprintf(stderr, "[netplay-test] racing contact event=%u tick=%u slots=%d,%d speed_mps=%.2f,%.2f\n",
                         d.event_id, d.tick, victim_slot, other_slot, first, second);
        }
    }
    for (int slot : {victim_slot, other_slot}) {
        d.bodywork[slot].capture_until = d.tick + 36;
        const auto peer = d.peers.find(d.roster[slot].owner);
        if (peer != d.peers.end() && peer->second.alive && d.puppet_cars.count(peer->first)) {
            peer->second.hand_over(d.tick);
            peer->second.hits.met(static_cast<uint8_t>(slot == victim_slot ? other_slot : victim_slot), d.tick);
        }
    }
    return false;
}

void Session::feel_hit(uint32_t car, uint32_t other_car, const float impulse[3], const float point[3]) {
    Impl &d = *d_;
    if (d.role != Impl::Role::Guest || !in_event_ || !d.bound || !d.go || d.my_slot < 0 || d.result_until || host_settles()) return;
    const uint32_t mine = netplay_car::car_of_slot(d.my_slot);
    if (!mine || car == other_car || (car != mine && other_car != mine)) return;
    const uint32_t partner = car == mine ? other_car : car;
    size_t slot = 0;
    while (slot < d.roster.size() && netplay_car::car_of_slot(slot) != partner) ++slot;
    netplay_car::State own;
    if (slot == d.roster.size() || !netplay_car::read(mine, own)) return;
    auto claim = std::find_if(d.felt.begin(), d.felt.end(), [&](const hit::Claim &c) { return c.partner == slot; });
    if (claim == d.felt.end()) {
        d.felt.emplace_back();
        claim = d.felt.end() - 1;
        claim->tick = d.tick; claim->slot = static_cast<uint8_t>(d.my_slot); claim->partner = static_cast<uint8_t>(slot);
    }
    const float strength = hit::length(impulse);
    float *kept = car == mine ? claim->own_impulse : claim->partner_impulse;
    if (strength > hit::length(kept)) std::copy_n(impulse, 3, kept);
    if (strength <= claim->strength) return;
    claim->strength = strength;
    for (int i = 0; i < 3; ++i) claim->point[i] = point[i] - own.pose[9 + i];
}

// Guest, after the step: what the crashes of this step did to the other car, before that one goes back to its owner's way.
void Session::Impl::hits_felt() {
    for (hit::Claim &c : felt) {
        netplay_car::State pushed;
        const auto placed = shown.find(c.partner);
        if (placed == shown.end() || !netplay_car::read(netplay_car::car_of_slot(c.partner), pushed)) continue;
        for (int i = 0; i < 3; ++i) { c.speed[i] = pushed.vel[i] - placed->second.vel[i]; c.spin[i] = pushed.ang[i] - placed->second.ang[i]; }
        if (c.strength < hit::kHard) continue;
        // The host's word of this crash is a trip away or more. Until then the car it hit goes where it was knocked here: a parked
        // one stood still for five steps first.
        if (!loose.count(c.partner)) {
            netplay_car::take_back_step(pushed, placed->second, stood[size_t(c.partner)]);   // placed one step ahead for the contact, then moved another
            netplay_car::write(netplay_car::car_of_slot(c.partner), pushed);
        }
        loose[c.partner] = tick + hit::kWaitSteps + 2 + uint32_t(std::min(host_clock.round_trip_ms(), 400u) * .06f);
        const auto old = std::find_if(telling.begin(), telling.end(), [&](const hit::Claim &t) { return t.partner == c.partner && c.tick < t.tick + hit::kPairSteps; });
        if (old == telling.end()) telling.push_back(c);
        else if (c.tick <= old->tick + hit::kGrowSteps && c.strength > old->strength) { c.tick = old->tick; *old = c; }
    }
    felt.clear();
}
void Session::Impl::tell_hits(const netplay_car::State &own) {
    for (hit::Claim &c : telling) {
        if (tick > c.tick + hit::kTellSteps) continue;
        c.own = own; c.own_tick = tick;
        Writer w; w.u32(event_id); hit::put(w, c);
        send_to(host_addr, K_HIT, my_id, w);
    }
    std::erase_if(telling, [&](const hit::Claim &c) { return tick >= c.tick + hit::kPairSteps; });
}
// Host, before the step: crashes a driver had and this computer did not. Both cars get what they got there.
void Session::Impl::judge_hits() {
    for (auto &[id, peer] : peers) {
        if (!peer.alive || !puppet_cars.count(id)) continue;
        peer.hits.judge(tick, [&, &peer = peer](const hit::Claim &c) {
            const uint32_t car = netplay_car::car_of_slot(c.slot), partner = netplay_car::car_of_slot(c.partner);
            netplay_car::State now, other;
            if (!car || !partner || !netplay_car::read(car, now) || !netplay_car::read(partner, other)) return;
            const auto there = netplay_car::extrapolate(c.own, float(std::min(tick - std::min(tick, c.own_tick), 30u)) / 60.f);
            const auto apart = [&](const netplay_car::State &s) { return std::hypot(there.pose[9] - s.pose[9], there.pose[10] - s.pose[10], there.pose[11] - s.pose[11]); };
            if (apart(now) > hit::kReach || apart(other) > hit::kReach || now.warp_gen != c.own.warp_gen) return;
            // The game's own answer to a solved contact: damage, points, dents and the hand-over of players' cars.
            const EEState saved = g_ee;
            const uint32_t memory = g_ee.r[29].uw[0] - 0x40;
            g_ee.r[29].ud[0] = memory;
            const auto touch = [&](uint32_t body, const float impulse[3], uint32_t by) {
                float point[3];
                for (int i = 0; i < 3; ++i) point[i] = there.pose[9 + i] + c.point[i];
                ee_write_block(memory + 0x10, impulse, sizeof point); ee_write_block(memory + 0x20, point, sizeof point);
                g_ee.r[4].ud[0] = body; g_ee.r[5].ud[0] = memory + 0x10; g_ee.r[6].ud[0] = memory + 0x20;
                g_ee.r[7].ud[0] = 0x6D; g_ee.r[8].ud[0] = by; g_ee.r[31].ud[0] = 0;
                f_00189648();
            };
            touch(car, c.own_impulse, partner);
            touch(partner, c.partner_impulse, car);
            g_ee = saved;
            peer.hand_over(tick);
            for (auto &[other_id, p] : peers) if (p.impact_from == tick) p.impact_from = tick - 1;   // pushed where it stood, not placed ahead for it
            netplay_car::write(car, peer.told_easing.begin(now, there));
            for (int i = 0; i < 3; ++i) { other.vel[i] += c.speed[i]; other.ang[i] += c.spin[i]; }
            netplay_car::write(partner, other);
            std::fprintf(stderr, "[netplay] a crash only its driver met: tick %u, taken over at %u, cars %u and %u, %.1f m/s, %.2f m from where it was here\n",
                         c.tick, tick, c.slot, c.partner, hit::length(c.speed), apart(now));
        });
        if (!peer.told_easing.active()) continue;
        netplay_car::State body;
        const uint32_t car = netplay_car::car_of_slot(uint32_t(seat_of(id)));
        if (peer.impact_through && netplay_car::read(car, body)) { peer.told_easing.step(body); netplay_car::write(car, body); }
        else peer.told_easing.stop();
    }
}

void Session::record_damage_feedback(uint32_t car, float flash, float shake) {
    Impl &d = *d_;
    if (!in_event_ || d.role != Impl::Role::Host || !d.go || d.result_until) return;
    for (const auto &[owner, puppet] : d.puppet_cars) {
        if (puppet != car) continue;
        Peer &peer = d.peers.at(owner);
        if (peer.impact_through > d.tick) {
            // Several native contact callbacks can contribute to one checkpoint.
            // The local camera keeps the strongest pulse; adding their damage
            // together would turn a series of small taps into a heavy hit.
            auto &feedback = peer.impact_feedback;
            if (feedback.tick <= peer.impact_revision) feedback.shake = 0.f;
            feedback.tick = d.tick + 1; // step_end stamps this completed step
            feedback.flash = flash;
            feedback.shake = std::max(feedback.shake, shake);
        }
        return;
    }
}

void Session::step_begin() {
    Impl &d = *d_;
    if (!in_event_ || d.role == Impl::Role::None || d.abort_requested) return;
    auto fail_grid = [&](const char *reason) {
        if (d.abort_requested) return; // A disconnect or explicit cancellation already owns the reason and teardown.
        error_ = d.last_error = reason;
        d.abort_requested = true;
        if (d.role == Impl::Role::Host) {
            Writer end; end.u32(d.event_id);
            for (const auto &kv : d.peers) if (kv.second.alive) d.send_to(kv.second.addr, K_END, 0, end);
        }
        session_abort_event();
    };
    if (!d.bound) {
        if (const char *path = std::getenv("EOD_NETPLAY_BIND_RAM")) {
            if (FILE *f = std::fopen(path, "wb")) { std::fwrite(g_ram, 1, EE_RAM_SIZE, f); std::fclose(f); }
        }
        // Ownership comes from the shared roster, never from whichever native
        // Human happens to be visited last. Validate the constructed world.
        const uint8_t local_id = d.local_owner();
        int owned_slot = -1, owned_slot_p2 = -1; uint32_t humans = 0;
        if (d.roster.empty() || d.roster.size() != netplay_car::slot_count()) {
            fail_grid("The event did not create every starting seat."); return;
        }
        std::vector<uint32_t> cars, bodies;
        for (uint32_t i = 0; i < d.roster.size(); ++i) {
            const uint32_t car = netplay_car::car_of_slot(i);
            const uint32_t body = netplay_car::body_of(car);
            if (!car || !body || std::find(cars.begin(), cars.end(), car) != cars.end() ||
                std::find(bodies.begin(), bodies.end(), body) != bodies.end()) {
                fail_grid("The event did not create a separate physical car for every player."); return;
            }
            cars.push_back(car); bodies.push_back(body);
            humans += netplay_car::is_human(car);
            if (netplay_hooks::detention_bus_slot >= 0 && d.roster[i].owner != 0xFF && std::getenv("EOD_NETPLAY_DEBUG"))
                std::fprintf(stderr, "[netplay] Detention owner=%u slot=%u vehicle=%u bus_slot=%u damage_factor=%.6f\n",
                             d.roster[i].owner, i, ee_r32(car + 0x24C), ee_r32(0x003CD8F4), native_float(car + 0x4B0));
            if (d.roster[i].owner == local_id) {
                const uint32_t pad = ee_r8(car + 0x250) & 3u;
                if (owned_slot < 0 && pad == 0 && netplay_car::human_controller_of(car)) {
                    owned_slot = (int)i;
                } else if (d.local_split_p2 && owned_slot_p2 < 0 && pad == 1 && netplay_car::is_human(car)) {
                    owned_slot_p2 = (int)i;
                } else {
                    fail_grid("Your selected car did not receive the local controller."); return;
                }
            }
            std::fprintf(stderr, "[netplay] bind slot=%u owner=%u car=%08x type=%x pad=%u grid=%u body=%08x driver=%08x human=%08x\n",
                         i, d.roster[i].owner, car, ee_r32(car + netplay_car::kType),
                         ee_r8(car + 0x250) & 3, ee_r8(car + 0x252), body, ee_r32(car + 0x1C1C), netplay_car::human_controller_of(car));
        }
        const uint32_t expected_humans = (d.local_split_p2 && owned_slot_p2 >= 0) ? 2u : 1u;
        if (owned_slot < 0 || humans != expected_humans || ee_r32(0x4473C8) != (uint32_t)owned_slot) {
            fail_grid("The event did not bind local human driver(s)."); return;
        }
        d.seat = owned_slot;
        d.my_slot = d.spectator ? -1 : owned_slot;
        d.my_slot_p2 = owned_slot_p2;
        d.remote.clear(); d.shown.clear();
        d.battle = {}; d.received_battle = {}; d.reset_battle_rx();
        d.host_chickens = {}; d.chicken_serial = {}; d.chicken_flying = {}; d.chicken_last_blast = {}; d.prop_wait_tick = 0;
        for (auto &[id, peer] : d.peers) peer.chickens = {};
        d.bodywork = {}; d.next_bodywork_sample = 0;
        for (auto &kv : d.peers) kv.second.bodywork_acks.fill(0);
        d.last_battle_state = d.last_respawn_request = d.respawn_request = 0;
        d.impact_received = d.impact_applied = 0;
        d.impact_easing.stop();
        d.felt.clear(); d.telling.clear(); d.loose.clear(); d.told.clear();
        d.predicted_impact_at = d.last_impact_resolution = d.last_verdict = 0;
        for (auto &kv : d.peers) {
            kv.second.battle_respawn_requested = 0;
            kv.second.has_latest = false; kv.second.latest_tick = 0; kv.second.driven.clear(); kv.second.schedule.reset();
            kv.second.impact_through = kv.second.impact_revision = 0;
            kv.second.hits = {}; kv.second.told_easing.stop();
            kv.second.impact_feedback = {};
        }
        for (uint32_t i = 0; i < d.roster.size(); ++i) {
            if ((int)i == d.my_slot || (int)i == d.my_slot_p2) continue;
            bool remote_human = d.roster[i].owner != 0xFF && d.roster[i].owner != local_id;
            if (remote_human && d.role == Impl::Role::Host) {   // lost while loading: the computer keeps the car
                const auto peer = d.peers.find(d.roster[i].owner);
                remote_human = peer != d.peers.end() && peer->second.alive && peer->second.waiting_event != d.event_id;
            }
            if (d.role == Impl::Role::Guest || remote_human) {
                netplay_car::set_puppet(cars[i], true);
                d.puppet_cars[d.role == Impl::Role::Host ? d.roster[i].owner : (int)(100 + i)] = cars[i];
            }
        }
        d.towed.clear(); d.towed_follower.reset();
        if (const uint32_t flags = ee_r32(kNativeEventType) & (netplay_towed::kTrailerRace | netplay_towed::kChainRace)) {
            // The participant table holds the pulling cars only. What they pull travels in the same grid message.
            for (uint32_t i = 0; i < d.roster.size(); ++i) {
                const uint32_t towed = netplay_towed::towed_by(cars[i]);
                if (!towed && (flags & netplay_towed::kChainRace)) continue;   // an odd car drives alone
                if (!towed || !netplay_car::body_of(towed)) {
                    fail_grid("The event did not attach a trailer to every starting car."); return;
                }
                d.towed.push_back({i, towed});
            }
            for (const auto &link : d.towed) cars.push_back(link.car);
            std::fprintf(stderr, "[netplay] towed: %zu behind %zu cars\n", d.towed.size(), d.roster.size());
        }
        // FR-SP-1 & Wave 3 Mode Sync: disable SP heavy-hit slow-mo/crash-orbit online
        // and zero-init per-round mode/trailer/prop flags (LOG-003, LOG-006).
        eod_eve_set_online_slowmo_bypass(1);
        const uint32_t native_evt_type = ee_r32(kNativeEventType);
        auto &ms = netplay::modes_sync::engine();
        ms.reset(d.event_id, netplay::modes_sync::mode_kind_from_event_type(native_evt_type), native_evt_type);
        const bool is_trl_evt = (native_evt_type & 0x800u) != 0;
        for (uint32_t i = 0; i < d.roster.size() && i < netplay::modes_sync::kMaxSlots; ++i) {
            const bool is_hum = d.roster[i].owner != 0xFF;
            ms.init_slot(static_cast<uint8_t>(i), is_hum, is_trl_evt);
        }
        d.my_phase = P_LOADED;
        if (d.role == Impl::Role::Host) {
            d.initial_grid.clear(); d.reset_grid_rx(); d.grid_acks.clear();
            const bool impact_test = netplay_impact_fixture::enabled();
            const bool test_battle = d.event_name == "Battle (4 AI)" || d.event_name == session_catalog::kHumanBattle;
            const bool impact_event = test_battle || d.event_name == "Demolition Derby";
            const size_t fixture_size = (netplay_impact_fixture::pack_collision() || std::getenv("EOD_NETPLAY_TEST_OBSERVER")) ? 3 : 2;
            if (impact_test && (cars.size() != fixture_size || !impact_event || d.track_name != "Anoka")) {
                fail_grid("Impact fixture requires its configured driver count on Anoka Battle or Demolition Derby."); return;
            }
            unsigned ai_index = 0;
            for (uint32_t i = 0; i < cars.size(); ++i) {
                netplay_car::State state;
                if (!netplay_car::read(cars[i], state)) { fail_grid("The event created an invalid starting position."); return; }
                if (test_battle && d.track_name == "Anoka") {
                    const auto owner = d.roster[i].owner;
                    netplay_impact_fixture::position_chicken_test_car(cars[i], owner, ai_index, state);
                    if (owner == 0xff) ++ai_index;
                }
                for (const auto &other : d.initial_grid) {
                    float dist2 = 0;
                    for (int k = 9; k < 12; ++k) { const float delta = state.pose[k] - other.pose[k]; dist2 += delta * delta; }
                    if (dist2 < 1.f) { fail_grid("The event placed two cars in the same starting seat."); return; }
                }
                std::fprintf(stderr, "[netplay] grid slot=%u pos=%.3f %.3f %.3f vel=%.3f %.3f %.3f\n", i,
                             state.pose[9], state.pose[10], state.pose[11], state.vel[0], state.vel[1], state.vel[2]);
                d.initial_grid.push_back(state);
            }
            d.grid_event = d.applied_grid_event = d.event_id;
            const auto on_grid = [&](const Peer &p) {
                return p.seen_event == d.event_id && p.phase >= P_LOADED && d.grid_acks[p.id] == d.event_id &&
                       (!d.event_has_mutator || d.mutator_acks[p.id] == d.event_id);
            };
            if (!wait_until([&] { return d.all_peers([&](const Peer &p) { return (p.waiting_event == d.event_id && !p.rear) || on_grid(p); }); },
                            60000, "Waiting for everyone to reach the starting grid") && !d.abort_requested && !d.human_battle())
                d.leave_behind(on_grid);
            if (d.abort_requested || (d.event_guest_mask.any() && !d.guests_racing()) || (d.human_battle() && !d.all_peers(on_grid))) {   // a host may race alone
                fail_grid("Not everyone confirmed a valid starting grid."); return;
            }
            d.go = true;
        } else {
            if (!wait_until([&] { return d.grid_event == d.event_id; }, 180000, "Waiting for the host's starting grid") || d.abort_requested) {
                fail_grid("The host did not send a starting grid."); return;
            }
            if (d.initial_grid.size() != cars.size()) { fail_grid("The host's starting grid has a different number of cars."); return; }
            // Apply once, including our own human, before acknowledging. Later
            // snapshots never write the local owner's slot.
            for (uint32_t i = 0; i < cars.size(); ++i) { netplay_car::set_down(cars[i], d.initial_grid[i]); find_on_track(i, true); }
            d.applied_grid_event = d.event_id;
            Writer ack; ack.u32(d.event_id); d.send_to(d.host_addr, K_GRID_ACK, d.my_id, ack);
            if (!wait_until([&] { return d.go; }, 180000, "Waiting for everyone to confirm the starting grid") || d.abort_requested) {
                fail_grid("The host did not start the confirmed grid."); return;
            }
        }
        const uint32_t active_event = ee_r32(kNativeEventType);
        d.completion_mode = event_completion_mode(active_event);
        if (d.completion_mode == EventCompletionMode::Battle && d.roster.size() > battle_layout::kCapacity) {
            fail_grid("The starting grid exceeds Battle's participant limit."); return;
        }
        SlotMask participants;
        for (size_t i = 0; i < d.roster.size(); ++i) {
            if (d.completion_mode == EventCompletionMode::Derby || d.completion_mode == EventCompletionMode::Battle ||
                d.completion_mode == EventCompletionMode::LastMan || d.roster[i].owner != 0xFF)
                slot_set(participants, i);
        }
        d.completion.reset(d.completion_mode, participants);
        d.event_started_at = now_us();
        if (session_test_auto_drive() && (d.completion_mode == EventCompletionMode::Race || !session_test_native_lap())) {
            // DriverWrapper selects its built-in racing AI at 0x0018E898.
            // The local slot stays human-owned and receives real checkpoint and lap updates.
            d.saved_auto_driver = ee_r32(0x003CE55C);
            d.native_lap_driver = true;
            d.logged_racing_contact = false;
            ee_w32(0x003CE55C, 1);
            // The native skill, catch-up and steering logic reads this live descriptor.
            std::fprintf(stderr, "[netplay-test] retail CPU event=%u owner=%u slot=%d strength=%u\n",
                         d.event_id, d.my_id, d.my_slot, ee_r32(battle_layout::kSetupGlobal + battle_layout::setup_off(0x990) + 0x28));
        }
        if (std::getenv("EOD_NETPLAY_TEST_TERMINAL"))
            std::fprintf(stderr, "[netplay-test] active type=%08x mode=%u participant_mask=%llx\n",
                         active_event, static_cast<unsigned>(d.completion_mode),
                         static_cast<unsigned long long>(slot_mask_low64(participants)));
        d.my_phase = P_RACING; d.bound = true; d.tick = 0; d.host_lead = 0;
        if (d.spectator) {
            // The race is under way: join it where the host is now. Nothing here has a car of its own to finish with.
            d.tick = d.watch_tick;
            ee_w32(kNativeRaceClock, std::bit_cast<uint32_t>(d.watch_clock));
            d.local_finish = EventFinishState::Completed;
            for (size_t i = 0; i < d.roster.size(); ++i) d.remote[int(i)].reset();
        }
        mutator::engine().on_world_bound(d.event_id, d.start_info.seed, d.role == Impl::Role::Host, d.my_slot);
        if (netplay_impact_fixture::enabled() && (cars.size() == 2 || cars.size() == 3)) {
            auto &observation = netplay_impact_fixture::observation;
            observation = {};
            observation.event = d.event_id;
            for (unsigned i = 0; i < cars.size(); ++i) {
                const auto owner = d.roster[i].owner;
                const unsigned fixture_slot = netplay_impact_fixture::pair_slot(owner);
                if (i == static_cast<unsigned>(d.my_slot)) observation.local_slot = fixture_slot;
                if (fixture_slot >= netplay_impact_fixture::collider_count()) { observation.observer = cars[i]; continue; }
                observation.cars[fixture_slot] = cars[i];
                observation.native_indices[fixture_slot] = static_cast<int32_t>(ee_r32(cars[i] + 0x1DC));
            }
        }
        std::fprintf(stderr, "[netplay] GO (slot %d, %zu puppets)\n", d.my_slot, d.puppet_cars.size());
    }
    poll();
    if (d.result_until) return;
    if (netplay_impact_fixture::enabled() && d.tick >= netplay_impact_fixture::kStartTick) {
        auto &observation = netplay_impact_fixture::observation;
        if (observation.event == d.event_id && !observation.started) {
            if (const char *gate = std::getenv("EOD_NETPLAY_TEST_IMPACT_GATE")) {
                // In a headless multi-process run a faster guest can reach
                // the fixture before the host reaches the native countdown.
                std::fprintf(stderr, "[netplay-impact] ready event=%u\n", d.event_id);
                if (!wait_until([&] { return std::ifstream(gate).good(); }, 45000, "Waiting for the impact fixture")) {
                    d.abort_requested = true;
                    session_abort_event();
                    return;
                }
            }
            // Use the driving area for each Anoka variant. The derby
            // penalizes both drivers immediately for leaving its boundary.
            for (size_t seat = 0; seat < d.roster.size(); ++seat) {
                if (netplay_impact_fixture::pair_slot(d.roster[seat].owner) >= netplay_impact_fixture::collider_count()) continue;
                d.remote.erase(seat);
                d.shown.erase(seat);
            }
            const bool battle_frag = d.completion_mode == EventCompletionMode::Battle &&
                                     std::getenv("EOD_NETPLAY_TEST_BATTLE_FRAG");
            const char *following = std::getenv("EOD_NETPLAY_TEST_FOLLOWING");
            for (unsigned i = 0; i < netplay_impact_fixture::collider_count(); ++i) {
                // For a pileup, all three approach the same point 120 degrees apart.
                constexpr float pack_x[] = {1.f, -.5f, -.5f};
                constexpr float pack_z[] = {0.f, .8660254f, -.8660254f};
                const float direction = i == 0 ? 1.f : -1.f;
                const float forward_x = netplay_impact_fixture::pack_collision() ? pack_x[i] : direction;
                const float forward_z = netplay_impact_fixture::pack_collision() ? pack_z[i] : 0.f;
                netplay_car::State state;
                state.pose[0] = state.pose[8] = forward_z;
                state.pose[2] = -forward_x;
                state.pose[6] = forward_x;
                // Leave a one-step gap for the simultaneous impact case. A longer
                // approach allows older in-flight driver snapshots to stagger arrivals.
                const float approach_radius = netplay_impact_fixture::pack_collision() ? 2.7f : 5.f;
                state.pose[9] = -approach_radius * forward_x;
                const char *height = std::getenv("EOD_NETPLAY_TEST_AIRBORNE_METRES");
                state.pose[10] = 0.35f + (height ? std::clamp(std::strtof(height, nullptr), 0.f, 12.f) : 0.f);
                const char *offset = std::getenv("EOD_NETPLAY_TEST_IMPACT_OFFSET");
                const float separation = offset ? std::clamp(std::strtof(offset, nullptr), 0.f, 1.5f) : 0.f;
                const float contact_z = d.event_name == "Demolition Derby" ? 20.f : -45.f;
                state.pose[11] = contact_z - approach_radius * forward_z + direction * separation * .5f;
                state.vel[0] = forward_x * (103.f / 3.6f);
                state.vel[2] = forward_z * (103.f / 3.6f);
                if (following) {
                    // The guest follows the host on the same line. Only the
                    // initial velocities differ; the native solver handles contact.
                    state.pose[2] = -1.f;
                    state.pose[6] = 1.f;
                    state.pose[9] = i == 0 ? -5.5f : 0.f;
                    float speed_kmh = std::strcmp(following, "follow") == 0 ? 72.f : 36.f;
                    if (i == 0 && std::strcmp(following, "nudge") == 0) speed_kmh = 46.f;
                    if (i == 0 && std::strcmp(following, "ram") == 0) speed_kmh = 105.f;
                    state.vel[0] = speed_kmh / 3.6f;
                }
                state.gear = 3;
                // This fixture seeds pre-existing wear. The real native
                // collision must make the final transition to a wreck.
                const char *wreck_driver = std::getenv("EOD_NETPLAY_TEST_WRECK_DRIVER");
                const bool test_respawn = battle_frag && std::getenv("EOD_NETPLAY_TEST_BATTLE_RESPAWN");
                const bool wreck_second = battle_frag ? (!test_respawn && d.event_id % 2 != 0) :
                                          !wreck_driver || std::strcmp(wreck_driver, "guest") != 0;
                const bool wear_both = wreck_driver && std::strcmp(wreck_driver, "both") == 0 && !battle_frag;
                if ((d.event_name == "Demolition Derby" || battle_frag) && (wear_both || ((i == 1) == wreck_second))) {
                    state.damage = battle_frag || wear_both ? 0.999f : 0.94f;
                    state.damage_stage = 3;
                } else if (battle_frag && !test_respawn && d.role == Impl::Role::Host) {
                    const uint32_t master = ee_r32(0x003CF194);
                    const uint32_t slot = ee_r8(observation.cars[i] + 0x252);
                    if (master && master <= EE_RAM_SIZE - battle_layout::kMasterSize &&
                        ee_r32(master) == battle_layout::kMasterVtable && slot < d.roster.size()) {
                        const uint32_t record = master + battle_layout::kParticipants + slot * battle_layout::kParticipantStride;
                        ee_w32(record + 0x0C, ee_r32(record + 0x14) + 4);
                        std::fprintf(stderr, "[netplay-test] battle approach event=%u slot=%u owner=%u points=4\n",
                                     d.event_id, slot, d.roster[slot].owner);
                    }
                }
                netplay_car::write(observation.cars[i], state);
                netplay_car::write_condition(observation.cars[i], state);
            }
            observation.started = true;
        }
    }
    if (d.impact_received > d.impact_applied) {
        const uint32_t car = netplay_car::car_of_slot(d.my_slot);
        netplay_car::State local;
        if (netplay_car::read(car, local)) {
            // The host settled this crash one trip ago: carry it on to now, then ease the car over.
            const float trip_s = std::min(d.host_clock.round_trip_ms(), 500u) * .0005f + 1.f / 60.f;
            const auto settled = netplay_car::extrapolate(d.impact_state, trip_s);
            // The host reports a crash every other step while it lasts. Moving the car each time shook it back and forth.
            if (netplay_car::same_outcome(local, settled)) d.impact_easing.settle();
            else netplay_car::write(car, d.impact_easing.begin(local, settled));
            netplay_car::write_condition(car, d.impact_state);
            netplay_car::write_controls(car, local);
            if (d.local_finish == EventFinishState::Totalled && d.impact_state.damage_stage < 10)
                d.local_finish = EventFinishState::Active;
            if (d.impact_feedback.tick > d.impact_applied) {
                netplay_hooks::apply_damage_feedback(car, d.impact_feedback.flash, d.impact_feedback.shake);
                if (netplay_impact_fixture::enabled())
                    std::fprintf(stderr, "[netplay-impact] feedback event=%u tick=%u flash=%.6f shake=%.6f\n",
                                 d.event_id, d.impact_feedback.tick, d.impact_feedback.flash, d.impact_feedback.shake);
            }
            d.impact_applied = d.impact_received;
            d.predicted_impact_at = 0;
            d.last_impact_resolution = d.last_verdict = d.tick;
            netplay_car::State applied;
            if ((netplay_impact_fixture::enabled() || std::getenv("EOD_NETPLAY_TEST_CHICKEN")) &&
                netplay_car::read(car, applied))
                std::fprintf(stderr, "[netplay-impact] reconciled event=%u tick=%u revision=%u slot=%d before_vx=%.6f vx=%.6f vz=%.6f damage=%.6f stage=%u\n",
                             d.event_id, d.tick, d.impact_applied, d.my_slot, local.vel[0],
                             applied.vel[0], applied.vel[2], applied.damage, applied.damage_stage);
        }
    }
    if (d.impact_easing.active()) {
        const uint32_t car = netplay_car::car_of_slot(d.my_slot);
        netplay_car::State own;
        if (netplay_car::read(car, own)) { d.impact_easing.step(own); netplay_car::write(car, own); }
    }
    // A computer that could not keep up drops the time it lost, and a guest hears the start one trip late: its race
    // clock stayed behind for good. Run a little faster or slower until both worlds show the same moment.
    netplay_hooks::world_rate = d.role == Impl::Role::Guest && std::fabs(d.host_lead) > 1.f ? 1.0 + std::clamp(d.host_lead * .0015f, -.06f, .06f) : 1.0;
    if (netplay_hooks::world_rate != 1.0) {
        // The game counts the steps it owes from real time (0x178670, 16683 us each, since the moment kept here) and made
        // up for every slower or faster frame. That moment moves along, so the other pace stays.
        constexpr uint32_t kStepsSince = 0x00447388;
        const uint64_t since = (uint64_t(ee_r32(kStepsSince + 4)) << 32 | ee_r32(kStepsSince)) + int64_t(16683.0 / netplay_hooks::world_rate - 16683.0);
        ee_w32(kStepsSince, uint32_t(since)); ee_w32(kStepsSince + 4, uint32_t(since >> 32));
    }
    if (d.role == Impl::Role::Guest) {
        if (d.predicted_impact_at && now_us() >= d.prediction_deadline) {
            d.predicted_impact_at = 0;
            d.last_impact_resolution = d.tick;
        }
        if (!d.predicted_impact_at) netplay_car::read(netplay_car::car_of_slot(d.my_slot), d.before_contact);
    }
    d.felt.clear();
    if (d.role == Impl::Role::Host) d.judge_hits();
    // puppets: place each remote car before the step so contacts see it where its owner has it
    std::array<netplay_car::State, kMaxPlayers> contact_cars;
    std::bitset<kMaxPlayers> contact_seats;
    for (size_t i = 0; i < std::min(d.roster.size(), contact_cars.size()); ++i) {
        // The host resolves contacts throughout the field, even when its
        // own driver is far away from a pair of guests or an AI opponent.
        if (d.role == Impl::Role::Host || static_cast<int>(i) == d.my_slot)
            contact_seats[i] = netplay_car::read(netplay_car::car_of_slot(i), contact_cars[i]);
    }
    for (auto &kv : d.remote) {
        if (!kv.second.ready()) continue;
        if (kv.first < 0 || static_cast<size_t>(kv.first) >= d.roster.size()) continue;
        uint32_t car = netplay_car::car_of_slot((uint32_t)kv.first);
        if (!car || !netplay_car::is_puppet(car)) continue;
        uint32_t route_rtt = d.host_clock.round_trip_ms();
        if (d.role == Impl::Role::Host) {
            auto peer = d.peers.find(d.roster[kv.first].owner);
            if (peer != d.peers.end()) route_rtt = peer->second.route.ms();
            if (peer != d.peers.end() && peer->second.impact_through) {
                if (d.tick - peer->second.latest_host_tick >= netplay_car::Remote::kStallSteps)
                    netplay_car::release_controls(car);
                else if (peer->second.has_latest)
                    netplay_car::write_controls(car, peer->second.latest);
                kv.second.pass();
                continue;  // native bodies keep both sides of the host's collision impulse
            }
        }
        if (kv.second.stalled()) {
            netplay_car::release_controls(car);
            kv.second.pass();
            continue;  // gravity, ground contact and momentum continue in the native solver
        }
        float proximity = 0.f;
        for (size_t i = 0; i < contact_cars.size() && proximity < 1.f; ++i) {
            if (contact_seats[i] && i != static_cast<size_t>(kv.first))
                proximity = std::max(proximity, kv.second.proximity_to(contact_cars[i]));
        }
        if (d.role == Impl::Role::Guest && proximity > 0.f) {
            // A guest-owned snapshot reaches another guest via the host.
            const uint8_t owner = d.roster[kv.first].owner;
            if (owner != 0 && owner != 0xFF)
                for (const auto &player : d.lobby_players)
                    if (player.id == owner) { route_rtt += player.ping; break; }
        }
        if (netplay_car::State native; netplay_car::read(car, native)) { kv.second.start_from(native); d.stood[size_t(kv.first)] = native; }
        d.shown[kv.first] = kv.second.advance(g_config.snapshot_buffer_ms, proximity, route_rtt);
        if (const auto knocked = d.loose.find(kv.first); knocked != d.loose.end()) {
            netplay_car::State native;
            const auto apart = [&](int i) { return native.pose[i] - d.shown[kv.first].pose[i]; };   // far off: put back on the track
            if (d.tick < knocked->second && netplay_car::read(car, native) && std::hypot(apart(9), apart(10), apart(11)) < 8.f) {
                netplay_car::write_controls(car, d.shown[kv.first]);
                d.shown[kv.first] = native;
                continue;
            }
            d.loose.erase(knocked);
        }
        const netplay_car::State &shown = d.shown[kv.first];
        const auto was = [&](int i) { return native_float(car + netplay_car::kPose + 4 * i) - shown.pose[i]; };
        const bool moved_away = std::hypot(was(9), was(10), was(11)) > 8.f;
        if (moved_away) { netplay_car::set_down(car, shown); find_on_track(kv.first, false); d.stood[size_t(kv.first)] = shown; }
        else netplay_car::write(car, shown);
        netplay_car::write_condition(car, shown);
    }
    d.towed_place();
    d.rear_step();
    d.sync_chickens(); // replay at a world-step boundary, after placing all shooter bodies
    mutator::engine().tick(d.tick);
    if (netplay_impact_fixture::enabled()) {
        const auto &obs = netplay_impact_fixture::observation;
        if (obs.started && obs.event == d.event_id && obs.tick <= 120 && d.role == Impl::Role::Host) {
            for (unsigned slot = 0; slot < netplay_impact_fixture::collider_count(); ++slot) {
                netplay_car::State state;
                if (netplay_car::read(obs.cars[slot], state))
                    std::fprintf(stderr, "[netplay-impact] before event=%u tick=%u slot=%u vx=%.5f vz=%.5f z=%.5f\n",
                                 obs.event, obs.tick, slot, state.vel[0], state.vel[2], state.pose[11]);
            }
        }
    }
}
bool Session::step_allowed() const {
    return !in_event_ || (d_->bound && d_->go && !d_->abort_requested && !d_->result_until);
}
uint32_t Session::host_settles() const {
    const Impl &d = *d_;
    return in_event_ && d.role == Impl::Role::Guest && d.last_verdict && d.tick < d.last_verdict + 10 ? netplay_car::car_of_slot(d.my_slot) : 0;
}
bool Session::rear_drives(uint32_t car) { return in_event_ && d_->rear_drives(car); }
int Session::host_seat() const {
    for (size_t i = 0; i < d_->roster.size(); ++i) if (d_->roster[i].owner == 0) return static_cast<int>(i);
    return -1;
}
bool Session::player_seat(uint32_t slot) const { return slot < d_->roster.size() && d_->roster[slot].owner != 0xFF; }

int Session::last_man_out(uint32_t slot) const {
    const Impl &d = *d_;
    if (!in_event_ || d.role != Impl::Role::Guest) return -1;
    return d.standing_state(slot) == EventFinishState::Eliminated;
}

// Before every world step, after the cars that pull were placed.
void Session::Impl::towed_place() {
    for (const auto &link : towed) {
        const uint8_t owner = roster[link.slot].owner;
        const bool mine = int(link.slot) == my_slot;
        if (role == Role::Guest) towed_follower.step(link, !mine, true);
        else if (!mine && owner != 0xFF) towed_follower.step(link, true, false);
    }
}
// Who drives the car behind: reads the controls, uses them here at once and sends them to the computer that owns the pair.
void Session::Impl::rear_step() {
    const int front = rear_slot();
    if (front < 0 || !go || result_until) return;
    static const bool computer = battle_driver_get_live_control().ai_autodrive;
    if (computer) return;                       // it follows by itself
    HostPadState pad{};
    if (!overlay_menu_open()) platform_get_pad(0, &pad);
    float want = (float(pad.lx) - 128.f) / 127.f;
    want = std::fabs(want) < .12f ? 0 : want * std::fabs(want);
    if (pad.buttons & PAD_LEFT) want = -1;
    if (pad.buttons & PAD_RIGHT) want = 1;
    // The wheel turns as fast as a person's; at speed it turns less far.
    float speed = 0;
    for (const auto &link : towed) if (int(link.slot) == front) if (netplay_car::State s; netplay_car::read(link.car, s)) speed = std::hypot(s.vel[0], s.vel[2]);
    want = std::clamp(want, -1.f, 1.f) / (1.f + std::max(speed - 10.f, 0.f) * .04f);
    rear_steer += std::clamp(want - rear_steer, -.08f, .08f);
    const auto pressed = [&](uint16_t bit, int k) { return pad.buttons & bit ? (pad.pressure[k] ? float(pad.pressure[k]) / 255.f : 1.f) : 0.f; };
    netplay_towed::Pedals p{rear_steer, pressed(PAD_CROSS, 6), pressed(PAD_SQUARE, 7),
                            pad.buttons & pad_mapping::kDriveBit[pad_mapping::DRIVE_HANDBRAKE] ? 1.f : 0.f,
                            (pad.buttons & pad_mapping::kDriveBit[pad_mapping::DRIVE_REVERSE]) != 0};
    if (p.reverse) p.gas = 1;
    rear_pedals[static_cast<uint8_t>(front)] = {p, tick, now_us()};
    if (tick % 2) return;
    Writer w; w.u32(event_id); w.u32(tick); w.u8(static_cast<uint32_t>(front)); netplay_towed::put(w, p);
    send_to(host_addr, K_PEDALS, my_id, w);
}
// Both sides hear about chains: a guest from the host (sender 0), the host from the guest whose pair or pedals they are.
void Session::Impl::hear_chain(uint8_t kind, Reader &r, uint8_t sender, uint64_t t, bool in_event) {
    const uint32_t id = r.u32(), sent = r.u32();
    if (!r.ok || id != event_id || !in_event || !bound || !go || abort_requested) return;
    if (kind == K_TOWED) {
        while (r.p < r.e) {
            netplay_towed::Row row;
            if (!netplay_towed::get(r, row) || row.slot >= roster.size() || (sender != 0 && roster[row.slot].owner != sender)) return;
            if (int(row.slot) != my_slot || role == Role::Guest) towed_follower.hear(sent, row);
        }
        return;
    }
    const uint32_t slot = r.u8();
    netplay_towed::Pedals pedals;
    if (!netplay_towed::get(r, pedals) || r.p != r.e || slot >= roster.size() || (sender != 0 && roster[slot].rear != sender)) return;
    Rear &rear = rear_pedals[static_cast<uint8_t>(slot)];
    if (rear.at && sent <= rear.tick && t - rear.at < netplay_towed::kPedalsLastUs) return;
    rear = {pedals, sent, t};
    if (role != Role::Host) return;
    if (const auto front = peers.find(roster[slot].owner); front != peers.end() && front->second.alive && front->second.waiting_event != event_id) {
        Writer w; w.u32(id); w.u32(sent); w.u8(slot); netplay_towed::put(w, pedals);
        send_to(front->second.addr, K_PEDALS, 0, w);
    }
}
bool Session::Impl::rear_drives(uint32_t car) {
    if (rear_pedals.empty()) return false;
    for (const auto &link : towed) if (link.car == car) {
        const auto it = rear_pedals.find(static_cast<uint8_t>(link.slot));
        if (it == rear_pedals.end()) return false;
        const auto &p = it->second.pedals;
        if (now_us() - it->second.at > netplay_towed::kPedalsLastUs) {   // he left: it rolls behind its partner again
            rear_pedals.erase(it);
            driver_eyes::steer(car, {});
            return false;
        }
        driver_eyes::steer(car, {.steer = p.steer, .gas = p.gas, .brake = p.brake, .handbrake = p.handbrake, .reverse = p.reverse});
        return true;
    }
    return false;
}
// The host tells everybody about all of them, a page at a time; a guest tells the host about its own.
void Session::Impl::towed_send() {
    if (towed.empty()) return;
    const uint32_t every = role == Role::Guest ? 6 : 6 * std::max<uint32_t>(1, (static_cast<uint32_t>(alive_count()) + 3) / 4);
    if (tick - towed_sent < every) return;
    towed_sent = tick;
    Writer w; w.u32(event_id); w.u32(tick);
    netplay_towed::Row row;
    if (role == Role::Guest) {
        for (const auto &link : towed) if (int(link.slot) == my_slot && netplay_towed::read(link, row)) netplay_towed::put(w, row);
        if (w.b.size() > 8) send_to(host_addr, K_TOWED, my_id, w);
        return;
    }
    for (size_t i = 0; i < std::min(towed.size(), netplay_towed::kRowsPerPage); ++i)
        if (netplay_towed::read(towed[(towed_next + i) % towed.size()], row)) netplay_towed::put(w, row);
    towed_next = (towed_next + netplay_towed::kRowsPerPage) % towed.size();
    for (const auto &kv : peers) if (sees(kv.second)) send_to(kv.second.addr, K_TOWED, 0, w);
}

// After every world step. Host: the score goes out ten times a second. Guest: it is held against the score kept here.
void Session::Impl::referee_step() {
    const uint32_t type = ee_r32(kNativeEventType);
    if (role == Role::Guest && completion_mode == EventCompletionMode::LastMan) {
        for (const auto &car : standings) {
            const uint32_t driver = ee_r32(battle_layout::kDriverTable + 4 * car.slot);
            if (car.state != EventFinishState::Eliminated || !driver || (driver & 3) || driver > EE_RAM_SIZE - 0x100 || ee_r32(driver + 0x94) == 3) continue;
            ee_w32(driver + 0x94, 3);
            const auto saved = g_ee;
            g_ee.r[4].ud[0] = driver; g_ee.r[31].ud[0] = 0;
            ee_call(0x001B9578);   // out of the race: stops the car and tells the player
            g_ee = saved;
        }
    }
    if (completion_mode == EventCompletionMode::Battle) return;   // it has its own (BattleFrame)
    const auto where = netplay_referee::regions(type);
    if (where.empty()) return;
    const auto own = netplay_referee::capture(where);
    netplay_car::State ball_now;
    const bool have_ball = netplay_referee::read_ball(type, ball_now);
    if (role == Role::Host) {
        // About 30 KB/s for one friend, shared out when there are many.
        const uint32_t every = 6 * std::max<uint32_t>(1, (static_cast<uint32_t>(alive_count()) + 3) / 4);
        if (tick - referee_sent < every) return;
        referee_sent = tick;
        const auto send = [&](const Writer &w) { for (const auto &kv : peers) if (sees(kv.second)) send_to(kv.second.addr, K_REFEREE, 0, w); };
        for (const uint8_t page : referee_sender.due(own, tick, 3)) {
            Writer w; w.u32(event_id); w.u32(tick); w.u16(static_cast<uint32_t>(own.size())); w.u8(page);
            for (size_t i = page * netplay_referee::kPageWords; i < std::min(own.size(), (page + 1) * netplay_referee::kPageWords); ++i) w.u32(own[i]);
            send(w);
        }
        if (have_ball) {
            Writer w; w.u32(event_id); w.u32(tick); w.u16(0); w.u8(kBallPage);
            for (float v : ball_now.pose) w.f32(v);
            for (float v : ball_now.vel) w.f32(v);
            for (float v : ball_now.ang) w.f32(v);
            send(w);
        }
        return;
    }
    referee.remember(tick, own);
    for (const auto &page : referee_pages)
        for (const auto &fix : referee.compare(page.tick, page.first, page.words, EE_RAM_SIZE)) {
            static const bool dbg = std::getenv("EOD_NETPLAY_DEBUG") != nullptr;
            if (dbg) std::fprintf(stderr, "[referee] t=%u type=%x word=%zu here=%08x host=%08x\n", tick, type, fix.word, own[fix.word], fix.value);
            netplay_referee::write(where, fix.word, fix.value);
        }
    referee_pages.clear();
    if (!have_ball) return;
    ball_seen[tick % ball_seen.size()] = {tick, ball_now};
    if (!host_ball || host_ball->first <= ball_tick) return;
    const auto &[at, theirs] = *host_ball;
    const auto &seen = ball_seen[std::min(at, tick) % ball_seen.size()];
    ball_tick = at;
    if (seen.first != std::min(at, tick)) return;
    float place[3], speed[3], spin[3], off = 0;
    for (int k = 0; k < 3; ++k) {
        place[k] = theirs.pose[9 + k] - seen.second.pose[9 + k];
        speed[k] = theirs.vel[k] - seen.second.vel[k];
        spin[k] = theirs.ang[k] - seen.second.ang[k];
        off += place[k] * place[k];
    }
    off = std::sqrt(off);
    ball_worst = std::max(ball_worst, off);
    static const bool dbg = std::getenv("EOD_NETPLAY_DEBUG") != nullptr;
    if (dbg && at / 300 != ball_logged) { ball_logged = at / 300; std::fprintf(stderr, "[referee] t=%u ball off by %.2f m, worst %.2f m\n", tick, off, ball_worst); ball_worst = 0; }
    if (off < .03f) return;
    const float take = off > 6.f ? 1.f : .3f;   // a small difference closes over a few updates, a goal reset at once
    const auto shift = [&](netplay_car::State &s) {
        for (int k = 0; k < 3; ++k) { s.pose[9 + k] += place[k] * take; s.vel[k] += speed[k] * take; s.ang[k] += spin[k] * take; }
    };
    shift(ball_now);
    netplay_referee::write_ball(ball_now);
    for (auto &past : ball_seen) if (tick - past.first < ball_seen.size()) shift(past.second);   // or the same error would count twice
}

void Session::step_end() {
    Impl &d = *d_;
    if (!in_event_ || !d.bound || !d.go || d.abort_requested || d.result_until || d.role == Impl::Role::None) return;
    d.sync_bodywork();
    if (netplay_impact_fixture::enabled()) {
        auto &observation = netplay_impact_fixture::observation;
        if (observation.started && observation.event == d.event_id && observation.tick <= 180) {
            for (unsigned i = 0; i < netplay_impact_fixture::collider_count(); ++i) {
                const auto car = observation.cars[i];
                netplay_car::State state;
                if (!netplay_car::read(car, state)) continue;
                if (observation.tick == 0 || observation.tick == 120 || observation.tick == 180) {
                    const auto detail = netplay_damage::capture(car);
                    uint32_t hash = 2166136261u;
                    for (uint8_t b : detail) hash = (hash ^ b) * 16777619u;
                    std::fprintf(stderr, "[netplay-impact] shape event=%u tick=%u slot=%u bytes=%zu hash=%08x panels=%04x wheels=%x\n",
                                 observation.event, observation.tick, i, detail.size(), hash,
                                 detail.empty() ? 0 : (detail[1] << 8) | detail[2], detail.empty() ? 0 : detail[3]);
                }
                std::fprintf(stderr, "[netplay-impact] sample event=%u tick=%u local=%u slot=%u x=%.5f y=%.5f z=%.5f vx=%.5f vz=%.5f damage=%.6f wreck=%u native_tick=%u paused=%u\n",
                             observation.event, observation.tick, observation.local_slot, i,
                             state.pose[9], state.pose[10], state.pose[11], state.vel[0], state.vel[2], state.damage, ee_r32(car + 0x1BE8),
                             ee_r32(0x003CDA8C), ee_r32(0x003CDAC4));
            }
            if (observation.local_slot == 2 && observation.observer) {
                netplay_car::State third;
                if (netplay_car::read(observation.observer, third))
                    std::fprintf(stderr, "[netplay-impact] observer tick=%u x=%.5f z=%.5f gas=%.5f\n",
                                 observation.tick, third.pose[9], third.pose[11], third.gas);
            }
            ++observation.tick;
        }
    }
    d.referee_step();
    d.towed_send();
    // Update Wave 3 mode sync (green flag lock, trailer hitch->DNF, damage/totaled parity).
    {
        auto &ms = netplay::modes_sync::engine();
        if (ee_r32(0x3cf198) != 0) ms.on_green_flag(d.tick);
        for (uint32_t i = 0; i < d.roster.size() && i < netplay::modes_sync::kMaxSlots; ++i) {
            const uint32_t car = netplay_car::car_of_slot(i);
            if (!car) continue;
            netplay_car::State cur;
            if (netplay_car::read(car, cur)) {
                ms.sync_slot_damage(static_cast<uint8_t>(i), cur.damage, cur.damage_stage, cur.damage_stage >= 10);
                if (ms.is_trailer_mode()) {
                    const bool intact = netplay_car::attached_trailer(car) != 0;
                    ms.update_trailer_hitch(static_cast<uint8_t>(i), intact, d.tick, ms.slot_state(static_cast<uint8_t>(i)).lap);
                }
            }
        }
    }
    d.hits_felt();
    for (auto &kv : d.shown) {
        if (kv.first < 0 || static_cast<size_t>(kv.first) >= d.roster.size()) continue;
        uint32_t car = netplay_car::car_of_slot((uint32_t)kv.first);
        if (!car || !netplay_car::is_puppet(car)) continue;
        if (d.role == Impl::Role::Host) {
            auto peer = d.peers.find(d.roster[kv.first].owner);
            if (peer != d.peers.end() && peer->second.impact_through) {
                // It was placed one step ahead for this contact, then the solver moved it another: take one back.
                netplay_car::State body;
                if (peer->second.impact_from == d.tick && netplay_car::read(car, body)) {
                    netplay_car::take_back_step(body, kv.second, d.stood[size_t(kv.first)]);
                    netplay_car::write(car, body);
                }
                continue;
            }
        }
        auto remote = d.remote.find(kv.first);
        if (remote != d.remote.end() && (remote->second.stalled() || d.loose.count(kv.first))) {
            netplay_car::State native;
            if (netplay_car::read(car, native)) remote->second.follow_native(native);
        } else {
            // ASSERT-NET-PARITY: Do not zero or clobber puppet velocity if native solver
            // imparted a collision impulse this tick; preserve post-step velocity while keeping pose synced.
            netplay_car::State post_step;
            netplay_car::State to_write = kv.second;
            if (netplay_car::read(car, post_step)) {
                const float dvx = post_step.vel[0] - kv.second.vel[0];
                const float dvz = post_step.vel[2] - kv.second.vel[2];
                if (dvx * dvx + dvz * dvz > 1.0f) {
                    to_write.vel[0] = post_step.vel[0];
                    to_write.vel[1] = std::clamp(post_step.vel[1], -18.0f, 18.0f);
                    to_write.vel[2] = post_step.vel[2];
                }
            }
            netplay_car::write(car, to_write);
        }
        netplay_car::write_condition(car, kv.second);
    }
    ++d.tick;
    static const bool dbg = std::getenv("EOD_NETPLAY_DEBUG") != nullptr;
    if (dbg && d.tick % 60 == 0) {
        netplay_car::State me;
        if (d.my_slot >= 0 && netplay_car::read(netplay_car::car_of_slot((uint32_t)d.my_slot), me))
            std::fprintf(stderr, "[netplay] t=%u own slot %d pos %.2f %.2f %.2f speed %.1f steer %.3f gas %.3f brake %.3f native_frame %llu\n", d.tick, d.my_slot, me.pose[9], me.pose[10], me.pose[11], std::sqrt(me.vel[0] * me.vel[0] + me.vel[2] * me.vel[2]), me.steer, me.gas, me.brake, (unsigned long long)ee_r32(0x3CDA8C));
        for (uint32_t i = 0; i < d.roster.size(); ++i)
            if (d.roster[i].owner != 0xFF && (int)i != d.my_slot && d.shown.count((int)i))
                std::fprintf(stderr, "[netplay] t=%u remote slot %u shown %.2f %.2f %.2f (newest tick %.0f)\n", d.tick, i, d.shown[(int)i].pose[9], d.shown[(int)i].pose[10], d.shown[(int)i].pose[11], d.remote[(int)i].newest_tick());
    }
    const uint64_t t = now_us();
    if (d.role == Impl::Role::Guest) {
        netplay_car::State s;
        if (d.my_slot >= 0 && netplay_car::read(netplay_car::car_of_slot((uint32_t)d.my_slot), s)) {
            netplay_car::State s2;
            const bool have_p2 = d.my_slot_p2 >= 0 && netplay_car::read(netplay_car::car_of_slot((uint32_t)d.my_slot_p2), s2);
            Writer w; w.u32(d.event_id); w.u32(d.impact_applied); w.u32(d.tick);
            w.u8(have_p2 ? 2 : 1);
            const auto put = [&](int slot, uint32_t age, const netplay_car::State &car) {
                const auto record = snapshot::encode(static_cast<uint8_t>(slot), age, car);
                w.b.insert(w.b.end(), record.begin(), record.end());
            };
            if (d.predicted_impact_at) put(d.my_slot, d.tick - d.predicted_impact_at, d.before_contact);
            else put(d.my_slot, 0, s);
            if (have_p2) put(d.my_slot_p2, 0, s2);
            if (d.completion_mode == EventCompletionMode::Battle &&
                static_cast<size_t>(d.my_slot) < d.battle.seats.size())
                w.u32(d.battle.seats[d.my_slot].spawn_tick);
            d.send_to(d.host_addr, K_SNAP, d.my_id, w);
            d.tell_hits(s);
        }
    } else {
        const size_t guests = static_cast<size_t>(d.alive_count());
        d.encode_field(t);
        for (auto &kv : d.peers) {
            Peer &p = kv.second; if (!d.sees(p)) continue;
            const bool watcher = p.waiting_event == d.event_id;
            if (p.impact_through && !(d.tick & 1)) {
                for (size_t i = 0; i < d.roster.size(); ++i) {
                    if (d.roster[i].owner != p.id) continue;
                    if ((!p.impact_revision || p.impact_revision < p.impact_through) &&
                        netplay_car::read(netplay_car::car_of_slot(i), p.impact_state)) {
                        p.impact_revision = d.tick;
                        if (p.told_easing.active()) p.impact_state = p.told_easing.settled(p.impact_state);
                        if (netplay_impact_fixture::enabled() || std::getenv("EOD_NETPLAY_TEST_CHICKEN"))
                            std::fprintf(stderr, "[netplay-impact] confirmed event=%u revision=%u slot=%zu vx=%.6f vz=%.6f damage=%.6f stage=%u\n",
                                         d.event_id, p.impact_revision, i, p.impact_state.vel[0], p.impact_state.vel[2],
                                         p.impact_state.damage, p.impact_state.damage_stage);
                    }
                    if (p.impact_revision) {
                        Writer correction; correction.u32(d.event_id);
                        put_car(correction, i, p.impact_revision, p.impact_state);
                        correction.u32(p.impact_feedback.tick);
                        correction.f32(p.impact_feedback.flash);
                        correction.f32(p.impact_feedback.shake);
                        if (d.completion_mode == EventCompletionMode::Battle) correction.u32(d.battle.seats[i].spawn_tick);
                        d.send_to(p.addr, K_IMPACT_STATE, 0, correction);
                    }
                    break;
                }
            }
            for (uint32_t i = 0; i < d.roster.size(); ++i) {
                const auto &car = d.field[i];
                if ((d.roster[i].owner == p.id && !watcher) || !car.valid) continue;
                float rate = .25f;
                if (p.has_latest) {
                    const float dx = car.position[0] - p.latest.pose[9], dz = car.position[2] - p.latest.pose[11];
                    rate = snapshot::Schedule::rate(dx * dx + dz * dz, guests);
                }
                p.schedule.add(static_cast<uint8_t>(i), rate);
            }
            Writer w; w.b.reserve(kMaxDatagramBytes);
            w.u32(d.event_id); w.u32(d.tick); w.u8(0);
            const size_t sent = p.schedule.send(d.roster.size(), snapshot::Schedule::budget(guests), [&](uint8_t slot) {
                w.b.insert(w.b.end(), d.field[slot].record.begin(), d.field[slot].record.end());
            });
            if (!sent) continue;
            w.b[8] = static_cast<uint8_t>(sent);
            d.send_to(p.addr, K_SNAP, 0, w);
        }
    }
}

int Session::online_ai_override() const {
    const Impl &d = *d_;
    if (!in_event_ || d.event_ai_count < 0) return -1;
    return std::clamp(d.event_ai_count, 0, LobbyInvariants::kMaxExplicitAiBots);
}

Session &session() { static Session s; return s; }
namespace {
const bool g_registered = [] {
    namespace H = netplay_hooks;
    H::remote_driver_car = [](uint32_t car) { return session().remote_driver_car(car); };
    H::chicken_authority = [] { return session().chicken_authority(); };
    H::chicken_player_slot = [](uint32_t slot) { return session().chicken_player_slot(slot); };
    H::chicken_launch = [](uint32_t slot, const float p[3], const float v[3]) { session().chicken_launch(slot, p, v); };
    H::chicken_blast = [](uint32_t slot, const float p[3]) { session().chicken_blast(slot, p); };
    H::chicken_prop_contact = [](uint32_t s, uint32_t b, uint32_t p, uint32_t i) { session().chicken_prop_contact(s, b, p, i); };
    H::chicken_victim = [](uint32_t slot) { session().chicken_victim(slot); };
    H::eligible_battle_slots = [] { return session().eligible_battle_slots(); };
    H::car_contact = [](uint32_t car, int32_t other) { return session().car_contact(car, other); };
    H::damage_feedback = [](uint32_t car, float flash, float shake) { session().record_damage_feedback(car, flash, shake); };
    H::race_rules = [] { return session().online_rules(); };
    H::race_tuning = [] { return session().online_tuning(); };
    H::menu_enter = [] { session().menu_enter(); };
    H::menu_leave = [] { session().menu_leave(); };
    H::menu_held = [] { session().menu_held(); };
    H::take_start = [](H::StartInfo &i) { return session().take_start(i); };
    H::player_seat = [](uint32_t slot) { return session().player_seat(slot); };
    H::host_seat = [] { return session().host_seat(); };
    netplay_towed::rear_drives = [](uint32_t car) { return session().rear_drives(car); };
    H::last_man_out = [](uint32_t slot) { return session().last_man_out(slot); };
    H::race_order = [](uint32_t *order, uint32_t cars) { return session().race_order(order, cars); };
    H::official_results = [](unified_results::RaceResults &r) { session().official_results(r); };
    H::race_running = [] { return session().event_active() && session().step_allowed(); };
    H::car_chosen = [](uint32_t v) { session().car_chosen(v, ""); };
    H::track_chosen = [](const std::string &t) { session().track_chosen(t); };
    H::wait_track = [](std::string &t) { return session().wait_track(t); };
    H::event_ended = [] { session().event_ended(); };
    H::event_active = [] { return session().event_active(); };
    H::active = [] { return session().active(); };
    H::is_host = [] { return session().is_host(); };
    H::remote_humans = [] { return session().remote_humans(); };
    H::online_ai_override = [] { return session().online_ai_override(); };
    H::roster_pre = [](uint32_t d) { session().roster_pre(d); };
    H::roster_post = [](uint32_t d) { session().roster_post(d); };
    return true;
}();
}
}  // namespace netplay
