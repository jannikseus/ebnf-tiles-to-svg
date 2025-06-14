# Pattern 2F – Viertelverband

Pattern 2F erzeugt ein einfaches, aber wirkungsvolles Fliesenmuster durch **abwechselnden Zeilenversatz**. Es handelt
sich um einen klassischen **Viertelverband**, bei dem jede zweite Zeile um 0.75 × Fliesenbreite nach rechts verschoben
ist.

---

## 🧱 Beschreibung

- Rechteckige Fliesen (`w ≠ h`)
- Jede zweite Zeile ist horizontal versetzt (`0.75 × w`)
- Am Anfang versetzter Zeilen wird ggf. eine **Teilfliese** eingefügt
- Innerhalb einer Zeile werden normale Fliesen mit voller Breite (`w`) verwendet – letzter Fliesenrand kann
  abgeschnitten sein

---

## 🔁 Algorithmus (Pseudocode)


??? "Pseudocode anzeigen"

    ```text
    shift = false
    for y in 0..floor_height step h:
        offset_x = shift ? 0.75 × w : w
    
        wenn offset_x > 0:
            platziere Teilfliese bei (0, y)
    
        for x in offset_x bis floor_width step w:
            platziere Fliese mit Breite = min(w, floor_width - x)
    
        shift = !shift
    ```

---

## 💡 C++-Implementierung (Auszug)


??? "C++-Auszug anzeigen"

    ```cpp
    while (y < config.floor_height) {
        const double offset_x = shift ? shift_offset : w;
    
        if (offset_x > 1e-6) {
            floor.addTile({0.0, y, offset_x, h, 0.0});
        }
    
        for (double x = offset_x; x < config.floor_width; x += w) {
            const double width = std::min(w, config.floor_width - x);
            floor.addTile({x, y, width, h, 0.0});
        }
    
        shift = !shift;
        y += h;
    }
    ```

---

## 📐 EBNF für Pattern 2F

```ebnf
pattern2F       ::= row { row }
row             ::= shifted_row | unshifted_row
shifted_row     ::= partial_tile { tile }
unshifted_row   ::= tile { tile }
tile            ::= Tile(w, h, 0)
partial_tile    ::= Tile(f × w, h, 0) // f < 1.0
```

> Jede zweite Zeile beginnt mit einer Teilfliese zur Kompensation des horizontalen Versatzes. Danach folgt reguläre
> Fliesenverlegung.

---

## 🔄 Periodizität und Struktur

- Periodizität: **alle 2 Zeilen**
- Horizontaler Versatz in jeder zweiten Zeile: `0.75 × w`
- Kombination aus vollständigen und abgeschnittenen Fliesen

---

## 📤 Beispielausgabe

- CSV-Datei mit abwechselnden Startpunkten
- SVG zeigt den typischen Halbverband mit Teilfliesen:

![Pattern 2F – Halbversetzter Verband](../../res/fliesenmuster/fliesen_2f.svg)

---

## ✅ Besonderheiten

- Einfaches, bewährtes Muster in Wand- und Bodenverlegung
- Periodischer Zeilenversatz erzeugt Dynamik
- Teilfliesen an Zeilenanfängen bei Versatz notwendig