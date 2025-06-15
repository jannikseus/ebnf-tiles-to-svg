# Pattern 2A – Rechtecke mit quadratischen Einlagen

Dieses Kapitel beschreibt Pattern 2A, ein unregelmäßig versetztes Fliesenmuster mit **rechteckigen Fliesen** und *
*wechselnder Rotation**. Die Anordnung variiert zwischen vertikalen und horizontalen Startpositionen in jeder Spalte.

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
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h
    
    Setze col_step = 0.75 × w
    Setze row_step = 3.0 × h
    Setze isVerticalStart = true
    
    Für x von 0 bis floor_width in Schritten von col_step:
        Für y von 0 bis floor_height in Schritten von row_step:
                Wenn isVerticalStart:
                    Platziere vertikale Fliese (w x h, 90° rotiert) bei:
                        (x - w/4, y + h/2)
                    Falls zu nah am rechten Rand:
                        Platziere horizontale Fliese (w/2 x h) bei (x + w/2, y)
                Sonst:
                    Platziere horizontale Fliese (w x h) bei (x + w/2, y)
                Platziere zusätzliche horizontale Fliese (w/2 x h) bei:
                    (x + w/2, y + h)
            Sonst:
                Platziere horizontale Fliese (w x h) bei:
                    (x - 0.75 × w, y + 2h)
                Platziere vertikale Fliese (w x h, 90° rotiert) bei:
                    (x, y + 1.5h)
        Wechsle Startmuster (isVerticalStart = !isVerticalStart)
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

> Diese EBNF beschreibt die zwei typischen Gruppen (Vertikalstart vs. Horizontalstart) und die Rotationslage der
> Fliesen.
> Positionierungen sind vereinfacht – du kannst sie durch konkrete x/y-Werte ergänzen, wenn du möchtest.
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