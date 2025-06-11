#include "patterns/Pattern1D.h"
#include <cmath>
#include <stdexcept>

void Pattern1D::apply(Floor &floor, const Config &cfg) {
    const double tile_width = cfg.tile_width;
    const double tile_height = cfg.tile_height;

    if (tile_width <= 0 || tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
    if (tile_height != tile_width) {
        throw std::runtime_error("Pattern1A benötigt quadratische Fliesen (tile_width == tile_height).");
    }

    const double step = 4 * tile_height;

    for (double current_pos_y = 0; current_pos_y + step < cfg.floor_height + 4 * tile_height; current_pos_y += step) {
        for (double current_pos_x = 0; current_pos_x + step < cfg.floor_width + 4 * tile_width; current_pos_x += step) {
            // 1. Reihe
            floor.addTile({current_pos_x, current_pos_y, tile_width, tile_height, 0.0});
            floor.addTile({
                current_pos_x + 0.75 * tile_width, current_pos_y - 0.50 * tile_height, tile_width, tile_height, 90.0
            });

            // 2. Reihe
            floor.addTile({
                current_pos_x + 0.5 * tile_width, current_pos_y + tile_height, tile_width, tile_height, 0.0
            });
            floor.addTile({
                current_pos_x + 1.25 * tile_width, current_pos_y + 0.50 * tile_height, tile_width, tile_height, 90.0
            });

            // 3. Reihe
            floor.addTile({
                current_pos_x - 0.25 * tile_width, current_pos_y + 1.5 * tile_height, tile_width, tile_height, 90.0
            });
            floor.addTile({
                current_pos_x + tile_width, current_pos_y + 2 * tile_height, tile_width, tile_height, 0.0
            });

            //  4. Reihe
            floor.addTile({
                current_pos_x - 0.5 * tile_width, current_pos_y + 3 * tile_height, tile_width, tile_height, 0.0
            });
            floor.addTile({
                current_pos_x + 0.25 * tile_width, current_pos_y + 2.5 * tile_height, tile_width, tile_height, 90.0
            });
        }
    }
}
