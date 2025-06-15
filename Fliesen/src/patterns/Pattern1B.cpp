#include "patterns/Pattern1B.h"
#include <cmath>
#include <iostream>

void Pattern1B::apply(Floor &floor, const Config &config) {
    const double l = config.tile_width;

    validatePositiveDimensions(config);
    validateSquareTiles(config);

    double y = 0.0;
    int block_index = 0;

    while (y <= config.floor_height) {
        const double shift_x = block_index * 0.5 * l;
        double shift_y_edge = -0.5 * l;
        double x_edge = -2 * l;
        const double half_l = 0.5 * l;

        // Zusätzliche Blöcke am linken Rand
        while (x_edge + shift_x + 2 * l >= 0) {
            // solange sie in die Fläche ragen
            floor.addTile({x_edge + shift_x, y - shift_y_edge, l, l, 0.0});
            floor.addTile({x_edge + shift_x + l, y - shift_y_edge, l, l, 0.0});
            floor.addTile({x_edge + shift_x, y + l - shift_y_edge, l, l, 0.0});
            floor.addTile({x_edge + shift_x + l, y + l - shift_y_edge, l, l, 0.0});

            const double sx = x_edge + shift_x;
            const double sy = y - shift_y_edge;
            const double small_x = sx + 2 * l;
            const double small_y = sy + l + half_l;

            if (small_x + half_l <= config.floor_width &&
                small_y + half_l <= config.floor_height) {
                floor.addTile({small_x, small_y, half_l, half_l, 0.0});
            }
            shift_y_edge -= half_l;
            x_edge -= 2 * l;
        }

        double x = 0.0;
        double shift_y = 0.0;

        // Normale "innere" Blöcke
        while (x + shift_x <= config.floor_width) {
            floor.addTile({x + shift_x, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x, y + l - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y + l - shift_y, l, l, 0.0});

            const double sx = x + shift_x;
            const double sy = y - shift_y;
            const double small_x = sx + 2 * l;
            const double small_y = sy + 1.5 * l;

            if (small_x + half_l <= config.floor_width &&
                small_y + half_l <= config.floor_height) {
                floor.addTile({small_x, small_y, half_l, half_l, 0.0});
            }
            x += 2 * l;
            shift_y += half_l;
        }
        y += 2 * l;
        block_index += 1;
    }
}
