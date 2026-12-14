#pragma once

#include <cstdint>

namespace editor_frame_stream {
constexpr int kWidth = 1280;
constexpr int kHeight = 720;

// Open the private playtest frame file once. Failure leaves the normal game window available.
bool enabled();
bool publish(const uint32_t *rgba, int width, int height);
}
