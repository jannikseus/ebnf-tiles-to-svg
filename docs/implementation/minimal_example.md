# Minimales Beispiel: Vollständiges Quadrat-Raster

Dieses Kapitel beschreibt das einfachste mögliche Fliesenmuster: ein lückenloses Quadrat-Raster ohne Versatz, Rotation
oder Blockbildung. Es dient als Einstieg und Grundlage für alle komplexeren Patterns.

---

## 🧱 Beschreibung

Bei diesem Beispiel wird die Bodenfläche systematisch mit gleich großen Fliesen ausgefüllt, ohne jeglichen Versatz oder
Rotation.

Die Fliesen werden zeilenweise von oben nach unten und innerhalb jeder Zeile von links nach rechts angeordnet:

```text
[ ][ ][ ]
[ ][ ][ ]
[ ][ ][ ]
```

- Alle Fliesen haben die gleiche Größe (`tile_width × tile_height`)
- Die Fläche wird vollständig abgedeckt, solange die Fliese vollständig in die Fläche passt

---

## 🧠 Algorithmus (Pseudocode)

```text
for y from 0 to floor_height step tile_height:
    for x from 0 to floor_width step tile_width:
        if (x + tile_width ≤ floor_width) and (y + tile_height ≤ floor_height):
            addTile(x, y, tile_width, tile_height, rotation = 0)
```

---

## 💡 Implementierungsbeispiel (C++)

```cpp
double x = 0;
double y = 0;

while (y + tile_height <= floor_height) {
    x = 0;
    while (x + tile_width <= floor_width) {
        floor.addTile({x, y, tile_width, tile_height, 0.0});
        x += tile_width;
    }
    y += tile_height;
}
```

---

## 📤 Ausgabe

Die Ausgabe besteht aus:

- einer **CSV-Datei**, z. B.:

```
x,y,width,height,rotation
0,0,30,30,0
30,0,30,30,0
...
```

- einer **SVG-Datei**, die das Flächenraster visuell darstellt

![SVG-Fliesenmuster](../res/fliesenmuster/fliesen_minimal.svg)
---

## ✅ Fazit

Dieses Minimalbeispiel zeigt:

- Wie Fliesen mit festen Maßen platziert werden
- Wie die Bodenfläche systematisch durchlaufen wird
- Wie ohne komplexe Pattern-Logik eine einfache Ausgabe entsteht

Es dient als stabile Basis für alle komplexeren Verlegemuster (siehe [Implementierung](../implementation/squares/pattern1a.md)).