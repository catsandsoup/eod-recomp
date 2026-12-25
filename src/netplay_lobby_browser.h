#pragma once
// Public lobby description, carried opaquely by the relay (tools/relay) to every player who opens the lobby list.
// Untrusted on arrival: decode() accepts only complete, printable, in-range records.
#include "netplay_wire.h"
#include <optional>

namespace netplay {
struct PublicLobby {
    std::string code, host, track, mode;
    uint16_t protocol = kProtocol, ping_ms = 0;     // ping: host to server when published, player to host once listed
    uint8_t players = 1, capacity = 2, ai = 0, mods = 0;
    bool locked = false, racing = false, late_join = true;
    // since version 2 of this record
    bool password = false, waiting_race = false;    // waiting_race: the host drives until someone comes
    uint8_t event = 0, events = 0;                  // an Eve: event 2 of 5
    std::string name;                               // empty: none given

    std::vector<uint8_t> encode() const {
        Writer w;
        w.u8(2); w.u16(protocol);
        w.str(code, 8); w.str(host, 16); w.str(track, 40); w.str(mode, 40);
        w.u8(players); w.u8(capacity); w.u8(ai); w.u8(mods);
        w.u8((locked ? 1u : 0u) | (racing ? 2u : 0u) | (late_join ? 4u : 0u) | (password ? 8u : 0u) | (waiting_race ? 16u : 0u));
        w.u16(ping_ms);
        w.u8(event); w.u8(events); w.str(name, 24);
        return w.b;
    }
    static std::optional<PublicLobby> decode(const uint8_t *data, size_t size) {
        Reader r(data, size);
        PublicLobby l;
        const uint32_t version = r.u8();
        if (version != 1 && version != 2) return std::nullopt;
        l.protocol = static_cast<uint16_t>(r.u16());
        l.code = r.str(); l.host = r.str(); l.track = r.str(); l.mode = r.str();
        l.players = static_cast<uint8_t>(r.u8()); l.capacity = static_cast<uint8_t>(r.u8());
        l.ai = static_cast<uint8_t>(r.u8()); l.mods = static_cast<uint8_t>(r.u8());
        const uint32_t flags = r.u8();
        l.locked = flags & 1; l.racing = flags & 2; l.late_join = flags & 4;
        l.ping_ms = static_cast<uint16_t>(r.u16());
        if (version == 2) {
            l.password = flags & 8; l.waiting_race = flags & 16;
            l.event = static_cast<uint8_t>(r.u8()); l.events = static_cast<uint8_t>(r.u8()); l.name = r.str();
            if (l.event > l.events || l.name.size() > 24 || std::any_of(l.name.begin(), l.name.end(), [](unsigned char c) { return c < 32 || c > 126; })) return std::nullopt;
        }
        const auto printable = [](const std::string &s, size_t max) {
            return !s.empty() && s.size() <= max && std::all_of(s.begin(), s.end(), [](unsigned char c) { return c >= 32 && c < 127; });
        };
        if (!r.ok || r.p != r.e || !printable(l.code, 8) || !printable(l.host, 16) || !printable(l.track, 40) || !printable(l.mode, 40) ||
            !l.players || l.players > kMaxPlayers || l.capacity < l.players || l.capacity > kMaxPlayers) return std::nullopt;
        return l;
    }
};

// Who takes the lobby over when the host leaves, best first, each with the Garage Code it will open.
// Every guest holds the same list, so nobody has to agree on anything after the host is gone.
struct Heir { uint8_t id = 0; std::string code; uint32_t ip = 0; };   // ip (host order): direct players, for a LAN without the server
constexpr size_t kMaxHeirs = 3;
struct Succession {
    bool now = false, listed = false;      // now: switch immediately; listed: the lobby is in the public list
    bool friends_only = false, locked = false;
    std::string password;                  // its key, never the word
    std::vector<Heir> heirs;
};
inline void put_succession(Writer &w, const Succession &s) {
    w.u8((s.now ? 1u : 0u) | (s.listed ? 2u : 0u) | (s.friends_only ? 4u : 0u) | (s.locked ? 8u : 0u));
    w.str(s.password, 40);
    w.u8(static_cast<uint32_t>(std::min(s.heirs.size(), kMaxHeirs)));
    for (size_t i = 0; i < s.heirs.size() && i < kMaxHeirs; ++i) { w.u8(s.heirs[i].id); w.str(s.heirs[i].code, 8); w.u32(s.heirs[i].ip); }
}
inline bool get_succession(Reader &r, Succession &out) {
    const uint32_t flags = r.u8();
    std::string password = r.str();
    const uint32_t count = r.u8();
    if (!r.ok || count > kMaxHeirs || password.size() > 40) return false;
    out = {}; out.now = flags & 1; out.listed = flags & 2; out.friends_only = flags & 4; out.locked = flags & 8; out.password = std::move(password);
    for (uint32_t i = 0; i < count; ++i) {
        Heir h; h.id = static_cast<uint8_t>(r.u8()); h.code = r.str(); h.ip = r.u32();
        if (!r.ok || !h.id || h.id >= kMaxPlayers || h.code.size() != 5) return false;
        out.heirs.push_back(std::move(h));
    }
    return r.p == r.e;
}

constexpr size_t kMaxChatBytes = 120, kChatLog = 50;
inline std::string clean_chat(std::string text) {
    std::erase_if(text, [](unsigned char c) { return c < 32 || c == 127; });
    if (text.size() > kMaxChatBytes) {
        size_t n = kMaxChatBytes;
        while (n && (static_cast<unsigned char>(text[n]) & 0xC0) == 0x80) --n;   // never cut a character in half
        text.resize(n);
    }
    if (text.find_first_not_of(' ') == std::string::npos) text.clear();
    return text;
}
}  // namespace netplay
