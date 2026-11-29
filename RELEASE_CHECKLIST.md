# Publikacja pierwszego wydania

- [x] Scalono PR #2 z klasycznym menu i domyślną strefą systemową; zatwierdzony HEAD `7ef7fd50c62678b3c16a9b93a206f5e68515b70e`.
- [x] Poprawki po audycie RC zakończono i scalono w PR #1; zatwierdzony HEAD: `498572639d0fa0d785bf4b56fa26b34a8eb6832d`.

- [x] Właściciel zatwierdził licencję MIT dla własnego kodu; dodano plik licencji.
- [ ] Po utworzeniu tagu ustalić źródła i sumy SHA-256; dostosować PKGBUILD do podpisanego archiwum, przetestować makepkg w czystym środowisku.
- [ ] Uruchomić i przejrzeć GitHub Actions po publikacji; zweryfikować Windows, `windeployqt`, DLL, pluginy platformowe i audio oraz uruchomienie na czystym komputerze.
- [ ] Dla każdego artefaktu sporządzić pełny wykaz dołączonych komponentów, wersji, licencji i wymaganych informacji; dołączyć odpowiednie teksty licencji i materiały wymagane dla Qt/FFmpeg i pozostałych zależności.
- [ ] Wykonać ręczne testy z ACCEPTANCE.md, w tym słyszalność alarmu, uśpienie oraz integrację zasobnika/Waylanda i Windows.
- [ ] Po zaakceptowaniu wyników przygotować numer, notatki, sumy kontrolne i podpisy artefaktów; dopiero wtedy utworzyć tag i publikować.

- [ ] Przed przywróceniem uploadu paczki Windows: uruchomić `scripts/check_windows_bundle.py` na rzeczywistej paczce i uzyskać zatwierdzenie audytu licencji.
- [ ] Wykonać ręczny odbiór według WINDOWS_ACCEPTANCE.md; nie traktować CI jako fizycznego testu Windows.
- [ ] Potwierdzić komplet źródeł i warunków wszystkich rzeczywistych binariów Windows, ich wersje, hashe, konfiguracje i konieczne noty; ocenić usunięcie zbędnych pluginów bez regresji.
