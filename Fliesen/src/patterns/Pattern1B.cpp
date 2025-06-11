#include "patterns/Pattern1B.h"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <bits/ostream.tcc>

void Pattern1B::apply(Floor &floor, const Config &cfg) {
    const double tile_length = cfg.tile_width;

    if (cfg.tile_height != tile_length) {
        throw std::runtime_error("Pattern1B benötigt quadratische Fliesen (tile_width == tile_height).");
    }

    double current_pos_y = 0;
    double shift_x = 0;
    double shift_y = 0;
    double tile_shift_x = 0;
    double tile_shift_y = 0;

    while (current_pos_y < cfg.floor_height) {
        double current_pos_x = 0;

        while (current_pos_x < cfg.floor_width) {
            floor.addTile({
                current_pos_x + tile_shift_x, current_pos_y - tile_shift_y, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + tile_length + tile_shift_x, current_pos_y - tile_shift_y, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + tile_shift_x, current_pos_y + tile_length - tile_shift_y, tile_length, tile_length, 0.0
            });
            floor.addTile({
                current_pos_x + tile_length + tile_shift_x, current_pos_y + tile_length - tile_shift_y, tile_length,
                tile_length, 0.0
            });

            current_pos_x += 2 * tile_length;
            shift_y = std::fmod(shift_y + 0.25, 1.0);
            tile_shift_y = 2 * tile_length * shift_y;
            //std::cout << "shifty:" << shift_y << " tile_shift_y: " << tile_shift_y << std::endl;
        }
        std::cout << "-----" << std::endl;
        shift_x = std::fmod(shift_x + 0.25, 1.0);
        tile_shift_x = 2 * tile_length * shift_x;
        std::cout << "shiftx: " << shift_x << " tile_shift_x: " << tile_shift_x << std::endl;
        current_pos_y += 2 * tile_length;
    }
}
