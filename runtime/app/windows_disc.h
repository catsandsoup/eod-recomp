#pragma once
#include "disc_import.h"
// Normalize Windows UTF-16 arguments to the UTF-8 runtime path convention.
void windows_utf8_arguments(int &argc, char **&argv);
// Finds the game's files, or says in problem why the first-start screen (runtime/ui/setup_screen.h) is needed.
bool windows_prepare_disc(std::string &root, const std::string &exe_dir, bool headless, const DiscId &id, std::string *problem = nullptr);
// The first start: always copies into the player's own folder, so a USB stick can go afterwards. root = the copy.
DiscResult windows_copy_disc(const std::string &source, std::string &root, const DiscId &id, const DiscProgress &progress);
