# Glossary

Dieses Glossar enthält wichtige Begriffe, die im Kontext des Fliesenprojekts verwendet werden.

---

### 🧱 Block

Ein **Block** bezeichnet eine logische Gruppierung von mehreren Fliesen, die gemeinsam platziert werden – z. B. ein
2×2-Raster aus vier Einzelfliesen. Viele Patterns bauen wiederholt solche Blöcke in regelmäßigen Abständen auf.

---

### 🧩 Pattern

Ein **Pattern** beschreibt die Regel oder den Algorithmus, mit dem Fliesen auf einer Fläche platziert werden.  
Beispiele:

- Pattern 1A: gleichmäßige 2×2-Blöcke ohne Versatz
- Pattern 1B: 2×2-Blöcke mit vertikalem Versatz

Patterns sind im Code als Klassen implementiert, die von einer gemeinsamen Schnittstelle `Pattern` erben.

---

### 🟫 Tile

Eine **Tile** ist eine einzelne Fliese mit folgenden Attributen:

- Position `(x, y)`
- Breite, Höhe
- Rotation (in Grad, optional)

Tiles werden im Objekt `Floor` gesammelt.

---

### ↔ Versatz (Offset)

Ein **Versatz** ist eine bewusste Verschiebung von Blöcken in X- oder Y-Richtung, um z. B. ein versetztes oder
diagonales Muster zu erzeugen.  
Beispiel: Pattern 1B verschiebt jeden Block um `0.5 × tile_length` nach oben.

---

### 📐 Bounding

Ein **Bounding**-Check prüft, ob eine Fliese innerhalb der definierten Bodenfläche liegt, bevor sie hinzugefügt wird.  
Dies verhindert, dass z. B. überstehende Teile außerhalb der Bodenfläche gezeichnet oder exportiert werden.

---

### 🔄 Periodizität

Viele Muster wiederholen sich nach einer bestimmten Anzahl von Zeilen oder Blöcken. Diese Regelmäßigkeit wird als *
*Periodizität** bezeichnet.

---

### 🧮 Floor

Die zentrale Datenstruktur, in der alle Tiles gespeichert werden. Sie kennt die Dimensionen des Bodens (Breite, Höhe)
und bietet Exportfunktionen wie `writeCsv()` und `writeSvg()`, um sozusagen den gesamten Boden zu "exportieren".

---