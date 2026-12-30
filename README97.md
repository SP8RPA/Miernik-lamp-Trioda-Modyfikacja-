# RC9.7 • CYD 4″ i 2,8″

Przycisk „Powtórz pomiar” zachowuje lampę i otwiera potwierdzenie. Dopiero START uruchamia pomiar. „Wstecz” w katalogu wraca do menu, a strony zmienia się przyciskami „Poprz.” i „Dalej”. Powrót z wyniku otwartego w historii zachowuje jej stronę.

ATmega32 16 MHz • bash build97.sh (gcc-avr, avr-libc, binutils-avr). Zainstaluj oba wsady razem. Limity pozostają bez zmian. RC9.7 potwierdza przekroczenie na kolejnych blokach 32 próbek i pokazuje odczyt oraz próg w diagnostyce i dzienniku alarmów. Moc zaokrąglana w górę do 0,01 W tylko na ekranie. Szybkie odcięcie pokazuje surowy odczyt ADC. Testy na komputerze uruchom poleceniem `bash test97.sh` (g++, Node.js). Testy nie obejmują pracy na urządzeniu.

W katalogu CYD (4″) lub CYD28 (2,8″) ustaw ESP_CORE na katalog Arduino ESP32 2.0.17 i XTENSA_PREFIX na ścieżkę zakończoną xtensa-esp32-elf- (8.4.0 2021r2-patch5). Zainstaluj esptool 4.8.1 i wykonaj `python3 build9.py && python3 full97.py`. Pełny obraz FULL służy do programowania od 0x0000 i nadpisuje ustawienia. Do aktualizacji OTA użyj APP dla swojego rozmiaru ekranu. Przed programowaniem odłącz wysokie napięcie.

## Krosowanie

Wybierz lampę → Krosowanie. Przejrzyj podstawki i sekcje. Podgląd nie zmienia profilu i nie włącza zasilania. W katalogu pomiarowym wybierz konkretną sekcję, np. PCL86P, a potem Schemat. A oznacza elektrodę anody w widoku poglądowym, bez przypisania wyjścia. Kreska oznacza brak przewodu. Kilka numerów w jednym polu wymaga połączenia wszystkich tych styków z tym samym sygnałem. W przypadku EF22 i EL34 ujęto połączenie G3 z K.

Numery odnoszą się do wyprowadzeń jednej podstawki. Przed przepięciem odłącz zasilanie i potwierdź brak napięć. Sprawdź numerację, tor A1/A2 i rezystor 10 kΩ przy styku G1. Bez zmian profili ATmegi RC9.6. Referencje dla nowych rysunków to pierwsze strony kart Philips na https://frank.pocnet.net/sheets/030/ w podkatalogach e/ i p/ (np. p/PCL86.pdf). Dla ECL80 i ECH81 zachowano połączenia nieczynnych siatek z K według wcześniejszych schematów projektu.

### Adapter równoległy

P1–P10 odpowiadają numerom styków wszystkich podstawek, w tym Magnoval B9D. Żarzenie podłącz zgodnie z konkretną kartą. Tylko jedna lampa jednocześnie. Osłoń pozostałe podstawki, również na nich występuje napięcie. Odłącz zasilanie i sprawdź brak napięć przed przepinaniem. Karty EL508 i PL508 są informacyjne. 1 i 8 to G1, styki 2 i 9 pozostają wolne. Źródła https://www.r-type.org/pdfs/el508.pdf i https://www.r-type.org/pdfs/pl508.pdf

## RC9.7a • EL84
Punkt odniesienia Philips EL84, styczeń 1969, strona 3, pierwsza tabela, bez sygnału.
https://www.drtube.com/datasheets/el84-philips1969.pdf#page=3
Ua i Ug2 250 V, Ug1 −8,4 V, Ia 36 mA, Ig2 4,1 mA, S 10 mA/V. Nominalnie 9 W przy limicie 12 W. Zabezpieczenia bez zmian. Wgraj obie części. Start EL84 wymaga zgodnej wersji ATmegi i panelu. Nowy pomiar ma oznaczenie w niewykorzystanym drugim wyniku. Historyczne wyniki 48 mA zachowują poprzednie odniesienie. Ocena orientacyjna, wymaga weryfikacji na urządzeniu.
