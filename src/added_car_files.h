// Where files of cars added by mods live, for the menus, the Paint Shop and the Garage. mod_cars.cpp fills these in;
// tools and tests that never load mods leave them empty.
#pragma once
#include <cstdint>
#include <filesystem>
#include <string>
#include <string_view>

namespace added_car {
inline std::filesystem::path (*body_file)(const std::string &chassis) = nullptr;       // its .CAR
inline std::filesystem::path (*paint_archive)(uint32_t number) = nullptr;              // holds <number>.tex, .tm0, .pic
inline std::filesystem::path (*wheel_archive)(const std::string &prefix) = nullptr;    // holds <prefix>0.mod ...
inline std::string (*paint_label)(uint32_t number) = nullptr;                          // "24 Jeff Gordon"
inline std::string (*body_title)(const std::string &chassis) = nullptr;                // "Cup Ford" for CupFord
inline bool (*body_texture)(std::string_view texture) = nullptr;                       // is it an added car's paint sheet? Any thread, no allocation

inline std::filesystem::path body(const std::string &chassis) { return body_file ? body_file(chassis) : std::filesystem::path(); }
inline std::filesystem::path paint(uint32_t number) { return paint_archive ? paint_archive(number) : std::filesystem::path(); }
inline std::filesystem::path wheels(const std::string &prefix) { return wheel_archive ? wheel_archive(prefix) : std::filesystem::path(); }
inline std::string label(uint32_t number) { return paint_label ? paint_label(number) : std::string(); }
inline std::string title(const std::string &chassis) { return body_title ? body_title(chassis) : std::string(); }
inline bool is_body_texture(std::string_view texture) { return body_texture && body_texture(texture); }
}  // namespace added_car
