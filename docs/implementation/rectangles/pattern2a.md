# Pattern 2A – Rechtecke mit quadratischen Einlagen

Dieses Kapitel beschreibt Pattern 2A, ein unregelmäßig versetztes Fliesenmuster mit **rechteckigen Fliesen** und **wechselnder Rotation**. Die Anordnung variiert zwischen vertikalen und horizontalen Startpositionen in jeder Spalte.

---

## 🧱 Beschreibung

Pattern 2A verwendet rechteckige Fliesen (`w ≠ h`) und kombiniert sie zu einer abwechslungsreichen Fläche durch:

- **abwechselnde Startorientierung** (vertikal ↔ horizontal)
- **Rotation um 90°** für einige Fliesen
- **Variable Positionierung** durch verschobene Startpunkte

Die Spalten sind versetzt und folgen einem periodischen Raster, bei dem sich alle zwei Spalten die Struktur wiederholt.

---

## 🔁 Algorithmus (Pseudocode)

??? "Pseudocode anzeigen"

    ```text
    for x from 0 to floor_width step 0.75 × w:
        for y from 0 to floor_height step 3 × h:
            if vertikal_start:
                platziere vertikale Fliese (rotated 90°)
                platziere horizontale(n) Fliese(n)
            else:
                platziere horizontale Fliese
                platziere vertikale Fliese
        vertikal_start = !vertikal_start
    ```

---

## 💡 C++-Implementierung (Auszug)

??? "C++-Auszug anzeigen"

    ```cpp
    for (double x = 0; x < config.floor_width; x += col_step) {
        for (double y = 0; y < config.floor_height; y += row_step) {
            if (isVerticalStart) {
                floor.addTile({x - w / 4.0, y + h / 2.0, w, h, 90.0});
                if (x + 1.5 * w > config.floor_width) {
                    floor.addTile({x + w / 2.0, y, w / 2, h, 0.0});
                } else {
                    floor.addTile({x + w / 2.0, y, w, h, 0.0});
                }
                floor.addTile({x + w / 2.0, y + h, w / 2.0, h, 0.0});
            } else {
                floor.addTile({x - 0.75 * w, y + 2.0 * h, w, h, 0.0});
                floor.addTile({x, y + 1.5 * h, w, h, 90.0});
            }
        }
        isVerticalStart = !isVerticalStart;
    }
    ```

---

## 📐 EBNF für Pattern 2A

```ebnf
pattern2A       ::= column { column }
column          ::= { tile_group }
tile_group      ::= v_start | h_start
v_start         ::= tile_r(90) tile_r(0) tile_r(0)
h_start         ::= tile_r(0) tile_r(90)
tile_r(angle)   ::= 'Tile(w, h, angle)'
```

> Die EBNF unterscheidet zwischen zwei Gruppentypen: startend mit vertikaler oder horizontaler Fliese. Die Rotation (0°
> oder 90°) ist entscheidend.

---

## 🔄 Periodizität und Struktur

- Spaltenabstand: `0.75 × w`
- Zeilenabstand: `3 × h`
- Wiederholung: alle zwei Spalten alterniert das Startmuster (vertikal ↔ horizontal)
- Keine Blockstruktur im klassischen Sinne, sondern modulare Gruppierung

---

## 📤 Beispielausgabe

- CSV-Datei mit Fliesenpositionen und Rotationen
- SVG-Datei zur Visualisierung des versetzten Rechteckmusters:

![Pattern 2A – Rechteckmuster mit Rotation](../../res/fliesenmuster/fliesen_2a.svg)

---

## ✅ Besonderheiten

- Kombination aus Rotation, Versatz und Rechteckform
- Gut geeignet für lebendige Wand- oder Bodenoptik
- Wechselt regelmäßig zwischen zwei strukturellen Motiven