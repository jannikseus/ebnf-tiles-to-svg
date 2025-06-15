# Pattern 1A – Flechtmuster

Dieses Kapitel beschreibt das sogenannte „Flechtmuster“, das als Pattern 1A im Projekt implementiert ist. Es besteht aus
einer Mischung von großen und kleinen quadratischen Fliesen, die in einem wiederkehrenden 3×3-Raster angeordnet werden.

---

## 🧱 Beschreibung

Pattern 1A basiert auf der Platzierung von:

- **9 großen Fliesen** (volle Kantenlänge `l × l`)
- **4 kleinen Fliesen** (halbe Kantenlänge `0.5l × 0.5l`)

pro Rasterblock. Dieses Muster erzeugt eine flechtartige Struktur mit zentralen Lücken, in denen kleinere Fliesen
eingebettet sind. Das Raster wiederholt sich in X- und Y-Richtung alle `3 × l`.

---

## 🔁 Algorithmus (Pseudocode)

??? "Pseudocode anzeigen"

    ```text
    Gegeben: Fliesenlänge l, Halbe Länge h = l / 2

    Für y von 0 bis Bodenhöhe in Schritten von 3 * l:
        Für x von 0 bis Bodenbreite in Schritten von 3 * l:
            Platziere große Fliesen (mit Kantenlänge l), zentriert um:
                (x - h, y - h), (x + l, y), (x, y + h),
                (x - h, y + 1.5l), (x + l, y + l), (x + 2l, y + h),
                (x + h, y + 2l), (x + 1.5l, y + 2l), (x + l, y + 3l)
            Platziere kleine Fliesen (mit Kantenlänge 0.5l) an:
                (x + h, y), (x + 2l, y), (x + h, y + 1.5l), (x + 2l, y + 1.5l)
    ```

---

## 📐 EBNF für Pattern 1A

```ebnf
pattern1A     = { rasterblock } ;
rasterblock   = position , big_tiles , small_tiles ;
position      = "at", "x =", number , "y =", number ;
big_tiles     = 9 * big_tile ;
small_tiles   = 4 * small_tile ;
big_tile      = "tile(l, l, x, y)" ;
small_tile    = "tile(0.5l, 0.5l, x, y)" ;

```

> Diese EBNF-ähnliche Darstellung veranschaulicht den periodischen Aufbau eines Blocks, der aus 9 großen und 4 kleinen
> Fliesen besteht.

---

## 🔄 Periodizität und Blockstruktur

Pattern 1A ist **periodisch** – jeder Block hat die Größe `3 × l` in X- und Y-Richtung.  
Ein **Block** besteht aus exakt **13 Fliesen**:

- 9 große (`l × l`)
- 4 kleine (`0.5l × 0.5l`)

Die Wiederholung erfolgt rasterweise:

- Horizontal: `x += 3 * l`
- Vertikal: `y += 3 * l`

---

## 📤 Ausgabe

- CSV-Datei mit allen Fliesenpositionen
- SVG-Datei mit grafischer Darstellung:

![Pattern 1A – Flechtmuster](../../res/fliesenmuster/fliesen_1a.svg)

---

## ✅ Besonderheiten

- Dieses Pattern erzeugt ein visuell ansprechendes, asymmetrisches Raster
- Es kombiniert unterschiedlich große Fliesen
- Begrenzungen durch Floor-Abmessungen werden automatisch berücksichtigt und nicht zu viele Fliesen generiert