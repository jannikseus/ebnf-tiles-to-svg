#include "patterns/Pattern1A.h"
#include <cmath>
#include <stdexcept>

void Pattern1A::apply(Floor &floor, const Config &config) {
    const double l = config.tile_width;

    validatePositiveDimensions(config);
    validateSquareTiles(config);

    const double half_l = l / 2.0;

    double y = 0;
    while (y <= config.floor_height) {
        double x = 0;

        while (x <= config.floor_width) {

            // Hilfs-Lambda zum Platzieren eines großen Tiles mit Kürzung
            auto addBigTile = [&](double tx, double ty) {
                double w = l;
                double h = l;

                if (tx < 0 && tx + l > 0) {
                    w = l + tx;
                    tx = 0;
                }
                if (ty < 0 && ty + l > 0) {
                    h = l + ty;
                    ty = 0;
                }
                if (tx >= config.floor_width || ty >= config.floor_height) return;
                if (tx + w > config.floor_width) w = config.floor_width - tx;
                if (ty + h > config.floor_height) h = config.floor_height - ty;

                if (w > 0 && h > 0) {
                    floor.addTile({tx, ty, w, h, 0.0});
                }
            };

            // === Große Fliesen (ggf. mit Randkürzung)
            addBigTile(x - half_l, y - half_l);
            addBigTile(x + l, y);
            addBigTile(x, y + half_l);
            addBigTile(x - half_l, y + 1.5 * l);
            addBigTile(x + l, y + l);
            addBigTile(x + 2 * l, y + half_l);
            addBigTile(x + half_l, y + 2 * l);
            addBigTile(x + 1.5 * l, y + 2 * l);
            addBigTile(x + l, y + 3 * l);

            // === Kleine Fliesen (0.5 x 0.5) – keine Randbehandlung nötig
            floor.addTile({x + half_l, y, half_l, half_l, 0.0});
            floor.addTile({x + 2 * l, y, half_l, half_l, 0.0});
            floor.addTile({x + half_l, y + 1.5 * l, half_l, half_l, 0.0});
            floor.addTile({x + 2 * l, y + 1.5 * l, half_l, half_l, 0.0});

            x += 3 * l;
        }
        y += 3 * l;
    }
}
