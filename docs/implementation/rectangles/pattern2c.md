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
    evenRow = true
    for y in 0..floor_height step 2 × h:
        for x in 0..floor_width step 1.5 × w:
            if evenRow:
                platziere 2 horizontale Fliesen (übereinander)
                platziere 1 vertikale Fliese rechts (rotiert 90°)
            else:
                platziere 1 vertikale Fliese links (rotiert 90°)
                platziere 2 horizontale Fliesen rechts
        evenRow = !evenRow
    ```

---

## 💡 C++-Implementierung (Auszug)


??? "C++-Auszug anzeigen"

    ```cpp
    for (double y = 0; y < config.floor_height; y += step_y) {
        for (double x = 0; x < config.floor_width; x += step_x) {
            if (evenRow) {
                floor.addTile({x, y, w, h, 0.0});
                floor.addTile({x, y + h, w, h, 0.0});
                floor.addTile({x + 0.75 * w, y + 0.5 * h, w, h, 90.0});
            } else {
                floor.addTile({x - 0.25 * w, y + 0.5 * h, w, h, 90.0});
                floor.addTile({x + 0.5 * w, y, w, h, 0.0});
                floor.addTile({x + 0.5 * w, y + h, w, h, 0.0});
            }
        }
        evenRow = !evenRow;
    }
    ```

---

## 📐 EBNF für Pattern 2C

```ebnf
pattern2C     ::= row { row }
row           ::= even | odd
even          ::= hori_pair vert
odd           ::= vert hori_pair
hori_pair     ::= tile_r(0) tile_r(0)
vert          ::= tile_r(90)
tile_r(angle) ::= 'Tile(w, h, angle)'
```

> Die EBNF zeigt das zweizeilige Wechselschema: Zeilen wechseln zwischen `horizontal+vertikal` und
`vertikal+horizontal`.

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