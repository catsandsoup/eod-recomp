// Host paths are UTF-8 throughout the runtime, including on Windows.
// host_path() / host_path_utf8() are the only std::string <-> std::filesystem::path conversions:
// path(std::string) and path::string() use the ANSI code page on Windows, and C++20 made
// u8path() deprecated and u8string() return std::u8string.
#pragma once
#include <cstdio>
#include <filesystem>
#include <string>
#include <string_view>
#ifdef _WIN32
#include <cerrno>
#endif

inline std::filesystem::path host_path(std::string_view utf8) {
    return std::filesystem::path(std::u8string_view(reinterpret_cast<const char8_t *>(utf8.data()), utf8.size()));
}

inline std::string host_path_utf8(const std::filesystem::path &p) {
    const std::u8string s = p.u8string();
    return std::string(reinterpret_cast<const char *>(s.data()), s.size());
}

inline std::string host_path_generic_utf8(const std::filesystem::path &p) {
    const std::u8string s = p.generic_u8string();
    return std::string(reinterpret_cast<const char *>(s.data()), s.size());
}

inline FILE *host_fopen(const char *path, const char *mode) {
#ifdef _WIN32
    if (!path || !mode) { errno = EINVAL; return nullptr; }
    try {
        std::wstring wide_mode;
        for (const char *p = mode; *p; ++p) wide_mode += static_cast<unsigned char>(*p);
        return _wfopen(host_path(path).c_str(), wide_mode.c_str());
    } catch (const std::filesystem::filesystem_error &) {
        errno = EINVAL;
        return nullptr;
    }
#else
    return std::fopen(path, mode);
#endif
}
