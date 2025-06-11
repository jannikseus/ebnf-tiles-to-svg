#include "patterns/Pattern1A.h"
#include <cmath>
#include <stdexcept>

void Pattern1A::apply(Floor &floor, const Config &cfg) {
    const double tile_length = cfg.tile_width;

    if (cfg.tile_height != tile_length) {
        throw std::runtime_error("Pattern1A benoetigt quadratische Fliesen (tile_width == tile_height).");
    }

    double current_pos_y = 0;

    while (current_pos_y <= cfg.floor_height) {
        double current_pos_x = 0;

        while (current_pos_x <= cfg.floor_width) {
            floor.addTile({
                current_pos_x - 0.5 * tile_length, current_pos_y - 0.5 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + tile_length, current_pos_y * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x, current_pos_y + 0.5 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x - 0.5 * tile_length, current_pos_y + 1.5 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + tile_length, current_pos_y + tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + 2 * tile_length, current_pos_y + 0.5 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + 0.5 * tile_length, current_pos_y + 2 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + 1.5 * tile_length, current_pos_y + 2 * tile_length, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x +  tile_length, current_pos_y + 3 * tile_length, tile_length, tile_length, 0.0
            });

            current_pos_x += 3 * tile_length;
        }

        current_pos_y += 3 * tile_length;
    }
}
