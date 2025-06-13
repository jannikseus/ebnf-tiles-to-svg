#pragma once
#include <string>
#include <vector>
#include "Tile.h"

class Floor {
public:
    Floor(double width, double height);

    void addTile(const SquareTile& t);

    void addTile(const RectTile& t);

    [[nodiscard]] const std::vector<Tile> &tiles() const;

    void writeCsv(const std::string &filename) const;

    void writeSvg(const std::string &filename, double angleOffset = 0.0) const;

private:
    double width_, height_;
    std::vector<Tile> tiles_;
};
