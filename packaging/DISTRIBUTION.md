# Dystrybucja — stan roboczy

Instalacja lokalna do katalogu użytkownika: `cmake --install build --prefix "$HOME/.local"`. Nie uruchamiaj instalacji systemowej bez świadomej decyzji. `.desktop` i ikona SVG są własnymi zasobami projektu.

Na Windows zbuduj wersję Release odpowiednim zestawem Qt/MSVC, skopiuj `aeroclock.exe` do pustego katalogu, uruchom `windeployqt --release --no-translations <katalog>/aeroclock.exe` i spakuj katalog. Workflow tworzy taki artefakt; nie został jeszcze sprawdzony na Windows.

PKGBUILD jest szkicem dla lokalnego archiwum źródeł. Przed publikacją trzeba ustalić oficjalny URL, licencję projektu i zweryfikować sumę źródeł zamiast `SKIP`, a następnie przetestować makepkg w czystym środowisku. Nie jest gotowy do AUR.

Licencja kodu projektu nie została zadeklarowana przez właściciela; nie należy zakładać zgody na redystrybucję. Qt jest dostępne na licencjach komercyjnych i LGPL/GPL w zależności od modułu i sposobu użycia. Przed dystrybucją sprawdź licencje dokładnych wersji Qt i pluginów, dołącz wymagane informacje i teksty licencji, oraz zapewnij zgodność z wymaganiami dla bibliotek dynamicznych i możliwość ich wymiany. Backend multimedialny może używać FFmpeg i innych bibliotek o odrębnych warunkach; sprawdź rzeczywisty zestaw binariów, konfigurację i kodeki. Nie jest to zatwierdzony audyt prawny.
