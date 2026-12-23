#pragma once
#include <filesystem>
#include <string>

int mcp_server(const std::filesystem::path &self);
// Every track of an unpacked NASCAR: Dirt to Daytona disc -> one .eodmod each (eod_kit_cli.cpp). 0 when all converted.
int nascar_tracks(const std::filesystem::path &nascar, const std::filesystem::path &retail, const std::filesystem::path &out_dir, std::string &report);
