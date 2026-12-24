#pragma once
// Garage Code rendezvous, public lobby list and UDP relay. Portable core: one thread, no sockets
// of its own, no allocation while forwarding. The client side is src/netplay_relay.cpp.
//
// Datagram: "EOR1", kind u8, token[16], body. Integers are big endian.
//   H/J/j  register: room key[20], cookie[16] (host / guest / guest that must use the relay)
//   C      cookie to repeat; proves the sender owns its address before anything is stored or listed
//   R E    registered (generation[4]) / refused (C code in use, N no such room, F full)
//   K X F  keep alive / leave / the game admitted me
//   A Q    host: players u8 + friend keys / anyone: is this friend key hosting?
//   N P    to host: a guest is joining / address to try directly
//   D      generation[4], route u16, game packet
//   I      host: public lobby description (opaque to the server), empty = private
//   L      list: page u16, pad[18], cookie[16] -> page u16, pages u16, count u8, {len u8, description}
#include "../../src/netplay_online_wire.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

namespace garage_relay {
constexpr double kLease = 30, kAdmission = 10;
constexpr size_t kMaxRooms = 1024, kMaxPlayers = 128;   // = battle_layout::kMaxCars (tests/garage_relay_test.cpp checks)
constexpr size_t kMaxMembers = 2 * kMaxPlayers;         // includes join attempts the game has not admitted yet
constexpr size_t kHeader = 21, kMaxPayload = 1500, kMaxInfo = 160, kListBytes = 1150;
// The free Oracle VM may send 50 Mbit/s and 10 TB a month. Staying inside both keeps it free.
constexpr double kServerRate = 5.2e6, kRoomRate = 4.0e6;    // bytes per second
constexpr uint64_t kMonthlyBytes = 9'000'000'000'000ull;

struct Address {
    uint32_t ip = 0; uint16_t port = 0;                     // host order
    bool operator==(const Address &) const = default;
};
struct AddressHash { size_t operator()(const Address &a) const { return std::hash<uint64_t>()(uint64_t(a.ip) << 16 | a.port); } };
using Token = std::array<uint8_t, 16>;
using Key = std::array<uint8_t, 20>;

struct Bucket {
    double rate, tokens = rate / 4, at = 0;
    explicit Bucket(double r) : rate(r) {}
    void refill(double now) { if (at) tokens = std::min(rate / 4, tokens + (now - at) * rate); at = now; }
    // Downloads stop at half a bucket, so they never displace the cars, controls and voice of a race.
    bool allows(size_t n, bool bulk) const { return tokens >= double(n) + (bulk ? rate / 8 : 0); }
};

class Relay {
public:
    using Send = std::function<void(const Address &, const uint8_t *, size_t)>;
    struct Stats { uint64_t forwarded = 0, dropped = 0, bytes = 0; };

    Relay(Send send, const Key &secret, bool direct = true) : send_(std::move(send)), secret_(secret), direct_(direct) {}

    void handle(const uint8_t *p, size_t n, const Address &from, double now) {
        if (n < kHeader || n > kHeader + 6 + kMaxPayload || std::memcmp(p, "EOR1", 4)) return;
        const char kind = char(p[4]);
        Token token; std::copy_n(p + 5, token.size(), token.begin());
        const uint8_t *body = p + kHeader; const size_t size = n - kHeader;
        if (kind == 'H' || kind == 'J' || kind == 'j') { enroll(from, kind, token, body, size, now); return; }
        if (kind == 'L') { list(from, token, body, size, now); return; }
        if (kind == 'Q' && size == 20) {
            Key key; std::copy_n(body, 20, key.begin());
            if (const auto alias = aliases_.find(key); alias != aliases_.end()) {
                std::array<uint8_t, 21> reply; std::copy_n(body, 20, reply.begin());
                reply[20] = rooms_.at(alias->second).players;
                reply_to(from, 'Q', token, reply.data(), reply.size());
            }
            return;
        }
        const auto found = members_.find(from);
        if (found == members_.end() || !same(found->second.token, token)) return;
        Member &member = found->second;
        Room &room = rooms_.at(member.key);
        const bool host = member.route == 1;
        if (kind == 'D') {
            if (size < 10 || std::memcmp(body, room.generation.data(), 4) || body[6] != 0x7D || body[7] != 0x3E) return;
            const uint16_t route = uint16_t(body[4] << 8 | body[5]);
            const Address *to = nullptr;
            if (!host) { if (route == 1) to = &room.host; }
            else if (const auto guest = room.guests.find(route); guest != room.guests.end()) to = &guest->second;
            if (!to) return;
            member.seen = now;
            room.budget.refill(now); server_.refill(now);
            const size_t wire = n + 28; const bool bulk = is_bulk(body[8]);
            if (month_bytes >= kMonthlyBytes || !room.budget.allows(wire, bulk) || !server_.allows(wire, bulk)) { ++stats.dropped; return; }
            room.budget.tokens -= double(wire); server_.tokens -= double(wire);
            month_bytes += wire; ++stats.forwarded; stats.bytes += wire;
            // Forward in place: only the token and the sender's route change.
            std::array<uint8_t, kHeader + 6 + kMaxPayload> out;
            std::memcpy(out.data(), p, n);
            const Token &destination = members_.at(*to).token;
            std::copy(destination.begin(), destination.end(), out.begin() + 5);
            out[kHeader + 4] = uint8_t(member.route >> 8); out[kHeader + 5] = uint8_t(member.route);
            send_(*to, out.data(), n);
        } else if (kind == 'K' && !size) {
            member.seen = now;
            reply_to(from, 'R', token, room.generation.data(), 4);
        } else if (kind == 'X' && !size) {
            remove(from);
        } else if (kind == 'F' && !size) {
            finish_admission(member);
        } else if (kind == 'A' && host && size >= 1 && size <= 241 && (size - 1) % 20 == 0) {
            room.players = uint8_t(std::clamp<unsigned>(body[0], 1, kMaxPlayers));
            for (const Key &key : room.aliases) aliases_.erase(key);
            room.aliases.clear();
            for (size_t at = 1; at < size; at += 20) {
                Key key; std::copy_n(body + at, 20, key.begin());
                if (aliases_.emplace(key, member.key).second) room.aliases.insert(key);
            }
        } else if (kind == 'I' && host && size <= kMaxInfo) {
            room.info.assign(body, body + size);
        }
    }

    void expire(double now) {
        std::vector<Address> gone;
        for (auto &[address, member] : members_) {
            if (now - member.seen >= kLease) gone.push_back(address);
            else if (member.admission_until) {
                if (now >= member.admission_until) finish_admission(member);
                else if (now - member.notice_at >= 1) notify_admission(member, now);
            }
        }
        for (const Address &address : gone) remove(address);
    }

    size_t rooms() const { return rooms_.size(); }
    size_t members() const { return members_.size(); }
    bool hosting(const Address &a) const { const auto m = members_.find(a); return m != members_.end() && m->second.route == 1; }
    int players(const Key &key) const { const auto r = rooms_.find(key); return r == rooms_.end() ? 0 : r->second.players; }
    Stats stats;
    uint64_t month_bytes = 0;

private:
    struct Member {
        Address address; Token token{}; Key key{}; uint16_t route = 0;
        double seen = 0, admission_until = 0, notice_at = 0;
        std::array<uint8_t, 16> attempt{};
    };
    struct Room {
        Address host; std::unordered_map<uint16_t, Address> guests; unsigned next_route = 2;
        std::set<Key> aliases; uint8_t players = 1; std::array<uint8_t, 4> generation{};
        Bucket budget{kRoomRate}; std::vector<uint8_t> info;
    };
    Send send_; Key secret_; bool direct_;
    std::unordered_map<Address, Member, AddressHash> members_;
    std::map<Key, Room> rooms_;
    std::map<Key, Key> aliases_;
    Bucket server_{kServerRate};
    uint64_t serial_ = 0;

    // Map, mod, paint and shared-design chunks (values checked in tests/garage_relay_test.cpp).
    static bool is_bulk(uint8_t kind) { return kind == 33 || kind == 0x43 || kind == 0x62 || kind == 0x66; }

    static bool same(const Token &a, const Token &b) {
        unsigned diff = 0; for (size_t i = 0; i < a.size(); ++i) diff |= a[i] ^ b[i]; return !diff;
    }
    static std::vector<uint8_t> hash(const std::string &text) { return netplay_online::sha1(text); }
    static std::string text(const uint8_t *p, size_t n) { return std::string(reinterpret_cast<const char *>(p), n); }
    Token cookie(const Address &a, const std::string &request, uint64_t epoch) const {
        // HMAC-SHA1
        std::string inner(64, '\x36'), outer(64, '\x5c');
        for (size_t i = 0; i < secret_.size(); ++i) { inner[i] = char(inner[i] ^ secret_[i]); outer[i] = char(outer[i] ^ secret_[i]); }
        inner += std::to_string(a.ip) + ":" + std::to_string(a.port) + ":" + std::to_string(epoch) + ":" + request;
        const auto first = hash(inner);
        const auto digest = hash(outer + text(first.data(), first.size()));
        Token out; std::copy_n(digest.begin(), out.size(), out.begin()); return out;
    }
    bool proven(const Address &from, const Token &token, const std::string &request, const uint8_t *proof, double now) {
        const uint64_t epoch = uint64_t(now / kLease);
        Token given; std::copy_n(proof, given.size(), given.begin());
        if (same(given, cookie(from, request, epoch)) || (epoch && same(given, cookie(from, request, epoch - 1)))) return true;
        const Token fresh = cookie(from, request, epoch);
        reply_to(from, 'C', token, fresh.data(), fresh.size());
        return false;
    }
    void reply_to(const Address &to, char kind, const Token &token, const uint8_t *body, size_t size) {
        std::array<uint8_t, kHeader + kMaxPayload> out;
        std::memcpy(out.data(), "EOR1", 4); out[4] = uint8_t(kind);
        std::copy(token.begin(), token.end(), out.begin() + 5);
        if (size) std::memcpy(out.data() + kHeader, body, size);
        month_bytes += kHeader + size + 28;
        send_(to, out.data(), kHeader + size);
    }
    void refuse(const Address &to, const Token &token, char why) { const auto b = uint8_t(why); reply_to(to, 'E', token, &b, 1); }

    void notify_admission(Member &guest, double now) {
        const Room &room = rooms_.at(guest.key);
        const auto left = uint16_t(std::clamp((guest.admission_until - now) * 1000, 0., kAdmission * 1000));
        std::array<uint8_t, 22> body;
        std::copy(room.generation.begin(), room.generation.end(), body.begin());
        std::copy(guest.attempt.begin(), guest.attempt.end(), body.begin() + 4);
        body[20] = uint8_t(left >> 8); body[21] = uint8_t(left);
        reply_to(room.host, 'N', members_.at(room.host).token, body.data(), body.size());
        guest.notice_at = now;
    }
    void finish_admission(Member &member) {
        if (!member.admission_until) return;
        member.admission_until = 0;
        notify_admission(member, 0);
    }
    void remove(const Address &address) {
        const auto found = members_.find(address);
        if (found == members_.end()) return;
        const Key key = found->second.key;
        Room &room = rooms_.at(key);
        if (found->second.route == 1) {
            for (const auto &[route, guest] : room.guests) members_.erase(guest);
            for (const Key &alias : room.aliases) aliases_.erase(alias);
            rooms_.erase(key);
        } else {
            finish_admission(found->second);
            room.guests.erase(found->second.route);
        }
        members_.erase(address);
    }

    void enroll(const Address &from, char kind, const Token &token, const uint8_t *body, size_t size, double now) {
        if (size != 36) return;
        if (!proven(from, token, kind + text(token.data(), token.size()) + text(body, 20), body + 20, now)) return;
        // The cookie proves this is the same address, so a different token is the same computer starting over
        // (the game crashed or was closed by force). Its old membership must not hold the address for a lease.
        if (const auto old = members_.find(from); old != members_.end() && !same(old->second.token, token)) remove(from);
        Key key; std::copy_n(body, 20, key.begin());
        if (kind != 'H') if (const auto alias = aliases_.find(key); alias != aliases_.end()) key = alias->second;
        auto room = rooms_.find(key);
        auto member = members_.find(from);
        if (member != members_.end() && member->second.key == key && same(member->second.token, token)) {
            if ((kind == 'H') != (member->second.route == 1)) return;
        } else {
            if (kind == 'H' && room != rooms_.end()) return refuse(from, token, 'C');
            if (kind != 'H' && room == rooms_.end()) return refuse(from, token, 'N');
            if (kind == 'H' ? rooms_.size() >= kMaxRooms : room->second.guests.size() >= kMaxMembers) return refuse(from, token, 'F');
            if (member != members_.end()) return;
            Member fresh; fresh.address = from; fresh.token = token; fresh.key = key;
            if (kind == 'H') {
                fresh.route = 1;
                room = rooms_.emplace(key, Room{}).first;
                room->second.host = from;
                const auto id = hash(text(secret_.data(), secret_.size()) + "generation" + std::to_string(++serial_));
                std::copy_n(id.begin(), 4, room->second.generation.begin());
            } else {
                // A route is never reused while the room lives: a delayed packet cannot reach a different player.
                if (room->second.next_route > 65535) return refuse(from, token, 'F');
                fresh.route = uint16_t(room->second.next_route++);
                // Ties the game's JOIN to this reservation. It is no credential and carries no address.
                const auto id = netplay_online::rendezvous_hash('A', netplay_online::hex(token.data(), token.size()));
                std::copy_n(id.begin(), 16, fresh.attempt.begin());
                fresh.admission_until = now + kAdmission;
                room->second.guests[fresh.route] = from;
            }
            member = members_.emplace(from, fresh).first;
        }
        member->second.seen = now;
        reply_to(from, 'R', token, room->second.generation.data(), 4);
        if (kind != 'H' && member->second.admission_until) notify_admission(member->second, now);
        if (kind == 'J' && direct_) {
            const Address host = room->second.host;
            introduce(from, token, host);
            introduce(host, members_.at(host).token, from);
        }
    }
    void introduce(const Address &to, const Token &token, const Address &peer) {
        const uint8_t body[6] = {uint8_t(peer.ip >> 24), uint8_t(peer.ip >> 16), uint8_t(peer.ip >> 8), uint8_t(peer.ip),
                                 uint8_t(peer.port >> 8), uint8_t(peer.port)};
        reply_to(to, 'P', token, body, sizeof body);
    }

    void list(const Address &from, const Token &token, const uint8_t *body, size_t size, double now) {
        if (size != 36 || !proven(from, token, "L" + text(token.data(), token.size()), body + 20, now)) return;
        const unsigned wanted = unsigned(body[0]) << 8 | body[1];
        // Fullest lobbies first: people join where there already are people.
        std::vector<const Room *> open;
        for (const auto &[key, room] : rooms_) if (!room.info.empty()) open.push_back(&room);
        std::stable_sort(open.begin(), open.end(), [](const Room *a, const Room *b) { return a->players > b->players; });
        std::vector<uint8_t> out; unsigned page = 0, count = 0;
        const auto start = [&] { out.assign(5, 0); count = 0; };
        start();
        std::vector<uint8_t> chosen; unsigned chosen_count = 0;
        const auto finish = [&] { if (page == wanted) { chosen = out; chosen_count = count; } };
        for (const Room *room : open) {
            if (out.size() + 1 + room->info.size() > kListBytes) { finish(); ++page; start(); }
            out.push_back(uint8_t(room->info.size()));
            out.insert(out.end(), room->info.begin(), room->info.end());
            ++count;
        }
        finish();
        if (chosen.empty()) chosen.assign(5, 0);
        const unsigned pages = page + 1;
        chosen[0] = uint8_t(wanted >> 8); chosen[1] = uint8_t(wanted); chosen[2] = uint8_t(pages >> 8); chosen[3] = uint8_t(pages);
        chosen[4] = uint8_t(chosen_count);
        reply_to(from, 'L', token, chosen.data(), chosen.size());
    }
};
}  // namespace garage_relay
