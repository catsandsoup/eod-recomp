#pragma once
// Builds the mod host's folder (the eod-mods repository) that src/workshop_service.cpp reads:
//   catalog.json            schema 1; shelves, collections and hand-edited titles or summaries survive a rebuild
//   files/<id>-v<n>.eodmod  one file per version, also uploaded as a release download by the repository's workflow
//   art/<id>/hero.jpg, tile.jpg   put there first: a mod without both is refused
#include <filesystem>
#include <string>
#include <vector>

namespace eod::mods {
// Adds `packages` to the folder. A version already listed must be the same file; a new one needs `note`, one plain
// sentence for players. Nothing is written unless every package is good. `date` is YYYY-MM-DD.
bool update_workshop(const std::filesystem::path &repo, const std::vector<std::filesystem::path> &packages, const std::string &note,
                     const std::string &date, std::string &report);
}  // namespace eod::mods
