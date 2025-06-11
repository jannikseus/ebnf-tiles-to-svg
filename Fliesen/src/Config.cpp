#include "Config.h"
#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>
using json = nlohmann::json;

Config Config::fromJson(const std::string &filename) {
    std::ifstream ifs(filename);
    if (!ifs) {
        throw std::runtime_error("Cannot open config file: " + filename);
    }
    json j;
    ifs >> j;

    Config cfg;
    cfg.floor_width = j.at("floor_width").get<double>();
    cfg.floor_height = j.at("floor_height").get<double>();
    cfg.tile_width = j.at("tile_width").get<double>();
    cfg.tile_height = j.at("tile_height").get<double>();
    cfg.pattern = to_pattern_type(j.at("pattern").get<std::string>());
    cfg.angle_offset = j.value("angle_offset", 0.0);
    cfg.output_csv = j.at("output_csv").get<std::string>();
    cfg.output_svg = j.at("output_svg").get<std::string>();

    // Validierung
    if (cfg.floor_width <= 0 || cfg.floor_height <= 0 ||
        cfg.tile_width <= 0 || cfg.tile_height <= 0) {
        throw std::runtime_error("All dimensions must be positive.");
    }
    return cfg;
}
