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
    Gegeben: Fliesenlänge l, Offset o = 0.5 * l, Halbe Fliesenlänge h = l / 2
    
    Erste Zeile (y = 0):
        Für jede Spalte col (x = col * l):
              Platziere große Fliese (l x l) bei (x, 0)
              Falls col % 5 ∈ {0,1,2}:
                    Platziere kleine Fliese (0.5 x 0.5) leicht versetzt oberhalb
            
    Erste Spalte (x = 0), ab Zeile 1:
        Für jede Zeile row (y = row * l):
              Platziere große Fliese (l x l) bei (0, y)
              Falls row % 5 ∈ {0,1,3,4}:
                  Platziere kleine Fliese leicht rechts davon
    
    Innerer Bereich (Blöcke à 5x5 Tiles):
    Für jede Block-Zeile (row += 5) und Block-Spalte (col += 5):
    Berechne baseX, baseY = col * l, row * l
    
       Für jedes (dx, dy) aus patternOffsets:
           Setze x = baseX + dx, y = baseY + dy
           Wenn innerhalb der Fläche:
               Platziere große Fliese (ggf. gekürzt bei Rändern)
               Falls volle Fliese:
                   Platziere kleine Fliese direkt rechts davon
    ```

---

## 📐 EBNF für Pattern 1D

```ebnf
pattern1D        = edge_rows , edge_cols , { block } ;

edge_rows        = { edge_col_tile } ;
edge_cols        = { edge_row_tile } ;

edge_col_tile    = "tile(l,l,x,0)" , [ small_tile_above ] ;
edge_row_tile    = "tile(l,l,0,y)" , [ small_tile_right ] ;

block            = "block @", baseX , baseY , { tile_with_offset } ;

tile_with_offset = big_tile , [ small_tile_right ] ;

big_tile         = "tile(l,h,x,y)" ;
small_tile_above = "tile(0.5l,0.5l,x,y+)" ;
small_tile_right = "tile(0.5l,0.5l,x+l,y+h)" ;

baseX            = float ;
baseY            = float ;
x, y             = float ;
```

> Diese Spezifikation erfasst die Initialreihen und die wiederholte Struktur im inneren Bereich mit Fliesenplatzierung
> inklusive Kürzung und angrenzender kleiner Fliese.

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