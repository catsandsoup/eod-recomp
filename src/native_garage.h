#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace paint_studio { struct PaintMaterial; }

namespace native_garage {

// Match settings and the selected owner/seat live in the caller. Entering the
// Garage edits that specific vehicle without closing or rebuilding its lobby.
enum class Origin { Career, Solo, SplitScreen, Online };
enum class Page { Garage, PaintShop, Parts };
struct Request {
    Origin origin = Origin::Career;
    uint32_t vehicle_id = 0;
    int seat = 0;
    std::string car_stem;
    int input_port = 0; // -1 is keyboard/mouse; independent of logical local seat
};
struct VehicleChoice {
    int slot;
    uint32_t vehicle_id;
    std::string car_stem;
    bool selected;
};
struct PartStatus {
    std::string category;
    std::string installed;
    std::string detail;
    uint32_t part_key = 0;
    int price = 0;
    bool can_install = false;
    bool inspection_only = false;
    bool already_installed = false;
};
struct PartFit {
    std::string name;
    std::string compatibility;
    std::vector<std::string> effects;
    int price = 0;
    bool can_install = false;
    bool inspection_only = false;
    bool already_installed = false;
    int64_t balance_before = 0;
    int64_t balance_after = 0;
    std::string artwork_compatibility;
};
struct VehicleInspection {
    bool available = false;
    float condition = 1.f;
};

// Returns true for an open Studio or a queued retail Career scene. Resume the
// underlying game loop if Studio is still closed so the transition can complete.
bool open_from_menu(const Request& request, std::string& error);
// Where that seat's designs are kept (garage_bindings.json), for showing the car as it will race.
int design_slot(Origin origin, int seat);
const Request& context();
bool is_active();
bool uses_compatibility_scene();
// Only populated while editing the human driver's live Career vehicle.
uint32_t live_owner();
// The 4x3 matrix the live car's body is drawn with. It sits lower than the
// physics pose, so cameras and surface picking must use this one.
bool live_body_matrix(float out[12]);
Page page();
void set_page(Page value);
void request_paint_after_menu();
void tick();
// Network-validated remote baked revision; owner is the live car instance.
void set_remote_appearance(uint32_t owner, uint64_t livery_id);
// Draws a wheel object under its own car's paint, wherever the wheel is drawn from.
void submit_wheel(uint32_t wheel, void (*submit)(void));
std::vector<VehicleChoice> vehicles();
bool select_owned_car(int slot, std::string& error);
std::vector<PartStatus> parts();
PartFit inspect_part(uint32_t key);
VehicleInspection inspect_condition();
bool install_part(uint32_t key,std::string& error);

} // namespace native_garage
