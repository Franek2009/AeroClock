# AeroClock — 1.0.0-rc.1 w przygotowaniu

[![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE) [![CI](https://github.com/Franek2009/AeroClock/actions/workflows/build.yml/badge.svg)](https://github.com/Franek2009/AeroClock/actions/workflows/build.yml)

Repozytorium: https://github.com/Franek2009/AeroClock

![Zegar AeroClock](screenshots/visual-b/win7.png)

Natywny zegar C++20 i Qt 6 Widgets z zapisami BIN, DEC, HEX, OCT i BCD, strefami, stoperem, minutnikiem, konwerterem dużych liczb oraz sześcioma motywami. Projekt nie używa WebEngine. Niezależną Web Edition v0.4.0 można uruchomić, otwierając oryginalny `aero_clock_v0.4.0.html` w przeglądarce.

## Budowanie i testy

Wymagane: kompilator C++20, CMake 3.21+, Qt 6 Core, Widgets, Multimedia i Test oraz Python 3 do testów referencyjnych.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/aeroclock
```

Instalacja do katalogu użytkownika: `cmake --install build --prefix "$HOME/.local"`. W systemie Windows użyj zgodnych wersji Qt i MSVC oraz `cmake --build build --config Release`. Dalsze szczegóły i ograniczenia: [dystrybucja](packaging/DISTRIBUTION.md).

## Używanie

Klasyczny pasek menu oraz menu pod prawym przyciskiem myszy udostępniają ustawienia i narzędzia. Domyślnie zegar używa aktualnej strefy systemowej; wcześniej zapisane strefy pozostają bez zmian. Skróty 1–4 przełączają widoki, F włącza tryb skupienia, Escape z niego wychodzi. Autostart bieżącego użytkownika i minimalizowanie do zasobnika są opcjonalne. Reset ustawień zegara przywraca format, motyw, kolor, strefę, datę i sekundy; nie zmienia autostartu ani ustawień pulpitu i geometrii. Pełnoekranowy zegar nie jest systemowym wygaszaczem ani blokadą ekranu.

Na Waylandzie uruchom `QT_QPA_PLATFORM=wayland ./build/aeroclock`. Kompozytor steruje pozycją i warstwą okna, więc aplikacja nie wymusza pozycji ani always-on-top. Zasobnik wymaga hosta pulpitu; gdy nie jest dostępny, opcja minimalizowania do zasobnika jest wyłączona. Jeśli host zniknie po ukryciu okna, aplikacja próbuje je przywrócić.

Stoper i minutnik korzystają z zegara monotonicznego Qt, a nie zegara ściennego. Doliczanie czasu uśpienia zależy od platformy i zegara użytego przez Qt; nie jest gwarantowane. Alarm pojawia się po wykryciu końca odliczania. Rzeczywiste uśpienie oraz fizyczna słyszalność alarmu wymagają ręcznej weryfikacji.

## CLI, Waybar i Hyprland

`aeroclock --print --mode HEX --zone UTC` wypisuje czas bez inicjalizacji GUI. `--json` zwraca obiekt `text`, `tooltip`, `class` dla Waybara. Opcje GUI: `--mode BIN|DEC|HEX|OCT|BCD`, `--theme win7|vista|xp|classic|crt|frutiger`, `--zone <IANA|local>`, `--view clock|stopwatch|timer|converter`. Przykłady konfiguracji: [Waybar](examples/waybar.jsonc) i [Hyprland](examples/hyprland.conf); nie są instalowane do konfiguracji użytkownika.

## Status wydania

Własny kod i zasoby projektu są udostępnione na licencji [MIT](LICENSE). Qt oraz pozostałe zależności mają odrębne licencje — zobacz [informacje o dystrybucji](packaging/DISTRIBUTION.md). GitHub Actions przeszły na Linux i Windows; ręczny odbiór na rzeczywistym Windows i pozostałe testy platformowe pozostają otwarte. Przed publikacją przejdź [checklistę wydania](RELEASE_CHECKLIST.md) i [testy odbiorcze](ACCEPTANCE.md). Różnice wyglądu względem Web Edition są świadome; zrzuty porównawcze znajdują się w `screenshots/visual-b/`.

Testy odbiorcze Windows opisuje [WINDOWS_ACCEPTANCE.md](WINDOWS_ACCEPTANCE.md); pozostają do wykonania. Pakiet Windows nie jest dopuszczony do dystrybucji przed weryfikacją rzeczywistych zależności oraz licencji. Terminal Edition v1.1.0 jest planowana; wybór FTXUI wymaga osobnej analizy.
