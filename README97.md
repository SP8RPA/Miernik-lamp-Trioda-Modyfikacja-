# RC9.7 • CYD 4″ i 2,8″

Przycisk „Powtórz pomiar” zachowuje lampę i otwiera potwierdzenie. Dopiero START uruchamia pomiar. „Wstecz” w katalogu wraca do menu, a strony zmienia się przyciskami „Poprz.” i „Dalej”. Powrót z wyniku otwartego w historii zachowuje jej stronę.

Oprogramowanie ATmegi zostaje bez zmian. Testy na komputerze uruchom poleceniem `bash test97.sh` (g++, Node.js). Testy nie obejmują pracy na urządzeniu.

W katalogu CYD (4″) lub CYD28 (2,8″) ustaw ESP_CORE na katalog Arduino ESP32 2.0.17 i XTENSA_PREFIX na ścieżkę zakończoną xtensa-esp32-elf- (8.4.0 2021r2-patch5). Zainstaluj esptool 4.8.1 i wykonaj `python3 build9.py && python3 full97.py`. Pełny obraz FULL służy do programowania od 0x0000 i nadpisuje ustawienia. Do aktualizacji OTA użyj APP dla swojego rozmiaru ekranu. Przed programowaniem odłącz wysokie napięcie.
