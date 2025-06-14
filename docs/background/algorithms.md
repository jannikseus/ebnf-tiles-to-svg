# Algorithmen der Musterplatzierung

In diesem Kapitel werden die Algorithmen erläutert, mit denen Fliesen auf der Bodenfläche platziert werden. Die Muster
sind jeweils als C++-Klassen implementiert und folgen einfachen geometrischen Regeln.

## 📌 Allgemeines Schema

Alle Pattern-Algorithmen folgen einem ähnlichen Aufbau:

1. **Initialisierung** der Bodenparameter (Fliesengröße, Bodenhöhe/Breite)
2. **Iteration über Zeilen und Spalten**
3. Platzierung von 1 oder mehreren Fliesenblöcken pro Position
4. Anwendung von Verschiebungen (Versatz) oder Wiederholungen je nach Pattern

## 🧩 Pattern 1A – Basisraster

**Beschreibung:**  
Fliesen werden lückenlos in 2×2-Blöcken platziert. Es erfolgt keine Verschiebung, keine Rotation. Jede Zeile und Spalte
ist exakt an der vorherigen ausgerichtet.

**Pseudocode:**

```text
for y in 0..floor_height step 2 * tile_length:
    for x in 0..floor_width step 2 * tile_length:
        platziere 2x2 Block bei (x, y)
```

Charakteristik:

- Vollständiges, gleichmäßiges Raster
- Keine Versätze
- Einfach zu berechnen

---

## 🌀 Pattern 1B: Diagonal versetzte Blöcke

### Beschreibung:

Wie Pattern 1A, aber jeder neue Block wird um `0.5 * tile_length` in Y-Richtung nach oben versetzt – ergibt ein
„steigendes“ diagonales Muster.

??? "Pseudocode anzeigen"

    ```python
    for row in 0..:
        shift_y = row * 0.5 * tile_length
        for col in 0..:
            x = col * 2 * tile_length
            y = row * 2 * tile_length + shift_y
            platziere 2x2 Block bei (x, y)
    ```

## 🧠 Ausblick: Formale Beschreibung (EBNF)

Die verschiedenen Patterns können alternativ auch formal beschrieben werden, z. B. mit einer EBNF-ähnlichen Grammatik.
Diese Darstellung folgt im nächsten Kapitel, wenn alle Patterns eingeführt wurden.