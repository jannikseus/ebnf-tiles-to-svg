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
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h
    
    Initialisiere:
      y = 0
      shift = false
      shift_offset = 0.75 × w
      
    Solange y < floor_height:
      offset_x = (shift) ? shift_offset : w

    Wenn offset_x > 0:
        Platziere Teilfliese bei (0, y) mit Breite offset_x

    Für x von offset_x bis floor_width in Schritten von w:
        Berechne width = min(w, floor_width - x)
        Platziere Fliese bei (x, y) mit Breite width

    shift = !shift
    y += h
    ```

---

## 📐 EBNF für Pattern 2F

```ebnf
pattern2F       = { zeile } ;
zeile           = start_tile , { vollfliese } , NEWLINE ;

start_tile      = tile(0.0, y, offset_x, h, 0.0) ;
vollfliese      = tile(x, y, w_i, h, 0.0) ;  // w_i = w oder gekürzt

offset_x        = w | 0.75w ;                // Wechselt jede Zeile
tile(x, y, w, h, angle) = "tile(w, h, x, y, 0.0)" ;
```

> Jede Zeile beginnt abwechselnd mit einem Versatz von w bzw. 0.75w.
> Das erzeugt ein leicht zickzackförmiges Muster mit Teilfliese am linken Rand.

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