// What a Career keeps, all of it [save]: the byte layout is fixed, old saves must load. Rules of money, parts and rank: [rule].
// src/career_upgrades.h has the same blocks as C++ structs for native code, checked by size.
#pragma once
#include "../lang.h"

// The whole, 0xE7C bytes, "CareerSaveInfo", version 2, tag "Crer". One, made when a Career begins or loads. The garage and the results in it
// are copies: CareerGarageTo/From and CareerResultsTo/From copy the live blocks as a whole before a save and after a load.
namespace decomp_lang::career_info {
inline I32 info() { return i32(0x3D9384); }                        // [pointer]
constexpr int32_t kDriver = 4, kSettings = 0x3C, kGarage = 0x80, kResults = 0xCE8;  // 0x38, 0x44, 0xC68 and 0x194 bytes
inline I32 is_valid(int32_t self) { return i32(self); }            // 1: there is a Career; the others are made fresh when 0
}  // namespace decomp_lang::career_info

// Money, parts and cars, 0xC68 bytes, "CDBupgr Info". One.
namespace decomp_lang::garage {
inline I32 garage() { return i32(0x3D9398); }                      // [pointer]
constexpr int32_t kParts = 0x18, kPartSize = 4;                    // [limit] 20 parts; see career_part
constexpr int32_t kCars = 0x68, kCarSize = 0x300;                  // [limit] 4 cars; see owned_car
inline I32 driven_slot() { return i32(0x4AAFD4); }                 // which of his cars he drives; not saved
inline I32 driver_id(int32_t self) { return i32(self); }           // the player's own number among the drivers, 3 at first
inline I32 money(int32_t self) { return i32(self + 4); }           // dollars, 75 at first; CareerAddMoney, CareerSpendMoney
inline I32 money_earned(int32_t self) { return i32(self + 8); }    // never goes down
inline I32 car_count(int32_t self) { return i32(self + 0xC); }
inline I32 part_count(int32_t self) { return i32(self + 0x10); }
inline I32 has_first_car(int32_t self) { return i32(self + 0x14); }  // 1: he chose his first car; 0 sends him to the dealer. Not the driven car: driven_slot()
}  // namespace decomp_lang::garage

// A car he owns, 0x300 bytes, at garage + 0x68 + its number x 0x300; cars after a sold one move up.
namespace decomp_lang::owned_car {
constexpr int32_t kTuning = 8, kDamage = 0x54;                     // 0x4C bytes (CarConditionInit), 0x2AC bytes (CarStateInit)
inline I32 car_id(int32_t self) { return i32(self); }              // vehicle number, 0x41 = the first Hornet
}  // namespace decomp_lang::owned_car

// Rank and results, 0x194 bytes, "CDBResSaveInfo". One.
namespace decomp_lang::career_results {
inline I32 results() { return i32(0x3D9394); }                     // [pointer]
constexpr int32_t kRankList = 8, kLastEve = 0x1C, kBestFinish = 0x118, kChallenges = 0x140;
// kBestFinish: a byte per Eve, 40, 0xFF = not driven. kChallenges: a byte per home challenge: losses, 0xFE beaten just now, 0xFF beaten.
inline I32 rank(int32_t self) { return i32(self); }                // 0 = champion, 99 = the start
inline I32 rank_list_count(int32_t self) { return i32(self + 4); } // [limit] 4: Eves open at this rank
inline I32 has_last_eve(int32_t self) { return i32(self + 0x18); } // 1: the results of the last Eve follow, 0x100 bytes with it
inline I32 minutes(int32_t self) { return i32(self + 0x170); }     // played
inline I32 homes_beaten(int32_t self) { return i32(self + 0x174); }  // [packed] a bit per home
inline I32 texts_shown(int32_t self) { return i32(self + 0x184); }   // [packed] a bit per help text
}  // namespace decomp_lang::career_results

namespace decomp_lang::career_lists {
inline I32 eve_count() { return i32(0x4AB150); }                   // Eves of the Career, 12 bytes each at 0x4AB158
inline I32 cars_with_price() { return i32(0x3D93C0); }             // [pointer] 0x14 bytes per car: price, name
inline I32 car_count() { return i32(0x3D93C4); }                  
inline I32 prices() { return i32(0x3D93B8); }                      // [pointer] 8 bytes per kind of car
inline I32 price_count() { return i32(0x3D93BC); }                
inline I32 away_challenges() { return i32(0x3D93E8); }             // [pointer] 0x44 bytes each, driven at a rival's home
inline I32 home_challenges() { return i32(0x3D93F0); }               // [pointer] 0x44 bytes each, driven at his own home
inline I32 challenge() { return i32(0x4AE4D0); }                   // the one that runs, -1 = none
inline I32 challenge_is_home() { return i32(0x4AE4D4); }           // which of the two lists
inline I32 credit_line_count() { return i32(0x4AAF18); }           // lines of the credits, 8 bytes each at 0x4A8F18
}  // namespace decomp_lang::career_lists
