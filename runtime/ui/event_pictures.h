// event_pictures.h - every dare and every kind of event has a picture of its own: a still of the original event films
// on the player's disc ("film:<FILE>@<byte>", track_film::still), or a photo taken in the game ("menu:<name>").
// Pictures are never shared between kinds of event, and a track's picture never stands in for one.
#pragma once
#include <string>

namespace event_pictures {
std::string dare(int id);                    // 1..30
std::string event(const std::string &name);  // as the mode list calls it ("Chain Race"); empty for one it does not know
std::string party(int preset);               // mutator::PRESET_*; empty for the original rules
}
