# Kompilacja RC9.6

- ATmega32 z kwarcem 16 MHz. Zainstaluj avr-gcc, avr-libc i binutils-avr. W katalogu głównym uruchom `bash build96.sh`.
- ESP32. Wybierz katalog `CYD` dla 4″ albo `CYD28` dla 2,8″. Ustaw ESP_CORE na katalog Arduino ESP32 2.0.17, a XTENSA_PREFIX na ścieżkę zakończoną `xtensa-esp32-elf-` (8.4.0 2021r2-patch5). Zainstaluj esptool 4.8.1. Uruchom `python3 build9.py && python3 full96.py` w wybranym katalogu. Pliki APP w repozytorium znajdują się w OTA.

## Testy na komputerze

W katalogu głównym z g++ i Node.js wykonaj

```bash
set -e
mkdir -p build CYD/build
for t in views views28 rc96 memory96; do
  g++ -std=c++14 tests/$t.cpp -o build/$t
  ./build/$t
done
(cd CYD && g++ -std=c++14 check_web.cpp -o build/test && ./build/test)
node tests/web96.js
```
