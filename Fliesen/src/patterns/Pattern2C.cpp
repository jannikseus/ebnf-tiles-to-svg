#include "patterns/Pattern2C.h"
#include <cmath>
#include <stdexcept>

void Pattern2C::apply(Floor &floor, const Config &cfg) {
    const double tile_width = cfg.tile_width;
    const double tile_height = cfg.tile_height;

    if (tile_width <= 0 || tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
    if (std::abs(tile_width - 2 * tile_height) > 1e-6) {
        throw std::runtime_error("Pattern2B benötigt tile_width = 2 * tile_height");
    }

    double current_pos_x = 0, current_pos_y = 0;
    bool evenRow = true;

    while (current_pos_y < cfg.floor_height) {
        current_pos_x = 0;

        while (current_pos_x < cfg.floor_width) {
            if (evenRow) {
                floor.addTile({current_pos_x, current_pos_y, tile_width, tile_height, 0.});
                floor.addTile({current_pos_x, current_pos_y + tile_height, tile_width, tile_height, 0.});
                floor.addTile({
                    current_pos_x + 0.75 * tile_width, current_pos_y + 0.5 * tile_height, tile_width, tile_height, 90.
                });
            } else {
                floor.addTile({
                    current_pos_x - 0.25 * tile_width, current_pos_y + 0.5 * tile_height, tile_width, tile_height, 90.
                });
                floor.addTile({current_pos_x + tile_width * 0.5, current_pos_y, tile_width, tile_height, 0.});
                floor.addTile({current_pos_x + tile_width * 0.5, current_pos_y + tile_height, tile_width, tile_height, 0.});

            }
            current_pos_x += 1.5 * tile_width;
        }
        evenRow = !evenRow;
        current_pos_y += 2 * tile_height;
    }
}
