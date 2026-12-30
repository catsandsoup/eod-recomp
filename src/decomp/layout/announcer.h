// The announcer: what he knows, what he may say next and the sentence he is in. [show]; draws from random stream 5 only.
#pragma once
#include "../lang.h"

// One state for the race, at fixed places; cleared by AnnouncerRaceReset (0x257310).
namespace decomp_lang::announcer {
// The table of sentences: 540 entries of 8 bytes, in order of number: +0 number (16 bits), +4 function. It ships in the program. [limit]
constexpr int32_t kNodes = 0x3D6138, kNodeSize = 8, kNodeCount = 540;
constexpr int32_t kSaid = 0x4A0D58;                            // 2 bytes per node: +1 = was said in this race
constexpr int32_t kStarts = 0x3D22E0;                          // 8 bytes per event: +0 event, +4 node it begins with
inline I32 node() { return i32(0x3D22B0); }                    // the node to go on with, -1 = nothing to say; the nodes write it
inline I32 is_on() { return i32(0x3D22B4); }                   // the setting "announcer"
inline I32 spoke() { return i32(0x4A15C4); }                   // 1: this node found words that were not used up
inline I32 walks_on() { return i32(0x4A15C0); }                // 0: wait for the voice before the next node
inline I32 event() { return i32(0x3D7220); }                   // what he tells about, 0 = nothing
inline F32 last_event_time() { return f32(0x3D22D4); }         // seconds; -999 = none
inline F32 race_time() { return f32(0x4A0CCC); }               // seconds since the reset
inline F32 silence() { return f32(0x4A0CC8); }                 // seconds since the voice last stopped; 0 while it speaks
inline F32 time_before() { return f32(0x4A0CD0); }             // race_time at the step before
inline I32 is_silenced() { return i32(0x3D7268); }             // 1 until something important happens
inline I32 laps_to_go() { return i32(0x3D7264); }
inline I32 leader_lap() { return i32(0x3D724C); }
constexpr int32_t kFacts = 0x3D6048, kFactsSize = 0xDC;        // about the event told now; cleared and filled again at each event
constexpr int32_t kPlayers = 0x4A0CE8;                         // a byte per player: his car
inline U8 player_count() { return u8(0x4A0CEC); }
inline I32 uses_copy() { return i32(0x3D6124); }                   // 0: a node reads the event at 0x3D7220, else the copy of the order at 0x4A15A8
inline I32 race_type() { return i32(0x4A0CA4); }                   // [packed] the bits of the event, see race setup
inline I32 is_race() { return i32(0x4A0CA8); }                     // 1: places and laps are worth telling
inline I32 has_referee() { return i32(0x4A0CB4); }                 // 1: a referee decides, only its events are told
inline U8 car_count() { return u8(0x4A0CED); }                     // racers at the start
inline I32 lap_count() { return i32(0x4A0CF0); }                   // of the race
inline I32 car_places() { return i32(0x3D22C4); }                  // [pointer] a byte per car: its place
inline I32 event_car() { return i32(0x3D7224); }                   // the car an event is about, -1 = none
inline I32 event_other_car() { return i32(0x3D7228); }             // -1 = none
inline I32 has_eve_drivers() { return i32(0x3D22D8); }             // 1: the list of drivers in the Eve is filled in
inline I32 eve_driver_count() { return i32(0x496930); }            // in the list at 0x496750, 0x10 bytes each: the driver first
}  // namespace decomp_lang::announcer

// Accidents he may tell about, one list (0x3D2428, 0x3C20 bytes). 0.75 s after it began the list is
// used (AccidentListUpdate); a list that was told is cleared, or kept again after 5 s of silence. [limit] 128 accidents
namespace decomp_lang::accident_list {
constexpr int32_t kList = 0x3D2428, kFirst = 4, kSize = 0x78;
inline I32 count(int32_t self) { return i32(self); }
inline F32 since(int32_t self) { return f32(self + 0x3C04); }  // race time at which this list began
inline I32 is_told(int32_t self) { return i32(self + 0x3C0C); }
}  // namespace decomp_lang::accident_list
namespace decomp_lang::accident {
inline I32 kind(int32_t self) { return i32(self); }            // 0xA two cars hit each other, 0xB one car alone
inline I32 car(int32_t self) { return i32(self + 4); }
inline I32 other_car(int32_t self) { return i32(self + 0x34); }  // -1 for 0xB
inline F32 force(int32_t self) { return f32(self + 0x68); }      // the hardest hit so far: blow / average of car +0xC0 of the two (its own for 0xB)
}  // namespace decomp_lang::accident

namespace decomp_lang::announcer_facts {
inline I32 car() { return i32(0x3D6048); }                         // the car an order is about: the first of the two
inline I32 other_car() { return i32(0x3D604C); }                   // the second
inline I32 accident_kind() { return i32(0x3D6068); }               // a copy of the accident (0x78 bytes) begins here
inline I32 accident_car() { return i32(0x3D606C); }               
inline I32 accident_other_car() { return i32(0x3D609C); }          // -1 = it was alone
inline I32 told_car() { return i32(0x3D6114); }                    // for the events that name one car
inline I32 told_number() { return i32(0x3D611C); }                 // laps to go, a place or a gap, by event
inline F32 accident_force() { return f32(0x3D60D0); }            // the hardest hit in it: blow / average of car +0xC0 of the two
}  // namespace decomp_lang::announcer_facts
