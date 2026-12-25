// menu_car.h - any car in the game as the full-detail model the menu turns around (runtime/render/menu_model.h).
#pragma once
#include "paint_studio.h"
#include "render/menu_model.h"
#include "app/game_frontend.h"
#include <memory>
#include <string>

namespace menu_car {
struct Want {
    std::string model;     // session_catalog::Vehicle::name
    uint32_t number = 0;   // the vehicle number: picks the paint
    int seat_slot = 0;     // whose garage designs it wears (native_garage::design_slot), 0 stock paint only
    int garage = -1;       // a car of the Career's own garage: its place there, instead of a seat
    game_frontend::WornPaint sent;  // another player's own paint, instead of either
    bool operator==(const Want &) const = default;
};
struct Car {
    Want want;
    std::shared_ptr<const menu_model::Mesh> mesh;  // null: the game has no such model
    std::array<menu_model::Coat, menu_model::WearCount> coats;
};
// The car once it is read; until then (first time only, a blink) the last one that was ready, or null.
std::shared_ptr<const Car> get(const Want &want);
// A small picture of the car on nothing, for a tile; null until it is drawn (one after another, off the menu's thread).
// The disc has portraits of the race cars only: Career cars and painted ones come from here.
std::shared_ptr<const menu_model::Image> portrait(const Want &want);
// Dresses coats in a design; what it leaves out keeps what coats had.
void wear(std::array<menu_model::Coat, menu_model::WearCount> &coats, paint_studio::Studio::SavedAppearance &&design);
// A garage visit may have changed any design.
void designs_changed();
}  // namespace menu_car
