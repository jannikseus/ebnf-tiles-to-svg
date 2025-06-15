# Pattern 2C – Dreierblockverband

Pattern 2C ist ein symmetrisch versetztes Fliesenmuster, das rechteckige Fliesen sowohl horizontal als auch vertikal
verwendet. Es basiert auf einem alternierenden Zeilenprinzip, bei dem jede zweite Zeile gespiegelt aufgebaut ist.

---

## 🧱 Beschreibung

- Fliesen sind rechteckig (`w ≠ h`)
- In geraden Zeilen:
    - Zwei horizontale Fliesen übereinander
    - Eine vertikale Fliese rechts davon (rotiert 90°)
- In ungeraden Zeilen:
    - Eine vertikale Fliese links
    - Zwei horizontale Fliesen rechts daneben

Die Zeilen sind dadurch symmetrisch verschränkt – ein versetztes, blockartiges Erscheinungsbild entsteht.

---

## 🔁 Algorithmus (Pseudocode)

??? "Pseudocode anzeigen"

    ```text
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h

    Setze:
        step_x = 1.5 * w
        step_y = 2.0 * h
        evenRow = true
    
    Für y von 0 bis Bodenhöhe in Schritten von step_y:
        Für x von 0 bis Bodenbreite in Schritten von step_x:
            Wenn evenRow:
                // Zwei horizontale Fliesen übereinander
                Platziere bei (x, y) und (x, y + h)
                // Vertikale Fliese überlappt rechts
                Platziere bei (x + 0.75 * w, y + 0.5 * h), 90°
            Sonst:
                // Vertikale Fliese leicht links versetzt
                Platziere bei (x - 0.25 * w, y + 0.5 * h), 90°
                // Zwei horizontale Fliesen rechts davon
                Platziere bei (x + 0.5 * w, y) und (x + 0.5 * w, y + h)
        Wechsel evenRow (true/false)
    ```

---

## 📐 EBNF für Pattern 2C

```ebnf
pattern2C        = { reihe } ;
reihe            = "even" , even_block | "odd" , odd_block ;

even_block       = horz_tile , horz_tile , vert_tile_right ;
odd_block        = vert_tile_left , horz_tile , horz_tile ;

horz_tile        = "tile(w, h, x, y, 0.0)" ;
vert_tile_right  = "tile(w, h, x + 0.75w, y + 0.5h, 90.0)" ;
vert_tile_left   = "tile(w, h, x - 0.25w, y + 0.5h, 90.0)" ;

```

> Die Struktur alterniert zeilenweise:

> - Gerade Zeilen starten mit horizontalen Fliesen, vertikal ergänzt rechts.
> - Ungerade Zeilen starten mit vertikaler Fliese, dann horizontale rechts
---

## 🔄 Periodizität und Struktur

- Horizontale Periodizität: `1.5 × w`
- Vertikale Periodizität: `2 × h`
- Wiederholungseinheit: **3 Fliesen pro Rasterzelle**
- Zeilen spiegeln sich strukturell → Versatz entsteht automatisch

---

## 📤 Beispielausgabe

- CSV-Datei mit Fliesenpositionen und Rotationen
- SVG-Datei zeigt das versetzte Rechteckschema:

![Pattern 2C – Versetztes Rechteckmuster](../../res/fliesenmuster/fliesen_2c.svg)

---

## ✅ Besonderheiten

- Regelmäßige Verschränkung von horizontalen und vertikalen Fliesen
- Durch einfache Regeln entsteht ein optisch komplexes Layout
- Sehr symmetrisches und vielseitiges Muster