// eve_tracker.h - native EveTracker results tables (src/eve_tracker.cpp).
// The EveTracker (heap 0x2824 bytes, pointer 0x3C4BF8; vtables 0x3EEBC8 Career, 0x3EEC40 Season) kept 20 finishers
// per event (+0x18A0 + event * 0xF8) and 30 standings rows per Eve (+0x14 + eve * 0xBC). The records, the ranking
// and the standings now live in battle_layout::kEveStore for every car of the grid; the object keeps its scalars
// (+0x10 eve index, +0x1818 event count, +0x189C driver count, +0x181C/+0x1820 roster, done flags +0xCC + eve * 0xBC).
#pragma once
#include <cstdint>

namespace eve_tracker {

struct Row {
    int id = 0;      // driver key: participant +0x68 id | occurrence << 10 (every car of a grid past the roster)
    int place = 0;   // 1-based; equal points rank by event places, full ties share a place
    int points = 0;  // Eve points (0x123798 per event: 20 - place, 0 past 20th) or event score sum
    int value = 0;   // standings value: prize money (race Eves) or points (score Eves)
};

// Active tracker (0x3C4BF8), 0 when none.
uint32_t active();

// Progress of the running Eve. Season trackers (CareerDoEve) hold the Eve's events as tracker entries (list +0x1798,
// count +0xC, entry index +0x10), each of Eve info +0x18 events; Career trackers count the current entry only.
struct Progress {
    int done = 0;           // events recorded
    int total = 0;          // events of the Eve
    bool complete = false;  // every event recorded
};
Progress progress(uint32_t tracker);
// No event of the Eve recorded yet (entry 0, no event in it): Career trackers keep each event as an entry.
bool first_event(uint32_t tracker);
// Tracker entry the Eve plays next (SelectEvent argument), -1 when the Eve is complete or the tracker has none.
int next_event(uint32_t tracker);
// Eve standings for every driver over every recorded event (completed entries + the running one), sorted by place.
int overall(uint32_t tracker, Row* out, int cap);
// Driver key / event place (the results struct RunRaceContest scored, 0 none) of grid slot `slot` in the last
// recorded event.
int slot_driver(int slot);
int slot_place(int slot);
// Quit the running Eve (Career: its Eve list entry becomes -1, retail vtable +0x20 0x121578).
void quit_eve(uint32_t tracker);

}  // namespace eve_tracker
