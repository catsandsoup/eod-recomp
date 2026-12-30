#pragma once
#include <string>
namespace netplay {
std::string report_json();
// {"do":"host"|"setup"|"start"|"end"|"join"|"ready"|"leave", ...}: the lobby for the Creation Kit, which has no menus to click.
std::string do_json(const std::string &request);
}
