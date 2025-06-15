# Architektur der Anwendung

Dieses Kapitel beschreibt die Softwarearchitektur der Fliesenanwendung, einschließlich des modularen Aufbaus, zentraler
Komponenten und der Interaktion zwischen ihnen. Ziel ist es, die Wartbarkeit, Erweiterbarkeit und Wiederverwendbarkeit
der Software zu fördern.

---

## 🧱 Modularer Aufbau

Die Anwendung ist in folgende Hauptkomponenten untergliedert:

| Modul                          | Aufgabe                                                           |
|--------------------------------|-------------------------------------------------------------------|
| `main.cpp`                     | Einstiegspunkt, steuert Konfigurationsladevorgang und Pattern     |
| `Config`                       | Liest JSON-Konfiguration, stellt Parameter bereit, erzeugt Config |
| `Floor`                        | Verwalter der Bodenfläche, enthält alle platzierten Fliesen       |
| `Tile`                         | Repräsentiert eine einzelne Fliese mit Position, Größe, Rotation  |
| `Pattern`                      | Abstrakte Factory Schnittstelle für Musterklassen                 |
| `PatternX`                     | Konkrete Implementierungen (z.B. Pattern1A, Pattern2C, …)         |
| `Floor::writeCsv` / `writeSvg` | Exportieren das Ergebnis als CSV- bzw. SVG-Datei                  |

---

## 🏭 Factory Pattern

Die Erstellung von Objekten erfolgt über ein (Abstract) Factory-Pattern:

| Objekt    | Fabrikmethode                  | Rückgabetyp | Beschreibung                                            |
|-----------|--------------------------------|-------------|---------------------------------------------------------|
| `Pattern` | `static Pattern::create(...)`  | `Pattern*`  | Gibt ein konkretes `PatternX` zurück (z.B. `Pattern1B`) |
| `Config`  | `static Config::fromJson(...)` | `Config`    | Erzeugt ein konfiguriertes Objekt aus einer JSON-Datei  |

**Vorteile:**

- Gute Erweiterbarkeit
- Geringe Kopplung zwischen `main` und konkreten Implementierungen
- Austauschbarkeit der Logik durch Konfigurationswerte

> 🔎 Hinweis: Eine separate `PatternFactory`-Klasse existiert nicht, die Factory-Logik ist direkt in `Pattern`
> eingebettet.

---

## 🧩 UML-Diagramm

Das folgende Klassendiagramm zeigt die wichtigsten Beziehungen zwischen den zentralen Klassen:

![UML-Diagramm](res/uml/uml_fliesen.png)

---

## 📤 Exportstruktur

Die Klasse `Floor` enthält Methoden zum Export der Ergebnisdaten:

- `writeCsv(...)`: Schreibt alle Fliesen mit `x`, `y`, `width`, `height`, `rotation` in eine Datei
- `writeSvg(...)`: Erzeugt eine grafische Visualisierung des Fliesenplans

Die Ausgabeformate sind unabhängig vom jeweils verwendeten Pattern.

---

## 🧠 Erweiterbarkeit

Neue Patterns lassen sich hinzufügen durch:

1. Ableitung einer Klasse von `Pattern`
2. Implementierung der `apply()`-Methode
3. Registrierung im `Pattern::create(...)`-Mechanismus

Die bestehenden Komponenten bleiben dabei unverändert – das ist ein zentrales Merkmal der eingesetzten Architektur.

---

## 📌 Fazit

Die Software folgt einem **modularen, objektorientierten Entwurf**, bei dem jedes Pattern kapselbar und austauschbar
ist. Durch die Trennung von Konfiguration, Logik und Ausgabe ist die Anwendung klar strukturiert und einfach zu
erweitern.

## 📝 Weiterführende Informationen
Abstract Factory Pattern: [Refactoring-Guru](https://refactoring.guru/design-patterns/abstract-factory)