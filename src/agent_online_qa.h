// agent_online_qa.h - online racing QA for the game MCP (src/agent_mcp.cpp): one call plays a whole online race between
// games on this computer, over a chosen connection, and says what a player would have seen go wrong.
#pragma once
#include "../tools/editor/third_party/nlohmann/json.hpp"

#include <functional>
#include <string>

namespace agent_online_qa {
using Json = nlohmann::json;

// A connection between each player and the relay. Every packet from one player to another passes it twice.
struct Line {
    std::string name;             // "" = none: the games may talk to each other directly
    double delay_ms = 0, jitter_ms = 0, loss_percent = 0;   // one pass; jitter is 0..jitter_ms on top
    double hiccup_ms = 0;         // every 5 s nothing arrives for this long, then everything at once
    double ping_ms() const { return 4 * (delay_ms + jitter_ms / 2); }   // guest to host and back
};
// Arguments connection, delay_ms, jitter_ms, loss_percent, hiccup_ms. Throws on a bad value.
Line line_of(const Json &args);
Json describe(const Line &line);
// The process that is the bad connection: argv = exe, kLineSwitch, relay port, own port, delay, jitter, loss, hiccup.
inline constexpr const char *kLineSwitch = "--agent-bad-line";
int line_main(int argc, char **argv);

// What a run needs from the MCP server. call: any tool; throws std::runtime_error in plain words.
struct Host {
    std::function<Json(const std::string &tool, Json args)> call;
    std::function<void(const Json &report)> save;      // the report so far
    std::function<std::string(const std::string &game)> folder;
};
// Sets the lobby of game "host" by names and, with start, races. Returns what the lobby then says.
Json set_race(const Json &args, Host &host);
// The whole run; blocks until it is over. Never throws: a run that could not be set up says so in the report.
Json run(const Json &args, Host &host);
// One player's online state with the running order cut to what a reader needs.
Json brief(Json state);
}  // namespace agent_online_qa
