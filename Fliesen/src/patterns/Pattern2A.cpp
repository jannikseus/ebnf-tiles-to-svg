#include "patterns/Pattern2A.h"
#include <cmath>
#include <stdexcept>

void Pattern2A::apply(Floor &floor, const Config &config) {

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    const double w = config.tile_width;
    const double h = config.tile_height;
    const double col_step = 0.75 * w;
    const double row_step = 3.0 * h;

    bool isVerticalStart = true;

    for (double x = 0; x < config.floor_width; x += col_step) {
        for (double y = 0; y < config.floor_height; y += row_step) {
            if (isVerticalStart) {
                floor.addTile({x - w / 4.0, y + h / 2.0, w, h, 90.0});
                if (x + 1.5 * w > config.floor_width) {
                    floor.addTile({x + w / 2.0, y, w / 2, h, 0.0});
                } else {
                    floor.addTile({x + w / 2.0, y, w, h, 0.0});
                }
                floor.addTile({x + w / 2.0, y + h, w / 2.0, h, 0.0});
            } else {
                floor.addTile({x - 0.75 * w, y + 2.0 * h, w, h, 0.0});
                floor.addTile({x, y + 1.5 * h, w, h, 90.0});
            }
        }
        isVerticalStart = !isVerticalStart;
    }
}
