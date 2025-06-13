#include "patterns/Pattern1A.h"
#include <cmath>
#include <stdexcept>

void Pattern1A::apply(Floor &floor, const Config &config) {
    const double l = config.tile_width;

    validatePositiveDimensions(config);
    validateSquareTiles(config);

    double y = 0;

    while (y <= config.floor_height) {
        double x = 0;

        while (x <= config.floor_width) {
            // Große Fliesen
            floor.addTile({x - 0.5 * l, y - 0.5 * l, l, l, 0.0});
            floor.addTile({x + l, y * l, l, l, 0.0});
            floor.addTile({x, y + 0.5 * l, l, l, 0.0});
            floor.addTile({x - 0.5 * l, y + 1.5 * l, l, l, 0.0});
            floor.addTile({x + l, y + l, l, l, 0.0});
            floor.addTile({x + 2 * l, y + 0.5 * l, l, l, 0.0});
            floor.addTile({x + 0.5 * l, y + 2 * l, l, l, 0.0});
            floor.addTile({x + 1.5 * l, y + 2 * l, l, l, 0.0});
            floor.addTile({x + l, y + 3 * l, l, l, 0.0});

            // Vier kleine Quadrate (1/2 Länge)
            floor.addTile({x + 0.5 * l, y, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 2 * l, y, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 0.5 * l, y + 1.5 * l, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 2 * l, y + 1.5 * l, 0.5 * l, 0.5 * l, 0.0});

            x += 3 * l;
        }
        y += 3 * l;
    }
}
