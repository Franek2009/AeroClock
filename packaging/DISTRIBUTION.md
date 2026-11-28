# Budowanie i dystrybucja

Lokalny test instalacji: `cmake --install build --prefix "$PWD/build/install-test"`. Instalacja użytkownika: `cmake --install build --prefix "$HOME/.local"`. Wayland wymaga wtyczki platformowej Qt Wayland, hosta zasobnika dla ikony oraz dostępnego backendu dźwięku.

`PKGBUILD` buduje bieżące lokalne drzewo źródeł i nie zawiera fikcyjnego URL ani sumy. Nie jest recepturą do AUR: przed publikacją wymagane są rzeczywiste źródła, wersjonowane archiwum, suma i licencja projektu.

Windows: zbudować Release, uruchomić `windeployqt --release --no-translations` na exe i spakować wynik. Workflow pokazuje ten proces; nie był uruchomiony ani zweryfikowany na Windows. Artefakt nie jest jeszcze kompletnym pakietem wydawniczym.

## Licencje i zależności

Licencja kodu AeroClock nie została określona; MIT jest rozważana, lecz niezatwierdzona. Nie przyznaje się automatycznie praw redystrybucji. Qt 6 (Core, Gui, Widgets, Network, Multimedia, pluginy platformowe i multimedialne) jest oferowane na warunkach komercyjnych oraz zależnie od komponentu LGPL/GPL; sprawdzić dokładny zestaw, wersje i licencje. Dynamiczne dołączenie nie usuwa obowiązków LGPL: należy dołączyć właściwe informacje i teksty oraz zapewnić spełnienie warunków wymiany biblioteki. FFmpeg, jeśli dołączony przez backend Qt, oraz jego kodeki mają licencje zależne od konfiguracji (LGPL/GPL i licencje komponentów); wymagana jest inspekcja rzeczywistych binariów. Inne biblioteki systemowe i tranzytywne mają własne licencje; pełny wykaz dla każdej paczki musi być sporządzony po zbudowaniu artefaktu. Nie jest to opinia prawna ani zatwierdzony audyt dystrybucji.

W lokalnej kompilacji Arch `ldd` wskazuje bezpośrednio m.in. Qt6 Widgets, Multimedia, Gui, Network i Core, libstdc++, glibc, OpenGL i GLX. Pośrednio ładowane są m.in. Qt DBus, PulseAudio, X11, fontconfig, ICU i biblioteki sieciowe; pluginy wybierane dynamicznie przez Qt nie muszą pojawić się w `ldd`. Ostateczny zestaw Windows/Linux należy sprawdzić osobno wraz z ich licencjami.
