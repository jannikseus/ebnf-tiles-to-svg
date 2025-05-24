#pragma once
#include <string>

struct Config {
    double floor_width;
    double floor_height;
    double tile_width;
    double tile_height;
    std::string pattern;
    double angle_offset;
    std::string output_csv;
    std::string output_svg;

    static Config fromJson(const std::string &filename);
};
