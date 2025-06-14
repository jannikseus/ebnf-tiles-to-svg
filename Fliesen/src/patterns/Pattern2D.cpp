#include "patterns/Pattern2D.h"
#include <cmath>
#include <stdexcept>

void Pattern2D::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    const double step = 4 * h;

    for (double y = 0; y < config.floor_height; y += step) {
        // X-Schritt: größer als step, da horizontale Ausdehnung nicht 4h, sondern bis ~3w
        for (double x = 0; x < config.floor_width - step + 4 * w; x += step) {
            // 1. Reihe
            floor.addTile({x, y, w, h, 0.0});
            floor.addTile({x + 0.75 * w, y - 0.5 * h, w, h, 90.0});

            // 2. Reihe
            floor.addTile({x + 0.5 * w, y + h, w, h, 0.0});
            floor.addTile({x + 1.25 * w, y + 0.5 * h, w, h, 90.0});

            // 3. Reihe
            floor.addTile({x - 0.25 * w, y + 1.5 * h, w, h, 90.0});
            floor.addTile({x + w, y + 2 * h, w, h, 0.0});

            // 4. Reihe
            floor.addTile({x - 0.5 * w, y + 3 * h, w, h, 0.0});
            floor.addTile({x + 0.25 * w, y + 2.5 * h, w, h, 90.0});
        }
    }
}
