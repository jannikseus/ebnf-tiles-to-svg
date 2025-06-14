#include <filesystem>
#include <iostream>
#include "Config.h"
#include "Floor.h"
#include "patterns/Pattern.h"

int main(const int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <config.json>";
        return 1;
    }

    try {
        // 1. Config einlesen
        const Config config = Config::fromJson(argv[1]);

        // 2. Floor anlegen
        Floor floor(config.floor_width, config.floor_height);

        // 3. Pattern auswählen und anwenden
        const auto pattern = Pattern::create(config);
        pattern->apply(floor, config);

        // 4. Ausgabe CSV und SVG
        std::filesystem::create_directories("out");
        floor.writeCsv(config.output_csv);
        floor.writeSvg(config.output_svg, config.angle_offset);

        std::cout << "Ergebnisse geschrieben nach: "
                << config.output_csv << ", " << config.output_svg << "";
    } catch (const std::exception &ex) {
        std::cerr << "Fehler: " << ex.what() << "";
        return 1;
    }

    return 0;
}
