#include "Floor.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <filesystem>
#include <iostream>

Floor::Floor(const double width, const double height)
    : width_(width), height_(height) {
}

void Floor::addTile(const Tile &tile) {
    if (tile.x < width_ && tile.y < height_) {
        tiles_.push_back(tile);
    }
}

const std::vector<Tile> &Floor::tiles() const {
    return tiles_;
}

void Floor::writeCsv(const std::string &filename) const {
    std::ofstream out(filename);
    out << "x,y,width,height,angle\n";
    for (const auto &tile: tiles_) {
        out << std::fixed << std::setprecision(2)
                << tile.x << "," << tile.y << ","
                << tile.width << "," << tile.height << ","
                << tile.angle << "\n";
    }
}

void Floor::writeSvg(const std::string &filename, const double angleOffset) const {
    std::ofstream out(filename);
    out << R"(<?xml version="1.0" encoding="UTF-8" standalone="no"?>)"
            << "\n<svg xmlns=\"http://www.w3.org/2000/svg\" "
            << "width=\"" << width_ << "\" height=\"" << height_ << "\" "
            << "viewBox=\"0 0 " << width_ << " " << height_ << "\">\n";

    int i = 0;
    for (const auto &t: tiles_) {
        const double cx = t.x + t.width / 2.0;
        const double cy = t.y + t.height / 2.0;

        std::vector<std::pair<double, double> > corners = {
            {-t.width / 2, -t.height / 2},
            {t.width / 2, -t.height / 2},
            {t.width / 2, t.height / 2},
            {-t.width / 2, t.height / 2},
        };


        const double angle = (t.angle + angleOffset) * M_PI / 180.0;

        // Farbe nach Orientierung
        std::string fill = (std::fmod(t.angle + angleOffset, 180.0) == 0.0)
                               ? "lightblue"
                               : "tomato";

        out << "<polygon points=\"";
        for (auto [dx, dy]: corners) {
            const double rx = cx + dx * cos(angle) - dy * sin(angle);
            const double ry = cy + dx * sin(angle) + dy * cos(angle);
            out << std::fixed << std::setprecision(2)
                    << rx << "," << ry << " ";
        }
        out << "\" fill=\"" << fill
                << "\" stroke=\"black\" stroke-width=\"1\" />\n";

        out << "<text x=\"" << cx << "\" y=\"" << cy
                << R"(" font-size="10" fill="black" text-anchor="middle" alignment-baseline="middle">)"
                << i << "</text>\n";

        ++i;
    }

    out << "</svg>\n";
}
