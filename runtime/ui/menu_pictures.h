// menu_pictures.h - the menu's own pictures (runtime/ui/pictures/*.jpg), built into the program.
#pragma once
#include <cstdint>
#include <span>
#include <string_view>

namespace menu_pictures {
// The JPEG called `name` ("Anoka", "garage"), empty when there is none. crisp::picture() takes "menu:<name>" as a path.
std::span<const uint8_t> find(std::string_view name);
}
