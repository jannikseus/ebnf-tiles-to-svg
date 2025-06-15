# Fliesen: Effiziente Programmierung (C++)

## 🧭 Überblick

Dieses Projekt simuliert verschiedene Fliesenverbände zur Parkettierung einer rechteckigen Fläche. Die Ausgabe erfolgt
als CSV-Tabelle und SVG-Grafik. Implementiert in modernem **C++17** unter Einsatz der STL und einer konfigurierbaren
JSON-Eingabedatei.

Ziel: mathematisch saubere, effiziente Parkettierung mit Erweiterbarkeit auf komplexe Verbände wie z. B. Rosenspitz,
Fischgrät, Teilfliesen etc.


---

## 🔧 Voraussetzungen

- CMake ≥ 3.10
- C++17-kompatibler Compiler (z. B. GCC, Clang, MSVC, MinGW)
- Git

### Empfohlene Umgebung

- CLion oder VSCode mit CMake-Plugin
- Plattform: Windows, Linux oder macOS

---

## 📦 Projektstruktur

```
jannik-seus/
└── Fliesen/
    ├── include/             # Header-Dateien
    ├── src/                 # Implementierung
    ├── examples/            # JSON-Konfigurationen für alle Verbandstypen
    ├── docs/                # Grammatiken, Blog, Beispielausgabe etc.
    ├── CMakeLists.txt       # Build-Konfiguration
└── docs/                    # Dokumentation (Markdown), deploybar als GitLab Pages mit Mkdocs
├── .clang-tidy          # Clang-Tidy Konfiguration
├── .gitignore            # Git Ignore-Datei
└── README.md            # Diese Datei
```

---

## ⚙️ Build-Anleitung

```bash
# Build-Verzeichnis anlegen
mkdir -p build && cd build

# CMake-Konfiguration + Build
cmake ..
cmake --build .

# Programm starten mit Beispielkonfiguration
./fliesen.exe ../examples/config_b_blockparkett.json
```

> Ausgabe: `out/fliesen_b.csv` und `out/fliesen_b.svg`


---

## 🧾 Konfigurationsdatei (JSON)

Beispiel: `examples/config_b_blockparkett.json`

```json
{
  "floor_width": 400,
  "floor_height": 300,
  "tile_width": 100,
  "tile_height": 50,
  "pattern": "2b",
  "angle_offset": 0,
  "output_csv": "out/fliesen_2b.csv",
  "output_svg": "out/fliesen_2b.svg"
}
```

---

## 🧩 Unterstützte Pattern / Fliesenverbände

| Pattern | Beschreibung               | Typ      |
|---------|----------------------------|----------|
| `1a`    | Flechtenmuster             | Quadrat  |
| `1b`    | verschobene Viererblöcke   | Quadrat  |
| `1c`    | Rosenspitz                 | Quadrat  |
| `1d`    | verschobene Quadrate       | Quadrat  |
| `2a`    | Quadratische Einlagen      | Rechteck |
| `2b`    | Blockparkett               | Rechteck |
| `2c`    | Dreierblockverband         | Rechteck |
| `2d`    | Schwalbenschwanz           | Rechteck |
| `2e`    | Viertelverband, abgetreppt | Rechteck |
| `2f`    | Viertelverband             | Rechteck |

---

## 📤 Ausgabeformate

- **CSV:** Spalten `x,y,width,height,angle` (Fliesenmittelpunkt und Rotation)
- **SVG:** `<polygon>`-Elemente mit Rotation, nummeriert und farbig nach Ausrichtung

---

## 📝 Autor & Lizenz

**Autor:** Jannik Seus  
**Projekt im Rahmen der Veranstaltung:** *Effiziente Programmierung* (Sommersemester 2025)  
**Lizenz:** MIT


---

## 📸 Weitere Dokumentation

Fortführende Dokumentation ist dem [docs/-Verzeichnis](docs) und/oder [GitLab Pages](https://jannik-seus-d6c8b8.pages.gitlab.rlp.net/) dieses Projektes zu entnehmen. 
---

Für Feedback, Erweiterungen oder Dokumentationshilfe – einfach melden!
