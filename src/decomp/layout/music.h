// Music during a race: which song, and how loud under the announcer's voice. [show]
#pragma once
#include "../lang.h"

namespace decomp_lang::race_music {
inline I32 state() { return i32(0x3D7300); }                       // 0 or 1 not playing yet, then what was asked
inline I32 asked() { return i32(0x3D7304); }                       // 1 next song, 3 fade out; taken over at the next step
inline I32 speech_was_left() { return i32(0x3D72D4); }             // 1: the announcer spoke at the step before, so the music was low
inline F32 loudness() { return f32(0x3D72DC); }                    // the player's volume for it
inline F32 volume() { return f32(0x3D72E0); }                      // 0..1, now
inline F32 fade_from() { return f32(0x3D72E4); }                   // volume when the fade began
inline F32 fade_to() { return f32(0x3D72E8); }                     // the volume it goes to: 0.83 of the loudness, 0.35 under speech
inline F32 fade_began() { return f32(0x3D72EC); }                  // race clock
}  // namespace decomp_lang::race_music
