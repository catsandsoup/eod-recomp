// The running match (event_rules.h) and the drivers with orders (ai_intent.h), tied to the game's cars. One interface for
// a mode script, the setup screen and testers: match_script.h's words. Offline and on the host this judges and drives;
// a guest only shows what the host sends and drives its own cars by the permissions they have.
#pragma once
#include "match_hooks.h"
#include <string>

namespace match { class Match; }

namespace match_control {
const match::Match &match();
// {"cmd":"match.start","rules":{..},"cars":{"all":ROLE,"3":ROLE},"seed":7}   from the light on, or at once in a running race
// or {"cmd":"match.start","event":"Crown Run"}: one of match_events.h
// {"cmd":"match.do","do":{..} or [..]}   {"cmd":"match.state"}   {"cmd":"match.stop"}
// {"cmd":"match.retail"}: the running event of the game, as rules a script can start from
std::string command(const std::string &request);   // JSON in, JSON out
}  // namespace match_control
