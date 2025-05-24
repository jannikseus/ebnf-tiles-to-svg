#include "patterns/Pattern2E.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

void Pattern2E::apply(Floor &floor, const Config &cfg) {
    const double tile_width = cfg.tile_width;
    const double tile_height = cfg.tile_height;

    if (tile_width <= 0 || tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
    if (std::abs(tile_width - 2 * tile_height) > 1e-6) {
        throw std::runtime_error("Pattern2B benötigt tile_width = 2 * tile_height");
    }

    double current_pos_y = 0;
    double current_offset = 0;

    while (current_pos_y < cfg.floor_height) {
        const double offset_x = current_offset * tile_width;

        // 🧩 Teilfliese am Zeilenanfang, wenn offset > 0
        if (offset_x > 1e-6) {
            const double partial_width = offset_x;
            floor.addTile({0.0, current_pos_y, partial_width, tile_height, 0.});
        }

        double current_pos_x = offset_x;
        while (current_pos_x < cfg.floor_width) {
            // Stelle sicher, dass du am Ende nicht über den Boden hinaus malst
            const double width = std::min(tile_width, cfg.floor_width - current_pos_x);
            floor.addTile({current_pos_x, current_pos_y, width, tile_height, 0.});
            current_pos_x += tile_width;
        }

        current_offset = std::fmod(current_offset + 0.25, 1.0);
        current_pos_y += tile_height;
    }
}
