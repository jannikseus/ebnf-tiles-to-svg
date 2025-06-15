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
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h
    
    Setze:
        step = 4 × h
    
    Für y von 0 bis Bodenhöhe in Schritten von step:
        Für x von 0 bis floor_width - step + 4 × w in Schritten von step:
            // 1. Zeile
            Platziere horizontale Fliese bei (x, y)
            Platziere vertikale Fliese bei (x + 0.75w, y - 0.5h), 90°
    
            // 2. Zeile
            Platziere horizontale Fliese bei (x + 0.5w, y + h)
            Platziere vertikale Fliese bei (x + 1.25w, y + 0.5h), 90°
    
            // 3. Zeile
            Platziere vertikale Fliese bei (x - 0.25w, y + 1.5h), 90°
            Platziere horizontale Fliese bei (x + w, y + 2h)
    
            // 4. Zeile
            Platziere horizontale Fliese bei (x - 0.5w, y + 3h)
            Platziere vertikale Fliese bei (x + 0.25w, y + 2.5h), 90°

    ```

---

## 📐 EBNF für Pattern 2D

```ebnf
pattern2D       = { block } ;
block           = row1 , row2 , row3 , row4 ;

row1            = tile(0.0, x, y), tile(90.0, x + 0.75w, y - 0.5h) ;
row2            = tile(0.0, x + 0.5w, y + h), tile(90.0, x + 1.25w, y + 0.5h) ;
row3            = tile(90.0, x - 0.25w, y + 1.5h), tile(0.0, x + w, y + 2h) ;
row4            = tile(0.0, x - 0.5w, y + 3h), tile(90.0, x + 0.25w, y + 2.5h) ;

tile(angle, x, y) = "tile(w, h, x, y, angle)" ;
```

> Die Struktur ist periodisch in 4 Zeilen organisiert, wobei sich horizontale und vertikale Fliesen in einer
> Wellenbewegung abwechseln.
> Die Positionen sind fein versetzt, was dem Muster einen fließenden, rhythmischen Charakter verleiht.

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