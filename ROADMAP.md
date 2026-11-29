# Plan rozwoju

1. **Fundament**: CMake, Qt Widgets, logika pięciu zapisów czasu i testy. Zrealizowane w pierwszym etapie.
2. Ustawienia trwałe, wybór strefy i daty, skalowanie cyfr, pełna dostępność klawiatury oraz sześć motywów i kolory.
3. Stoper oparty na zegarze monotonicznym, okrążenia i minutnik z alarmem; testy granic i pauzy.
4. Konwerter dużych liczb, walidacja BCD i testy graniczne.
5. Pełny ekran, tryb bez ramek, zasobnik, zawsze na wierzchu tam, gdzie obsługiwane, oraz wygaszacz z osobną integracją platformową.
6. Integracje Waybar/Hyprland, pakowanie i CI dla Arch Linux oraz Windows 11.

Wayland pozostawia pozycjonowanie, warstwy i część dekoracji kompozytorowi; nie należy obiecywać globalnego always-on-top ani wymuszonej pozycji okna. Zasobnik wymaga dostępnego hosta StatusNotifier. Integracje wygaszacza i Hyprlanda wymagają osobnych mechanizmów platformowych i weryfikacji na rzeczywistym środowisku. Logika czasu pozostaje niezależna od widoków, integracje odizolowane od rdzenia.

## Stan prac nad v0.7.0

Widoki narzędzi, ustawienia i motywy są zaimplementowane. Etap B został zamknięty w uzgodnionym zakresie; w C pozostaje weryfikacja akceptacyjna, w tym na docelowych platformach i rzeczywistym wyjściu audio. Zrzuty offscreen nie zastępują testów Wayland ani Windows.

## v0.7.0 — zamknięte etapy

- A — Correctness & Testing: **ukończony**. Testy obejmują referencyjne konwersje Python `int`, izolowane ustawienia, zegar, modele i widoki. Jednokrotne wyzwolenie i zatrzymanie alarmu oraz zmiana zegara ściennego są testowane przez wstrzykiwane zależności okna.
- B — Visual Polish: **zamknięty** w uzgodnionym zakresie. Wykonano skalowanie cyfr, style, porównania i podstawową kontrolę interakcji; dalsze różnice względem HTML nie blokują odbioru.
- C — Acceptance Testing: oczekuje.

## v0.8–0.9 — w toku

Dodano podstawowy zasobnik, opcję minimalizowania, warunkowe always-on-top, geometrię, pełnoekranowy zegar oraz CLI JSON/tekst. Instalacja CMake, przykłady i CI są przygotowane do weryfikacji. Pozostają: weryfikacja Wayland i Windows, ukończenie PKGBUILD oraz przegląd licencji zależności. Alarm i zachowanie podczas uśpienia nadal wymagają ręcznego potwierdzenia. Nie jest to jeszcze wydanie gotowe do publikacji.

## 1.0.0-rc.1 — przygotowanie

Poprawki po audycie RC scalono w PR #1; pasek menu i systemową strefę domyślną scalono w PR #2. Przed publikacją pozostają suma pakietu, audyt licencji zależności oraz ręczne testy Windows, Waylanda, alarmu i uśpienia. Dystrybucja paczki Windows pozostaje zablokowana. Szczegóły w RELEASE_CHECKLIST.md.

## v1.1.0 — Terminal Edition (plan)

Projekt odrębnej edycji terminalowej; implementacja nie została rozpoczęta.

## Dystrybucja RC — gałąź przygotowawcza

Windows: sprawdzenie manifestu podłączone do katalogu pakowania; audyt rzeczywistych binariów, źródeł i licencji oraz zatwierdzenie pozostają otwarte. Linux: lokalny PKGBUILD jest weryfikowany bez publikacji w AUR. Terminal Edition v1.1.0 pozostaje planem; FTXUI wymaga odrębnej analizy zależności i licencji.

Weryfikacja pakowania: aktualny lokalny PKGBUILD zbudowano bez `--nodeps` i przetestowano instalację/odinstalowanie w katalogu z kopią bazy pacmana; czysty chroot i GUI pozostają do sprawdzenia. Workflow porównuje warianty Windows wyłącznie gdy dostępna jest odpowiednia opcja narzędzia; audyt licencji i fizyczny test dźwięku pozostają otwarte.
