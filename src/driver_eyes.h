// What our own drivers (match_control.cpp, race_drivers.cpp) see of the running world.
#pragma once
#include "ai_intent.h"
#include <vector>

namespace driver_eyes {
bool look(int slot, ai::Car &out);                       // place, speed and health; false: no such car. A wrecked one is not `in`
void chickens(std::vector<ai::Obstacle> &out);           // those in the air
// A few thousand questions about the ground a step, until every place a car can reach from `ground`'s start is known.
void survey(ai::Ground &ground);
void start(ai::Ground &ground, int cars);                // from where the cars stand
void steer(uint32_t car, const ai::Controls &c);         // the brain's right is (fz, -fx), the game has its own
float wheel(uint32_t car);                               // how far it is turned now, 1 full right in the brain's sense
void set_wheel(uint32_t car, float steer);
void brake(uint32_t car, float how_hard);
}  // namespace driver_eyes
