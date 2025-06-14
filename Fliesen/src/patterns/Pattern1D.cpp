#include "patterns/Pattern1D.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

void Pattern1D::apply(Floor &floor, const Config &config) {
    const double tile_length = config.tile_width;

    if (tile_length <= 0 || config.tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
    if (tile_length != config.tile_height) {
        throw std::runtime_error("Pattern1D benötigt quadratische Fliesen (tile_width == tile_height).");
    }

    const int rows = static_cast<int>(config.floor_height / tile_length);
    const int cols = static_cast<int>(config.floor_width / tile_length);
    const double offset = 0.5 * tile_length;

    // === 1. Erste Reihe (y == 0) ===
    for (int col = 0; col * tile_length < config.floor_width; ++col) {
        double x = col * tile_length;
        floor.addTile({x, 0.0, tile_length, tile_length, 0.0});
    }

    // === 2. Erste Spalte (x == 0), ab row = 1 ===
    for (int row = 1; row * tile_length < config.floor_height; ++row) {
        double y = row * tile_length;
        floor.addTile({0.0, y, tile_length, tile_length, 0.0});
    }

    // === 3. Innenbereich in 5x5-Musterblöcken ===
    const std::vector<std::pair<double, double>> patternOffsets = {
        {-offset, 0},
        {+offset, -offset},
        {0, tile_length * 1},
        {tile_length, tile_length - offset},
        {tile_length * 2, 0},
        {tile_length * 3, -offset},

        {-offset, tile_length * 2 + offset},
        {+offset, tile_length * 2},
        {tile_length + offset, tile_length * 2 - offset},
        {tile_length * 2 + offset, tile_length},
        {tile_length * 3 + offset, tile_length - offset},

        {0, tile_length * 3 + offset},
        {tile_length, tile_length * 3},
        {tile_length * 2, tile_length * 3 - offset},
        {tile_length * 3, tile_length * 2},
        {tile_length * 4, tile_length * 2 - offset},

        {tile_length + offset, tile_length * 4},
        {tile_length * 2 + offset, tile_length * 4 - offset},
        {tile_length * 3 + offset, tile_length * 3},
        {tile_length * 4 + offset, tile_length * 3 - offset},
        {tile_length * 4, tile_length * 4}
    };

    for (int row = 1; row <= rows; row += 5) {
        for (int col = 1; col <= cols; col += 5) {
            double baseX = col * tile_length;
            double baseY = row * tile_length;

            for (const auto &[dx, dy] : patternOffsets) {
                double x = baseX + dx;
                double y = baseY + dy;

                if (x >= 0 && x + tile_length <= config.floor_width &&
                    y >= 0 && y + tile_length <= config.floor_height) {
                    floor.addTile({x, y, tile_length, tile_length, 0.0});
                }
            }
        }
    }
}

