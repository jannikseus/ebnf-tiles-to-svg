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
    Gegeben: Fliesenlänge l, halbe Länge h = l / 2
    
    Setze block_index = 0
    Für y von 0 bis Bodenhöhe in Schritten von 2 * l:
        Berechne shift_x = block_index * 0.5 * l
    
        // Linker Rand
        Setze shift_y_edge = -0.5 * l
        Setze x_edge = -2 * l
        Solange (x_edge + shift_x + 2 * l) ≥ 0:
            Platziere 2x2 große Fliesen bei:
                (x_edge + shift_x, y - shift_y_edge)
                (x_edge + shift_x + l, y - shift_y_edge)
                (x_edge + shift_x, y + l - shift_y_edge)
                (x_edge + shift_x + l, y + l - shift_y_edge)
            Falls Platz:
                Platziere kleine Fliese (0.5 x 0.5) bei:
                    (x_edge + shift_x + 2l, y - shift_y_edge + 1.5l)
            shift_y_edge -= 0.5 * l
            x_edge -= 2 * l
    
        // Hauptbereich
        Setze shift_y = 0
        Für x von 0 bis Bodenbreite - shift_x in Schritten von 2 * l:
            Platziere 2x2 große Fliesen bei:
                (x + shift_x, y - shift_y)
                (x + shift_x + l, y - shift_y)
                (x + shift_x, y + l - shift_y)
                (x + shift_x + l, y + l - shift_y)
            Falls Platz:
                Platziere kleine Fliese bei:
                    (x + shift_x + 2l, y - shift_y + 1.5l)
            shift_y += 0.5 * l
    
        block_index += 1
    ```

---

## 📐 EBNF für Pattern 1B

```ebnf
pattern1B     = { block_row } ;
block_row     = "row", index , shift_x , [ left_edge_blocks ] , { core_block } ;

index         = integer ;
shift_x       = "shift_x =", float ;
left_edge_blocks = { shifted_block_left } ;
core_block    = shifted_block_core ;

shifted_block_left  = "block @", x , y , "shifted_y =", float , [ small_tile ] ;
shifted_block_core  = "block @", x , y , "shifted_y =", float , [ small_tile ] ;

small_tile    = "tile(0.5l, 0.5l, x, y)" ;
x             = float ;
y             = float ;
```

> Diese EBNF beschreibt die Anordnung von Blockreihen mit X-Shift und Y-Verschiebung.
> Die Blöcke bestehen aus je 4 großen Fliesen und einer kleinen Fliese.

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