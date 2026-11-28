# Mapa kodu

- `aero_clock_v0.4.0.html` — niezależna Web Edition, oryginalny plik.
- `src/clock.*` — formatowanie czasu i konwersja strefy bez zależności od interfejsu.
- `src/window.*`, `src/main.cpp` — natywny interfejs Qt Widgets i uruchamianie.
- `tests/clock_tests.cpp` — testy logiki Qt Test; `CMakeLists.txt` — cele i CTest.
- `src/tools.*` — niezależne modele stopera, minutnika i konwerter liczb o dowolnej precyzji.
- `src/themes.*` — palety i style interfejsu; `tests/tools_tests.cpp` — testy modeli.
- `tests/converter_driver.cpp`, `tests/converter_reference.py` — porównanie konwertera z Python `int`.
- `tests/window_tests.cpp` — izolowane ustawienia i testy integracyjne okna offscreen.
- `src/clockdisplay.*` — skalowanie tekstu zegara według metryk i rozmiaru panelu.
- `src/cli.*` — analiza parametrów i format wyjścia CLI/Waybar bez GUI.
- `packaging/`, `examples/`, `.github/workflows/` — instalacja, przykłady i CI.
- `src/autostart.*` — zapis wpisu autostartu Linux; `RELEASE_CHECKLIST.md` — warunki publikacji.
