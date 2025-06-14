# Pattern 1D – Kreuzverband

Dieses Kapitel beschreibt Pattern 1D, auch bekannt als **Kreuzverband**. Es kombiniert eine initiale Zeile und Spalte
mit einem wiederkehrenden, komplexen 5×5-Musterblock im Innenbereich. Die Anordnung ergibt ein abwechslungsreiches,
rasterartiges Fliesenbild mit rhythmischem Versatz.

---

## 🧱 Beschreibung

Pattern 1D ist ein periodisches Muster, bei dem:

- Die **erste Zeile** und **erste Spalte** vollständig gefliest werden.
- Danach wird ein **Blockmuster** aus 21 Einzelfliesen verwendet, das sich alle 5 Zeilen und 5 Spalten wiederholt.
- Innerhalb eines Blocks erfolgt die Platzierung über ein definiertes Offset-Schema relativ zum Blockursprung.

Die Fliesen sind quadratisch und es gibt keine Rotation.

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    // Erste Reihe (oben)
    für jede Spalte:
        platziere Fliese bei (x, 0)
    
    // Erste Spalte (links)
    für jede Zeile ab 1:
        platziere Fliese bei (0, y)
    
    // Innenbereich in 5×5-Blöcken
    für row in 1..rows step 5:
        für col in 1..cols step 5:
            für jeden (dx, dy) im Musteroffset:
                platziere Fliese bei (col * l + dx, row * l + dy) falls innerhalb des Bodens
    ```

---

## 💡 C++-Implementierung (Auszug)


??? "C++-Auszug anzeigen"

    ```cpp
    // Beispiel für Platzierung der Innenfliesen
    for (int row = 1; row <= rows; row += 5) {
        for (int col = 1; col <= cols; col += 5) {
            double baseX = col * tile_length;
            double baseY = row * tile_length;
    
            for (const auto &[dx, dy] : patternOffsets) {
                double x = baseX + dx;
                double y = baseY + dy;
    
                if (x >= 0 && x + tile_length <= config.floor_width &&
                    y >= 0 && y + tile_length <= config.floor_height) {
                    floor.addTile({x, y, tile_length, tile_length, 0.0});
                }
            }
        }
    }
    ```

---

## 📐 EBNF für Pattern 1D

```ebnf
pattern1D       ::= border_row border_col { pattern_block }
border_row      ::= tile_l{cols}
border_col      ::= tile_l{rows - 1}
pattern_block   ::= origin { tile_offset }
tile_offset     ::= Tile(x + dx, y + dy)
tile_l          ::= 'Tile(l, l)'
```

> Die Blockstruktur basiert auf 21 festen Offsets, die im 5×5-Raster mit variierenden Verschiebungen positioniert
> werden.

---

## 🔄 Periodizität und Blöcke

- Periodizität: alle **5 Zeilen** und **5 Spalten**
- Ein **Block** besteht aus bis zu **21 Fliesen**
- Der Startpunkt des Blocks liegt bei `(col * l, row * l)`
- Versatz innerhalb des Blocks basiert auf vordefinierten Offsets (teilweise ±0.5l)

---

## 📤 Beispielausgabe

- CSV-Datei mit variablen Positionen je nach Block und Offset
- SVG-Datei zeigt den typischen Kreuzverband-Aufbau:

![Pattern 1D – Kreuzverband](../../res/fliesenmuster/fliesen_1d.svg)

---

## ✅ Besonderheiten

- Starke visuelle Struktur
- Kombiniert einfache Randverlegung mit komplexem Blockmuster
- Ideal für dekorative, modulare Bodenlayouts