# Publikacja pierwszego wydania

- [x] Właściciel zatwierdził licencję MIT dla własnego kodu; dodano plik licencji.
- [ ] Po utworzeniu tagu ustalić źródła i sumy SHA-256; dostosować PKGBUILD do podpisanego archiwum, przetestować makepkg w czystym środowisku.
- [ ] Uruchomić i przejrzeć GitHub Actions po publikacji; zweryfikować Windows, `windeployqt`, DLL, pluginy platformowe i audio oraz uruchomienie na czystym komputerze.
- [ ] Dla każdego artefaktu sporządzić pełny wykaz dołączonych komponentów, wersji, licencji i wymaganych informacji; dołączyć odpowiednie teksty licencji i materiały wymagane dla Qt/FFmpeg i pozostałych zależności.
- [ ] Wykonać ręczne testy z ACCEPTANCE.md, w tym słyszalność alarmu, uśpienie oraz integrację zasobnika/Waylanda i Windows.
- [ ] Po zaakceptowaniu wyników przygotować numer, notatki, sumy kontrolne i podpisy artefaktów; dopiero wtedy utworzyć tag i publikować.

- [ ] Przed przywróceniem uploadu paczki Windows: uruchomić `scripts/check_windows_bundle.py` na rzeczywistej paczce i uzyskać zatwierdzenie audytu licencji.
