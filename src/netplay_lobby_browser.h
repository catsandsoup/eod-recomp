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

    std::vector<uint8_t> encode() const {
        Writer w;
        w.u8(1); w.u16(protocol);
        w.str(code, 8); w.str(host, 16); w.str(track, 40); w.str(mode, 40);
        w.u8(players); w.u8(capacity); w.u8(ai); w.u8(mods);
        w.u8((locked ? 1u : 0u) | (racing ? 2u : 0u) | (late_join ? 4u : 0u));
        w.u16(ping_ms);
        return w.b;
    }
    static std::optional<PublicLobby> decode(const uint8_t *data, size_t size) {
        Reader r(data, size);
        PublicLobby l;
        if (r.u8() != 1) return std::nullopt;
        l.protocol = static_cast<uint16_t>(r.u16());
        l.code = r.str(); l.host = r.str(); l.track = r.str(); l.mode = r.str();
        l.players = static_cast<uint8_t>(r.u8()); l.capacity = static_cast<uint8_t>(r.u8());
        l.ai = static_cast<uint8_t>(r.u8()); l.mods = static_cast<uint8_t>(r.u8());
        const uint32_t flags = r.u8();
        l.locked = flags & 1; l.racing = flags & 2; l.late_join = flags & 4;
        l.ping_ms = static_cast<uint16_t>(r.u16());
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
    std::vector<Heir> heirs;
};
inline void put_succession(Writer &w, const Succession &s) {
    w.u8((s.now ? 1u : 0u) | (s.listed ? 2u : 0u));
    w.u8(static_cast<uint32_t>(std::min(s.heirs.size(), kMaxHeirs)));
    for (size_t i = 0; i < s.heirs.size() && i < kMaxHeirs; ++i) { w.u8(s.heirs[i].id); w.str(s.heirs[i].code, 8); w.u32(s.heirs[i].ip); }
}
inline bool get_succession(Reader &r, Succession &out) {
    const uint32_t flags = r.u8(), count = r.u8();
    if (!r.ok || count > kMaxHeirs) return false;
    out = {}; out.now = flags & 1; out.listed = flags & 2;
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
