#pragma once
#include <memory>

#include "Floor.h"
#include "Config.h"

class Pattern {
public:
    virtual ~Pattern() = default;
    virtual void apply(Floor &floor, const Config &config) = 0;

    static std::unique_ptr<Pattern> create(const Config &config);

    static void validatePositiveDimensions(const Config& cfg);
    static void validateSquareTiles(const Config& cfg);
    static void validateRectangularTiles(const Config& cfg);
};
