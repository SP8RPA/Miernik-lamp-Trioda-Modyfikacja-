# Miernik lamp PRO · CYD 2,8″ · RC9.6

Wariant dla ESP32-2432S028 z 4 MB flash, ST7789 i rezystancyjnym dotykiem XPT2046. Sprawdź oznaczenia przed wgraniem. Płytki z ILI9341 wyglądają podobnie. Program zachowuje katalog, pomiary, historię, Wi-Fi i podgląd WWW. Użyj wspólnego wsadu RC9.6 do ATmegi32.

## Pierwsze uruchomienie

1. Odłącz wysokie napięcie. Programuj sam panel przez USB, odłączony od miernika.
2. W programatorze przeglądarkowym wybierz ESP32 i jeden plik **RC9_6_CYD28_FULL_0x0000.bin** pod adresem **0x0000**. Plik zawiera bootloader i partycje. Nadpisuje ustawienia i historię. Kolejne aktualizacje przez Wi-Fi na tej wersji wykonuj plikiem **RC9_6_CYD28_APP.bin**. Nie mieszaj wsadów 4″ i 2,8″.
3. Podczas kalibracji krótkim naciśnięciem BOOT możesz zmieniać kolory i obrót. Dotknij kolejno czterech znaczników rysikiem. Czwarty sprawdza poprawność kalibracji. Aby ją powtórzyć, przytrzymaj BOOT przez 2 s w menu głównym.
4. Odłącz zasilania przed montażem. Sprawdź rozładowanie kondensatorów. Po podłączeniu UART sprawdź komunikację w diagnostyce przy odłączonym wysokim napięciu.

## Izolowany UART · 38 400 bit/s · 8N1

![Schemat połączeń z ISO7721DWV](../UART/UART_CYD28.svg)

U2 pozostaje puste po wyjęciu MAX202. ISO7721DWV bez przyrostka F. CYD z osobnego powerbanku USB. Nie łącz mas obu stron izolatora. GPIO pracują z 3,3 V.

| Sygnał | Połączenie |
|---|---|
| Odbiór CYD | U2.11 → ISO.3 → ISO.6 → P3 IO35 |
| Nadawanie CYD | P3 IO22 → ISO.7 → ISO.2 → U2.12 |
| Strona AVT | U2.16 → ISO.1, U2.15 → ISO.4 |
| Strona CYD | CN1 3V3 → ISO.8, GND → ISO.5 |

Kondensatory 100 nF przy pinach 1–4 i 8–5. Rezystory 10 kΩ między 1–3 i 8–7. Sprawdź nadruk na swojej płytce. IO25 i IO32 obsługują dotyk. IO21 steruje podświetleniem.

## Front AMS

192 × 132 × 3 mm, gniazda Ø12,2 mm. Dysza 0,4 mm, warstwa 0,2 mm, druk napisami do góry. Przypisz ciemny filament do korpusu i biały do napisów. Wydrukuj PDF w skali 100% bez dopasowania albo przymierz ramkę STL. USB po prawej od frontu. Rozstaw śrub 78 × 42 mm, otwory Ø3,6 mm. Okno 59,6 × 45,2 mm przesunięte względem środka mocowań o 2,2 mm w lewo i 0,4 mm w dół na podstawie zdjęcia. Dobierz dystanse do rzeczywistej wysokości szkła, bez docisku ekranu.

## Weryfikacja i źródła

Sprawdzono kompilację i programowy test interfejsu. Dopasowanie mechaniczne, obraz, dotyk i UART wymagają sprawdzenia na egzemplarzu 2,8″. Do kompilacji w katalogu CYD28 użyj Arduino ESP32 2.0.17, xtensa-esp32-elf 8.4.0 2021r2-patch5 i esptool 4.8.1. Ustaw ESP_CORE i XTENSA_PREFIX zgodnie z build9.py, uruchom `python3 build9.py && python3 full96.py`.

[Projekt Tomasza SP8RPA](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-) · [Piny CYD](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/blob/main/PINS.md) · [Warianty wyświetlacza](https://github.com/witnessmenow/ESP32-Cheap-Yellow-Display/issues/278)
