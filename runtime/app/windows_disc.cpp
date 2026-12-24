// First launch uses the same verified, transactional disc importer as macOS.
#include "../core/host_file.h"
#include "windows_disc.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "windows_settings.h"
#include <shlobj.h>
#include <shellapi.h>
#include <filesystem>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace fs = std::filesystem;

void windows_utf8_arguments(int &argc, char **&argv) {
    int wide_argc = 0;
    wchar_t **wide_argv = CommandLineToArgvW(GetCommandLineW(), &wide_argc);
    if (!wide_argv) return;
    static std::vector<std::string> strings;
    static std::vector<char *> pointers;
    strings.clear(); pointers.clear();
    strings.reserve(wide_argc);
    for (int i = 0; i < wide_argc; ++i) strings.push_back(host_path_utf8(fs::path(wide_argv[i])));
    LocalFree(wide_argv);
    for (auto &s : strings) pointers.push_back(s.data());
    pointers.push_back(nullptr);
    argc = wide_argc; argv = pointers.data();
}

bool windows_prepare_disc(std::string &root, const std::string &exe_dir, bool headless, const DiscId &id, std::string *problem) {
    const auto fail = [&](const std::string &why) {
        if (problem && !headless) *problem = why;
        else std::fprintf(stderr, "%s\n", why.c_str());
        return false;
    };
    const auto support = windows_support_folder();
    if (support.empty()) return fail("Windows did not give the game a folder for its files. Restart the computer, then try again.");
    const auto install = support / L"disc";
    std::error_code ec;
    const auto recovery = disc_recover_install(host_path_utf8(install));
    if (!recovery.ok()) std::fprintf(stderr, "%s\n", recovery.message.c_str());

    if (root.empty()) {
        for (const auto &dir : {host_path_utf8(install), exe_dir, std::string(".")}) {
            if (disc_check_folder(dir, id).ok()) {
                root = host_path_utf8(fs::absolute(host_path(dir), ec).lexically_normal());
                return !ec;
            }
        }
        if (headless) return fail("Choose a game ISO or pass --data <image>.");
        return fail("Eve of Destruction needs the files from your own copy: the North American version, 1.00. You do this once.");
    }
    // An explicit source (including a folder holding a single ISO) must be tried, rather than silently ignored in
    // favor of an older installed copy. A usable folder is played where it is.
    auto source = host_path(root);
    if (_wcsicmp(source.filename().c_str(), L"SLUS_209.10") == 0 && fs::is_regular_file(source, ec)) source = source.parent_path();
    if (disc_check_folder(host_path_utf8(source), id).ok()) {
        root = host_path_utf8(fs::absolute(source, ec).lexically_normal());
        return !ec;
    }
    const auto result = disc_import(host_path_utf8(source), host_path_utf8(install), id);
    if (!result.ok()) return fail(result.message);
    root = host_path_utf8(install);
    return true;
}

DiscResult windows_copy_disc(const std::string &source, std::string &root, const DiscId &id, const DiscProgress &progress) {
    const auto support = windows_support_folder();
    if (support.empty()) return {DiscStatus::IoError, "Windows did not give the game a folder for its files."};
    const auto install = support / L"disc";
    std::error_code ec;
    DiscResult r;
    if (!fs::equivalent(host_path(source), install, ec) || !disc_check_folder(source, id).ok()) r = disc_import(source, host_path_utf8(install), id, progress);
    if (r.ok()) root = host_path_utf8(install);
    return r;
}
