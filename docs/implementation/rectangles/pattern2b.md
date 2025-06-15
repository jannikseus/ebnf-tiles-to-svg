# Pattern 2B – Blockparkett

Pattern 2B kombiniert **rechteckige Fliesen** mit einem systematischen Wechsel aus vertikaler und horizontaler
Ausrichtung. Das Muster wirkt dabei rasterartig, aber aufgelockert durch die abwechselnde Rotationslogik.

---

## 🧱 Beschreibung

- Verwendet nur rechteckige Fliesen (`w ≠ h`)
- Jeder Abschnitt (2×2-Fliesenblock) enthält entweder:
    - zwei vertikal platzierte, um 90° rotierte Fliesen, oder
    - zwei horizontal platzierte Fliesen

Die Orientierung wechselt **innerhalb jeder Zeile** und **zwischen den Zeilen**, was ein Schachbrett-ähnliches
Wechselmuster ergibt.

---

## 🔁 Algorithmus (Pseudocode)

??? "Pseudocode anzeigen"

    ```text
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h
    
    Setze:
        x_offset = w / 4
        step_x = w
        step_y = 2 * h
        verticalTile = true
        
    Für y von 0 bis Bodenhöhe in Schritten von step_y:
        Für x von 0 bis Bodenbreite in Schritten von step_x:
            Wenn verticalTile:
                Platziere zwei vertikale Fliesen (w x h, 90° rotiert) bei:
                    (x - x_offset, y + h/2)
                    (x - x_offset + h, y + h/2)
                verticalTile = false
            Sonst:
                Platziere zwei horizontale Fliesen (w x h) bei:
                    (x, y)
                    (x, y + h)
                verticalTile = true
        Am Ende jeder Zeile: verticalTile umkehren
    ```

---

## 📐 EBNF für Pattern 2B

```ebnf
pattern2B       = { zeile } ;
zeile           = { fliesenpaar }, NEWLINE ;
fliesenpaar     = vertical_pair | horizontal_pair ;

vertical_pair   = tile(90, x1, y), tile(90, x2, y) ;
horizontal_pair = tile(0, x, y), tile(0, x, y+h) ;

tile(angle, x, y) = "tile(w, h, x, y, angle)" ;
```

> Die Fliesen werden paarweise platziert:
> In einer Zeile alternieren vertikale und horizontale Paare,
> und die Startausrichtung kippt von Zeile zu Zeile.

---

## 🔄 Periodizität und Blockstruktur

- Horizontale Periodizität: `w`
- Vertikale Periodizität: `2 × h`
- Wiederholungseinheit: **2 Fliesen**
- Wechsel nach jedem Paar → "Zickzack"-Effekt

---

## 📤 Beispielausgabe

- CSV-Datei mit Position und Rotation je Fliese
- SVG-Visualisierung des Wechselschemas:

![Pattern 2B – Wechselmuster](../../res/fliesenmuster/fliesen_2b.svg)

---

## ✅ Besonderheiten

- Klare, wiederholbare Logik mit einfachem Aufbau
- Sehr strukturierter Look durch regelmäßigen Wechsel
- Geringe Komplexität bei hoher optischer Wirkung