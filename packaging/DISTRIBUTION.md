# Budowanie i dystrybucja

Lokalny test instalacji: `cmake --install build --prefix "$PWD/build/install-test"`. Instalacja użytkownika: `cmake --install build --prefix "$HOME/.local"`. Wayland wymaga wtyczki platformowej Qt Wayland, hosta zasobnika dla ikony oraz dostępnego backendu dźwięku.

`PKGBUILD` buduje bieżące lokalne drzewo źródeł i nie zawiera fikcyjnego URL ani sumy. Nie jest recepturą do AUR: przed wydaniem wymagane są wersjonowane archiwum i zweryfikowana suma źródeł. Repozytorium: https://github.com/Franek2009/AeroClock.

Windows: zbudować Release, uruchomić `windeployqt --release --no-translations` na exe i spakować wynik. Workflow skompilował i przetestował aplikację oraz utworzył archiwum na runnerze Windows; uruchomienie na fizycznym Windows pozostaje niezweryfikowane. Artefakt nie jest jeszcze kompletnym pakietem wydawniczym.

## Licencje i zależności

Własny kod AeroClock i własne zasoby projektu są udostępnione na licencji MIT (zob. `LICENSE`). Licencja ta nie zastępuje licencji zależności ani nie obejmuje cudzych zasobów. Qt 6 (Core, Gui, Widgets, Network, Multimedia, pluginy platformowe i multimedialne) jest oferowane na warunkach komercyjnych oraz zależnie od komponentu LGPL/GPL; sprawdzić dokładny zestaw, wersje i licencje. Dynamiczne dołączenie nie usuwa obowiązków LGPL: należy dołączyć właściwe informacje i teksty oraz zapewnić spełnienie warunków wymiany biblioteki. FFmpeg, jeśli dołączony przez backend Qt, oraz jego kodeki mają licencje zależne od konfiguracji (LGPL/GPL i licencje komponentów); wymagana jest inspekcja rzeczywistych binariów. Inne biblioteki systemowe i tranzytywne mają własne licencje; pełny wykaz dla każdej paczki musi być sporządzony po zbudowaniu artefaktu. Nie jest to opinia prawna ani zatwierdzony audyt dystrybucji.

W lokalnej kompilacji Arch `ldd` wskazuje bezpośrednio m.in. Qt6 Widgets, Multimedia, Gui, Network i Core, libstdc++, glibc, OpenGL i GLX. Pośrednio ładowane są m.in. Qt DBus, PulseAudio, X11, fontconfig, ICU i biblioteki sieciowe; pluginy wybierane dynamicznie przez Qt nie muszą pojawić się w `ldd`. Ostateczny zestaw Windows/Linux należy sprawdzić osobno wraz z ich licencjami.

## Zasoby

Ikona SVG została narysowana na potrzeby projektu. Zrzuty przedstawiają własną aplikację i dostarczoną Web Edition; porównania zawierają wizualne inspiracje stylistyką Windows, bez dołączonych ikon systemowych ani zewnętrznych bitmap. Web Edition jest plikiem dostarczonym przez właściciela; zewnętrznych obrazów ani skryptów z sieci w niej nie wykryto. Qt, GitHub Actions i backendy multimedialne stanowią niezależne zależności, nie są objęte licencją MIT projektu.

## Inwentaryzacja artefaktu CI Windows

W przebiegu CI dla commita `c320d9b` archiwum zawierało `aeroclock.exe`, biblioteki `Qt6Core`, `Qt6Gui`, `Qt6Widgets`, `Qt6Network`, `Qt6Multimedia`, `Qt6Svg`, pluginy Qt (Windows platform, multimedia FFmpeg i Windows, formaty obrazów, SVG, TLS, style, sieć i dotyk), biblioteki FFmpeg `avcodec-61`, `avformat-61`, `avutil-59`, `swresample-5`, `swscale-8` oraz `D3Dcompiler_47` i `opengl32sw`. Są to nazwy rzeczywistych plików w artefakcie CI, nie pełna identyfikacja wersji, konfiguracji ani warunków ich redystrybucji. W archiwum nie znaleziono plików licencji ani notyfikacji. Przed wydaniem należy ustalić pochodzenie i wersje każdego składnika, konfigurację FFmpeg i OpenGL, zebrać właściwe teksty licencji i noty oraz zweryfikować zobowiązania licencyjne. Artefakt CI nie jest zatwierdzoną paczką wydawniczą.

### Blokada audytu Windows

Workflow nie udostępnia obecnie archiwum jako artefaktu. Przywrócenie uploadu wymaga pomyślnego uruchomienia `check_windows_bundle.py` na rzeczywistym katalogu paczki oraz zatwierdzonego audytu licencyjnego; sam wynik skryptu nie stanowi zatwierdzenia prawnego. Automatyczna kontrola `python scripts/check_windows_bundle.py <katalog>` wymaga rekordu dla każdej DLL i EXE, w tym wersji, pochodzenia, konfiguracji, licencji, źródeł, tekstu licencji oraz SHA-256. Kontrola sprawdza kompletność i zgodność plików, nie rozstrzyga zgodności prawnej. Aktualny pakiet nie ma takiego manifestu ani wymaganych tekstów i nie przejdzie kontroli. Wersje i konfiguracje Qt, FFmpeg i pozostałych bibliotek muszą zostać ustalone na podstawie rzeczywistego zestawu Windows; nie są jeszcze zweryfikowane. Nie publikować pakietu ani oznaczać audytu licencji jako zakończonego.

## Przygotowanie RC — otwarte kwestie

Workflow używa oficjalnej dystrybucji Qt 6.8.3 MSVC 2022 przez install-qt-action; archiwum testowe opisane powyżej było wynikiem `windeployqt`. Same nazwy DLL i numer Qt nie dowodzą dokładnych wersji, konfiguracji ani pochodzenia wszystkich DLL: wymagane są identyfikacja binariów po hashach i metadanych, pliki źródłowe/offer odpowiednie dla faktycznych kompilacji, teksty licencji i noty. Nie ustalono zweryfikowanego kompletu wymaganych materiałów; możliwość usunięcia poszczególnych pluginów wymaga testów regresyjnych na Windows. `check_windows_bundle.py` jest uruchamiany na rzeczywistym katalogu `package` przed jakimkolwiek archiwizowaniem; niepowodzenie oznacza blokadę dystrybucji. Workflow nie przesyła pakietu i nie generuje archiwum, nawet gdy kontrola techniczna przejdzie, do czasu zatwierdzenia audytu.

Lokalny `makepkg --nodeps --noconfirm` wykonał kompilację, 8/8 CTest i utworzył paczkę z plikiem wykonywalnym, ikoną, wpisem desktopowym i licencją MIT. Kontrole zależności pominięto jawnie; nie wykonano instalacji ani odinstalowania przez pacman, aby nie zmieniać systemu. Przepis używa lokalnego drzewa, nie jest jeszcze gotowy do AUR. Qt Wayland wskazano jako zależność opcjonalną.

Aktualna receptura zbudowała się także bez `--nodeps`; pacman zainstalował i usunął paczkę w izolowanym katalogu z kopią lokalnej bazy pakietów, a CLI uruchomiło się z katalogu instalacyjnego przy użyciu bibliotek gospodarza. Nie był to czysty chroot ani test GUI. Po zatwierdzonym tagu należy pobrać autentyczne archiwum `v1.0.0-rc.1` z repozytorium, obliczyć `sha256sum` pobranego pliku, wpisać rzeczywisty adres i wynik do `source`/`sha256sums`, a następnie zweryfikować `makepkg --verifysource` i budowanie w czystym chroocie Arch. Suma nie może być wyliczona przed istnieniem ostatecznego archiwum.

[Qt Multimedia 6.8](https://doc.qt.io/qt-6.8/qtmultimedia-index.html) opisuje QSoundEffect jako podstawowe API Qt Multimedia oraz FFmpeg jako domyślny backend dla innych funkcji multimedialnych. To uzasadnia test wariantu bez FFmpeg, ale sam opis nie dowodzi poprawnego alarmu w konkretnej paczce. Workflow próbuje `--no-ffmpeg` wyłącznie jeśli zainstalowane narzędzie deklaruje tę opcję; log zawiera rozmiary, wersje i SHA-256 plików obu wariantów. Żadna z paczek nie jest publikowana. Na Windows należy uruchomić oba warianty na czystym systemie i sprawdzić start oraz fizycznie słyszalny WAV, pauzę, restart i zatrzymanie alarmu przed podjęciem decyzji o usunięciu zależności.

### Wynik porównania Windows (runner CI)

Przebieg 46298934234 utworzył katalog bazowy 71 795 128 B oraz wariant `--no-ffmpeg` 53 456 144 B (różnica 18 338 984 B). Qt DLL zgłaszają 6.8.3.0; FFmpeg DLL zgłaszają `avcodec` 61.19.100, `avformat` 61.7.100, `avutil` 59.39.100, `swresample` 5.3.100 i `swscale` 8.3.100. Log CI zawiera hashe SHA-256 każdego pliku. Jest to porównanie zawartości, bez dowodu działania alarmu i bez zatwierdzenia dystrybucji. Konfiguracja i pochodzenie wszystkich binariów oraz kompletne noty nadal wymagają weryfikacji.

Punkty wyjścia do zebrania właściwych materiałów: [Qt licensing](https://www.qt.io/licensing/open-source-lgpl-obligations), [Qt source packages](https://download.qt.io/archive/qt/6.8/6.8.3/), [FFmpeg legal](https://ffmpeg.org/legal.html), [FFmpeg source](https://ffmpeg.org/download.html). Dokładne wersje źródeł i konfigurację należy dopasować do hashy rzeczywistych bibliotek; same linki nie stanowią kompletnego pakietu licencyjnego.
