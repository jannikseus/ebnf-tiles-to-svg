# Voraussetzungen

Dieses Kapitel beschreibt die technischen und organisatorischen Voraussetzungen für das Fliesenprojekt sowie die
verwendeten Tools und Bibliotheken.

## ⚙️ Technische Umgebung (bei der Entwicklung)

| Komponente             | Version / Bemerkung                                   |
|------------------------|-------------------------------------------------------|
| **Programmiersprache** | C++ (**Standard: C++17**)                             |
| **Compiler**           | Clang (über CLion)                                    |
| **Build-System**       | CMake (CMakeLists.txt projektspezifisch konfiguriert) |
| **IDE**                | CLion                                                 |
| **Codeanalyse**        | Clang-Tidy (integriert über CLion)                    |
| **Betriebssystem**     | Windows 11                                            |

> 💡 Die Nutzung von C++17 ermöglicht moderne Sprachfeatures wie strukturierte Bindungen, `if constexpr`, `std::optional`
> etc., was die Lesbarkeit und Wartbarkeit des Codes verbessert.

## 📚 Verwendete Bibliotheken

| Zweck                        | Bibliothek                                                                                      |
|------------------------------|-------------------------------------------------------------------------------------------------|
| **Konfigurations-Import**    | [`nlohmann/json`](https://github.com/nlohmann/json) – zum Einlesen der JSON-Konfigurationsdatei |
| **SVG-Ausgabe**              | Manuell über `std::ofstream`                                                                    |
| **CSV-Ausgabe**              | Manuell über `std::ofstream`                                                                    |
| **Mathematische Funktionen** | `<cmath>` (`std::round`, `std::floor`, etc.)                                                    |

> ✅ Die einzige externe Abhängigkeit ist `nlohmann/json`, welche als Header-only-Bibliothek eingebunden ist. Alle
> weiteren Funktionen sind eigenständig implementiert.
