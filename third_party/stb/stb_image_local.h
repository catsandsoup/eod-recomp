// stb_image.h here is stb_image 2.30 (public domain) as shipped in SDL 3's source; these are the names SDL's copy expects.
#pragma once
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
namespace stb_local {
using Uint8 = uint8_t;
using Uint16 = uint16_t;
using Sint16 = int16_t;
using Uint32 = uint32_t;
using Sint32 = int32_t;
#define SDL_SetError(...) ((void)0)
#define STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_STATIC
#define STBI_NO_STDIO
#define STBI_NO_LINEAR
#define STBI_NO_HDR
#define STBI_MAX_DIMENSIONS 8192
#define STBI_ONLY_JPEG
#define STBI_ONLY_PNG
#ifndef STBI_ASSERT
#define STBI_ASSERT(x) ((void)0)
#endif
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-function"
#endif
#include "stb_image.h"
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif
#undef SDL_SetError
}  // namespace stb_local
