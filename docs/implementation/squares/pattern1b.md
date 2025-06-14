# Pattern 1B – Verschobene Viererblöcke

Dieses Kapitel beschreibt Pattern 1B, bei dem 2×2-Blöcke schräg über die Fläche gestaffelt werden. Durch einen stetig
zunehmenden Versatz entsteht eine diagonale, treppenartige Struktur.

---

## 🧱 Beschreibung

Pattern 1B basiert auf der periodischen Wiederholung von **2×2-Blöcken**, also jeweils vier gleich großen Fliesen (
`l × l`), die rechteckig angeordnet sind.  
Besonderheit: Jeder Block wird in der y-Achse weiter nach oben verschoben als der vorherige – in der x-Achse ebenso.

Das Ergebnis ist ein „diagonales“ Layout, das an ein Treppenmuster erinnert.

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    block_index = 0
    for y from 0 to floor_height step 2 * l:
        shift_x = block_index * 0.5 * l
        shift_y = 0
    
        for x from 0 to floor_width step 2 * l:
            platziere 2×2 Block bei (x + shift_x, y - shift_y)
            shift_y += 0.5 * l
    
        block_index += 1
        ggf. Zurücksetzen von block_index
    ```

---

## 💡 C++-Implementierung (Ausschnitt)


??? "C++-Auszug anzeigen"

    ```cpp
    while (y <= config.floor_height) {
        const double shift_x = block_index * 0.5 * l;
    
        double x = 0.0;
        double shift_y = 0.0;
    
        while (x <= config.floor_width) {
            floor.addTile({x + shift_x, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x, y + l - shift_y, l, l, 0.0});
            floor.addTile({x + shift_x + l, y + l - shift_y, l, l, 0.0});
    
            x += 2 * l;
            shift_y += 0.5 * l;
        }
    
        y += 2 * l;
    
        if (block_index > config.floor_width / l * 0.625) {
            block_index = 0;
        } else {
            block_index += 1;
        }
    }
    ```

---

## 📐 EBNF für Pattern 1B

```ebnf
pattern1B     ::= row { row }
row           ::= shifted_blocks
shifted_blocks ::= shifted_block { shifted_block }
shifted_block ::= tile_l tile_l tile_l tile_l
tile_l        ::= 'Tile(l, l)'
```

> Jeder `shifted_block` ist ein 2×2-Quadratblock mit Versatz. Die Zeilen selbst sind ebenfalls entlang der X-Achse
> verschoben.

---

## 🔄 Periodizität und Versatz

- Die **Periodizität** in Y-Richtung beträgt `2 × l`
- Der **Versatz in X-Richtung** nimmt mit jedem Zeilenblock um `0.5 × l` zu
- Innerhalb einer Zeile wird der **Y-Versatz** zusätzlich um `0.5 × l` gesteigert (Treppeneffekt)

---

## 📤 Beispielausgabe

- CSV-Datei mit 2×2-Blöcken und steigender Verschiebung
- SVG-Datei mit treppenartiger Blockstruktur:

![Pattern 1B – schräg gestaffelt](../../res/fliesenmuster/fliesen_1b.svg)

---

## ✅ Besonderheiten

- Dynamischer Versatz erzeugt schräges Layout
- Ideal für dynamische Wand- oder Bodenoptiken
- Komplexer als [Pattern 1A](pattern1a.md) durch doppelte Verschiebung (X/Y)