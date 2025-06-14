# Pattern 1A – Flechtmuster

Dieses Kapitel beschreibt das sogenannte „Flechtmuster“, das als Pattern 1A im Projekt implementiert ist. Es besteht aus
einer Mischung von großen und kleinen quadratischen Fliesen, die in einem wiederkehrenden 3×3-Raster angeordnet werden.

---

## 🧱 Beschreibung

Pattern 1A basiert auf der Platzierung von:

- **9 großen Fliesen** (volle Kantenlänge `l × l`)
- **4 kleinen Fliesen** (halbe Kantenlänge `0.5l × 0.5l`)

pro Rasterblock. Dieses Muster erzeugt eine flechtartige Struktur mit zentralen Lücken, in denen kleinere Fliesen
eingebettet sind. Das Raster wiederholt sich in X- und Y-Richtung alle `3 × l`.

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    for y from 0 to floor_height step 3 * l:
        for x from 0 to floor_width step 3 * l:
            platziere 9 große Fliesen rund um das Zentrum
            platziere 4 kleine Fliesen an definierten Positionen im Zentrum
    ```

---

## 💡 C++-Implementierung (Ausschnitt)


??? "C++-Auszug anzeigen"

    ```cpp
    while (y <= config.floor_height) {
        double x = 0;
        while (x <= config.floor_width) {
            // Große Fliesen
            floor.addTile({x - 0.5 * l, y - 0.5 * l, l, l, 0.0});
            floor.addTile({x + l, y * l, l, l, 0.0});
            floor.addTile({x, y + 0.5 * l, l, l, 0.0});
            floor.addTile({x - 0.5 * l, y + 1.5 * l, l, l, 0.0});
            floor.addTile({x + l, y + l, l, l, 0.0});
            floor.addTile({x + 2 * l, y + 0.5 * l, l, l, 0.0});
            floor.addTile({x + 0.5 * l, y + 2 * l, l, l, 0.0});
            floor.addTile({x + 1.5 * l, y + 2 * l, l, l, 0.0});
            floor.addTile({x + l, y + 3 * l, l, l, 0.0});
    
            // Kleine Fliesen
            floor.addTile({x + 0.5 * l, y, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 2 * l, y, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 0.5 * l, y + 1.5 * l, 0.5 * l, 0.5 * l, 0.0});
            floor.addTile({x + 2 * l, y + 1.5 * l, 0.5 * l, 0.5 * l, 0.0});
    
            x += 3 * l;
        }
        y += 3 * l;
    }
    ```

---

## 📐 EBNF für Pattern 1A

```ebnf
pattern1A       ::= block { block }
block           ::= 9_large_tiles 4_small_tiles
9_large_tiles   ::= tile_l{9}
4_small_tiles   ::= tile_half{4}
tile_l          ::= 'Tile(l, l)'
tile_half       ::= 'Tile(0.5l, 0.5l)'
```

> Diese EBNF-ähnliche Darstellung veranschaulicht den periodischen Aufbau eines Blocks, der aus 9 großen und 4 kleinen
> Fliesen besteht.

---

## 🔄 Periodizität und Blockstruktur

Pattern 1A ist **periodisch** – jeder Block hat die Größe `3 × l` in X- und Y-Richtung.  
Ein **Block** besteht aus exakt **13 Fliesen**:

- 9 große (`l × l`)
- 4 kleine (`0.5l × 0.5l`)

Die Wiederholung erfolgt rasterweise:

- Horizontal: `x += 3 * l`
- Vertikal: `y += 3 * l`

---

## 📤 Ausgabe

- CSV-Datei mit allen Fliesenpositionen
- SVG-Datei mit grafischer Darstellung:

![Pattern 1A – Flechtmuster](../../res/fliesenmuster/fliesen_1a.svg)

---

## ✅ Besonderheiten

- Dieses Pattern erzeugt ein visuell ansprechendes, asymmetrisches Raster
- Es kombiniert unterschiedlich große Fliesen
- Begrenzungen durch Floor-Abmessungen werden automatisch berücksichtigt und nicht zu viele Fliesen generiert