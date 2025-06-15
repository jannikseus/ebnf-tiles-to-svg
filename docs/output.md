# Ausgabeformate (CSV und SVG)

Die Anwendung erzeugt als Ergebnis zwei Ausgabeformate:

- **CSV-Datei** für weiterverarbeitbare Fliesendaten
- **SVG-Datei** für eine visuelle Darstellung der Bodenfläche

---

## 🧾 CSV-Ausgabe

Die CSV-Datei enthält eine Zeile pro Fliese mit folgenden Spalten:

| Spalte   | Bedeutung                         |
|----------|-----------------------------------|
| `x`      | X-Position der linken oberen Ecke |
| `y`      | Y-Position der oberen Kante       |
| `width`  | Breite der Fliese                 |
| `height` | Höhe der Fliese                   |
| `angle`  | Rotation (in Grad)                |

**Beispielauszug:**

```
x,y,width,height,angle
0.00,0.00,30.00,30.00,0.00
30.00,0.00,30.00,30.00,90.00
```

Exportiert wird die CSV über:

```cpp
floor.writeCsv(config.output_csv);
```

---

## 🎨 SVG-Ausgabe

Die SVG-Datei enthält eine Zeichnung aller Fliesen auf der Bodenfläche. Jede Fliese wird als `polygon` dargestellt,
zusätzlich nummeriert (`<text>`-Element).

### Eigenschaften:

- **Farbe** hängt von der Rotation ab:
    - `0°`: `lightblue`
    - `90°`: `tomato`
- **Koordinaten** werden automatisch berechnet basierend auf der Mitte + Rotation

Export erfolgt via:

```cpp
floor.writeSvg(config.output_svg, config.angle_offset);
```

Beispiele sind im Kapitel [Implementierung](implementation/rectangles/pattern2a.md/#beispielausgabe) zu finden.

---

## ⚙️ Technische Details

- Der `angle_offset` (aus der Config) kann optional alle Fliesen global drehen
- Teilfliesen werden berücksichtigt (z. B. am rechten Rand)
- Die SVG-Datei verwendet `viewBox`, sodass Zoom/Export einfach möglich ist

---

## 🔁 Wiederverwendbarkeit

Die Ausgabeformate sind **unabhängig vom verwendeten Pattern**. Alle Muster nutzen dieselbe `Floor`-Instanz zur Ausgabe.

---

## 📂 Beispielpfade

Die Pfade für die Ausgabe werden in der JSON-Konfiguration festgelegt:

```json
{
  "output_csv": "out/pattern1a.csv",
  "output_svg": "out/pattern1a.svg"
}
```

## 🔍 Code-Einblick: Config und Floor im Outputprozess

### 🛠️ `Config.cpp`

Die `Config`-Struktur wird aus einer JSON-Datei geladen und enthält die Pfade für die Ausgabedateien:

```cpp
config.output_csv = json.at("output_csv").get<std::string>();
config.output_svg = json.at("output_svg").get<std::string>();
```

Optional kann ein globaler Rotations-Offset angegeben werden:

```cpp
config.angle_offset = json.value("angle_offset", 0.0);
```

Diese Werte werden später in main() an Floor::writeCsv(...) und writeSvg(...) übergeben.

### 🧱 `Floor.cpp`

Die Klasse `Floor` verwaltet alle platzierten Fliesen und enthält die beiden zentralen Exportfunktionen:

#### 📤 `writeCsv(...)`

Erzeugt eine strukturierte Liste mit:

- `x`, `y`: Position
- `width`, `height`: Maße
- `angle`: Rotation der Fliese

```cpp
out << "x,y,width,height,angle\\n";
for (const auto &tile : tiles_) {
out << tile.x << "," << tile.y << "," << tile.width << "," << tile.height << "," << tile.angle << "\\n";
}
```

#### 🖼️ `writeSvg(...)`

Erzeugt eine `<svg>`-Datei mit `<polygon>`-Elementen für jede Fliese. Optional kann ein `angleOffset` auf alle
Rotationen addiert werden:

```cpp
const double angle = (tile.angle + angleOffset) * M_PI / 180.0;
```

Farbe:

- lightblue → 0°
- tomato → 90°
  (automatisch anhand der Rotation zugewiesen)

**Jede Fliese wird zusätzlich nummeriert**, um sie im SVG eindeutig zu identifizieren.