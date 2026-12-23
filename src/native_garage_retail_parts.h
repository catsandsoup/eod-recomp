#pragma once

// Retail-only inventory and stock assembly inspection. The parts catalogue
// describes tuning, not interchangeable body meshes. Read from the user's
// actual game assets instead of assuming cosmetic options exist.
#include "added_car_files.h"
#include "cooker/retail_formats.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <string>
#include <string_view>
#include <vector>

namespace native_garage::retail_parts {

struct CatalogEntry {
    unsigned chassis_class;
    unsigned category;
    std::string name;
};

inline std::string lowercase(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return value;
}

inline bool read_table(const std::filesystem::path& archive_path, std::string_view member,
                       std::vector<eod::cooker::KeyValueSection>& table) {
    eod::cooker::Archive archive;
    std::string error;
    if (!archive.open(archive_path, error)) return false;
    const auto* entry = archive.find(std::string(member));
    return entry && eod::cooker::parse_key_value_table(archive.member_ptr(*entry), entry->size, table, error);
}

inline std::vector<CatalogEntry> read_catalog(const std::filesystem::path& root) {
    std::vector<eod::cooker::KeyValueSection> table;
    std::vector<CatalogEntry> result;
    if (!read_table(root / "DATA" / "RES" / "COMMON.RES", "catalog.val", table)) return result;
    for (const auto& section : table) {
        const auto kind = lowercase(section.name);
        unsigned category;
        if (kind == "engine") category = 0;
        else if (kind == "suspension") category = 1;
        else if (kind == "exhaust") category = 4; // The retail item is actually chassis reinforcement.
        else continue;
        const auto* chassis = section.find("car_class");
        const auto* name = section.find("name");
        if (!chassis || !name || name->empty()) continue;
        const auto class_name = lowercase(*chassis);
        unsigned chassis_class;
        if (class_name == "compact") chassis_class = 0;
        else if (class_name == "midsize") chassis_class = 1;
        else if (class_name == "muscle") chassis_class = 2;
        else continue;
        result.push_back({chassis_class, category, *name});
    }
    return result;
}

inline bool authentic(const std::vector<CatalogEntry>& catalog, unsigned chassis_class,
                       unsigned category, const std::string& name) {
    return std::any_of(catalog.begin(), catalog.end(), [&](const auto& entry) {
        return entry.chassis_class == chassis_class && entry.category == category && entry.name == name;
    });
}

constexpr unsigned kStockFront = 0x1000;
constexpr unsigned kStockRear = 0x1001;
constexpr unsigned kStockChassis = 0x1002;

struct Inspection {
    unsigned key;
    std::string name;
    std::vector<std::string> values;
};

inline void append_value(std::vector<std::string>& values, const eod::cooker::KeyValueSection& section,
                         std::string_view key, std::string_view label, std::string_view units = {}) {
    if (const auto* value = section.find(key); value && !value->empty()) {
        values.push_back(std::string(label) + ": " + *value + std::string(units));
    }
}

inline std::vector<Inspection> inspect_stock(const std::filesystem::path& root, std::string stem) {
    // Accept only the existing catalogue's simple archive names.
    if (stem.empty() || stem.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != std::string::npos)
        return {};
    std::transform(stem.begin(), stem.end(), stem.begin(), [](unsigned char c) {
        return static_cast<char>(std::toupper(c));
    });
    std::vector<eod::cooker::KeyValueSection> table;
    const auto added = added_car::body(stem);
    if (!read_table(added.empty() ? root / "DATA" / "CAR" / (stem + ".CAR") : added, "physics.val", table))
        return {};
    std::vector<Inspection> result;
    for (const auto& section : table) {
        const auto name = lowercase(section.name);
        if (name == "chassis") {
            Inspection item{kStockChassis, "Original chassis", {}};
            append_value(item.values, section, "wheelbase", "Wheelbase", " in");
            append_value(item.values, section, "ftrack", "Front track", " in");
            append_value(item.values, section, "rtrack", "Rear track", " in");
            append_value(item.values, section, "mass", "Stock mass", " lb");
            if (!item.values.empty()) result.push_back(std::move(item));
        } else if (name == "front" || name == "rear") {
            const bool front = name == "front";
            Inspection item{front ? kStockFront : kStockRear, front ? "Original front wheels" : "Original rear wheels", {}};
            append_value(item.values, section, "wheel_class", "Retail wheel class");
            append_value(item.values, section, "diameter", "Rim diameter", " in");
            append_value(item.values, section, "tire_diameter", "Tire diameter", " in");
            append_value(item.values, section, "width", "Tire width", " mm");
            append_value(item.values, section, "ride", "Suspension ride settings", " in");
            append_value(item.values, section, "solid_axle", "Solid axle");
            if (!item.values.empty()) result.push_back(std::move(item));
        }
    }
    return result;
}
} // namespace native_garage::retail_parts
