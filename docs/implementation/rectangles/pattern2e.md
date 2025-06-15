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
    Gegeben: Rechteckige Fliesen mit Breite w und Höhe h
    
    Initialisiere:
        y = 0
        offset_factor = 0.0
    
    Solange y < floor_height:
        Berechne offset_x = offset_factor × w
    
        Wenn offset_x > 0:
            Platziere Teilfliese (offset_x × h) ganz links bei (0, y)
    
        Für x von offset_x bis floor_width in Schritten von w:
            Berechne tile_w = min(w, floor_width - x)
            Platziere Fliese mit Breite tile_w bei (x, y)
    
        offset_factor = (offset_factor + 0.25) mod 1.0
        y += h
    ```

---

## 📐 EBNF für Pattern 2E

```ebnf
pattern2E       = { zeile } ;
zeile           = optional_teilstück , { vollfliese } , NEWLINE ;

optional_teilstück = [ tile(0.0, y, offset_x, h, 0.0) ] ;
vollfliese      = tile(x, y, w_i, h, 0.0) ;  // w_i = w oder gekürzt am Rand

tile(x, y, w, h, angle) = "tile(w, h, x, y, 0.0)" ;

offset_x        = offset_factor × w ;
offset_factor   = 0.0 | 0.25 | 0.5 | 0.75 (zyklisch)
```

> Die Besonderheit liegt im zyklischen horizontalen Versatz der Startposition jeder Zeile – nach vier Zeilen beginnt der
> Zyklus von vorn.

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