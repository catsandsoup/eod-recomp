// Garage Code server: admission, forwarding, isolation, presence, expiry, public list, free-tier limits,
// plus v1.4 extensions: 80m voice culling, appearance cache replay, PlayerID eviction, 3-tier QoS, 0-alloc proof.
#include "../tools/relay/relay_core.h"
#include "../src/battle_layout.h"
#include "../src/netplay_design_offer.h"
#include "../src/netplay_livery.h"
#include "../src/netplay_mod_stream.h"
#include "../src/netplay_wire.h"
#include <cstdio>
#include <cstdlib>
#include <new>

static bool g_forbid_allocs = false;
static uint64_t g_alloc_count = 0;

__attribute__((noinline)) void *operator new(size_t n) {
    if (g_forbid_allocs) ++g_alloc_count;
    void *p = std::malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    return p;
}
__attribute__((noinline)) void *operator new[](size_t n) { return ::operator new(n); }
__attribute__((noinline)) void operator delete(void *p) noexcept { std::free(p); }
__attribute__((noinline)) void operator delete(void *p, size_t) noexcept { std::free(p); }
__attribute__((noinline)) void operator delete[](void *p) noexcept { std::free(p); }
__attribute__((noinline)) void operator delete[](void *p, size_t) noexcept { std::free(p); }

using namespace garage_relay;
static void require(bool ok, const char *what) { if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); std::exit(1); } }
static_assert(kMaxPlayers == battle_layout::kMaxCars);
static_assert(netplay::K_VOICE == kWireVoice && kWireVoice == 18);
static_assert(netplay::K_MAP_CHUNK == 33 && netplay::mod_stream::wire::K_MOD_CHUNK == 0x43 &&
              netplay::livery::kChunkMessage == 0x62 && netplay::design_offer::kPackageChunk == 0x66);

struct Sent { Address to; std::string data; char kind() const { return data[4]; } std::string body() const { return data.substr(21); } };
struct Bench {
    std::vector<Sent> out; double now = 70;
    uint64_t zero_alloc_sends = 0;
    Relay relay;
    explicit Bench(bool direct = true) : relay([this](const Address &a, const uint8_t *p, size_t n) {
        if (g_forbid_allocs) { ++zero_alloc_sends; return; }
        out.push_back({a, std::string((const char *)p, n)});
    }, Key{7}, direct) {}
    static Address address(int who) { return {0x7F000001, uint16_t(5000 + who)}; }
    std::vector<Sent> packet(int who, char kind, const std::string &body = "", int token = -1) {
        out.clear();
        const std::string p = std::string("EOR1") + kind + std::string(16, char(token < 0 ? who : token)) + body;
        relay.handle((const uint8_t *)p.data(), p.size(), address(who), now);
        return out;
    }
    std::vector<Sent> admit(int who, char kind, const std::string &key, uint64_t player_id = 0, bool send_id = false) {
        std::string tail;
        if (send_id) {
            tail.resize(8);
            for (int i = 0; i < 8; ++i) tail[i] = char((player_id >> (56 - 8 * i)) & 0xFF);
        }
        const auto first = packet(who, kind, key + std::string(16, '\0') + tail);
        require(first.size() == 1 && first[0].kind() == 'C', "address is challenged first");
        return packet(who, kind, key + first[0].body() + tail);
    }
    std::vector<Sent> list(int who, unsigned page) {
        const std::string ask = std::string{char(page >> 8), char(page)} + std::string(18, '\0');
        const auto first = packet(who, 'L', ask + std::string(16, '\0'));
        require(first.size() == 1 && first[0].kind() == 'C' && first[0].data.size() <= 57, "an unproven list request is never amplified");
        return packet(who, 'L', ask + first[0].body());
    }
};
static std::string route(const std::string &generation, unsigned r, const std::string &game) { return generation + char(r >> 8) + char(r) + game; }

static std::string pos_body(float x, float y, float z) {
    std::string b(12, '\0');
    auto put = [&](size_t off, float v) {
        uint32_t u = 0; std::memcpy(&u, &v, 4);
        b[off] = char(u >> 24); b[off + 1] = char(u >> 16); b[off + 2] = char(u >> 8); b[off + 3] = char(u);
    };
    put(0, x); put(4, y); put(8, z);
    return b;
}

static std::string appearance_body(const std::array<uint8_t, kSha256Bytes> &sha, uint16_t declared_len, const std::string &payload) {
    std::string b;
    b.append(reinterpret_cast<const char *>(sha.data()), sha.size());
    b.push_back(char(declared_len >> 8));
    b.push_back(char(declared_len));
    b.append(payload);
    return b;
}

int main() {
    const std::string room(20, 'r'), friend_key(20, 'f'), game = std::string("\x7d\x3e\x01\x00", 4) + "fixture";
    {
        Bench b;
        const auto host = b.admit(1, 'H', room);
        require(host[0].kind() == 'R', "host registered");
        const std::string gen = host[0].body();
        require(b.admit(4, 'H', room)[0].body() == "C", "code in use");
        require(b.admit(4, 'j', std::string(20, '?'))[0].body() == "N", "no such room");
        require(b.admit(2, 'j', room)[0].kind() == 'R', "guest registered");
        const auto joined = b.admit(3, 'J', room);
        require(joined.size() == 4 && joined[1].kind() == 'N' && joined[2].kind() == 'P' && joined[3].kind() == 'P', "direct guest is introduced");
        auto got = b.packet(2, 'D', route(gen, 1, game));
        require(got.size() == 1 && got[0].to == Bench::address(1) && got[0].data == std::string("EOR1D") + std::string(16, 1) + route(gen, 2, game), "guest reaches host");
        require(b.packet(1, 'D', route(gen, 3, game)).at(0).to == Bench::address(3), "host reaches a guest");
        require(b.packet(2, 'D', route(gen, 3, game)).empty(), "guests cannot reach each other");
        require(b.packet(2, 'D', route(gen, 1, game), 0).empty(), "wrong token rejected");
        require(b.packet(2, 'D', route("zzzz", 1, game)).empty(), "old room rejected");
        b.packet(3, 'X');
        require(b.packet(1, 'D', route(gen, 3, game)).empty(), "departed guest unreachable");
        b.admit(3, 'j', room);
        require(b.packet(1, 'D', route(gen, 3, game)).empty() && b.packet(1, 'D', route(gen, 4, game)).size() == 1, "routes are never reused");
        b.packet(1, 'X');
        require(!b.relay.rooms() && !b.relay.members(), "host leaving closes the room");
    }
    {
        Bench b; Key key; key.fill('r');
        b.admit(1, 'H', room);
        for (const auto &[sent, want] : {std::pair{128, 128}, {255, 128}, {17, 17}, {0, 1}}) {
            b.packet(1, 'A', std::string(1, char(sent)));
            require(b.relay.players(key) == want, "player count clamped");
        }
        b.packet(1, 'A', std::string(1, 2) + friend_key);
        require(b.packet(9, 'Q', friend_key).at(0).body() == friend_key + char(2), "friend sees the host");
        require(b.admit(2, 'j', friend_key)[0].kind() == 'R', "friend key joins");
        b.now += kLease + 1; b.relay.expire(b.now);
        require(!b.relay.members() && b.packet(9, 'Q', friend_key).empty(), "silent room expires");
    }
    {
        Bench b;
        const auto cookie = b.packet(1, 'H', room + std::string(16, '\0'))[0].body();
        b.packet(2, 'H', room + cookie, 1);
        require(!b.relay.rooms(), "a cookie only works from its own address");
    }
    {   // The game crashed while hosting, and hosts again from the same address before the old room expires.
        Bench b; b.admit(1, 'H', room);
        const std::string key(20, 'n');
        const std::string cookie = b.packet(1, 'H', key + std::string(16, '\0'), 9)[0].body();
        const auto again = b.packet(1, 'H', key + cookie, 9);
        require(again.size() == 1 && again[0].kind() == 'R', "a restarted host gets its new room at once");
        require(b.relay.rooms() == 1 && b.admit(2, 'j', key)[0].kind() == 'R', "friends can join the restarted host");
        require(b.admit(3, 'j', room)[0].body() == "N", "the dead room is gone");
    }
    {
        Bench b(false);
        b.admit(1, 'H', room);
        std::map<int, std::string> pending;
        for (int guest : {2, 3, 4}) {
            const auto got = b.admit(guest, 'J', room);
            require(got.size() == 2 && got[1].kind() == 'N' && got[1].to == Bench::address(1) && got[1].data.size() == 43, "relay-only admission shares no address");
            require(uint8_t(got[1].data[41]) * 256 + uint8_t(got[1].data[42]) == 10000, "ten seconds to join");
            pending[guest] = got[1].data.substr(0, 41);
        }
        const std::string ended(2, '\0');
        require(b.packet(2, 'X').at(0).data == pending[2] + ended && b.packet(3, 'F').at(0).data == pending[3] + ended, "cancel and accept end the wait");
        b.out.clear(); b.relay.expire(b.now + 10);
        require(b.out.at(0).data == pending[4] + ended, "join attempt times out");
    }
    {   // public list: private rooms stay hidden, every page fits a datagram, nothing is lost or repeated
        Bench b; std::set<std::string> want, got;
        for (int i = 1; i <= 60; ++i) {
            b.admit(i, 'H', std::string(19, 'k') + char(i));
            if (i == 7) continue;
            const std::string info = "lobby " + std::to_string(i) + std::string(80, '.');
            b.packet(i, 'I', info); want.insert(info);
        }
        b.packet(3, 'A', std::string(1, 100));
        b.packet(5, 'I', ""); want.erase("lobby 5" + std::string(80, '.'));
        unsigned pages = 1;
        for (unsigned page = 0; page < pages; ++page) {
            const auto reply = b.list(200, page);
            require(reply.size() == 1 && reply[0].kind() == 'L' && reply[0].data.size() <= 1200, "list page fits");
            const auto body = reply[0].body(); pages = uint8_t(body[2]) * 256 + uint8_t(body[3]);
            size_t at = 5;
            for (int i = 0; i < uint8_t(body[4]); ++i) {
                const size_t n = uint8_t(body[at]); const auto info = body.substr(at + 1, n); at += 1 + n;
                if (!page && !i) require(info.starts_with("lobby 3."), "fullest lobby first");
                require(got.insert(info).second, "listed once");
            }
            require(at == body.size(), "list page parses exactly");
        }
        require(got == want, "every public lobby listed, private ones hidden");
        require(b.list(200, 999)[0].body()[4] == 0, "page past the end is empty");
        b.packet(4, 'I', std::string(kMaxInfo + 1, 'x'));
        require(got.count("lobby 4" + std::string(80, '.')), "oversized description ignored");
    }
    {   // limits: downloads give way to racing, and nothing is forwarded past the free monthly traffic
        Bench b; const auto gen = b.admit(1, 'H', room)[0].body(); b.admit(2, 'j', room);
        const std::string chunk = std::string("\x7d\x3e\x43\x00", 4) + std::string(1200, 'm'), snap = std::string("\x7d\x3e\x0c\x00", 4) + std::string(1200, 's');
        int chunks = 0; while (!b.packet(1, 'D', route(gen, 2, chunk)).empty()) ++chunks;
        require(chunks > 100 && chunks < 1000, "downloads are throttled");
        require(!b.packet(1, 'D', route(gen, 2, snap)).empty(), "race traffic still passes");
        b.now += 1;
        size_t cars = 0;   // 127 guests at 60 packets a second, 330 bytes each
        for (int i = 0; i < 60 * 127; ++i) { b.now += 1. / (60 * 127); cars += b.packet(1, 'D', route(gen, 2, snap.substr(0, 334))).size(); }
        require(cars == 60 * 127, "a full 128-player race fits the room limit");
        b.relay.month_bytes = kMonthlyBytes;
        require(b.packet(1, 'D', route(gen, 2, snap)).empty(), "stops before leaving the free allowance");
    }
    {   // v1.4 AC-59: per-room position table & 80m voice culling in Home Base vs global in Active Eve
        Bench b; Key key; key.fill('r');
        const auto gen = b.admit(1, 'H', room)[0].body();
        b.admit(2, 'j', room);
        const std::string voice_pkt = std::string("\x7d\x3e", 2) + char(netplay::K_VOICE) + '\x00' + std::string(80, 'v');
        // Set host at (0,0,0) and guest at (85.0, 0, 0) via 'S' packet
        b.packet(1, 'S', pos_body(0.0f, 0.0f, 0.0f));
        b.packet(2, 'S', pos_body(85.0f, 0.0f, 0.0f));
        require(!b.relay.in_active_eve(key), "default is Home Base (in_active_eve == false)");
        // Guest cannot toggle in_active_eve
        b.packet(2, 'V', std::string(1, '\x01'));
        require(!b.relay.in_active_eve(key) && !b.relay.set_active_eve(Bench::address(2), true), "only host can set in_active_eve");
        // At 85.0 m in Home Base: 0 voice packets forwarded
        int fwd_85 = 0;
        for (int i = 0; i < 50; ++i) fwd_85 += int(b.packet(1, 'D', route(gen, 2, voice_pkt)).size());
        require(fwd_85 == 0 && b.relay.stats.voice_culled == 50, "85.0 m in Home Base drops 100% of voice");
        // Move guest to 79.0 m in Home Base: 100% forwarded
        b.packet(2, 'S', pos_body(79.0f, 0.0f, 0.0f));
        int fwd_79 = 0;
        for (int i = 0; i < 50; ++i) fwd_79 += int(b.packet(1, 'D', route(gen, 2, voice_pkt)).size());
        require(fwd_79 == 50, "79.0 m in Home Base forwards 100% of voice");
        // Move guest to 500.0 m and enable Active Eve (host-only 'V'): 100% forwarded globally
        b.packet(2, 'S', pos_body(500.0f, 0.0f, 0.0f));
        b.packet(1, 'V', std::string(1, '\x01'));
        require(b.relay.in_active_eve(key), "host enabled Active Eve");
        int fwd_500_eve = 0;
        for (int i = 0; i < 50; ++i) fwd_500_eve += int(b.packet(1, 'D', route(gen, 2, voice_pkt)).size());
        require(fwd_500_eve == 50, "500.0 m in Active Eve forwards 100% of voice");
        std::printf("[AC-59 voice_cull] home_85m=%d/50 home_79m=%d/50 eve_500m=%d/50 culled=%llu\n",
                    fwd_85, fwd_79, fwd_500_eve, (unsigned long long)b.relay.stats.voice_culled);
    }
    {   // v1.4 AC-31/32/44: committed VehicleAppearancePacket + livery SHA-256 cache & late-join replay
        Bench b(false);
        b.admit(1, 'H', room);
        b.admit(2, 'j', room);
        b.packet(2, 'F');
        std::array<uint8_t, kSha256Bytes> sha1{}, sha2{};
        sha1.fill(0xA1); sha2.fill(0xB2);
        const std::string app1(120, 'H'), app2(192, 'G');
        // Reject zero-length, oversized (> 192), and partial/truncated packets
        b.packet(1, 'U', appearance_body(sha1, 0, ""));
        require(b.relay.member_appearance(Bench::address(1)) == nullptr, "zero-length appearance rejected");
        b.packet(1, 'U', appearance_body(sha1, 193, std::string(193, 'x')));
        require(b.relay.member_appearance(Bench::address(1)) == nullptr, "oversized (>192B) appearance rejected");
        b.packet(1, 'U', appearance_body(sha1, 100, std::string(50, 'p')));
        require(b.relay.member_appearance(Bench::address(1)) == nullptr, "partial/truncated appearance rejected");
        require(!b.relay.set_member_appearance(Bench::address(1), reinterpret_cast<const uint8_t *>(app1.data()), 0, sha1), "helper rejects size 0");
        require(!b.relay.set_member_appearance(Bench::address(1), reinterpret_cast<const uint8_t *>(app1.data()), 193, sha1), "helper rejects size > 192");
        // Commit valid appearances for host (route 1) and guest 2 (route 2)
        b.packet(1, 'U', appearance_body(sha1, uint16_t(app1.size()), app1));
        b.packet(2, 'U', appearance_body(sha2, uint16_t(app2.size()), app2));
        require(b.relay.member_appearance(Bench::address(1)) != nullptr && b.relay.member_appearance(Bench::address(1))->size == 120, "host appearance cached");
        require(b.relay.member_appearance(Bench::address(2)) != nullptr && b.relay.member_appearance(Bench::address(2))->size == 192, "guest appearance cached at max 192B");
        // Late-joiner 3 connects and finishes admission ('F'): receives 'N' to host + 2 replayed 'U' packets
        b.admit(3, 'j', room);
        const auto on_finish = b.packet(3, 'F');
        require(on_finish.size() == 3 && on_finish[0].kind() == 'N', "finish_admission notifies host and replays 2 appearances");
        int replayed = 0;
        for (size_t i = 1; i < on_finish.size(); ++i) {
            require(on_finish[i].to == Bench::address(3) && on_finish[i].kind() == 'U', "replayed packet is U to late-joiner");
            const std::string body = on_finish[i].body();
            const uint16_t owner = uint16_t(uint8_t(body[0]) << 8 | uint8_t(body[1]));
            const uint16_t len = uint16_t(uint8_t(body[34]) << 8 | uint8_t(body[35]));
            const std::string payload = body.substr(36);
            if (owner == 1) {
                require(len == 120 && payload == app1 && std::memcmp(body.data() + 2, sha1.data(), 32) == 0, "host appearance replayed verbatim");
                ++replayed;
            } else if (owner == 2) {
                require(len == 192 && payload == app2 && std::memcmp(body.data() + 2, sha2.data(), 32) == 0, "guest appearance replayed verbatim");
                ++replayed;
            }
        }
        require(replayed == 2, "both committed appearances replayed to late-joiner");
        std::printf("[AC-31/32/44 appearance] replayed=%d rejected_invalid=5\n", replayed);
    }
    {   // v1.4 AC-35/53: persistent PlayerID stale-lease eviction in a full room
        Bench b(false);
        const auto gen = b.admit(1, 'H', room)[0].body();
        constexpr uint64_t kTargetPlayerId = 0xDEADBEEFCAFE1234ull;
        // Fill room to kMaxMembers (256 guests)
        for (int i = 0; i < int(kMaxMembers); ++i) {
            const uint64_t pid = (i == 42) ? kTargetPlayerId : uint64_t(1000 + i);
            const auto res = b.admit(10 + i, 'j', room, pid, true);
            require(!res.empty() && res[0].kind() == 'R', "guest joins until room is full");
        }
        // Anonymous (pid=0) and unrelated pid are refused with 'F'
        require(b.admit(900, 'j', room)[0].body() == "F", "full room refuses anonymous guest");
        require(b.admit(901, 'j', room, 0x9999999999999999ull, true)[0].body() == "F", "full room refuses unknown player_id");
        // Reconnecting client with kTargetPlayerId from a NEW address evicts stale lease (10+42) and succeeds!
        const auto evicted_join = b.admit(902, 'j', room, kTargetPlayerId, true);
        bool got_registered = false;
        for (const auto &pkt : evicted_join) {
            if (pkt.to == Bench::address(902) && pkt.kind() == 'R') got_registered = true;
        }
        require(got_registered, "matching PlayerID evicts stale lease in full room");
        require(b.relay.member_player_id(Bench::address(902)) == kTargetPlayerId, "new address holds PlayerID");
        require(b.packet(10 + 42, 'D', route(gen, 1, game)).empty(), "evicted stale address cannot forward");
        require(b.packet(902, 'D', route(gen, 1, game)).size() == 1, "reconnected client forwards immediately");
        std::printf("[AC-35/53 player_id_evict] room_capacity=%zu evicted_stale=1 reconnected_ok=1\n", kMaxMembers);
    }
    {   // v1.4 3-tier QoS drop order: Tier 3 drops first -> Tier 2 drops next -> Tier 1 survives longest
        Bench b;
        const auto gen = b.admit(1, 'H', room)[0].body();
        b.admit(2, 'j', room);
        const std::string t3_bulk = std::string("\x7d\x3e", 2) + char(netplay::livery::kChunkMessage) + '\x00' + std::string(1000, 'b');
        const std::string t2_voice = std::string("\x7d\x3e", 2) + char(netplay::K_VOICE) + '\x00' + std::string(1000, 'v');
        const std::string t1_ctrl = std::string("\x7d\x3e\x0c\x00", 4) + std::string(1000, 'c');
        // Phase 1: drain bucket with Tier 3 until Tier 3 drops (at rate/8 remaining)
        int t3_pass = 0;
        while (!b.packet(1, 'D', route(gen, 2, t3_bulk)).empty()) ++t3_pass;
        require(t3_pass > 0, "Tier 3 passes while above half bucket");
        // Verify all 4 bulk wire IDs are blocked now
        for (uint8_t bulk_id : {uint8_t(33), uint8_t(0x43), uint8_t(0x62), uint8_t(0x66)}) {
            const std::string pkt = std::string("\x7d\x3e", 2) + char(bulk_id) + '\x00' + std::string(1000, 'b');
            require(b.packet(1, 'D', route(gen, 2, pkt)).empty(), "all Tier 3 bulk IDs yield below half bucket");
        }
        // Phase 2: Tier 2 (Opus voice) still passes after Tier 3 drops, until rate/16 remaining
        int t2_pass = 0;
        while (!b.packet(1, 'D', route(gen, 2, t2_voice)).empty()) ++t2_pass;
        require(t2_pass > 0, "Tier 2 voice survives after Tier 3 drops");
        require(b.packet(1, 'D', route(gen, 2, t3_bulk)).empty(), "Tier 3 still dropped");
        // Phase 3: Tier 1 (control/transforms) still passes after Tier 2 drops, down to 0
        int t1_pass = 0;
        while (!b.packet(1, 'D', route(gen, 2, t1_ctrl)).empty()) ++t1_pass;
        require(t1_pass > 0, "Tier 1 control survives after Tier 2 drops");
        require(b.packet(1, 'D', route(gen, 2, t2_voice)).empty(), "Tier 2 still dropped");
        std::printf("[3-tier QoS] tier3_passed=%d tier2_passed_after_t3=%d tier1_passed_after_t2=%d\n", t3_pass, t2_pass, t1_pass);
    }
    {   // v1.4 AC-63: 0-alloc proof across 1,000+ Tier 1/2/3 forwards, pos/cull checks, appearance updates, and 30-client disconnect spike
        Bench b(false);
        const auto gen = b.admit(1, 'H', room)[0].body();
        // Enroll 60 guests (30 will disconnect via 'X', 30 will expire via expire(now))
        for (int i = 2; i <= 61; ++i) {
            b.admit(i, 'j', room);
            b.packet(i, 'F');
        }
        // Pre-build raw EOR1 packets on the stack before enabling g_forbid_allocs
        auto make_raw = [&](int who, char kind, const std::string &body) {
            std::array<uint8_t, kHeader + 6 + kMaxPayload> buf{};
            const std::string p = std::string("EOR1") + kind + std::string(16, char(who)) + body;
            std::memcpy(buf.data(), p.data(), p.size());
            return std::pair{buf, p.size()};
        };
        const auto [pkt_t1, len_t1] = make_raw(1, 'D', route(gen, 2, std::string("\x7d\x3e\x0c\x00", 4) + std::string(64, 'c')));
        const auto [pkt_t2, len_t2] = make_raw(1, 'D', route(gen, 2, std::string("\x7d\x3e", 2) + char(netplay::K_VOICE) + '\x00' + std::string(64, 'v')));
        const auto [pkt_t3, len_t3] = make_raw(1, 'D', route(gen, 2, std::string("\x7d\x3e", 2) + char(netplay::livery::kChunkMessage) + '\x00' + std::string(64, 'b')));
        const auto [pkt_pos_host, len_pos_host] = make_raw(1, 'S', pos_body(0.0f, 0.0f, 0.0f));
        const auto [pkt_pos_near, len_pos_near] = make_raw(2, 'S', pos_body(50.0f, 0.0f, 0.0f));
        const auto [pkt_pos_far, len_pos_far] = make_raw(2, 'S', pos_body(120.0f, 0.0f, 0.0f));
        std::array<uint8_t, kSha256Bytes> sha{}; sha.fill(0x55);
        const auto [pkt_app, len_app] = make_raw(2, 'U', appearance_body(sha, 96, std::string(96, 'a')));
        std::array<std::pair<std::array<uint8_t, kHeader + 6 + kMaxPayload>, size_t>, 30> pkt_leave{};
        for (int i = 0; i < 30; ++i) pkt_leave[i] = make_raw(2 + i, 'X', "");

        const Address host_addr = Bench::address(1);
        const Address g2_addr = Bench::address(2);
        std::array<Address, 30> leave_addrs{};
        for (int i = 0; i < 30; ++i) leave_addrs[i] = Bench::address(2 + i);

        // Engage strict 0-alloc guard
        g_alloc_count = 0;
        b.zero_alloc_sends = 0;
        g_forbid_allocs = true;

        b.relay.handle(pkt_pos_host.data(), len_pos_host, host_addr, b.now);
        b.relay.handle(pkt_pos_near.data(), len_pos_near, g2_addr, b.now);
        // 1,200 mixed Tier 1 / Tier 2 / Tier 3 forwards + position/culling + appearance updates
        for (int i = 0; i < 400; ++i) {
            b.now += 0.002;
            b.relay.handle(pkt_t1.data(), len_t1, host_addr, b.now);
            b.relay.handle(pkt_t2.data(), len_t2, host_addr, b.now);
            b.relay.handle(pkt_t3.data(), len_t3, host_addr, b.now);
            if ((i & 31) == 0) {
                b.relay.handle(pkt_pos_far.data(), len_pos_far, g2_addr, b.now);
                b.relay.handle(pkt_t2.data(), len_t2, host_addr, b.now); // culled at 120m
                b.relay.handle(pkt_pos_near.data(), len_pos_near, g2_addr, b.now);
                b.relay.handle(pkt_app.data(), len_app, g2_addr, b.now);
            }
        }
        // 30-client simultaneous explicit disconnect spike ('X')
        for (int i = 0; i < 30; ++i) {
            b.relay.handle(pkt_leave[i].first.data(), pkt_leave[i].second, leave_addrs[i], b.now);
        }
        // 30-client simultaneous lease expiration spike via expire()
        b.relay.expire(b.now + kLease + 1.0);

        g_forbid_allocs = false;
        const uint64_t allocs = g_alloc_count;
        require(allocs == 0, "0 heap allocations on hot path and 30-client disconnect spike");
        require(b.zero_alloc_sends >= 1200, "all 1200+ hot-path forwards executed");
        require(b.relay.members() == 0 && b.relay.rooms() == 0, "all 60 guests + host cleaned up after spike");
        std::printf("[AC-63 zero_alloc] alloc_count=%llu hot_sends=%llu voice_culled=%llu\n",
                    (unsigned long long)allocs, (unsigned long long)b.zero_alloc_sends,
                    (unsigned long long)b.relay.stats.voice_culled);
    }
    std::puts("garage_relay_test ok");
}
