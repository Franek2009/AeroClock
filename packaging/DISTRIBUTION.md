# Budowanie i dystrybucja

Lokalny test instalacji: `cmake --install build --prefix "$PWD/build/install-test"`. Instalacja użytkownika: `cmake --install build --prefix "$HOME/.local"`. Wayland wymaga wtyczki platformowej Qt Wayland, hosta zasobnika dla ikony oraz dostępnego backendu dźwięku.

`PKGBUILD` buduje bieżące lokalne drzewo źródeł i nie zawiera fikcyjnego URL ani sumy. Nie jest recepturą do AUR: przed wydaniem wymagane są wersjonowane archiwum i zweryfikowana suma źródeł. Repozytorium: https://github.com/Franek2009/AeroClock.

Windows: zbudować Release, uruchomić `windeployqt --release --no-translations` na exe i spakować wynik. Workflow pokazuje ten proces; nie był uruchomiony ani zweryfikowany na Windows. Artefakt nie jest jeszcze kompletnym pakietem wydawniczym.

## Licencje i zależności

Własny kod AeroClock i własne zasoby projektu są udostępnione na licencji MIT (zob. `LICENSE`). Licencja ta nie zastępuje licencji zależności ani nie obejmuje cudzych zasobów. Qt 6 (Core, Gui, Widgets, Network, Multimedia, pluginy platformowe i multimedialne) jest oferowane na warunkach komercyjnych oraz zależnie od komponentu LGPL/GPL; sprawdzić dokładny zestaw, wersje i licencje. Dynamiczne dołączenie nie usuwa obowiązków LGPL: należy dołączyć właściwe informacje i teksty oraz zapewnić spełnienie warunków wymiany biblioteki. FFmpeg, jeśli dołączony przez backend Qt, oraz jego kodeki mają licencje zależne od konfiguracji (LGPL/GPL i licencje komponentów); wymagana jest inspekcja rzeczywistych binariów. Inne biblioteki systemowe i tranzytywne mają własne licencje; pełny wykaz dla każdej paczki musi być sporządzony po zbudowaniu artefaktu. Nie jest to opinia prawna ani zatwierdzony audyt dystrybucji.

W lokalnej kompilacji Arch `ldd` wskazuje bezpośrednio m.in. Qt6 Widgets, Multimedia, Gui, Network i Core, libstdc++, glibc, OpenGL i GLX. Pośrednio ładowane są m.in. Qt DBus, PulseAudio, X11, fontconfig, ICU i biblioteki sieciowe; pluginy wybierane dynamicznie przez Qt nie muszą pojawić się w `ldd`. Ostateczny zestaw Windows/Linux należy sprawdzić osobno wraz z ich licencjami.

## Zasoby

Ikona SVG została narysowana na potrzeby projektu. Zrzuty przedstawiają własną aplikację i dostarczoną Web Edition; porównania zawierają wizualne inspiracje stylistyką Windows, bez dołączonych ikon systemowych ani zewnętrznych bitmap. Web Edition jest plikiem dostarczonym przez właściciela; zewnętrznych obrazów ani skryptów z sieci w niej nie wykryto. Qt, GitHub Actions i backendy multimedialne stanowią niezależne zależności, nie są objęte licencją MIT projektu.

## Inwentaryzacja artefaktu CI Windows

W przebiegu CI dla commita `c320d9b` archiwum zawierało `aeroclock.exe`, biblioteki `Qt6Core`, `Qt6Gui`, `Qt6Widgets`, `Qt6Network`, `Qt6Multimedia`, `Qt6Svg`, pluginy Qt (Windows platform, multimedia FFmpeg i Windows, formaty obrazów, SVG, TLS, style, sieć i dotyk), biblioteki FFmpeg `avcodec-61`, `avformat-61`, `avutil-59`, `swresample-5`, `swscale-8` oraz `D3Dcompiler_47` i `opengl32sw`. Są to nazwy rzeczywistych plików w artefakcie CI, nie pełna identyfikacja wersji, konfiguracji ani warunków ich redystrybucji. W archiwum nie znaleziono plików licencji ani notyfikacji. Przed wydaniem należy ustalić pochodzenie i wersje każdego składnika, konfigurację FFmpeg i OpenGL, zebrać właściwe teksty licencji i noty oraz zweryfikować zobowiązania licencyjne. Artefakt CI nie jest zatwierdzoną paczką wydawniczą.
