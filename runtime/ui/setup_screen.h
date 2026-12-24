// setup_screen.h - the first start: getting the game's files from a copy the player has (docs/mockups/first_run).
// Shown while Menu::error_offers_disc(). Choosing sets Effects::choose_disc; the overlay runs the install handler on
// its own thread, the handler reports through job(), and the overlay hands the answer to finished().
#pragma once
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "frontend.h"

namespace setup_screen {

struct Job {
    std::atomic<uint64_t> done{0}, total{0};  // bytes; the second half of total is reading the copy back
    std::atomic<bool> hold{false}, stop{false};
    bool go_on(uint64_t done, uint64_t total);  // the importer's progress callback; waits while held
};
Job &job();

struct Host {
    std::function<std::string()> find;  // a usable copy on this computer, or ""; runs on its own thread
    bool find_now = false;              // look at once; false = only when asked (macOS asks before Downloads is read)
    std::string where;                  // where find looks, in words: "in Downloads and on USB drives"
    std::vector<std::pair<std::string, std::string>> places;  // name, folder: where choosing starts
};
void set_host(Host host);

void finished(const std::string &error);  // UI thread; "" = the game is installed
std::unique_ptr<frontend::HubPage> create();

}  // namespace setup_screen
