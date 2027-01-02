// eve_tracker.cpp - native EveTracker recording, ranking and standings for every car (config/hle.txt `replace`).
// Retail kept 20 finishers per event record and 30 rows per Eve standings inside the tracker object; a grid past
// 20 overran them (0x121990 then looped forever at the race finish). Every recorded driver now lives in
// battle_layout::kEveStore (layout in battle_layout.h). Places 1-20 keep retail points (0x123798), 21st on scores 0.
//
// Tracker object (heap 0x2824, pointer 0x3C4BF8), fields still used:
//   +0x00 vtable (0x3EEBC8 Career, 0x3EEC40 Season)   +0x10 eve index        +0x1818 events recorded this Eve
//   +0x181C/+0x1820 roster count / driver ids[30]      +0x189C driver count   +0xCC + eve * 0xBC Eve done flag
//   +0x1798 + eve * 4 Season Eve list, +0x2820 + eve * 4 Career Eve list, +0x28A0 Career Eve count, +0x1794 league
// Vtable slots: +0x1C record, +0x20 record+settle (Season), +0x24 clear standings, +0x30/+0x34 Eve counts,
// +0x40 league object, +0x48 reset events, +0x50 interim, +0x64 read standings, +0x68 overall standings.
#include "eve_tracker.h"

#include "battle_layout.h"
#include "ee.h"
#include "career_trace.h"

#include <algorithm>
#include <cstdio>
#include <vector>

extern "C" {
void f_00122BB0(void);  // participant driver count (setup entries of type 0x50..0x52)
void f_00122C98(void);  // current Career Eve uses the special event count
void f_0012A270(void);  // special Eve event count
void f_0012A220(void);  // Season: driver id a0 excluded from event a1
void f_00125388(void);  // Eve info (+0x18 event count)
void f_00123890(void);  // league prize for place (a0 league object, a1 place)
void f_001237B0(void);  // Eve prize money for place (a0 Eve, a1 place; places 1..8)
void f_0013D460(void);
void f_00122D80(void);  // Season: simulate an Eve's standings into a retail 0xBC block
}

namespace eve_tracker {
namespace {

namespace bl = battle_layout;

constexpr uint32_t kTrackerPtr = 0x003C4BF8u;
constexpr uint32_t kCareerVtable = 0x003EEBC8u;
constexpr uint32_t kEveIndex = 0x10, kEventCount = 0x1818, kRosterCount = 0x181C, kRoster = 0x1820;
constexpr uint32_t kDriverCount = 0x189C, kSeasonEves = 0x1798, kCareerEves = 0x2820, kCareerEveCount = 0x28A0;
constexpr uint32_t kSeasonLeague = 0x1794;
constexpr uint32_t kRetailStandings = 0x14, kRetailStandingStride = 0xBC, kRetailDone = 0xB8;
constexpr uint32_t kVtLeague = 0x40, kVtResetEvents = 0x48, kVtSeasonEves = 0x30, kVtEveCount = 0x34;
// Legacy vtable callers (retail screens) pass fixed buffers: interim 0xF8 (20 x 0xC), standings 0x1E8 (30 x 0x10).
constexpr int kLegacyInterimRows = 20, kLegacyStandingRows = 30;

inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline int16_t lh(uint32_t a) { return static_cast<int16_t>(MEM_LH(a)); }
inline void sw(uint32_t a, int32_t v) { MEM_SW(a, static_cast<uint32_t>(v)); }
inline void sh(uint32_t a, int v) { MEM_SH(a, static_cast<uint16_t>(v)); }
inline int32_t arg(int r) { return g_ee.r[r].sw[0]; }
inline void set_ret(int32_t v) { g_ee.r[2].sd[0] = v; }
void zero(uint32_t a, uint32_t n) {
    for (uint32_t i = 0; i < n; i += 4) MEM_SW(a + i, 0u);
}

// Guest calls clobber caller-saved registers only; keep $ra for the lifted caller.
struct GuestCalls {
    uint64_t ra = g_ee.r[31].ud[0];
    ~GuestCalls() { g_ee.r[31].ud[0] = ra; }
};
// Public API (called from C++ hooks between lifted calls): argument registers survive too.
struct ApiCalls {
    GuestCalls ra;
    uint64_t a[4] = {g_ee.r[4].ud[0], g_ee.r[5].ud[0], g_ee.r[6].ud[0], g_ee.r[7].ud[0]};
    ~ApiCalls() {
        for (int i = 0; i < 4; ++i) g_ee.r[4 + i].ud[0] = a[i];
    }
};
int32_t guest(void (*fn)(void), int32_t a0, int32_t a1 = 0, int32_t a2 = 0, int32_t a3 = 0) {
    g_ee.r[4].sd[0] = a0;
    g_ee.r[5].sd[0] = a1;
    g_ee.r[6].sd[0] = a2;
    g_ee.r[7].sd[0] = a3;
    fn();
    return g_ee.r[2].sw[0];
}
int32_t vcall(uint32_t t, uint32_t slot) {
    g_ee.r[4].sd[0] = static_cast<int32_t>(t);
    ee_call(MEM_LW(MEM_LW(t) + slot));
    return g_ee.r[2].sw[0];
}

// ---- Store (battle_layout::kEveStore) ----
uint32_t event_base(int e) { return bl::kEveEvents + static_cast<uint32_t>(e) * bl::kEveEventStride; }  // valid, type, count, entries
uint32_t entry(int e, int i) { return event_base(e) + 12 + static_cast<uint32_t>(i) * bl::kEveEntryBytes; }
uint32_t standing_base(int eve) { return bl::kEveStandings + static_cast<uint32_t>(eve) * bl::kEveStandingStride; }
uint32_t row(int eve, int i) { return standing_base(eve) + 8 + static_cast<uint32_t>(i) * bl::kEveRowBytes; }
bool owned(uint32_t t) { return t != 0 && MEM_LW(bl::kEveStore) == t; }
void claim(uint32_t t) {
    if (owned(t)) return;
    zero(bl::kEveStore, bl::kEveStandings + bl::kEveStandingsMax * bl::kEveStandingStride - bl::kEveStore);
    MEM_SW(bl::kEveStore, t);
}
int g_slot_ids[bl::kMaxCars];
int g_slot_places[bl::kMaxCars];
int g_slot_count = 0;
bool eve_ok(int eve) { return eve >= 0 && eve < static_cast<int>(bl::kEveStandingsMax); }

// Driver key (src/battle_layout.h kEveStore): a grid past the Eve roster repeats driver ids (participant +0x68), so every car is keyed by its id and
// its occurrence among the event's cars with that id (participant order): id | occurrence << kKeyShift. The roster
// drivers and the player keep key == id; retail readers of the standings get the plain id (driver_id()).
constexpr int kKeyShift = 10, kKeyIdMask = (1 << kKeyShift) - 1, kKeyMaxOccurrence = 0x7FFF >> kKeyShift;
int driver_id(int key) { return key & kKeyIdMask; }

// EvePointsForPlace (0x123798): 20 - place; place <= 0 and every place past 20th score 0.
int eve_points(int place) { return place <= 0 ? 0 : std::max(0, 20 - place); }

int event_type(uint32_t t) { return owned(t) && lw(event_base(0)) ? lw(event_base(0) + 4) : 0; }
uint32_t eve_ptr(uint32_t t, int eve) {
    return MEM_LW(t + (MEM_LW(t) == kCareerVtable ? kCareerEves : kSeasonEves) + static_cast<uint32_t>(eve) * 4u);
}

// The retail roster copy (0x11F9E8 at the Eve start, 0x120128 per contest -> +0x181C/+0x1820, clamped to 30 by
// tools/recomp.py) takes the contest DAVMap's first drivers, and a grid past 30 places the humans last: CareerDoEve's Eve results (vtable +0x6C 0x121140 ->
// 0x2E0788) are built from the roster and the post-Eve screen panics without the player ("calc_money_won_last",
// 0x373A30). Every human (0x439708 table, count 0x439858, +4 driver number) is kept in the roster, in place of the
// last AI drivers, as each event is recorded.
constexpr uint32_t kHumanTable = 0x00439708, kHumanCount = 0x00439858, kHumanStride = 0x54;
constexpr int kRosterMax = 30;
void keep_humans_in_roster(uint32_t t) {
    int n = std::clamp(lw(t + kRosterCount), 0, kRosterMax);
    int replaced = 0;
    const int humans = std::clamp(lw(kHumanCount), 0, 4);
    for (int h = 0; h < humans; ++h) {
        const int id = lw(kHumanTable + static_cast<uint32_t>(h) * kHumanStride + 4);
        bool in = false;
        for (int m = 0; m < n && !in; ++m) in = lw(t + kRoster + static_cast<uint32_t>(m) * 4) == id;
        if (in) continue;
        const int at = n < kRosterMax ? n++ : kRosterMax - 1 - replaced++;
        if (at < 0) break;
        sw(t + kRoster + static_cast<uint32_t>(at) * 4, id);
        std::fprintf(stderr, "[eve] roster: human driver %d kept at entry %d of %d\n", id, at + 1, n);
    }
    sw(t + kRosterCount, n);
}

// Record one event (retail 0x123560 / head of 0x121590): every driver of the grid.
void record_event(uint32_t t, uint32_t results, uint32_t parts) {
    claim(t);
    keep_humans_in_roster(t);
    const int drivers = std::min<int>(guest(f_00122BB0, static_cast<int32_t>(parts)), bl::kMaxCars);
    if (lw(t + kEventCount) <= 0) sw(t + kDriverCount, drivers);
    const int e = lw(t + kEventCount);
    if (e < 0 || e >= static_cast<int>(bl::kEveEventsMax)) {
        std::fprintf(stderr, "[eve] event record %d past %u (tracker %08X)\n", e, bl::kEveEventsMax, t);
        return;
    }
    const uint32_t ev = event_base(e);
    zero(ev, bl::kEveEventStride);
    const int type = MEM_LB(results + 8);
    for (int i = 0; i < drivers; ++i) {
        const uint32_t r = results + 0x10 + static_cast<uint32_t>(i) * 0xC;
        const uint32_t en = entry(e, i);
        const int id = lh(parts + 0x68 + static_cast<uint32_t>(i) * 0x78);
        int occurrence = 0;
        for (int j = 0; j < i; ++j) occurrence += lh(parts + 0x68 + static_cast<uint32_t>(j) * 0x78) == id;
        if (id < 0 || id > kKeyIdMask || occurrence > kKeyMaxOccurrence)
            std::fprintf(stderr, "[eve] driver id %d (car %d of that id) outside the driver key range\n", id, occurrence + 1);
        sh(en, id | std::min(occurrence, kKeyMaxOccurrence) << kKeyShift);
        g_slot_ids[i] = lh(en);
        g_slot_places[i] = lh(r);
        sh(en + 4, lh(r));                          // place (type 0 scores it; ties of every type rank by it)
        if (type == 1) sh(en + 2, lh(r + 4));       // score
        sh(en + 6, MEM_LW(r + 8) != 0);
    }
    g_slot_count = drivers;
    if (type > 1) std::fprintf(stderr, "[eve] unknown event results type %d\n", type);
    sw(ev, 1);
    sw(ev + 4, type);
    sw(ev + 8, drivers);
    sw(t + kEventCount, e + 1);
    std::fprintf(stderr, "[eve] event %d recorded: %d drivers, type %d\n", e, drivers, type);
}

// Rank the recorded events (retail 0x121990): Eve points per driver, then competition ranking (ties share a place).
// extra: optional non-participant results (count +0, 0xC records from +0x10) assigned to unflagged roster drivers.
std::vector<Row> rank(uint32_t t, uint32_t extra) {
    std::vector<Row> rows;
    const int events = std::min<int>(lw(t + kEventCount), bl::kEveEventsMax);
    if (!owned(t) || events <= 0) return rows;
    const int type = event_type(t);
    std::vector<char> flagged;  // retail: some event recorded the driver with finished == 0
    std::vector<int> place_sum;  // equal points rank by the drivers' event places (lower first)
    for (int e = 0; e < events; ++e) {
        if (!lw(event_base(e))) continue;
        const int n = std::min<int>(lw(event_base(e) + 8), bl::kMaxCars);
        for (int i = 0; i < n; ++i) {
            const uint32_t en = entry(e, i);
            const int id = lh(en);
            const int pts = type == 0 ? eve_points(lh(en + 4)) : lh(en + 2);
            const bool unfinished = lh(en + 6) == 0;
            const int place = lh(en + 4) > 0 ? lh(en + 4) : static_cast<int>(bl::kMaxCars) + 1;
            auto it = std::find_if(rows.begin(), rows.end(), [id](const Row& r) { return r.id == id; });
            if (it == rows.end()) {
                rows.push_back(Row{id, 0, pts, 0});
                flagged.push_back(unfinished);
                place_sum.push_back(place);
            } else {
                it->points += pts;
                flagged[it - rows.begin()] |= unfinished;
                place_sum[it - rows.begin()] += place;
            }
        }
    }
    if (extra != 0 && guest(f_0013D460, 0) < 3) {
        const int roster_n = lw(t + kRosterCount);
        for (int k = 0; k < lw(extra); ++k) {
            int pick = -1, at = -1;
            for (int m = 0; m < roster_n && pick < 0; ++m) {
                const int id = lw(t + kRoster + static_cast<uint32_t>(m) * 4);
                bool free_driver = true;
                at = -1;
                for (size_t j = 0; j < rows.size(); ++j)
                    if (rows[j].id == id) {
                        at = static_cast<int>(j);
                        if (flagged[j]) free_driver = false;
                    }
                if (free_driver) pick = m;
            }
            if (pick < 0) break;
            if (at < 0) {
                at = static_cast<int>(rows.size());
                rows.push_back(Row{});
                flagged.push_back(0);
                place_sum.push_back(0);
            }
            const uint32_t r = extra + 0x10 + static_cast<uint32_t>(k) * 0xC;
            rows[at].id = lw(t + kRoster + static_cast<uint32_t>(pick) * 4);
            rows[at].points = type == 0 ? eve_points(lw(r)) : lw(r + 4);
            flagged[at] = 1;
        }
    }
    std::vector<size_t> order(rows.size());
    for (size_t i = 0; i < order.size(); ++i) order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](size_t a, size_t b) {
        if (rows[a].points != rows[b].points) return rows[a].points > rows[b].points;
        if (place_sum[a] != place_sum[b]) return place_sum[a] < place_sum[b];
        return rows[a].id < rows[b].id;  // canonical tie-break across peers
    });
    std::vector<Row> ranked;
    ranked.reserve(rows.size());
    for (size_t i = 0; i < order.size(); ++i) {
        Row r = rows[order[i]];
        const bool tie = i > 0 && r.points == ranked.back().points && place_sum[order[i]] == place_sum[order[i - 1]];
        r.place = tie ? ranked.back().place : static_cast<int>(i) + 1;
        ranked.push_back(r);
    }
    return ranked;
}

// Finish an Eve (tail of 0x121590 / 0x1233C8): standings for every driver, done flag, next Eve, reset events.
void finalise(uint32_t t, int eve, uint32_t extra) {
    const std::vector<Row> rows = rank(t, extra);
    const int type = event_type(t);
    if (eve_ok(eve)) {
        zero(standing_base(eve), bl::kEveStandingStride);
        const int n = std::min<int>(static_cast<int>(rows.size()), bl::kMaxCars);
        for (int i = 0; i < n; ++i) {
            int value = rows[i].points;
            if (type == 0) value = guest(f_00123890, vcall(t, kVtLeague), rows[i].place);
            const uint32_t r = row(eve, i);
            sh(r, rows[i].id);  // driver key
            sh(r + 2, rows[i].place);
            sh(r + 4, value);
            sh(r + 6, rows[i].points);
        }
        sw(standing_base(eve), n);
        std::fprintf(stderr, "[eve] eve %d standings: %d drivers, leader id %d (%d pts), last place %d\n", eve, n,
                     n ? rows[0].id : -1, n ? rows[0].points : 0, n ? rows[n - 1].place : 0);
        sw(t + kRetailStandings + static_cast<uint32_t>(eve) * kRetailStandingStride + kRetailDone, 1);
    }
    sw(t + kEveIndex, lw(t + kEveIndex) + 1);
    vcall(t, kVtResetEvents);
}

int read_standings(uint32_t t, int eve, Row* out, int cap) {
    if (!owned(t) || !eve_ok(eve)) return 0;
    const int n = std::min(lw(standing_base(eve)), cap);
    for (int i = 0; i < n; ++i) {
        const uint32_t r = row(eve, i);
        out[i] = Row{lh(r), lh(r + 2), lh(r + 6), lh(r + 4)};
    }
    return n;
}

// Legacy vtable +0x64 output: 30 x {id, place, value, prize} at out, count +480, Eve +484.
void write_legacy_standings(uint32_t t, int eve, uint32_t out, uint32_t eveptr) {
    Row rows[kLegacyStandingRows];
    const int n = read_standings(t, eve, rows, kLegacyStandingRows);
    sw(out + 484, static_cast<int32_t>(eveptr));
    sw(out + 480, n);
    for (int i = 0; i < n; ++i) {
        const uint32_t o = out + static_cast<uint32_t>(i) * 16;
        sw(o, driver_id(rows[i].id));
        sw(o + 4, rows[i].place);
        sw(o + 8, rows[i].value);
        sw(o + 12, guest(f_001237B0, static_cast<int32_t>(eveptr), rows[i].place));
    }
}

void init(uint32_t t) {
    sw(t + kEveIndex, 0);
    sw(t + 8, 0);
    sw(t + 4, 0);
    for (uint32_t e = 0; e < bl::kEveStandingsMax; ++e)
        sw(t + kRetailStandings + e * kRetailStandingStride + kRetailDone, 0);
    MEM_SW(bl::kEveStore, 0u);
    claim(t);
    vcall(t, kVtResetEvents);
}

}  // namespace

uint32_t active() { return MEM_LW(kTrackerPtr); }
namespace {
bool season(uint32_t t) { return MEM_LW(t) != kCareerVtable; }
int entry_events(uint32_t t, int eve) {
    GuestCalls keep;
    if (!season(t) && guest(f_00122C98, static_cast<int32_t>(t))) return guest(f_0012A270, 0);
    const uint32_t ptr = eve_ptr(t, eve);
    if (ptr == 0xFFFFFFFFu) return 0;  // Eve number (0 is the first Eve), -1 = none
    return lw(static_cast<uint32_t>(guest(f_00125388, static_cast<int32_t>(ptr))) + 0x18);
}
}  // namespace
Progress progress(uint32_t t) {
    Progress p;
    if (!t) return p;
    ApiCalls keep;
    const int cur = lw(t + kEveIndex);
    if (season(t)) {
        const int entries = lw(t + 0xC);
        for (int e = 0; e < entries; ++e) {
            const int n = entry_events(t, e);
            p.total += n;
            if (e < cur) p.done += n;
        }
        if (cur < entries) p.done += lw(t + kEventCount);
        p.complete = cur >= entries;
    } else {
        p.total = entry_events(t, cur);
        p.done = lw(t + kEventCount);
        p.complete = p.total > 0 && p.done >= p.total;
    }
    return p;
}
bool first_event(uint32_t t) { return t && lw(t + kEveIndex) <= 0 && lw(t + kEventCount) <= 0; }
int next_event(uint32_t t) {
    if (!t || !season(t)) return -1;
    const int cur = lw(t + kEveIndex);
    return cur < lw(t + 0xC) ? cur : -1;
}
int overall(uint32_t t, Row* out, int cap) {
    if (!owned(t)) return 0;
    std::vector<Row> sums;  // place = sum of the driver's standings places (equal points rank by it), then the Eve place
    auto add = [&](const Row& r) {
        auto it = std::find_if(sums.begin(), sums.end(), [&](const Row& s) { return s.id == r.id; });
        if (it == sums.end()) it = sums.insert(sums.end(), Row{r.id, 0, 0, 0});
        it->points += r.points;
        it->value += r.value;
        it->place += r.place;
    };
    std::vector<Row> rows(bl::kMaxCars);
    const int done = std::min<int>(lw(t + kEveIndex), bl::kEveStandingsMax);
    for (int e = season(t) ? 0 : done; e < done; ++e) {
        const int n = read_standings(t, e, rows.data(), bl::kMaxCars);
        for (int i = 0; i < n; ++i) add(rows[i]);
    }
    if (lw(t + kEventCount) > 0)
        for (const Row& r : rank(t, 0)) add(r);
    else if (!season(t) && done > 0)  // Career: the Eve just finished, its standings are final
        for (int i = 0, n = read_standings(t, done - 1, rows.data(), bl::kMaxCars); i < n; ++i) add(rows[i]);
    std::stable_sort(sums.begin(), sums.end(),
                     [](const Row& a, const Row& b) { return a.points != b.points ? a.points > b.points : a.place < b.place; });
    const int n = std::min(static_cast<int>(sums.size()), cap);
    for (int i = 0; i < n; ++i) {
        const bool tie = i > 0 && sums[i].points == sums[i - 1].points && sums[i].place == sums[i - 1].place;
        out[i] = sums[i];
        out[i].place = tie ? out[i - 1].place : i + 1;
    }
    return n;
}
int slot_driver(int slot) { return slot >= 0 && slot < g_slot_count ? g_slot_ids[slot] : -1; }
int slot_place(int slot) { return slot >= 0 && slot < g_slot_count ? g_slot_places[slot] : 0; }
void quit_eve(uint32_t t) {
    if (t && MEM_LW(t) == kCareerVtable) sw(t + kCareerEves + static_cast<uint32_t>(lw(t + kEveIndex)) * 4, -1);
}

}  // namespace eve_tracker

using namespace eve_tracker;

extern "C" {

// EvePointsForPlace.
void f_00123798(void) { set_ret(eve_points(arg(4))); }

// Career init (vtable +0x10) / Season init.
void f_001218C0(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4));
    init(t);
    for (int e = 0; e < lw(t + kCareerEveCount); ++e) sw(t + kCareerEves + static_cast<uint32_t>(e) * 4, -1);
}
void f_00122AE8(void) {
    GuestCalls keep;
    init(static_cast<uint32_t>(arg(4)));
}

// Record one event's results (a0 tracker, a1 results, a2 participants, a3 extra results).
void f_00123560(void) {
    GuestCalls keep;
    record_event(static_cast<uint32_t>(arg(4)), static_cast<uint32_t>(arg(5)), static_cast<uint32_t>(arg(6)));
}
// Career record (vtable +0x1C): finish the Eve when its last event is in.
void f_00121590(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4)), extra = static_cast<uint32_t>(arg(7));
    const int eve = lw(t + kEveIndex);
    record_event(t, static_cast<uint32_t>(arg(5)), static_cast<uint32_t>(arg(6)));
    const int total = guest(f_00122C98, static_cast<int32_t>(t)) ? guest(f_0012A270, 0)
                                                                   : lw(static_cast<uint32_t>(guest(f_00125388, lw(t + kCareerEves + static_cast<uint32_t>(eve) * 4))) + 0x18);
    const int recorded = lw(t + kEventCount);
    career_trace::log_ee("EveTracker::CareerRecord", 0x00121590u,
                         "eve=%d recorded=%d total=%d finalising=%d",
                         eve, recorded, total, recorded == total ? 1 : 0);
    if (recorded == total) finalise(t, eve, extra);
}
// Season record (vtable +0x1C).
void f_001229F0(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4)), extra = static_cast<uint32_t>(arg(7));
    const int eve = lw(t + kEveIndex);
    record_event(t, static_cast<uint32_t>(arg(5)), static_cast<uint32_t>(arg(6)));
    const int total = lw(static_cast<uint32_t>(guest(f_00125388, lw(t + kSeasonEves + static_cast<uint32_t>(eve) * 4))) + 0x18);
    if (lw(t + kEventCount) == total) finalise(t, eve, extra);
}
// Season record and settle (vtable +0x20): drivers excluded from a special event score 0, others at least 1.
void f_00122898(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4)), extra = static_cast<uint32_t>(arg(7));
    const int eve = lw(t + kEveIndex);
    record_event(t, static_cast<uint32_t>(arg(5)), static_cast<uint32_t>(arg(6)));
    const int events = std::min<int>(lw(t + kEventCount), bl::kEveEventsMax);
    for (int e = 0; e < events; ++e)
        for (int j = 0; j < std::min<int>(lw(t + kDriverCount), lw(event_base(e) + 8)); ++j)
            for (int k = 0; k < guest(f_0012A270, 0); ++k) {
                const uint32_t en = entry(e, j);
                if (guest(f_0012A220, lh(en), k) != 0) {
                    sh(en + 2, 0);
                    sh(en + 4, 0);
                } else {
                    sh(en + 2, std::max<int>(1, lh(en + 2)));
                    sh(en + 4, std::max<int>(1, lh(en + 4)));
                }
            }
    finalise(t, eve, extra);
}
// Season finish (retail tail of 0x1229F0 / 0x122898; a0 tracker, a1 Eve, a3 extra).
void f_001233C8(void) {
    GuestCalls keep;
    finalise(static_cast<uint32_t>(arg(4)), arg(5), static_cast<uint32_t>(arg(7)));
}
// Reset events (vtable +0x48).
void f_00122768(void) {
    const uint32_t t = static_cast<uint32_t>(arg(4));
    if (owned(t))
        for (uint32_t e = 0; e < bl::kEveEventsMax; ++e) MEM_SW(event_base(static_cast<int>(e)), 0u);
    sw(t + kEventCount, 0);
}
// Interim standings (vtable +0x50) into a legacy 0xF8 buffer: {id, place, points} x 20, count +0xF0, events +0xF4.
void f_00122650(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4)), out = static_cast<uint32_t>(arg(5));
    zero(out, 0xF8);
    const std::vector<Row> rows = rank(t, 0);
    const int n = std::min(static_cast<int>(rows.size()), kLegacyInterimRows);
    for (int i = 0; i < n; ++i) {
        sw(out + static_cast<uint32_t>(i) * 0xC, driver_id(rows[i].id));
        sw(out + static_cast<uint32_t>(i) * 0xC + 4, rows[i].place);
        sw(out + static_cast<uint32_t>(i) * 0xC + 8, rows[i].points);
    }
    sw(out + 0xF0, n);
    sw(out + 0xF4, lw(t + kEventCount));
}
// Career clear standings (vtable +0x24): retail clears each Eve block, done flag included.
void f_00121508(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4));
    claim(t);
    for (int e = 0; e < vcall(t, kVtEveCount) && eve_ok(e); ++e) {
        zero(t + kRetailStandings + static_cast<uint32_t>(e) * kRetailStandingStride, kRetailStandingStride);
        zero(standing_base(e), bl::kEveStandingStride);
    }
}
// Season standings (vtable +0x24): 0x122D80 simulates each Eve from the roster into the retail block; import it.
void f_00122810(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4));
    const bool kept = owned(t);
    claim(t);
    for (int e = 0; e < vcall(t, kVtSeasonEves) && eve_ok(e); ++e) {
        const uint32_t block = t + kRetailStandings + static_cast<uint32_t>(e) * kRetailStandingStride;
        // ContestRun (0x120E08) asks again before every contest of a CareerDoEve Eve (0x4394FC is cleared per
        // contest by 0x120A18): an entry already raced keeps its recorded standings (retail simulated over them).
        if (kept && lw(block + kRetailDone) && lw(standing_base(e)) > 0) continue;
        g_ee.r[4].sd[0] = static_cast<int32_t>(t);
        g_ee.r[5].sd[0] = static_cast<int32_t>(block);
        g_ee.r[6].sd[0] = lw(t + kSeasonEves + static_cast<uint32_t>(e) * 4);
        g_ee.r[7].sd[0] = lw(t + kSeasonLeague);
        f_00122D80();
        zero(standing_base(e), bl::kEveStandingStride);
        const int n = std::clamp<int>(lw(block + 0xB4), 0, kLegacyStandingRows);
        for (int i = 0; i < n; ++i) {
            const uint32_t src = block + static_cast<uint32_t>(i) * 6;
            sh(row(e, i), lh(src));
            sh(row(e, i) + 2, lh(src + 2));
            sh(row(e, i) + 4, lh(src + 4));
        }
        sw(standing_base(e), n);
    }
}
// Read an Eve's standings (Career vtable +0x64; Season 0x1225D8 -> 0x1232C8 with a3 = Eve).
void f_001212C8(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4));
    write_legacy_standings(t, arg(5), static_cast<uint32_t>(arg(6)), eve_ptr(t, arg(5)));
}
void f_001232C8(void) {
    GuestCalls keep;
    write_legacy_standings(static_cast<uint32_t>(arg(4)), arg(5), static_cast<uint32_t>(arg(6)), static_cast<uint32_t>(arg(7)));
}
// Overall standings over the completed Eves (vtable +0x68): value and prize sums, ranked by value.
void f_00122338(void) {
    GuestCalls keep;
    const uint32_t t = static_cast<uint32_t>(arg(4)), out = static_cast<uint32_t>(arg(5));
    zero(out, 0x1E8);
    struct Sum { int id, place, value, prize; };
    std::vector<Sum> sums;
    for (int m = 0; m < lw(t + kRosterCount); ++m) sums.push_back(Sum{lw(t + kRoster + static_cast<uint32_t>(m) * 4), -1, 0, 0});
    std::vector<Row> rows(bl::kMaxCars);
    for (int e = 0; e < lw(t + kEveIndex); ++e) {
        const int n = read_standings(t, e, rows.data(), bl::kMaxCars);
        const uint32_t eveptr = eve_ptr(t, e);
        for (int i = 0; i < n; ++i) {
            auto it = std::find_if(sums.begin(), sums.end(), [&](const Sum& s) { return s.id == rows[i].id; });
            if (it == sums.end()) it = sums.insert(sums.end(), Sum{rows[i].id, -1, 0, 0});
            it->value += rows[i].value;
            it->prize += guest(f_001237B0, static_cast<int32_t>(eveptr), rows[i].place);
        }
    }
    std::stable_sort(sums.begin(), sums.end(), [](const Sum& a, const Sum& b) { return a.value > b.value; });
    for (size_t i = 0; i < sums.size(); ++i)
        sums[i].place = (i > 0 && sums[i].value == sums[i - 1].value) ? sums[i - 1].place : static_cast<int>(i) + 1;
    const int n = std::min(static_cast<int>(sums.size()), kLegacyStandingRows);
    for (int i = 0; i < n; ++i) {
        const uint32_t o = out + static_cast<uint32_t>(i) * 16;
        sw(o, driver_id(sums[i].id));
        sw(o + 4, sums[i].place);
        sw(o + 8, sums[i].value);
        sw(o + 12, sums[i].prize);
    }
    sw(out + 480, n);
}

}  // extern "C"
