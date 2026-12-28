# Miernik lamp PRO · SP8RPA

**[☕ Wesprzyj moje projekty na Ko-fi](https://ko-fi.com/sp8rpa)**

Modernizacja miernika lamp elektronowych **AVT5229**. Na oryginalnej płycie ATmega32 steruje pomiarem, a dotykowy panel CYD 4″ lub 2,8″ z ESP32 zastępuje wyświetlacz znakowy i enkoder. Całą obsługę pomiaru można przeprowadzić bez Wi-Fi.

**[RC9.5 · ATmega32 i CYD 4″ (ZIP)](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-/releases/download/RC9.5/RC9_5_Wsady.zip)** · [Wydanie RC9.5](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-/releases/tag/RC9.5) · [Instalacja](RC9_5.txt) · [Podłączenie CYD](#podłączenie-cyd-do-atmegi) · [Licencje](LICENSE.md)

**[CYD 2,8″ ST7789 · wsady i źródła](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-/raw/main/CYD28/RC9_5_CYD28.zip)** · [Instalacja i schemat dla 2,8″](CYD28/README.md)

| ECC85 · sekcja 1 | ECC85 · sekcja 2 |
|---|---|
| ![Miernik SP8RPA z lampą ECC85, prąd anodowy 6,66 mA](docs/ECC85-1.jpg) | ![Miernik SP8RPA z lampą ECC85, prąd anodowy 3,10 mA](docs/ECC85-2.jpg) |

| Pomiar ECC81 | Wynik i porównanie sekcji |
|---|---|
| ![Przebieg pomiaru ECC81](docs/ekrany/pomiar.png) | ![Ocena i zgodność sekcji ECC81](docs/ekrany/wynik.png) |

*Ekrany RC9.5 z przykładowymi odczytami.*

## Co potrafi miernik

- Wyszukuje lampy po nazwie i aliasie. Katalog zawiera **74 profile i 108 sekcji**, w tym lampy radiowe i pięć profili prostowników EZ. Można filtrować i sortować według typu.
- Pokazuje nastawy, mapę podstawek A–I oraz schematy adapterów dla wybranych lamp.
- Porównuje obie połówki lampy i pomaga dobierać pary. Zapisuje 20 ostatnich prób w panelu i opcjonalnie plik CSV na microSD.
- Łączy się z zapisaną siecią Wi-Fi. Po wpisaniu IP panelu w przeglądarce można obejrzeć bieżące odczyty, historię i pobrać CSV. Aktualizacja OTA obejmuje panel CYD.
- Po alarmie pokazuje zapamiętane napięcia obok aktualnych odczytów. Po dotknięciu przycisku informuje o potwierdzeniu, odmowie lub braku odpowiedzi ATmegi.

## Obsługa na ekranie CYD

| Menu główne | Filtrowanie katalogu |
|---|---|
| ![Menu](docs/ekrany/menu.png) | ![Rodzaje lamp](docs/ekrany/katalog.png) |
| **Karta lampy EF80** | **Połączenia adaptera EF80** |
| ![Nastawy EF80](docs/ekrany/karta.png) | ![Adapter EF80 od strony lutowania](docs/ekrany/adapter.png) |
| **Wybór podstawki dla ECC83** | **Diagnostyka po alarmie** |
| ![Podstawka G](docs/ekrany/podstawka.png) | ![Napięcia przy alarmie i po jego ustąpieniu](docs/ekrany/alarm.png) |

## Wsady i uruchomienie

> **Uwaga na wysokie napięcie.** Przeczytaj [zasady bezpieczeństwa](START.txt) przed podłączeniem zasilania.

| Urządzenie | Plik | Sposób instalacji |
|---|---|---|
| ATmega32 DIP40, 16 MHz | [HEX](RC9_5_M32_TC4426.hex) | USBasp przez CON2 |
| CYD LCDWiki E32R40T, 4 MB | [APP](CYD/RC9_5_CYD_APP.bin) | Aktualizacja przez Wi-Fi |
| Czysty CYD 4″ | [FULL z bootloaderem](CYD/RC9_5_CYD_FULL_0x0000.bin) | USB od `0x0000`. Nadpisuje ustawienia i historię |

[Instrukcja instalacji i kompilacji](RC9_5.txt) · [Sumy SHA-256](RC9_5_SHA256.txt) · [Izolowany UART](docs/AVT5229_RC8_UART.pdf) · [Kod AVR](AVR) · [Kod CYD 4″](CYD/src)

Podgląd WWW działa bez logowania. Używaj go tylko w zaufanej sieci lokalnej. Pomiar uruchamia się na ekranie urządzenia.

## Zmiany na oryginalnej płytce AVT5229

> Przed programowaniem i próbami UART fizycznie odłącz wysokie napięcie. [Pełna procedura bezpieczeństwa](START.txt)

| Element AVT5229 | Co zrobić |
|---|---|
| U3 i XTAL1 | Zastąp ATmegę16 układem ATmega32 DIP40 w tej samej orientacji. Zachowaj kwarc 16 MHz. Programuj przez CON2 (ISP). Nowy układ wymaga konfiguracji zegara. W projekcie przyjęto LFUSE `EF` i HFUSE `C9`. Sam zapis HEX nie ustawia tych bitów. |
| U2 i CON1 | Wyjmij MAX202 lub pozostaw U2 nieobsadzone. Wykorzystaj cztery pola U2 pokazane poniżej. Jeśli MAX202 jest wlutowany, nie dołączaj izolatora równolegle. Gniazdo DB9 pozostaje nieużywane. |
| J3 i J4 | Odłącz dotychczasowy LCD i enkoder. Panel przejmuje ich funkcje przez UART. |
| R3 | Pozostaw 200 kΩ według schematu AVT. |

## Podłączenie CYD do ATmegi

**Poniższy schemat dotyczy CYD 4″.** Dla [CYD 2,8″](CYD28/README.md) użyj P3 z IO35 (RX) i IO22 (TX). IO25 i IO32 zajmuje dotyk.

Użyj **ISO7721DWV** w obudowie 8-pinowej, bez przyrostka F. Na CYD E32R40T przewody trafiają do złącza **I2C**. Program przypisuje tym pinom UART2, **38 400 bit/s, 8N1**. Gniazdo opisane UART na CYD służy do innego połączenia.

![Schemat izolowanego UART między podstawką U2 i CYD](docs/UART_RC95.svg)

| Kierunek | Droga sygnału |
|---|---|
| Miernik → ekran | U3 pin 15 (PD1/TXD) → U2 pin 11 → ISO pin 3 (INB) → ISO pin 6 (OUTB) → IO25 (RX) |
| Ekran → miernik | IO32 (TX) → ISO pin 7 (INA) → ISO pin 2 (OUTA) → U2 pin 12 → U3 pin 14 (PD0/RXD) |

- **Strona AVT** — U2 pin 16 do ISO pin 1, U2 pin 15 do ISO pin 4. Podciąganie 10 kΩ między 1 i 3, kondensator 100 nF między 1 i 4.
- **Strona CYD** — 3V3 do ISO pin 8, GND do ISO pin 5. Podciąganie 10 kΩ między 8 i 7, kondensator 100 nF między 8 i 5. Kondensatory umieść przy izolatorze.
- **Zasilanie** — CYD zasil z osobnego powerbanku USB. Pin 3V3 zasila stronę izolatora. Nie łącz mas ani zasilań przez barierę. Nie podawaj 5 V na GPIO. Zachowaj odstępy izolacyjne według dokumentacji TI. Sam izolator UART nie zapewnia bezpieczeństwa całego miernika.

**Próba łączności bez stopni mocy.** Przy odłączonym zasilaniu sprawdź ciągłość U2–U3, licząc piny od znacznika od strony elementów. Odłącz USBasp. Po uruchomieniu samej logiki otwórz **Ustawienia → Diagnostyka**. Sprawdź, czy licznik RX rośnie. Odczyty żarzenia, anody i G2 powinny być bliskie zeru. Nie naciskaj START. Jeśli wystąpi alarm, przerwij próbę i ustal przyczynę.

[Połączenia do druku, PDF z RC8 — ten sam UART](docs/AVT5229_RC8_UART.pdf) · [AVT5229, rys. 4](https://serwis.avt.pl/manuals/AVT5229.pdf#page=4) · [ISO7721, obudowa DWV](https://www.ti.com/lit/ds/symlink/iso7721.pdf#page=6) · [Konfiguracja UART w RC9.5](CYD/src/main.cpp)

## Plany

1. Zweryfikować rozruch, kalibrację oraz zabezpieczenia na sprzęcie.
2. Dodać wielopunktową kalibrację i wykresy charakterystyk Ia(Ua) oraz Ia(Ug1) w granicach możliwości układu.
3. Rozszerzyć katalog o zweryfikowane profile i umożliwić ich aktualizację przez sieć.

## Dokumentacja i autorzy

[Katalog offline](Katalog_RC8.html) · [Ograniczenia profili](Audyt.txt) · [Adaptery](AVT5229_RC6_Adaptery.pdf) · [Prostowniki](AVT5229_RC8_Prostowniki.pdf) · [Projekt AVT5229](https://serwis.avt.pl/manuals/AVT5229.pdf)

### Prawa autorskie i licencje

**© 2026 Tomasz (SP8RPA) · Miernik lamp PRO.** Autorska część projektu jest otwarta. Przy dalszym udostępnianiu zachowaj oznaczenie autora i wymagane informacje licencyjne.

- **Kod i wsady** — [BSD-2-Clause](LICENSES/BSD-2-Clause.txt) dla wkładu SP8RPA. Do dystrybuowanych plików HEX i BIN dołącz tekst licencji z informacją o autorze.
- **Dokumentacja, grafika i modele 3D** — [CC BY 4.0](LICENSES/CC-BY-4.0.txt) dla materiałów SP8RPA. Podaj autora, źródło, licencję i zaznacz zmiany.

Część AVR bazuje na VTTester 1.16 autorstwa Adama Tatusia i Tomasza Gumnego. Powyższe licencje nie obejmują oryginalnego VTTester ani pozostałych cudzych składników. [Zakres licencji i wzór podpisu](LICENSE.md) · [Font Inter](CYD/OFL.txt)

## Dodatek · obudowa do druku 3D

[Obudowa z frontem 4″ (ZIP)](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-/releases/download/RC9.5/RC9_5_Druk_3D.zip) z [frontem AMS v9](mechanical/panel190_ams), [panelem IEC v3](mechanical/panel_iec), dystansami i szablonami do przymiarki.

[Front 2,8″ do Bambu Studio z AMS, szablon 1:1 i ramka do przymiarki (ZIP)](https://github.com/SP8RPA/Miernik-lamp-Trioda-Modyfikacja-/raw/main/CYD28/SP8RPA_CYD28_Panel_AMS.zip)
