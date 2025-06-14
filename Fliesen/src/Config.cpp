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
    json json;
    ifs >> json;

    Config config;
    config.floor_width = json.at("floor_width").get<double>();
    config.floor_height = json.at("floor_height").get<double>();
    config.tile_width = json.at("tile_width").get<double>();
    config.tile_height = json.at("tile_height").get<double>();
    config.pattern = to_pattern_type(json.at("pattern").get<std::string>());
    config.angle_offset = json.value("angle_offset", 0.0);
    config.output_csv = json.at("output_csv").get<std::string>();
    config.output_svg = json.at("output_svg").get<std::string>();

    // Validierung
    if (config.floor_width <= 0 || config.floor_height <= 0 ||
        config.tile_width <= 0 || config.tile_height <= 0) {
        throw std::runtime_error("All dimensions must be positive.");
    }
    return config;
}
