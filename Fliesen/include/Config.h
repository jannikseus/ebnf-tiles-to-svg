#pragma once
#include <string>

enum class PatternType {
    PATTERN_1A, PATTERN_1B, PATTERN_1C, PATTERN_1D,
    PATTERN_2A, PATTERN_2B, PATTERN_2C, PATTERN_2D, PATTERN_2E, PATTERN_2F,
    UNKNOWN
};

struct Config {
    double floor_width;
    double floor_height;
    double tile_width;
    double tile_height;
    double angle_offset;
    PatternType pattern;
    std::string output_csv;
    std::string output_svg;

    static PatternType to_pattern_type(const std::string &s) {
        if (s == "1a") return PatternType::PATTERN_1A;
        if (s == "1b") return PatternType::PATTERN_1B;
        if (s == "1c") return PatternType::PATTERN_1C;
        if (s == "1d") return PatternType::PATTERN_1D;
        if (s == "2a") return PatternType::PATTERN_2A;
        if (s == "2b") return PatternType::PATTERN_2B;
        if (s == "2c") return PatternType::PATTERN_2C;
        if (s == "2d") return PatternType::PATTERN_2D;
        if (s == "2e") return PatternType::PATTERN_2E;
        if (s == "2f") return PatternType::PATTERN_2F;
        return PatternType::UNKNOWN;
    }

    static Config fromJson(const std::string &filename);
};
