# AeroClock

Natywny zegar C++20/Qt 6 Widgets inspirowany niezależną Web Edition. Pierwszy etap obsługuje zegar BIN, DEC, HEX, OCT i BCD, ukrywanie sekund i menu kontekstowe. Używa lokalnej strefy systemowej; kolejne funkcje opisuje ROADMAP.md.

## Budowanie i testowanie

Wymagane: CMake 3.21+, kompilator C++20 oraz Qt 6 Widgets, Qt Multimedia i Qt Test.

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/aeroclock
```

Na Windows użyj zestawu Qt i kompilatora zgodnych ze sobą, np. poprzez CMake z odpowiednim `CMAKE_PREFIX_PATH`. Oryginalny `aero_clock_v0.4.0.html` można otworzyć osobno w przeglądarce.

## Analiza Web Edition v0.4.0

Interfejs opiera się na szklistej ramce, jasnych gradientach i ciemnym panelu cyfr; oferuje motywy Windows 7, Vista, XP, 98, CRT i Frutiger. Menu zawiera zegar, stoper z okrążeniami, minutnik z dźwiękiem, konwerter BigInt, wybór zapisu, sekund, daty, strefy, motywu i koloru. Ustawienia przechowywane są w localStorage; skróty 1–4 przełączają narzędzia, F tryb skupienia. BIN ma szerokości 5/6/6, pozostałe systemy po dwie cyfry, BCD koduje każdą cyfrę dziesiętną osobnym tetradem. Stoper korzysta z monotonicznego zegara, minutnik z terminu ściennego. Warstwa webowa i jej przechowywanie ustawień pozostają niezależne od aplikacji natywnej.

## Stan prac nad v0.7.0

Dodano robocze widoki stopera, minutnika i konwertera oraz sześć palet motywów. Konwerter wykonuje arytmetykę na ciągach dziesiętnych (maksymalnie 256 znaków wejściowych) bez Boost. Ustawienia są zapisywane przez QSettings. Stoper i minutnik korzystają z QElapsedTimer; odświeżanie i alarm są obsługiwane przez timer interfejsu niezależnie od wybranego widoku. Zachowanie zegara monotonicznego podczas uśpienia zależy od systemu i użytego przez Qt zegara: nie gwarantuje się doliczania czasu uśpienia. Alarm nastąpi przy następnym odświeżeniu po wykryciu końca odliczania.

Implementacja v0.7.0 jest nieukończona: motywy stanowią uproszczone palety, skróty i tryb skupienia wymagają dalszej weryfikacji z Web Edition. Testy akceptacyjne interfejsu i skalowania pozostają do wykonania. Nie potwierdzono zachowania na Windows ani podczas uśpienia. Alarm używa syntetycznego sygnału Qt Multimedia; jego słyszalność zależy od skonfigurowanego wyjścia audio. Nie należy traktować tej wersji jako pełnej zgodności z Web Edition.

Ostatnie zmiany dodają formatowanie czasów narzędzi i okrążeń we wszystkich trybach, przycisk resetu ustawień i zatrzymywany alarm na podstawie QSoundEffect. Dostępność Qt Multimedia jest wymagana do budowania. Nie sprawdzono odtwarzania na fizycznym urządzeniu ani zachowania po zmianie zegara systemowego w rzeczywistej sesji. Różnice wizualne względem Web Edition pozostają istotne: brak efektów tła, pełnej rekonstrukcji ramki i szczegółów wszystkich kontrolek. Skalowanie wymaga dalszej weryfikacji. Pliki w `screenshots/` są zrzutami widgetów platformy offscreen, nie potwierdzają integracji Wayland.

## Testy poprawności — etap A

Do uruchomienia testów potrzebny jest również Python 3. `ctest --test-dir build --output-on-failure` uruchamia Qt Test i niezależne porównanie konwertera z Python `int`. Testy okna ustawiają tymczasowy katalog QSettings i korzystają z platformy offscreen. Obejmują m.in. zapis, odczyt i reset ustawień, niepoprawne dane, zmiany widoku, okrążenia i stan alarmu; testy modeli używają sztucznych wartości zegara monotonicznego. Strefy obejmują oba przejścia DST w Warszawie.

Etap A zakończono na podstawie testów automatycznych opisanych powyżej. Test okna używa wstrzykiwanych zegarów i licznika żądań alarmu; nie bada systemowego urządzenia audio. Testy offscreen nie zastępują późniejszej weryfikacji platformowej.

## v0.7.0 — etap B w toku

Zegar używa metryk czcionki i rozmiaru panelu do dopasowania cyfr. Testy offscreen sprawdzają sześć motywów, pięć systemów, trzy rozmiary, opcje daty i sekund oraz skale 1, 1.5 i 2; testowane są także długi BCD, tryb skupienia i zmiana motywu przy aktywnym stoperze. Porównania Web/Desktop w jednakowym rozmiarze oraz zrzuty narzędzi znajdują się w `screenshots/visual-b/`. Czas w porównaniach jest ustalony wyłącznie w trybie zrzutu; oryginalny HTML nie był zmieniany.

Etap B nie jest jeszcze gotowy do odbioru: brak pełnej weryfikacji stanów interakcji, obcinania kontrolek i długich wyników konwertera. Pozostają różnice względem Web Edition, m.in. brak pełnego efektu szkła, poświaty i linii CRT, charakterystycznych dekoracji okna oraz identycznego układu narzędzi. Zrzuty offscreen nie potwierdzają jakości renderowania na rzeczywistym ekranie HiDPI.

Aktualizacja audytu: wyniki konwertera są prezentowane w przewijanym polu tylko do odczytu, aby długie liczby pozostawały dostępne. Plansze `screenshots/visual-b/audit-themes.png` i `audit-views.png` zestawiają wcześniejsze zrzuty; widok konwertera na planszy przedstawia aktualną wersję. Testy okna offscreen używają zastępczego backendu alarmu i nie wymagają urządzenia audio; działanie rzeczywistego odtwarzania pozostaje do weryfikacji w etapie C.

## CLI i integracja

`./build/aeroclock --print --mode HEX --zone UTC` wypisuje czas bez inicjalizacji GUI. `--json` zwraca pojedynczy obiekt Waybara (`text`, `tooltip`, `class`); przykłady są w `examples/`. Parametry GUI: `--mode BIN|DEC|HEX|OCT|BCD`, `--theme win7|vista|xp|classic|crt|frutiger`, `--zone <IANA|local>`, `--view clock|stopwatch|timer|converter`. Uruchom `--help` po skrótową pomoc. Parametry są tymczasowe i same nie zapisują ustawień.

Instalacja i ograniczenia pakowania: [packaging/DISTRIBUTION.md](packaging/DISTRIBUTION.md). Zasobnik zależy od hosta pulpitu. Zawsze na wierzchu jest wyłączone w Waylandzie, gdzie decyzję o warstwach podejmuje kompozytor. Tryb pełnoekranowego zegara nie jest wygaszaczem systemowym ani blokadą ekranu. Autostart jest domyślnie wyłączony; opcja w menu zmienia wyłącznie autostart bieżącego użytkownika.
