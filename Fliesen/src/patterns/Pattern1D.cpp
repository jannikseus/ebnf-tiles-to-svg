#include "patterns/Pattern1D.h"
#include <cmath>
#include <iostream>

std::vector<std::pair<double, double> > getPatternOffsets(double tile_length, const double offset) {
    double double_tile_length = tile_length * 2;
    double triple_tile_length = double_tile_length + tile_length;
    double quadruple_tile_length = double_tile_length * 2;

    double tile_length_minus_offset = tile_length - offset;
    double double_tile_length_minus_offset = double_tile_length - offset;
    double triple_tile_length_minus_offset = triple_tile_length - offset;

    double double_tile_length_plus_offset = double_tile_length + offset;
    double triple_tile_length_plus_offset = triple_tile_length + offset;

    return {
        {-offset, 0},
        {+offset, -offset},
        {0, tile_length},
        {tile_length, tile_length_minus_offset},
        {double_tile_length, 0},
        {triple_tile_length, -offset},

        {-offset, double_tile_length_plus_offset},
        {+offset, double_tile_length},
        {tile_length + offset, double_tile_length_minus_offset},
        {double_tile_length_plus_offset, tile_length},
        {triple_tile_length_plus_offset, tile_length_minus_offset},

        {0, triple_tile_length_plus_offset},
        {tile_length, triple_tile_length},
        {double_tile_length, triple_tile_length_minus_offset},
        {triple_tile_length, double_tile_length},
        {quadruple_tile_length, double_tile_length_minus_offset},

        {tile_length + offset, quadruple_tile_length},
        {double_tile_length_plus_offset, quadruple_tile_length - offset},
        {triple_tile_length_plus_offset, triple_tile_length},
        {quadruple_tile_length + offset, triple_tile_length_minus_offset},
        {quadruple_tile_length, quadruple_tile_length}
    };
}


void Pattern1D::apply(Floor &floor, const Config &config) {
    const double tile_length = config.tile_width;

    validatePositiveDimensions(config);
    validateSquareTiles(config);

    const int rows = static_cast<int>(config.floor_height / tile_length);
    const int cols = static_cast<int>(config.floor_width / tile_length);
    const double offset = 0.5 * tile_length;
    const double half_tile_length = tile_length / 2.0;

    // === 1. Erste Reihe (y == 0) ===;
    for (int col = 0; col * tile_length < config.floor_width; ++col) {
        const double x = col * tile_length;
        floor.addTile({x, 0.0, tile_length, tile_length, 0.0});
        // kleine Tiles (Randfälle)
        if (col != 0) {
            switch (col % 5) {
                case 0:
                    floor.addTile({x, tile_length, half_tile_length, half_tile_length, 0.0});
                    break;
                case 1:
                    floor.addTile({x + half_tile_length, 1.5 * tile_length, half_tile_length, half_tile_length, 0.0});
                    break;
                case 2:
                    floor.addTile({x + half_tile_length, tile_length, half_tile_length, half_tile_length, 0.0});
                    break;
                case 3:
                case 4:
                default:
                    break;
            }
        }
    }

    // === 2. Erste Spalte (x == 0), ab row = 1 ===
    for (int row = 1; row * tile_length < config.floor_height; ++row) {
        const double y = row * tile_length;
        floor.addTile({0.0, y, tile_length, tile_length, 0.0});

        if (row != 1) {
            switch (row % 5) {
                case 0:
                    floor.addTile({tile_length, y + half_tile_length, half_tile_length, half_tile_length, 0.0});
                    break;
                case 1:
                    floor.addTile({1.5 * tile_length, y + half_tile_length, half_tile_length, half_tile_length, 0.0});
                    break;
                case 2:
                    break;
                case 3:
                    floor.addTile({tile_length, y, half_tile_length, half_tile_length, 0.0});
                    break;
                case 4:
                    floor.addTile({1.5 * tile_length, y, half_tile_length, half_tile_length, 0.0});
                    break;
                default:
                    break;
            }
        }
    }


    // === 3. Innenbereich in 5x5-Musterblöcken ===
    const std::vector<std::pair<double, double> > patternOffsets = getPatternOffsets(tile_length, offset);

    for (int row = 1; row <= rows; row += 5) {
        for (int col = 1; col <= cols; col += 5) {
            const double baseX = col * tile_length;
            const double baseY = row * tile_length;

            for (const auto &[dx, dy]: patternOffsets) {
                double x = baseX + dx;
                double y = baseY + dy;

                // Randkürzung links/oben
                double w = tile_length;
                double h = tile_length;

                if (x < tile_length && x >= 0) {
                    w = half_tile_length;
                    x = tile_length;
                }
                if (y < tile_length && y >= 0) {
                    h = half_tile_length;
                    y = tile_length;
                }

                // Fall 1: passt vollständig
                if (x + w <= config.floor_width && y + h <= config.floor_height &&
                    x >= 0 && y >= 0) {
                    floor.addTile({x, y, w, h, 0.0});

                    if (w == tile_length && h == tile_length) {
                        const double smallX = x + tile_length; // + half_tile_length;
                        const double smallY = y + half_tile_length; // - half_tile_length;

                        floor.addTile({smallX, smallY, half_tile_length, half_tile_length, 0.0});
                    }
                }

                // Fall 2: rechts überstehend, aber x < Breite → zuschneiden
                else if (x < config.floor_width && y + h <= config.floor_height &&
                         x >= 0 && y >= 0) {
                    w = config.floor_width - x;
                    floor.addTile({x, y, w, h, 0.0});
                }

                // Fall 3: unten überstehend
                else if (y < config.floor_height && x + w <= config.floor_width &&
                         x >= 0 && y >= 0) {
                    h = config.floor_height - y;
                    floor.addTile({x, y, w, h, 0.0});
                }

                // Fall 4: rechts und unten überstehend
                else if (x < config.floor_width && y < config.floor_height &&
                         x >= 0 && y >= 0) {
                    w = config.floor_width - x;
                    h = config.floor_height - y;
                    floor.addTile({x, y, w, h, 0.0});
                }
            }
        }
    }
}
