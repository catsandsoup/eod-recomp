// live_share.h - the Creation Kit's live edits, passed on to everybody in an online match.
//
// The host keeps every edit its game accepted in a journal; each guest is sent the journal in order and
// makes the same edits. An entry replaced by a later one (an object still being dragged, a marking drawn
// again) leaves the journal, so somebody who joins late gets the track as it is now, not its history.
// Models travel with it and stay in the guest's memory only: nothing is saved on that computer.
//
// Game thread only. No sockets here: netplay_session.cpp carries the packets.
#pragma once
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "../tools/editor/third_party/nlohmann/json.hpp"

namespace eod::live_share {

using Bytes = std::vector<std::uint8_t>;

class Journal {
public:
    // False for commands that do not change the track. A model file is read here, at once.
    bool add(const nlohmann::json &request);
    // Guest: takes entry `seq` as the host has it.
    void put(std::uint32_t seq, Bytes entry);
    struct Entry { std::uint32_t seq = 0, before = 0; std::shared_ptr<const Bytes> bytes; };   // before: the entry in front of it
    Entry from(std::uint32_t seq) const;      // the first entry at or after `seq`; bytes null when there is none
    std::uint32_t last() const { return last_; }
    std::size_t size() const { return entries_.size(); }
    std::size_t bytes() const { return bytes_; }
    void clear();
    static nlohmann::json decode(const Bytes &entry);   // null when it is not an edit a guest may make
private:
    struct Kept { std::string cmd; std::shared_ptr<const Bytes> bytes; };
    void store(std::uint32_t seq, const nlohmann::json &request, Bytes entry);
    void drop(std::uint32_t seq);
    std::map<std::uint32_t, Kept> entries_;
    std::map<std::string, std::uint32_t> latest_;       // what an entry is about -> the entry
    std::uint32_t last_ = 0;
    std::size_t bytes_ = 0;
};

constexpr std::size_t kPiece = 1000;                    // of an entry in one packet
constexpr std::size_t kLargestEntry = std::size_t(64) << 20;

// One packet: a piece of one entry.
struct Piece {
    std::uint32_t seq = 0, before = 0, size = 0, offset = 0, last = 0;   // last: the newest entry of the host
    const std::uint8_t *data = nullptr;
    std::size_t count = 0;
};

// Host, one per guest: what to send next. The guest names what it needs, and lost packets go again from there.
class Sender {
public:
    void wants(std::uint32_t seq, std::uint32_t offset, std::uint32_t applied, std::uint32_t refused, std::uint64_t now);
    // Pieces that may go out now, at most `most`. They point into the journal.
    std::vector<Piece> next(const Journal &journal, std::uint64_t now, std::size_t most);
    bool heard() const { return heard_; }                // false: a game too old to show edits
    std::uint32_t applied() const { return applied_; }
    std::uint32_t refused() const { return refused_; }
private:
    std::uint32_t want_seq_ = 1, want_offset_ = 0, seq_ = 1, offset_ = 0, applied_ = 0, refused_ = 0;
    std::uint64_t moved_ = 0, asked_ = 0;
    bool heard_ = false;
};

// Guest: puts entries together, and makes the edits once the track is there.
class Receiver {
public:
    bool take(const Piece &piece);                       // true: something new came
    void apply(double budget_ms);                        // with the track loaded, each frame
    std::uint32_t want_seq() const { return want_; }
    std::uint32_t want_offset() const { return std::uint32_t(part_.size()); }
    std::uint32_t applied() const { return applied_; }
    std::uint32_t refused() const { return refused_; }
    std::uint32_t last() const { return last_; }
    const std::string &problem() const { return problem_; }
    void leave();                                        // takes the edits off the track again
private:
    std::map<std::uint32_t, Bytes> waiting_;
    Bytes part_;
    std::uint32_t part_seq_ = 0, want_ = 1, applied_ = 0, refused_ = 0, last_ = 0;
    std::string problem_;
};

// This game's own journal: live_link.cpp notes every edit the game accepted.
Journal &journal();

} // namespace eod::live_share
