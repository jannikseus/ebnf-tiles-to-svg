#include "patterns/Pattern2C.h"
#include <cmath>
#include <stdexcept>

void Pattern2C::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    const double step_x = 1.5 * w;
    const double step_y = 2.0 * h;

    bool evenRow = true;

    for (double y = 0; y < config.floor_height; y += step_y) {
        for (double x = 0; x < config.floor_width; x += step_x) {
            if (evenRow) {
                // zwei horizontale Fliesen übereinander
                floor.addTile({x, y, w, h, 0.0});
                floor.addTile({x, y + h, w, h, 0.0});

                // eine vertikale Fliese rechts davon
                floor.addTile({x + 0.75 * w, y + 0.5 * h, w, h, 90.0});
            } else {
                // eine vertikale Fliese links versetzt
                floor.addTile({x - 0.25 * w, y + 0.5 * h, w, h, 90.0});

                // zwei horizontale Fliesen rechts davon
                floor.addTile({x + 0.5 * w, y, w, h, 0.0});
                floor.addTile({x + 0.5 * w, y + h, w, h, 0.0});
            }
        }
        evenRow = !evenRow;
    }
}
