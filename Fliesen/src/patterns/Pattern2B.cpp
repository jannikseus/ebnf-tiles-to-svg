#include "patterns/Pattern2B.h"
#include <cmath>
#include <stdexcept>

void Pattern2B::apply(Floor &floor, const Config &cfg) {
    const double tile_width = cfg.tile_width;
    const double tile_height = cfg.tile_height;

    if (tile_width <= 0 || tile_height <= 0) {
        throw std::runtime_error("Tile width and height must be positive.");
    }
    if (std::abs(tile_width - 2 * tile_height) > 1e-6) {
        throw std::runtime_error("Pattern2B benötigt tile_width = 2 * tile_height");
    }

    double current_pos_x = 0, current_pos_y = 0;
    bool verticalTile = true;

    int counter = 0;
    while (current_pos_y < cfg.floor_height) {
        current_pos_x = 0;

        while (current_pos_x < cfg.floor_width) {
            if (verticalTile) {
                floor.addTile({
                    current_pos_x - tile_width / 4., current_pos_y + tile_height / 2., tile_width, tile_height, 90.
                });
                floor.addTile({
                    current_pos_x - tile_width / 4. + tile_height, current_pos_y + tile_height / 2., tile_width,
                    tile_height, 90.
                });
                verticalTile = false;
            } else {
                floor.addTile({current_pos_x , current_pos_y, tile_width, tile_height, 0.});
                floor.addTile({current_pos_x , current_pos_y + tile_height, tile_width, tile_height, 0.});
                verticalTile = true;
            }
            current_pos_x += tile_width;
        }
        counter++;
        verticalTile = !verticalTile;
        current_pos_y += 2 * tile_height;
    }
}
