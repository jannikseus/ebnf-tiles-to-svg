# Pattern 2E – Viertelverband, abgetreppt

Pattern 2E setzt rechteckige Fliesen im sogenannten **Viertelverband**. Dabei wird jede neue Zeile um ein Viertel der
Fliesenbreite versetzt. Dieses Muster ist besonders in modernen Architekturen verbreitet und sorgt für eine rhythmische,
gleichmäßige Struktur.

---

## 🧱 Beschreibung

- Nur horizontale, rechteckige Fliesen (`w ≠ h`)
- Jede Zeile beginnt mit einem **Versatz von 0.25 × w** mehr als die vorherige
- Nach vier Zeilen wiederholt sich der horizontale Versatz (Periodizität)

Falls durch den Versatz am Anfang der Zeile eine Lücke entsteht, wird diese mit einer **Teilfliese** gefüllt.

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    offset_factor = 0.0
    for y in 0..floor_height step h:
        offset_x = offset_factor × w
    
        wenn offset_x > 0:
            platziere Teilfliese bei (0, y)
    
        for x in offset_x bis floor_width step w:
            platziere Fliese mit Breite = min(w, floor_width - x)
    
        offset_factor = (offset_factor + 0.25) mod 1.0
    ```

---

## 💡 C++-Implementierung (Auszug)


??? "C++-Auszug anzeigen"

    ```cpp
    while (y < config.floor_height) {
        const double offset_x = offset_factor * w;
    
        if (offset_x > 1e-6) {
            floor.addTile({0.0, y, offset_x, h, 0.0});
        }
    
        for (double x = offset_x; x < config.floor_width; x += w) {
            const double tile_w = std::min(w, config.floor_width - x);
            floor.addTile({x, y, tile_w, h, 0.0});
        }
    
        offset_factor = std::fmod(offset_factor + 0.25, 1.0);
        y += h;
    }
    ```

---

## 📐 EBNF für Pattern 2E

```ebnf
pattern2E       ::= row { row }
row             ::= start_tile { tile }
start_tile      ::= partial_tile | tile
tile            ::= Tile(w, h, 0)
partial_tile    ::= Tile(w × f, h, 0)  // mit f < 1.0
```

> Jede Zeile startet entweder mit einer Teilfliese oder einer normalen Fliese – abhängig vom Versatz. Das Muster
> wiederholt sich alle vier Zeilen.

---

## 🔄 Periodizität und Struktur

- Horizontale Verschiebung: je Zeile +0.25 × w
- Periodische Wiederholung nach **4 Zeilen**
- Alle Fliesen haben die gleiche Höhe, unterschiedliche Startpositionen

---

## 📤 Beispielausgabe

- CSV-Datei mit exakter Fliesenbreite (inkl. Teilfliesen am Rand)
- SVG zeigt das regelmäßige Versatzmuster:

![Pattern 2E – Viertelverband](../../res/fliesenmuster/fliesen_2e.svg)

---

## ✅ Besonderheiten

- Einfache, aber effektive Regel
- Sehr gleichmäßige Verlegung
- Teilfliesen am Zeilenbeginn bei Versatz