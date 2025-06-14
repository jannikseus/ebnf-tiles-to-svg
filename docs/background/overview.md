# Theoretischer Überblick

In diesem Kapitel werden die grundlegenden Konzepte und Muster erläutert, auf denen das Projekt basiert. Dabei geht es
insbesondere um die geometrische Anordnung von Fliesen sowie die Definition wiederkehrender Fliesenmuster.

## 🧱 Was sind Fliesenmuster?

Ein Fliesenmuster beschreibt die systematische Anordnung gleichförmiger Fliesenelemente auf einer Fläche. In der
Architektur und im Bauwesen werden Fliesen so angeordnet, dass sie ästhetischen, funktionalen und oft auch praktischen
Regeln folgen.

Beispiele:

- Rechteckige Fliesen in einem regelmäßigen Raster
- Versetzte Fliesenreihen (ähnlich Mauerwerk)
- Periodisch wiederholte Blöcke mit definiertem Versatz

## 📐 Mathematischer Hintergrund

Fliesenmuster lassen sich als **zweidimensionale Packungsprobleme** formulieren: Wie kann man eine rechteckige Fläche
effizient mit kleineren Rechtecken (Fliesen) bedecken, unter Beachtung bestimmter Musterregeln?

Typische Parameter:

- Fliesengröße (`tile_width`, `tile_height`)
- Versatz pro Zeile oder Spalte
- Rotationswinkel (optional)
- Periodenlänge (nach wie vielen Zeilen/Spalten sich das Muster wiederholt)

## ♻️ Regelmäßigkeit und Periodizität

Die Muster im Projekt sind **periodisch**, d. h. sie wiederholen sich nach einer bestimmten Anzahl von Zeilen/Spalten.
Besonders interessant wird es, wenn sich die Muster **nicht exakt in beide Richtungen synchron wiederholen**, z. B.:

- Pattern 1A: einfache Wiederholung ohne Versatz
- Pattern 1B: Versatz in X- oder Y-Richtung nach jeder Zeile (schräger Verlauf)

## 🗂️ Musterkonfiguration als Konfiguration

Die Anwendung verwendet externe **JSON-Dateien**, um Parameter wie Fliesengröße, Bodenfläche und gewähltes Muster zu
laden.

Die Musterlogik selbst (z.B. Pattern 1A, 1B) ist **fest im Code als eigene C++-Klassen implementiert**. Die JSON-Datei
dient lediglich zur **Auswahl des Musters und Konfiguration der Parameter**.

??? "Beispielausschnitt anzeigen"

    ```json
    {
      "pattern": "1B",
      "tile_width": 30,
      "tile_height": 30,
      "floor_width": 300,
      "floor_height": 200
    }
    ```

Basierend auf "pattern": `"1B"` wird intern die entsprechende Klasse `Pattern1B` instanziiert und auf den Boden angewendet.

---
