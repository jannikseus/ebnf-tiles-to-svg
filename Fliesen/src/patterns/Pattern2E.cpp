#include "patterns/Pattern2E.h"
#include <cmath>
#include <stdexcept>

void Pattern2E::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);

    double y = 0.0;
    double offset_factor = 0.0;

    while (y < config.floor_height) {
        const double offset_x = offset_factor * w;

        // Teilfliese am Anfang der Zeile
        if (offset_x > 1e-6) {
            floor.addTile({0.0, y, offset_x, h, 0.0});
        }

        for (double x = offset_x; x < config.floor_width; x += w) {
            const double tile_w = std::min(w, config.floor_width - x);
            floor.addTile({x, y, tile_w, h, 0.0});
        }

        // Nächste Zeile: Versatz um 1/4
        offset_factor = std::fmod(offset_factor + 0.25, 1.0);
        y += h;
    }
}
