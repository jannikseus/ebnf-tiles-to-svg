# Pattern 2B – Blockparkett

Pattern 2B kombiniert **rechteckige Fliesen** mit einem systematischen Wechsel aus vertikaler und horizontaler
Ausrichtung. Das Muster wirkt dabei rasterartig, aber aufgelockert durch die abwechselnde Rotationslogik.

---

## 🧱 Beschreibung

- Verwendet nur rechteckige Fliesen (`w ≠ h`)
- Jeder Abschnitt (2×2-Fliesenblock) enthält entweder:
    - zwei vertikal platzierte, um 90° rotierte Fliesen, oder
    - zwei horizontal platzierte Fliesen

Die Orientierung wechselt **innerhalb jeder Zeile** und **zwischen den Zeilen**, was ein Schachbrett-ähnliches
Wechselmuster ergibt.

---

## 🔁 Algorithmus (Pseudocode)

??? "Pseudocode anzeigen"

    ```text
    for y in 0..floor_height step 2 × h:
        for x in 0..floor_width step w:
            if vertikal:
                platziere 2 vertikale Fliesen (rotated 90°)
            else:
                platziere 2 horizontale Fliesen
            vertikal = !vertikal
        vertikal = !vertikal // auch zwischen den Zeilen wechseln
    ```

---

## 💡 C++-Implementierung (Auszug)

??? "C++-Auszug anzeigen"
    ```text
    for (double y = 0; y < config.floor_height; y += step_y) {
        for (double x = 0; x < config.floor_width; x += step_x) {
            if (verticalTile) {
                floor.addTile({x - x_offset, y + h / 2, w, h, 90.0});
                floor.addTile({x - x_offset + h, y + h / 2, w, h, 90.0});
                verticalTile = false;
            } else {
                floor.addTile({x, y, w, h, 0.0});
                floor.addTile({x, y + h, w, h, 0.0});
                verticalTile = true;
            }
        }
        verticalTile = !verticalTile;
    }
    ```

---

## 📐 EBNF für Pattern 2B

```ebnf
pattern2B     ::= row { row }
row           ::= alternating_pairs
alternating_pairs ::= tile_pair { tile_pair }
tile_pair     ::= vert_block | hori_block
vert_block    ::= tile_r(90) tile_r(90)
hori_block    ::= tile_r(0) tile_r(0)
tile_r(angle) ::= 'Tile(w, h, angle)'
```

> Die EBNF zeigt das wiederholte Wechselschema, bei dem sich vertikale und horizontale Blöcke abwechseln.

---

## 🔄 Periodizität und Blockstruktur

- Horizontale Periodizität: `w`
- Vertikale Periodizität: `2 × h`
- Wiederholungseinheit: **2 Fliesen**
- Wechsel nach jedem Paar → "Zickzack"-Effekt

---

## 📤 Beispielausgabe

- CSV-Datei mit Position und Rotation je Fliese
- SVG-Visualisierung des Wechselschemas:

![Pattern 2B – Wechselmuster](../../res/fliesenmuster/fliesen_2b.svg)

---

## ✅ Besonderheiten

- Klare, wiederholbare Logik mit einfachem Aufbau
- Sehr strukturierter Look durch regelmäßigen Wechsel
- Geringe Komplexität bei hoher optischer Wirkung