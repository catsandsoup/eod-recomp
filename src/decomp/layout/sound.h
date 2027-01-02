// Sounds: effects, engines, dashboard sounds and speech. All of it is [show]; nothing here changes a race.
#pragma once
#include "../lang.h"

// One sound, 0x94 bytes ("Sound"); the dashboard's is 0x98 ("SoundDash"), the first 0x84 are the base of every kind. Made by SoundMake...
// (0x238098..) at the start of a race, a menu or a car and freed by its owner; one that still plays waits in a list until it stops ([limit] 256, SoundManager_DestroyWhenStopped). While it plays, the manager
// lends it a voice of the mixer; it keeps no picture of the wave itself. [limit] 2,048 in the table ("SoundManager::snd_tab").
namespace decomp_lang::sound {
inline F32 pitch(int32_t self) { return f32(self); }           // 1 = as recorded
inline F32 volume(int32_t self) { return f32(self + 4); }      // 0..1
inline I32 voice(int32_t self) { return i32(self + 8); }       // [pointer] what plays it; 0 = none lent
inline I32 is_audible(int32_t self) { return i32(self + 0x10); }
inline I32 is_playing(int32_t self) { return i32(self + 0x14); }
inline F32 loudest(int32_t self) { return f32(self + 0x18); }  // 0..1, never louder than this
inline F32 priority(int32_t self) { return f32(self + 0x1C); } // when voices run short; SoundOrderByPriority
inline F32 rank(int32_t self) { return f32(self + 0x20); }     // loudness at the nearest ear, sorted by
inline F32 front_back(int32_t self) { return f32(self + 0x24); }   // -1..1
inline F32 balance(int32_t self) { return f32(self + 0x28); }      // -1 left .. 1 right
inline F32 reverb(int32_t self) { return f32(self + 0x2C); }       // 0..1
inline I32 front_back_changed(int32_t self) { return i32(self + 0x30); }  // 1: hand it to the voice at the next step
inline I32 balance_changed(int32_t self) { return i32(self + 0x34); }
inline I32 reverb_changed(int32_t self) { return i32(self + 0x38); }
constexpr int32_t kName = 0x3C;                                    // 12 letters of the .sfx file, then 0
inline I32 family(int32_t self) { return i32(self + 0x4C); }       // which kind of sound, for sharing voices
inline I32 holds(int32_t self) { return i32(self + 0x50); }        // 1: ready and silent: play and loop wait until it is 0
inline I32 asks_loop(int32_t self) { return i32(self + 0x54); }    // asked for since the last step
inline I32 asks_play(int32_t self) { return i32(self + 0x58); }
inline I32 asks_stop(int32_t self) { return i32(self + 0x5C); }
inline I32 asks_end(int32_t self) { return i32(self + 0x60); }
inline I32 volume_changed(int32_t self) { return i32(self + 0x64); }
inline I32 pitch_changed(int32_t self) { return i32(self + 0x68); }
inline I32 kind(int32_t self) { return i32(self + 0x80); }         // [pointer] methods
}  // namespace decomp_lang::sound

// A sound at a place in the world (after the base).
namespace decomp_lang::world_sound {
inline F32 near_distance(int32_t self) { return f32(self + 0x84); }    // metres: full volume up to here
inline F32 far_distance(int32_t self) { return f32(self + 0x88); }     // metres: silent from here
inline I32 near_changed(int32_t self) { return i32(self + 0x8C); }
inline I32 far_changed(int32_t self) { return i32(self + 0x90); }
}  // namespace decomp_lang::world_sound

// The manager, one, made when the program starts; it steps every sound and gives the voices to the loudest.
namespace decomp_lang::sound_manager {
inline I32 manager() { return i32(0x3D21B8); }                 // [pointer]
constexpr int32_t kListeners = 0x60, kListenerSize = 0x40;     // a player each: number, how the ear stands (0x30 bytes), how fast it moves (12)
inline I32 plays_all(int32_t self) { return i32(self + 0x4); }         // 1: no class of sound is held back
inline I32 waits(int32_t self) { return i32(self + 0x8); }             // SoundManagerWaitStep sleeps until the sound step clears it
inline I32 sounds(int32_t self) { return i32(self + 0x10); }           // [pointer] all sounds, 2048
inline I32 sound_count(int32_t self) { return i32(self + 0x14); }
inline I32 mixer(int32_t self) { return i32(self + 0x160); }           // [pointer] makes the sounds
inline I32 dying_count(int32_t self) { return i32(self + 0x564); }     // in the list at +0x164: sounds deleted once they have stopped; [limit] 256 inline + host overflow
constexpr int32_t kInlineDyingCap = 0x100;
inline I32 replaced_count(int32_t self) { return i32(self + 0x56C); }  // in the list at +0x568: at most one
inline I32 asked_file(int32_t self) { return i32(self + 0x570); }      // another thread wants a sound made: the sound thread makes it
inline I32 asked_class(int32_t self) { return i32(self + 0x574); }
inline I32 answer(int32_t self) { return i32(self + 0x578); }          // [pointer] the new sound
inline I32 is_answered(int32_t self) { return i32(self + 0x57C); }
inline I32 stops_answering(int32_t self) { return i32(self + 0x580); } // 1 while everything is thrown away
inline I32 thread(int32_t self) { return i32(self + 0x588); }          // the one that steps the sound; others have to ask
}  // namespace decomp_lang::sound_manager

// Volumes that turn every sound down (a fade, a pause, the menu). [limit] 8, none freed in between.
namespace decomp_lang::sound_volume {
constexpr int32_t kSources = 0x496620, kSourceSize = 8;        // +0 volume 0..1, +4 in use
inline I32 source_count() { return i32(0x496660); }
inline F32 effects() { return f32(0x3D2278); }                 // the player's setting effects_volume, 0..1
inline F32 all() { return f32(0x3D227C); }                     // that times every source in use
}  // namespace decomp_lang::sound_volume

// Speech and music: a file played as it is read (VoiceSound), and the thing without sound for when there is no mixer (NullSound).
namespace decomp_lang::voice_sound {
inline I32 stream(int32_t self) { return i32(self + 8); }      // [pointer] of the reader
inline F32 volume(int32_t self) { return f32(self + 0x10); }
inline F32 pitch(int32_t self) { return f32(self + 0x14); }
inline F32 loudest(int32_t self) { return f32(self + 0x18); }
inline F32 priority(int32_t self) { return f32(self + 0x1C); }
inline F32 front_back(int32_t self) { return f32(self + 0x20); }
inline F32 balance(int32_t self) { return f32(self + 0x24); }
inline F32 reverb(int32_t self) { return f32(self + 0x28); }
inline I32 loops(int32_t self) { return i32(self + 0x30); }
inline I32 is_paused(int32_t self) { return i32(self + 0x34); }
inline F32 speech_volume() { return f32(0x3D22A0); }           // the player's setting, on sounds that are not music
}  // namespace decomp_lang::voice_sound

namespace decomp_lang::sound_pools {
inline I32 first_free_3d() { return i32(0x3D2260); }               // [pointer] sounds in the world come from a pool that grows
inline I32 free_3d_count() { return i32(0x3D2264); }               // sounds waiting in it
}  // namespace decomp_lang::sound_pools

namespace decomp_lang::sound_mixers {
inline I32 count() { return i32(0x496618); }                       // in the list at 0x496600; [limit] 6
}  // namespace decomp_lang::sound_mixers
