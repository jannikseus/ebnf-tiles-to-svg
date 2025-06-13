#include "patterns/Pattern2F.h"
#include <cmath>
#include <stdexcept>

void Pattern2F::apply(Floor &floor, const Config &config) {
    const double w = config.tile_width;
    const double h = config.tile_height;

    validatePositiveDimensions(config);
    validateRectangularTiles(config);
    const double shift_offset = 0.75 * w;

    double y = 0.0;
    bool shift = false;

    while (y < config.floor_height) {
        const double offset_x = shift ? shift_offset : w;

        // Teilfliese am Zeilenanfang (wenn Versatz aktiv)
        if (offset_x > 1e-6) {
            floor.addTile({0.0, y, offset_x, h, 0.0});
        }

        for (double x = offset_x; x < config.floor_width; x += w) {
            const double width = std::min(w, config.floor_width - x);
            floor.addTile({x, y, width, h, 0.0});
        }

        shift = !shift;
        y += h;
    }
}
