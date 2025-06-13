#include "patterns/Pattern1B.h"
#include <cmath>
#include <stdexcept>

void Pattern1B::apply(Floor &floor, const Config &config) {
    const double l = config.tile_width;

    validatePositiveDimensions(config);
    validateSquareTiles(config);

    double y = 0.0;
    int block_index = 0;

    while (y <= config.floor_height) {
        const double shift_x = block_index * 0.5 * l;

        double x = 0.0;
        double shift_y = 0.0;

        while (x <= config.floor_width) {
            floor.addTile({x + shift_x, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x, y + l - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y + l - shift_y, l, l, 0.0});

            x += 2 * l;
            shift_y += 0.5 * l;
        }

        y += 2 * l;

        if (block_index > config.floor_width / l * 0.625) {
            block_index = 0;
        } else {
            block_index += 1;
        }
    }
}
