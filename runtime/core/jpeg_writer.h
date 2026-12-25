// jpeg_writer.h - baseline JPEG (4:4:4, standard tables) from RGBA pixels. For small pictures on a worker thread.
#pragma once
#include <cstdint>
#include <string>
std::string write_jpeg(const uint32_t *rgba, int width, int height, int quality);  // 1..100; "" for an empty picture
