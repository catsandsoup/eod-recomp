// menu_music.h - every song in the menus: the thirteen on the disc and the player's own, shuffled, read a block at a
// time from their files and added to the finished mix. It fades out for a race or a film and carries on where it
// stopped. Local only: nothing here touches the game's memory or its random numbers. One thread: the sound update's.
#pragma once
#include <cstdint>
#include <string>
#include <vector>

#include "music_core.h"

namespace menu_music {

struct Own { std::string path; float gain = 1; };  // a decoded song in the cache (music::CacheHeader, then PCM)

void set_bank(const std::string &path, std::vector<music::BankRecord> songs);  // SPEECH.BNK and its songs
bool ready();  // has songs: the game's one short menu loop stays silent
// Adds the music to `frames` of 48 kHz stereo. wanted: a menu is on. volume: 0 to 100; 0 holds the song.
void mix(int16_t *stereo, int frames, bool wanted, int volume);
void reset();

}  // namespace menu_music
