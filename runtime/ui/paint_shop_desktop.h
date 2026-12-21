#pragma once

#include "../core/host_file.h"
#include <filesystem>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#include <shellapi.h>
#else
#include <cerrno>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
#endif

namespace paint_shop_desktop {

inline bool editor_supported() {
#if defined(_WIN32) || defined(__APPLE__)
    return true;
#else
    return false;
#endif
}

// Open only an existing user-selected local file/folder; do not invoke a shell.
// An explicit application is selected by the player with the native file picker.
inline std::string open_path(const std::string& utf8, const std::string& editor_utf8 = {}) {
    namespace fs = std::filesystem;
    std::error_code ec;
    auto path = fs::absolute(host_path(utf8), ec);
    if (ec || !fs::exists(path, ec) || ec) return "The working copy or folder is unavailable.";
    if (!editor_utf8.empty() && !fs::is_regular_file(path, ec)) return "Choose a working image file.";
#ifdef _WIN32
    std::wstring args;
    auto target = path;
    if (!editor_utf8.empty()) {
        target = fs::absolute(host_path(editor_utf8), ec);
        if (ec || !fs::is_regular_file(target, ec) || ec || target.extension() != L".exe")
            return "Choose an existing image-editor executable.";
        args = L"\"" + path.native() + L"\"";
    }
    const auto handle = ShellExecuteW(nullptr, L"open", target.c_str(), args.empty() ? nullptr : args.c_str(), nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<intptr_t>(handle) <= 32) return "The system could not open that file or application.";
    return {};
#elif defined(__APPLE__)
    std::vector<std::string> command{"/usr/bin/open"};
    if (!editor_utf8.empty()) {
        auto app = fs::absolute(host_path(editor_utf8), ec);
        if (ec || !fs::is_directory(app, ec) || ec || app.extension() != ".app")
            return "Choose an existing macOS application bundle.";
        command.emplace_back("-a");
        command.push_back(host_path_utf8(app));
    }
    command.push_back(host_path_utf8(path));
#else
    if (!editor_utf8.empty()) return "Choosing a specific editor is unavailable on this platform.";
    std::vector<std::string> command{"xdg-open", host_path_utf8(path)};
#endif
#ifndef _WIN32
    std::vector<char*> argv;
    for (auto& part : command) argv.push_back(part.data());
    argv.push_back(nullptr);
    pid_t child = 0;
    const auto spawn = posix_spawnp(&child, argv.front(), nullptr, nullptr, argv.data(), environ);
    if (spawn != 0) return "No suitable desktop file opener is available.";
    int status = 0;
    pid_t waited;
    do { waited = waitpid(child, &status, 0); } while (waited < 0 && errno == EINTR);
    if (waited != child || !WIFEXITED(status) || WEXITSTATUS(status) != 0)
        return "The system could not open that file or application.";
    return {};
#endif
}
} // namespace paint_shop_desktop
