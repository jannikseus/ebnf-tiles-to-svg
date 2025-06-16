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

    auto addOrTrimTile = [&](double x, double y, double tile_w, double tile_h, double rotation) {
        double w_eff = tile_w;
        double h_eff = tile_h;

        if (rotation == 0.0) {
            if (x < 0) {
                w_eff += x;
                x = 0;
            }
            if (x + w_eff > config.floor_width) {
                w_eff = config.floor_width - x;
            }
        } else if (rotation == 90.0) {
            if (y < 0) {
                h_eff += y;
                y = 0;
            }
            if (y + h_eff > config.floor_height) {
                h_eff = config.floor_height - y;
            }
        }

        if (w_eff > 0 && h_eff > 0) {
            floor.addTile({x, y, w_eff, h_eff, rotation});
        }
    };

    bool evenRow = true;

    for (double y = 0; y < config.floor_height; y += step_y) {
        for (double x = 0; x < config.floor_width; x += step_x) {
            if (evenRow) {
                // zwei horizontale Fliesen übereinander
                addOrTrimTile(x, y, w, h, 0.0);
                addOrTrimTile(x, y + h, w, h, 0.0);

                // eine vertikale Fliese rechts davon
                addOrTrimTile(x + 0.75 * w, y + 0.5 * h, w, h, 90.0);
            } else {
                // eine vertikale Fliese links versetzt
                addOrTrimTile(x - 0.25 * w, y + 0.5 * h, w, h, 90.0);

                // zwei horizontale Fliesen rechts davon
                addOrTrimTile(x + 0.5 * w, y, w, h, 0.0);
                addOrTrimTile(x + 0.5 * w, y + h, w, h, 0.0);
            }
        }
        evenRow = !evenRow;
    }
}
