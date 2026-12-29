@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "hex=RC9_6_M32_TC4426.hex"
set "rc=1"
echo SP8RPA  ^|  Miernik lamp PRO  ^|  RC9.6  ^|  TC4426
echo Odlacz fizycznie wysokie napiecie i zasilanie stopni mocy. Sprawdz brak napiec.
echo Podlacz USBasp do samej logiki. Zapis zastapi Flash i moze skasowac EEPROM.
call :check || goto fail
where avrdude.exe >nul 2>&1
if errorlevel 1 (
 echo Brak avrdude.exe. Dodaj AVRDUDE do PATH lub wypakuj obok START.cmd.
 goto end
)
echo 1/3  Sprawdzam USBasp i sygnature ATmega32...
avrdude.exe -c usbasp -p m32 -B 100 -n -v
if errorlevel 1 goto fail
echo USBasp nie rozpoznaje modelu U4. Sprawdz oznaczenie ukladu.
set "reply="
set /p "reply=Wpisz 4426 aby wgrac TC4426, albo Enter aby anulowac: "
setlocal EnableDelayedExpansion
if not "!reply!"=="4426" (
 echo Anulowano.
 set "rc=0"
 goto end
)
call :check || goto fail
echo 2/3  Zapis Flash...
avrdude.exe -c usbasp -p m32 -B 100 -U flash:w:%hex%:i
if errorlevel 1 goto fail
echo 3/3  Weryfikacja Flash...
avrdude.exe -c usbasp -p m32 -B 100 -U flash:v:%hex%:i
if errorlevel 1 goto fail
echo OK - RC9.6 TC4426 wgrano i zweryfikowano.
set "rc=0"
goto end
:check
powershell.exe -NoProfile -NonInteractive -Command "if ((Get-FileHash -LiteralPath '%hex%' -Algorithm SHA256 -ErrorAction Stop).Hash -ne '0f35b5abf3cbb5a3b4de7f96552c69b8d2488d1d49dd7f5f105173b1cb351bb2') {exit 1}"
exit /b %errorlevel%
:fail
echo Blad. Sprawdz plik HEX, sterownik USBasp, CON2 i zasilanie logiki. Nie uruchamiaj miernika.
:end
popd
pause
exit /b %rc%
