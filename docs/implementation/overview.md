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

## 🧱 Zentrale Klassen

| Klasse                               | Zweck                                                                                  |
|--------------------------------------|----------------------------------------------------------------------------------------|
| `Tile`                               | Repräsentiert eine einzelne Fliese (Position, Größe, Rotation)                         |
| `Floor`                              | Verwaltung der Gesamtfläche und aller Fliesen                                          |
| `Config`                             | Einlesen und Bereitstellen der Parameter aus der JSON-Datei                            |
| `Pattern`                            | Abstrahiertes Fliesenmuster für verschiedene Musterklassen (z.B. Pattern1A, Pattern1B) |
| `Pattern1A`, `Pattern1B`             | Konkrete Implementierungen eines Fliesenverlegemusters                                 |
| `PatternFactory`                     | Factory zur Auswahl und Erzeugung eines Pattern-Objekts anhand der Konfiguration       |
| `Floor::writeCsv`, `Floor::writeSvg` | Methoden zum Export der Ergebnisse                                                     |

## 🔁 Programmablauf

1. **Einlesen der Konfigurationsdatei** (`examples/*.json`)
    - über `Config` mit Hilfe von `nlohmann/json`
2. **Erzeugen eines leeren `Floor`-Objekts**
3. **Instanziierung des gewünschten Patterns über Factory**
    - `std::unique_ptr<Pattern> pattern = PatternFactory::create(config.getPatternName());`
4. **Anwenden des Patterns auf den Boden**
    - `pattern->apply(floor, config);`
5. **Export der Ergebnisse**
    - CSV: `Floor::writeCsv(floor, "out/file.csv");`
    - SVG: `Floor::writeSvg(floor, "out/file.svg");`

## 🏭 Factory Pattern

Die Erstellung konkreter Musterobjekte erfolgt über das Factory Pattern.  
Die Klasse `PatternFactory` nimmt einen Musterbezeichner (z. B. `"1A"`, `"1B"`) entgegen und gibt ein passendes Objekt
vom Typ `Pattern` zurück.

**Vorteile:**

- Gute Erweiterbarkeit
- Geringe Kopplung zwischen `main` und konkreten Pattern-Klassen
- Austauschbarkeit zur Laufzeit

## 🧩 UML-Diagramm

Das folgende Klassendiagramm zeigt die wichtigsten Beziehungen zwischen den zentralen Klassen:

![UML-Diagramm](../res/uml/uml-diagram.png)

---

Die nächsten Kapitel stellen einzelne Musterklassen und deren Funktionsweise exemplarisch vor.