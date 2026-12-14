#pragma once

#include "../platform/keyboard_input.h"

namespace editor_input {
bool read_keys(keyboard_input::Keys &keys);
bool driving();
}
