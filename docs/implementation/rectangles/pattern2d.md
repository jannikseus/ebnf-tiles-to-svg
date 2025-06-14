# Pattern 2D – Schwalbenschwanz

Pattern 2D (auch Fischgrätenmuster) erzeugt ein visuell dynamisches, **diagonal geschichtetes Muster** durch gezielte
Abfolge von horizontalen
und vertikalen rechteckigen Fliesen. Die Struktur erinnert an diagonale Wellenbewegungen oder ein Fischgrätmuster in
gestreckter Form.

---

## 🧱 Beschreibung

- Nur rechteckige Fliesen (`w ≠ h`)
- Jede Gruppe besteht aus **vier Zeilen** mit je zwei Fliesen:
    - Kombinationen aus horizontalen und 90° rotierten Fliesen
    - Versetzte Positionierung entlang der x- und y-Achse

Das Ergebnis ist eine diagonale Ausrichtung der Fliesenblöcke, die sich regelmäßig über die Fläche wiederholen.

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    for y in 0..floor_height step 4 × h:
        for x in 0..floor_width step (angepasster Wert abhängig von w):
            // Fliesen der Zeilen 1–4 platzieren mit jeweiligem Offset
    ```

---

## 💡 C++-Implementierung (Auszug)


??? "C++-Auszug anzeigen"

    ```cpp
    for (double y = 0; y < config.floor_height; y += step) {
        for (double x = 0; x < config.floor_width - step + 4 * w; x += step) {
            // 1. Reihe
            floor.addTile({x, y, w, h, 0.0});
            floor.addTile({x + 0.75 * w, y - 0.5 * h, w, h, 90.0});
    
            // 2. Reihe
            floor.addTile({x + 0.5 * w, y + h, w, h, 0.0});
            floor.addTile({x + 1.25 * w, y + 0.5 * h, w, h, 90.0});
    
            // 3. Reihe
            floor.addTile({x - 0.25 * w, y + 1.5 * h, w, h, 90.0});
            floor.addTile({x + w, y + 2 * h, w, h, 0.0});
    
            // 4. Reihe
            floor.addTile({x - 0.5 * w, y + 3 * h, w, h, 0.0});
            floor.addTile({x + 0.25 * w, y + 2.5 * h, w, h, 90.0});
        }
    }
    ```

---

## 📐 EBNF für Pattern 2D

```ebnf
pattern2D     ::= block { block }
block         ::= row1 row2 row3 row4
row1          ::= tile_r(0) tile_r(90)
row2          ::= tile_r(0) tile_r(90)
row3          ::= tile_r(90) tile_r(0)
row4          ::= tile_r(0) tile_r(90)
tile_r(angle) ::= 'Tile(w, h, angle)'
```

> Ein Block besteht aus vier Zeilen, die Fliesen in wechselnder Ausrichtung enthalten. Die Struktur wiederholt sich
> rasterartig.

---

## 🔄 Periodizität und Struktur

- Vertikale Periodizität: `4 × h`
- Horizontale Schrittweite: angepasst für ausreichend Platz durch diagonalen Verlauf
- Eine Wiederholungseinheit besteht aus **8 Fliesen in 4 Reihen**

---

## 📤 Beispielausgabe

- CSV-Datei mit wechselnden Fliesenpositionen und Rotationen
- SVG-Visualisierung des diagonalen Musters:

![Pattern 2D – Diagonal geschichtet](../../res/fliesenmuster/fliesen_2d.svg)

---

## ✅ Besonderheiten

- Diagonal organisierter Aufbau
- Reihung aus 4 Zeilen mit jeweils versetzten Fliesen
- Besonders geeignet für dekorative, dynamisch wirkende Flächen