#include "patterns/Pattern.h"
#include "patterns/Pattern2A.h"
#include "patterns/Pattern2B.h"
#include "patterns/Pattern2C.h"
#include "patterns/Pattern2D.h"
#include "patterns/Pattern2E.h"
#include "patterns/Pattern2F.h"
#include "patterns/Pattern1A.h"
#include "patterns/Pattern1B.h"
#include "patterns/Pattern1C.h"
#include "patterns/Pattern1D.h"
#include <stdexcept>
#include <memory>

std::unique_ptr<Pattern> Pattern::create(const Config &config) {
    switch (config.pattern) {
        case PatternType::PATTERN_1A:
            return std::make_unique<Pattern1A>();
        case PatternType::PATTERN_1B:
            return std::make_unique<Pattern1B>();
        case PatternType::PATTERN_1C:
            return std::make_unique<Pattern1C>();
        case PatternType::PATTERN_1D:
            return std::make_unique<Pattern1D>();
        case PatternType::PATTERN_2A:
            return std::make_unique<Pattern2A>();
        case PatternType::PATTERN_2B:
            return std::make_unique<Pattern2B>();
        case PatternType::PATTERN_2C:
            return std::make_unique<Pattern2C>();
        case PatternType::PATTERN_2D:
            return std::make_unique<Pattern2D>();
        case PatternType::PATTERN_2E:
            return std::make_unique<Pattern2E>();
        case PatternType::PATTERN_2F:
            return std::make_unique<Pattern2F>();
        default:
            throw std::runtime_error("Unknown pattern type.");
    }
}

void Pattern::validatePositiveDimensions(const Config &config) {
    if (config.tile_width <= 0 || config.tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
}

void Pattern::validateSquareTiles(const Config &config) {
    if (config.tile_width != config.tile_height) {
        throw std::runtime_error("This pattern requires square tiles (tile_width == tile_height).");
    }
}

void Pattern::validateRectangularTiles(const Config &config) {
    if (std::abs(config.tile_width - 2 * config.tile_height) > 1e-6) {
        throw std::runtime_error("This pattern requires rectangular tiles: tile_width == 2 * tile_height.");
    }
}
