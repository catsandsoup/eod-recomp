// Garage Code server: admission, forwarding, isolation, presence, expiry, public list, free-tier limits.
#include "../tools/relay/relay_core.h"
#include "../src/battle_layout.h"
#include "../src/netplay_design_offer.h"
#include "../src/netplay_livery.h"
#include "../src/netplay_mod_stream.h"
#include "../src/netplay_wire.h"
#include <cstdio>
#include <cstdlib>
using namespace garage_relay;
static void require(bool ok, const char *what) { if (!ok) { std::fprintf(stderr, "FAIL: %s\n", what); std::exit(1); } }
static_assert(kMaxPlayers == battle_layout::kMaxCars);
static_assert(netplay::K_MAP_CHUNK == 33 && netplay::mod_stream::wire::K_MOD_CHUNK == 0x43 &&
              netplay::livery::kChunkMessage == 0x62 && netplay::design_offer::kPackageChunk == 0x66);

struct Sent { Address to; std::string data; char kind() const { return data[4]; } std::string body() const { return data.substr(21); } };
struct Bench {
    std::vector<Sent> out; double now = 70;
    Relay relay;
    explicit Bench(bool direct = true) : relay([this](const Address &a, const uint8_t *p, size_t n) { out.push_back({a, std::string((const char *)p, n)}); }, Key{7}, direct) {}
    static Address address(int who) { return {0x7F000001, uint16_t(5000 + who)}; }
    std::vector<Sent> packet(int who, char kind, const std::string &body = "", int token = -1) {
        out.clear();
        const std::string p = std::string("EOR1") + kind + std::string(16, char(token < 0 ? who : token)) + body;
        relay.handle((const uint8_t *)p.data(), p.size(), address(who), now);
        return out;
    }
    std::vector<Sent> admit(int who, char kind, const std::string &key) {
        const auto first = packet(who, kind, key + std::string(16, '\0'));
        require(first.size() == 1 && first[0].kind() == 'C', "address is challenged first");
        return packet(who, kind, key + first[0].body());
    }
    std::vector<Sent> list(int who, unsigned page) {
        const std::string ask = std::string{char(page >> 8), char(page)} + std::string(18, '\0');
        const auto first = packet(who, 'L', ask + std::string(16, '\0'));
        require(first.size() == 1 && first[0].kind() == 'C' && first[0].data.size() <= 57, "an unproven list request is never amplified");
        return packet(who, 'L', ask + first[0].body());
    }
};
static std::string route(const std::string &generation, unsigned r, const std::string &game) { return generation + char(r >> 8) + char(r) + game; }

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
    std::puts("garage_relay_test ok");
}
