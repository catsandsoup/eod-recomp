// live_share.cpp - see live_share.h.
#include "live_share.h"

#include <algorithm>
#include <array>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <fstream>

#include "live_edit.h"

namespace eod::live_share {
namespace {
using Json = nlohmann::json;
constexpr std::array kShared = {"entity.spawn", "entity.spawn_batch", "entity.transform", "entity.meta", "entity.delete", "chaos.clean",
                                "scene.resync", "group.set", "group.clear", "terrain.new", "terrain.clear", "terrain.layers", "terrain.patch", "model.load"};
constexpr std::uint64_t kAgain = 250000;       // us without an answer before pieces go again
constexpr std::uint32_t kAhead = 96 * kPiece;  // unanswered bytes on the way to one guest

std::string text(const Json &j, const char *key) {
    return j.contains(key) && j[key].is_string() ? j[key].get<std::string>() : std::string();
}
std::string number(const Json &j, const char *key) { return j.contains(key) ? j[key].dump() : std::string(); }

// Two entries with the same subject: only the later one counts. Empty: every entry counts.
std::string subject(const Json &r) {
    const std::string cmd = text(r, "cmd");
    if (cmd == "model.load") return "model " + text(r, "asset_key");
    if (cmd == "entity.transform") return "place " + number(r, "entity_id");
    if (cmd == "entity.meta") return "meta " + number(r, "entity_id");
    if (cmd == "group.set") return "group " + text(r, "group");
    if (cmd == "terrain.layers") return "ground layers";
    if (cmd == "scene.resync") return "scene";
    if (cmd != "terrain.patch") return {};
    std::string out = "ground patch";
    const auto one = [&](const Json &p) {
        for (const char *key : {"x", "z", "w", "h"}) out += " " + number(p, key);
        for (const char *what : {"heights", "surface", "strength", "holes"}) if (p.contains(what)) out += what[1];
    };
    if (r.contains("patches") && r["patches"].is_array()) for (const auto &p : r["patches"]) one(p);
    else one(r);
    return out;
}
} // namespace

Json Journal::decode(const Bytes &entry) {
    Json r = Json::from_cbor(entry, true, false);
    if (!r.is_object()) return nullptr;
    const std::string cmd = text(r, "cmd");
    if (std::find(kShared.begin(), kShared.end(), cmd) == kShared.end()) return nullptr;
    // Never a file name from somebody else's computer.
    if (r.contains("path")) return nullptr;
    if (cmd == "model.load" && (!r.contains("file") || !r["file"].is_binary())) return nullptr;
    return r;
}

bool Journal::add(const Json &request) {
    const std::string cmd = text(request, "cmd");
    if (std::find(kShared.begin(), kShared.end(), cmd) == kShared.end()) return false;
    Json r = request;
    r.erase("id");
    r.erase("token");
    if (cmd == "model.load") {
        std::ifstream file(std::filesystem::path(text(r, "path")), std::ios::binary | std::ios::ate);
        const auto size = file ? std::int64_t(file.tellg()) : 0;
        if (size <= 0 || std::size_t(size) > kLargestEntry) return false;
        Bytes bytes(static_cast<std::size_t>(size));
        file.seekg(0);
        if (!file.read(reinterpret_cast<char *>(bytes.data()), size)) return false;
        r.erase("path");
        r["file"] = Json::binary(std::move(bytes));
    }
    store(last_ + 1, r, Json::to_cbor(r));
    return true;
}

void Journal::put(std::uint32_t seq, Bytes entry) {
    if (seq <= last_) return;
    const Json r = decode(entry);
    if (r.is_object()) store(seq, r, std::move(entry));
    else last_ = seq;
}

void Journal::drop(std::uint32_t seq) {
    const auto it = entries_.find(seq);
    if (it == entries_.end()) return;
    bytes_ -= it->second.bytes->size();
    entries_.erase(it);
}

void Journal::store(std::uint32_t seq, const Json &r, Bytes entry) {
    const std::string cmd = text(r, "cmd"), about = subject(r);
    // What starts afresh makes everything of its kind before it pointless. Models stay in the game.
    const auto forget = [&](auto &&gone) {
        for (auto it = entries_.begin(); it != entries_.end();) {
            const auto next = std::next(it);
            if (gone(it->second.cmd)) drop(it->first);
            it = next;
        }
        std::erase_if(latest_, [&](const auto &l) { return !entries_.contains(l.second); });
    };
    if (cmd == "scene.resync") forget([](const std::string &was) { return was.starts_with("entity.") || was == "scene.resync" || was == "chaos.clean"; });
    if (cmd == "group.clear") forget([](const std::string &was) { return was.starts_with("group."); });
    if (cmd == "terrain.new" || cmd == "terrain.clear") forget([](const std::string &was) { return was.starts_with("terrain."); });
    if (!about.empty()) {
        if (const auto it = latest_.find(about); it != latest_.end()) drop(it->second);
        latest_[about] = seq;
    }
    bytes_ += entry.size();
    entries_[seq] = {cmd, std::make_shared<const Bytes>(std::move(entry))};
    last_ = seq;
}

Journal::Entry Journal::from(std::uint32_t seq) const {
    const auto it = entries_.lower_bound(seq);
    if (it == entries_.end()) return {};
    return {it->first, it == entries_.begin() ? 0u : std::prev(it)->first, it->second.bytes};
}

void Journal::clear() { *this = {}; }

void Sender::wants(std::uint32_t seq, std::uint32_t offset, std::uint32_t applied, std::uint32_t refused, std::uint64_t now) {
    heard_ = true;
    applied_ = applied;
    refused_ = refused;
    if (seq < want_seq_ || (seq == want_seq_ && offset <= want_offset_)) return;
    want_seq_ = seq;
    want_offset_ = offset;
    moved_ = now;
    if (seq_ < seq || (seq_ == seq && offset_ < offset)) seq_ = seq, offset_ = offset;
}

std::vector<Piece> Sender::next(const Journal &journal, std::uint64_t now, std::size_t most) {
    std::vector<Piece> out;
    if (!heard_) return out;
    const bool behind = seq_ != want_seq_ || offset_ != want_offset_;
    if (behind && now - std::max(moved_, asked_) > kAgain) seq_ = want_seq_, offset_ = want_offset_, asked_ = now;
    std::size_t on_the_way = 0;
    if (seq_ == want_seq_) on_the_way = offset_ > want_offset_ ? offset_ - want_offset_ : 0;
    else for (std::uint32_t s = want_seq_; s < seq_ && on_the_way < kAhead;) {
        const auto e = journal.from(s);
        if (!e.bytes || e.seq >= seq_) break;
        on_the_way += e.bytes->size() + 1;
        s = e.seq + 1;
    }
    while (out.size() < most && on_the_way < kAhead) {
        const auto e = journal.from(seq_);
        if (!e.bytes) break;
        if (e.seq != seq_ || offset_ > e.bytes->size()) seq_ = e.seq, offset_ = 0;
        const std::size_t count = std::min(kPiece, e.bytes->size() - offset_);
        out.push_back({e.seq, e.before, std::uint32_t(e.bytes->size()), offset_, journal.last(), e.bytes->data() + offset_, count});
        offset_ += std::uint32_t(count);
        on_the_way += count;
        if (offset_ >= e.bytes->size()) seq_ = e.seq + 1, offset_ = 0;
        if (!behind) asked_ = now;
    }
    return out;
}

bool Receiver::take(const Piece &p) {
    last_ = std::max(last_, p.last);
    // `before` was in front of it: with that one here, nothing between is missing.
    if (p.seq < want_ || p.before >= want_ || !p.size || p.size > kLargestEntry || p.offset + p.count > p.size || !p.count) return false;
    if (part_seq_ != p.seq) part_seq_ = p.seq, part_.clear(), want_ = p.seq;
    if (p.offset != part_.size()) return false;
    part_.insert(part_.end(), p.data, p.data + p.count);
    if (part_.size() < p.size) return true;
    waiting_.emplace(p.seq, std::exchange(part_, {}));
    want_ = p.seq + 1;
    part_seq_ = 0;
    return true;
}

void Receiver::apply(double budget_ms) {
    const auto until = std::chrono::steady_clock::now() + std::chrono::duration<double, std::milli>(budget_ms);
    while (!waiting_.empty() && std::chrono::steady_clock::now() < until) {
        const auto it = waiting_.begin();
        const Json r = Journal::decode(it->second);
        Json reply;
        std::string why = "It was not an edit";
        if (r.is_object()) {
            try {
                live_edit::prepare(r);
                if (live_edit::handle(text(r, "cmd"), r, reply)) why = reply.value("ok", false) ? "" : text(reply, "error");
            } catch (const std::exception &e) {
                why = e.what();
            }
        }
        if (!why.empty()) ++refused_, problem_ = why;
        applied_ = it->first;
        waiting_.erase(it);
    }
}

void Receiver::leave() {
    const bool any = applied_ != 0;
    *this = {};
    if (!any) return;
    for (const Json &r : {Json{{"cmd", "group.clear"}}, Json{{"cmd", "terrain.clear"}}, Json{{"cmd", "scene.resync"}, {"environment", ""}, {"entities", Json::array()}}}) {
        Json reply;
        live_edit::handle(text(r, "cmd"), r, reply);
    }
}

Journal &journal() {
    static Journal j;
    return j;
}

} // namespace eod::live_share
