// netplay_eve.cpp - see netplay_eve.h.
#include "netplay_eve.h"
#include "netplay_wire.h"
#include <algorithm>
#include <tuple>
#include <utility>

namespace netplay::eve {
bool State::operator==(const State &o) const {
    return std::tie(stage, running, held, auto_start, vote, start_at, next, deadline_ms, votes, drivers, title) ==
               std::tie(o.stage, o.running, o.held, o.auto_start, o.vote, o.start_at, o.next, o.deadline_ms, o.votes, o.drivers, o.title) &&
           plan == o.plan && choices == o.choices &&
           std::equal(table.begin(), table.end(), o.table.begin(), o.table.end(), [](const Row &x, const Row &y) {
               return std::tie(x.name, x.person, x.points, x.last, x.wins) == std::tie(y.name, y.person, y.points, y.last, y.wins); });
}

static void put(Writer &w, const std::vector<Event> &events) {
    w.u8(uint32_t(events.size()));
    for (const Event &e : events) { w.str(e.track, 40); w.str(e.contest, 40); w.u8(e.preset); w.u8(e.ai); put_rules(w, e.rules); }
}
static bool get(Reader &r, std::vector<Event> &events, size_t most) {
    const size_t n = r.u8();
    if (!r.ok || n > most) return false;
    for (size_t i = 0; i < n; ++i) {
        Event e;
        e.track = r.str(); e.contest = r.str(); e.preset = uint8_t(r.u8()); e.ai = uint8_t(r.u8());
        // get_rules() reads to the end of a message, so its own bytes are cut out for it.
        if (!r.ok || r.e - r.p < kRulesBytes) return false;
        Reader own(r.p, kRulesBytes);
        e.rules = get_rules(own);
        r.p += kRulesBytes;
        if (!own.ok || e.track.empty() || e.contest.empty()) return false;
        events.push_back(std::move(e));
    }
    return true;
}
std::vector<uint8_t> encode(const State &s) {
    Writer w;
    w.u8(uint32_t(s.stage));
    w.u8((s.running ? 1u : 0u) | (s.held ? 2u : 0u) | (s.auto_start ? 4u : 0u) | (s.vote ? 8u : 0u));
    w.u8(s.start_at); w.u8(s.next); w.u32(s.deadline_ms);
    put(w, s.plan); put(w, s.choices);
    for (size_t i = 0; i < s.choices.size(); ++i) w.u8(i < s.votes.size() ? s.votes[i] : 0);
    const size_t rows = std::min(s.table.size(), kMostRows);
    w.u8(uint32_t(rows));
    for (size_t i = 0; i < rows; ++i) {
        const Row &row = s.table[i];
        w.str(row.name, kMaxResultName); w.u8(row.person); w.u16(row.points); w.u8(row.last); w.u8(row.wins);
    }
    const size_t named = std::min(s.drivers.size(), size_t(kMaxPlayers));
    w.u8(uint32_t(named));
    for (size_t i = 0; i < named; ++i) w.str(s.drivers[i], kMaxResultName);
    w.str(s.title, 24);
    return w.b;
}
bool decode(const uint8_t *data, size_t size, State &out) {
    Reader r(data, size);
    State s;
    const uint32_t stage = r.u8(), flags = r.u8();
    if (stage > uint32_t(Stage::Over)) return false;
    s.stage = Stage(stage);
    s.running = flags & 1; s.held = flags & 2; s.auto_start = flags & 4; s.vote = flags & 8;
    s.start_at = uint8_t(r.u8()); s.next = uint8_t(r.u8()); s.deadline_ms = r.u32();
    if (!get(r, s.plan, kMostEvents) || !get(r, s.choices, kMostChoices) || s.next > s.plan.size() || s.start_at < kLeastPeople || s.start_at > kMostPeople) return false;
    for (size_t i = 0; i < s.choices.size(); ++i) s.votes.push_back(uint8_t(r.u8()));
    const size_t rows = r.u8();
    if (!r.ok || rows > kMostRows) return false;
    for (size_t i = 0; i < rows; ++i) {
        Row row;
        row.name = r.str(); row.person = r.u8(); row.points = uint16_t(r.u16()); row.last = uint8_t(r.u8()); row.wins = uint8_t(r.u8());
        if (!r.ok || row.name.empty() || row.name.size() > kMaxResultName) return false;
        s.table.push_back(std::move(row));
    }
    const size_t named = r.u8();
    if (named > size_t(kMaxPlayers)) return false;
    for (size_t i = 0; i < named; ++i) { s.drivers.push_back(r.str()); if (s.drivers.back().size() > kMaxResultName) return false; }
    s.title = r.str();
    if (!r.ok || r.p != r.e || s.title.size() > 24) return false;
    out = std::move(s);
    return true;
}
bool Pages::take(uint32_t from_serial, uint8_t page, uint8_t pages, const uint8_t *data, size_t size, std::vector<uint8_t> &whole) {
    if (!pages || page >= pages || !size || size > kPageBytes) return false;
    if (serial && int32_t(from_serial - serial) < 0) return false;
    if (from_serial != serial || parts.size() != pages) { serial = from_serial; parts.assign(pages, {}); }
    parts[page].assign(data, data + size);
    if (std::any_of(parts.begin(), parts.end(), [](const auto &p) { return p.empty(); })) return false;
    whole.clear();
    for (const auto &p : parts) whole.insert(whole.end(), p.begin(), p.end());
    return true;
}

// ---------------------------------------------------------------- the host
void Host::countdown(uint64_t now, uint64_t length) {
    deadline_ = length ? now + length : 0;
    state.deadline_ms = deadline_ ? std::max<uint32_t>(1, uint32_t(deadline_ / 1000)) : 0;
}
bool Host::wait() {
    waits_ = !waits_;
    if (!waits_ && then_ == Do::StartWaiting) then_ = Do::Nothing;
    return waits_;
}
void Host::offer() {
    state.choices.clear(); state.votes.clear(); ballots_.clear();
    if (!state.running || state.next >= state.plan.size()) return;
    state.choices.push_back(state.plan[state.next]);
    if (state.vote && others) for (Event &e : others(state.choices.front(), kMostChoices - 1))
        if (state.choices.size() < kMostChoices && std::find(state.choices.begin(), state.choices.end(), e) == state.choices.end()) state.choices.push_back(std::move(e));
    state.votes.assign(state.choices.size(), 0);
}
const Event *Host::chosen() const {
    if (!state.running || state.choices.empty()) return nullptr;
    size_t best = 0;   // the host's plan wins a tie
    for (size_t i = 1; i < state.votes.size(); ++i) if (state.votes[i] > state.votes[best]) best = i;
    return &state.choices[best];
}
void Host::vote(uint32_t voter, uint8_t choice) {
    if (!state.vote || racing_) return;
    std::erase_if(ballots_, [&](const auto &b) { return b.first == voter; });
    if (choice < state.choices.size()) ballots_.emplace_back(voter, choice);
    state.votes.assign(state.choices.size(), 0);
    for (const auto &b : ballots_) ++state.votes[b.second];
}
void Host::forget(uint32_t voter) { vote(voter, kNoVote); }

bool Host::begin(uint64_t now) {
    if (state.plan.empty() || racing_) return false;
    state.running = true; state.held = false; state.next = 0; state.table.clear(); state.drivers.clear();
    offer();
    waits_ = false;
    then_ = Do::StartReal; give_up_ = now + kGiveUpUs;
    countdown(now, 0);
    state.stage = Stage::Starting;
    return true;
}
void Host::again() { cancel(); state.next = 0; state.table.clear(); state.drivers.clear(); }
void Host::cancel() {
    state.running = state.held = false;
    state.choices.clear(); state.votes.clear(); ballots_.clear();
    then_ = Do::Nothing;
    countdown(0, 0);
    if (!racing_) state.stage = Stage::Lobby;
}
void Host::skip(uint64_t now) {
    if (!state.running || racing_ || state.next >= state.plan.size()) return;
    ++state.next;
    then_ = Do::Nothing;
    offer();
    if (state.next >= state.plan.size()) { state.running = false; state.stage = Stage::Over; countdown(now, 0); }
    else if (!state.held) { countdown(now, kBetweenUs); state.stage = Stage::Countdown; }
}
void Host::hold(uint64_t now) {
    if (racing_) return;
    state.held = !state.held;
    then_ = Do::Nothing;
    countdown(now, 0);   // step() starts it again when it is wanted
}
void Host::replace(const Event &e) {
    if (racing_ || !state.running || state.choices.empty()) return;
    state.plan[state.next] = state.choices.front() = e;   // the vote starts again: what people voted on has changed
    ballots_.clear();
    state.votes.assign(state.choices.size(), 0);
}
void Host::touched(uint64_t now) {
    busy_until_ = now + kJoinedUs / 2;
    if (!racing_ && deadline_ && deadline_ < now + kJoinedUs) countdown(now, kJoinedUs);
}

void Host::started(bool real) {
    racing_ = true; real_ = real; scored_ = false;
    then_ = Do::Nothing;
    countdown(0, 0);
    if (real) waits_ = false;
    if (const Event *e = real ? chosen() : nullptr) state.plan[state.next] = *e;   // the table shows what was driven
    state.held = false;
    state.stage = real ? Stage::Racing : Stage::Waiting;
}
void Host::rank() {
    std::stable_sort(state.table.begin(), state.table.end(), [](const Row &a, const Row &b) {
        return std::tie(b.points, b.wins) < std::tie(a.points, a.wins); });
}
void Host::finished(const std::vector<Finish> &rows) {
    if (!racing_ || scored_) return;
    scored_ = true;
    if (!real_ || !state.running) return;
    for (Row &row : state.table) row.last = 0;
    for (const Finish &f : rows) {
        auto at = std::find_if(state.table.begin(), state.table.end(), [&](const Row &row) { return row.person == f.person && row.name == f.name; });
        if (at == state.table.end()) {
            if (state.table.size() >= kMostRows) continue;
            state.table.push_back({f.name, f.person});
            at = state.table.end() - 1;
        }
        at->last = uint8_t(std::clamp(f.points, 0, 255));
        at->points = uint16_t(std::min(65535, at->points + int(at->last)));
        at->wins = uint8_t(at->wins + (f.place == 1));
    }
    rank();
    ++state.next;
}
void Host::ended(uint64_t now) {
    if (!racing_) return;
    racing_ = false;
    if (!real_) {   // stopped by hand: the host is done waiting, unless the next race follows
        came_ = deadline_ != 0;   // it ran out by itself while someone was picking a car
        if (!scored_ && then_ == Do::Nothing) waits_ = false;
        countdown(now, 0);
        state.stage = then_ == Do::Nothing ? Stage::Lobby : Stage::Starting;
        give_up_ = now + kGiveUpUs;
        return;
    }
    state.stage = Stage::Lobby;
    if (!state.running) { if (!scored_) state.held = state.auto_start; return; }
    if (state.next >= state.plan.size()) { state.running = false; state.stage = Stage::Over; state.choices.clear(); state.votes.clear(); return; }
    offer();
    if (!scored_) { state.held = true; state.stage = Stage::Countdown; return; }   // the host stopped it: drive it again, or skip it
    countdown(now, kBetweenUs);
    state.stage = Stage::Countdown;
}

Do Host::step(const Facts &f) {
    const bool enough = f.people >= state.start_at;
    if (racing_) {
        if (real_ || !f.in_event || f.results) return Do::Nothing;
        if (!f.fresh) { if (deadline_ && then_ == Do::Nothing) countdown(f.now, 0); return Do::Nothing; }   // they left again
        if (then_ != Do::Nothing) return Do::Nothing;
        if (!deadline_) countdown(f.now, kJoinedUs);
        if (f.everyone_ready && deadline_ > f.now + kReadyUs) countdown(f.now, kReadyUs);
        if (f.now < deadline_) return Do::Nothing;
        then_ = enough ? Do::StartReal : Do::StartWaiting;
        countdown(f.now, 0);
        state.stage = Stage::Starting;
        return Do::EndWaiting;
    }
    if (f.in_event) return Do::Nothing;
    if (then_ != Do::Nothing) {
        if (then_ == Do::StartReal && !state.running && std::max(f.here, f.people) < state.start_at) {   // whoever came is gone again
            then_ = waits_ ? Do::StartWaiting : Do::Nothing;
            if (!waits_) state.stage = Stage::Lobby;
        }
        if (f.now >= give_up_) { then_ = Do::Nothing; state.held = state.running; state.stage = state.running ? Stage::Countdown : Stage::Lobby; return Do::Nothing; }
        return f.can_start ? then_ : Do::Nothing;
    }
    if (waits_ && !state.running) {
        then_ = enough && std::exchange(came_, false) ? Do::StartReal : Do::StartWaiting;
        give_up_ = f.now + kGiveUpUs;
        state.stage = Stage::Starting;
        return Do::Nothing;
    }
    const bool wanted = !state.held && (state.running || (state.auto_start && enough));
    if (!wanted) { if (deadline_) countdown(f.now, 0); if (!state.running && state.stage == Stage::Countdown) state.stage = Stage::Lobby; return Do::Nothing; }
    if (!deadline_) countdown(f.now, state.running ? kBetweenUs : kJoinedUs);
    state.stage = Stage::Countdown;
    if (f.everyone_ready && f.now >= busy_until_ && deadline_ > f.now + kReadyUs) countdown(f.now, kReadyUs);
    if (f.now < deadline_) return Do::Nothing;
    then_ = Do::StartReal;
    give_up_ = f.now + kGiveUpUs;
    countdown(f.now, 0);
    state.stage = Stage::Starting;
    return Do::Nothing;
}
void Host::adopt(const State &from, uint64_t now) {
    state = from;
    ballots_.clear();
    waits_ = racing_ = false; then_ = Do::Nothing;
    countdown(now, 0);
    state.held = false;
    if (state.running && state.next >= state.plan.size()) { state.running = false; state.stage = Stage::Over; state.choices.clear(); state.votes.clear(); return; }
    if (state.running) offer();
    state.stage = state.running ? Stage::Countdown : from.stage == Stage::Over ? Stage::Over : Stage::Lobby;
}
}  // namespace netplay::eve
