// watch_camera.h - the camera of somebody who watches an online race: a late arrival, or a driver who is home or out.
// Follow cameras are the race's own views (0x3C411C); the free one is flown by hand (hle_camera.cpp).
#pragma once
namespace watch_camera {
void run(bool allowed, bool spectator);   // every race frame, game thread
bool on();                    // a chosen camera is in use
bool free();                  // the free one: the game's own dials are not drawn
const char *name();           // "" while the camera is still the driver's own
void next();                  // Chase, Far, Trackside, Above, Bumper, Cockpit
void toggle_free();
void follow();                // out of the free camera
// Input for the free camera. Keys are Windows virtual keys; true: taken.
bool key(int vk, bool down);
void look(float dx, float dy);          // mouse, in pixels
struct Move { float forward = 0, right = 0, up = 0, turn = 0, tilt = 0; bool fast = false, slow = false, keyboard = false; };
Move move();                  // held keys
float take_yaw();             // what the mouse did since the last call, in radians
float take_pitch();
}
