#include "patterns/Pattern2D.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

void Pattern2D::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    const double step = 4 * h;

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
                y = 0;
            }
            else if (y + h_eff > config.floor_height) {

            }
        }

        if (w_eff > 0 && h_eff > 0) {
            floor.addTile({x, y, w_eff, h_eff, rotation});
        }
    };

    for (double y = 0; y < config.floor_height; y += step) {
        for (double x = 0; x < config.floor_width - step + 4 * w; x += step) {
            // 1. Reihe
            addOrTrimTile(x, y, w, h, 0.0);
            addOrTrimTile(x + 0.75 * w, y - 0.5 * h, w, h, 90.0);

            // 2. Reihe
            addOrTrimTile(x + 0.5 * w, y + h, w, h, 0.0);
            addOrTrimTile(x + 1.25 * w, y + 0.5 * h, w, h, 90.0);

            // 3. Reihe
            addOrTrimTile(x - 0.25 * w, y + 1.5 * h, w, h, 90.0);
            addOrTrimTile(x + w, y + 2 * h, w, h, 0.0);

            // 4. Reihe
            addOrTrimTile(x - 0.5 * w, y + 3 * h, w, h, 0.0);
            addOrTrimTile(x + 0.25 * w, y + 2.5 * h, w, h, 90.0);
        }
    }
}
