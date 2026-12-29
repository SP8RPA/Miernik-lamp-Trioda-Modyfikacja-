#!/usr/bin/env bash
set -eu
cd -- "$(dirname -- "$0")"
case "${1:-}" in
  "") echo 'Pobieram najnowszy HEX z GitHuba…' ;;
  --offline) echo 'Tryb lokalny RC9.6' ;;
  --check) echo 'Sprawdzam pobieranie bez USBasp…' ;;
  *) exit 2 ;;
esac
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
python3 -I latest.py "$work" "${1:-}"
cd "$work"
sha256sum -c check.sha
if [[ ${1:-} == --check ]]; then exit 0; fi
echo 'Przed ISP odłącz fizycznie wysokie napięcie i zasilanie stopni mocy. Sprawdź brak napięć.'
echo 'Zapis zastąpi Flash i może skasować EEPROM.'
command -v avrdude >/dev/null || { echo 'Zainstaluj AVRDUDE poleceniem sudo apt install avrdude'; exit 1; }
avr=(avrdude -c usbasp -p m32 -B 100)
if [[ $EUID != 0 && -x /usr/bin/sudo ]]; then avr=(/usr/bin/sudo "${avr[@]}"); fi
echo '1/3  Sprawdzam USBasp i sygnaturę ATmega32…'
"${avr[@]}" -n -v || { echo 'Sprawdź połączenie CON2 i zasilanie logiki.'; exit 2; }
read -r -p 'Wpisz numer z U4 (4426) aby zapisać, albo Enter aby anulować: ' reply
[[ "$reply" == 4426 ]] || { echo 'Anulowano.'; exit 0; }
sha256sum -c check.sha
echo '2/3  Zapis Flash…'
"${avr[@]}" -U flash:w:flash.hex:i || { echo 'Błąd zapisu. Nie uruchamiaj miernika.'; exit 3; }
echo '3/3  Weryfikacja…'
"${avr[@]}" -U flash:v:flash.hex:i || { echo 'Błąd weryfikacji. Nie uruchamiaj miernika.'; exit 4; }
echo 'OK — wgrano i zweryfikowano.'
