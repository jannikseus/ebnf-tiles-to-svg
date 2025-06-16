# Implementierungsübersicht

In diesem Kapitel wird die grundlegende Struktur des C++-Projekts beschrieben. Ziel ist es, einen Überblick über die
wichtigsten Komponenten, Dateien und den Aufbau der Anwendung zu geben.

## 📁 Projektstruktur

Die Projektverzeichnisse sind wie folgt organisiert:

```text
jannik-seus/
├── Fliesen/
│   ├── include/            # Header-Dateien (Tile, Floor, Config, Pattern, ...)
│   ├── src/                # Implementierungen der Klassen
│   ├── examples/           # JSON-Konfigurationen für die verschiedenen Muster
│   ├── out/                # Generierte CSV- und SVG-Dateien
│   ├── docs/               # Projektexterne Dokumente, Beispielausgaben, Blog
│   └── CMakeLists.txt      # Build-Konfiguration
├── docs/                   # Markdown-Dokumentation für MkDocs
├── .clang-tidy             # Statische Codeanalyse
├── .gitignore              # Ausschlussregeln für Git
└── README.md               # Kurzbeschreibung des Projekts
```

## 🔁 Programmablauf

1. **Einlesen der Konfigurationsdatei** (`examples/*.json`)
    - über `Config` mit Hilfe von `nlohmann/json`
2. **Erzeugen eines `Floor`-Objekts**
3. **Instanziierung des gewünschten Patterns über Factory**
    - `std::unique_ptr<Pattern> pattern = Pattern::create(config);`
4. **Anwenden des Patterns auf den Boden**
    - `pattern->apply(floor, config);`
5. **Export der Ergebnisse**
    - CSV: `Floor::writeCsv(floor, "out/file.csv");`
    - SVG: `Floor::writeSvg(floor, "out/file.svg");`

---

Die nächsten Kapitel stellen einzelne Musterklassen und deren Funktionsweise exemplarisch vor.