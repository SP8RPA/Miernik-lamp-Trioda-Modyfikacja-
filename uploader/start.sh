#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"
hex=RC9_6_M32_TC4426.hex
echo 'SP8RPA  |  Miernik lamp PRO  |  RC9.6  |  TC4426'
echo 'Przed ISP odłącz fizycznie wysokie napięcie i zasilanie stopni mocy. Sprawdź brak napięć.'
echo 'USBasp programuje samą logikę. Zapis zastąpi Flash i może skasować EEPROM.'
check() { printf '%s  %s\n' '0f35b5abf3cbb5a3b4de7f96552c69b8d2488d1d49dd7f5f105173b1cb351bb2' "$hex" | sha256sum -c -; }
check
command -v avrdude >/dev/null || { echo 'Zainstaluj AVRDUDE poleceniem sudo apt install avrdude'; exit 1; }
avr=(avrdude -c usbasp -p m32 -B 100)
if [[ $EUID != 0 && -x /usr/bin/sudo ]]; then avr=(/usr/bin/sudo "${avr[@]}"); fi
echo '1/3  Sprawdzam USBasp i sygnaturę ATmega32...'
"${avr[@]}" -n -v || { echo 'Błąd połączenia lub sygnatury. Sprawdź CON2 i zasilanie logiki.'; exit 2; }
echo 'USBasp nie rozpoznaje modelu U4. Sprawdź oznaczenie na układzie.'
read -r -p 'Wpisz 4426 aby wgrać TC4426, albo Enter aby zakończyć bez zapisu: ' reply
[[ "$reply" == 4426 ]] || { echo 'Anulowano.'; exit 0; }
check
echo '2/3  Zapis Flash...'
"${avr[@]}" -U "flash:w:$hex:i" || { echo 'Błąd zapisu. Nie uruchamiaj miernika.'; exit 3; }
echo '3/3  Porównuję pamięć Flash z plikiem HEX...'
"${avr[@]}" -U "flash:v:$hex:i" || { echo 'Błąd weryfikacji. Nie uruchamiaj miernika.'; exit 4; }
echo 'OK — RC9.6 TC4426 wgrano i zweryfikowano.'
