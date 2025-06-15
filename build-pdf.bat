@echo off
REM Stelle sicher, dass pandoc installiert ist und im PATH liegt

REM Name der Zieldatei
set OUTPUT=dokumentation.pdf

REM PDF erzeugen aus allen relevanten Markdown-Dateien (geordnet)
pandoc -s ^
  docs/index.md ^
  docs/prerequisites.md ^
  docs/background/overview.md ^
  docs/background/algorithms.md ^
  docs/implementation/overview.md ^
  docs/implementation/minimal_example.md ^
  docs/implementation/squares/pattern1a.md ^
  docs/implementation/squares/pattern1b.md ^
  docs/implementation/squares/pattern1d.md ^
  docs/implementation/rectangles/pattern2a.md ^
  docs/implementation/rectangles/pattern2b.md ^
  docs/implementation/rectangles/pattern2c.md ^
  docs/implementation/rectangles/pattern2d.md ^
  docs/implementation/rectangles/pattern2e.md ^
  docs/implementation/rectangles/pattern2f.md ^
  docs/output.md ^
  docs/use-cases.md ^
  docs/architecture.md ^
  docs/literature.md ^
  docs/glossary.md ^
  -o %OUTPUT% --resource-path=docs --toc --pdf-engine=xelatex -V geometry:margin=2.5cm

echo.
echo ===> PDF erfolgreich erstellt: %OUTPUT%
pause
