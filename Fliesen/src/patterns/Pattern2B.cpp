#include "patterns/Pattern2B.h"
#include <cmath>
#include <stdexcept>

void Pattern2B::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    const double x_offset = w / 4.0;
    const double step_y = 2 * h;
    const double step_x = w;

    bool verticalTile = true;

    for (double y = 0; y < config.floor_height; y += step_y) {
        for (double x = 0; x < config.floor_width; x += step_x) {
            if (verticalTile) {
                floor.addTile({x - x_offset, y + h / 2, w, h, 90.0});
                floor.addTile({x - x_offset + h, y + h / 2, w, h, 90.0});

                verticalTile = false;
            } else {
                floor.addTile({x, y, w, h, 0.0});
                floor.addTile({x, y + h, w, h, 0.0});

                verticalTile = true;
            }
        }
        verticalTile = !verticalTile;
    }
}
