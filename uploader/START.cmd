@echo off
setlocal
pushd "%~dp0" || exit /b 1
set "rc=1"
set "work=%TEMP%\SP8RPA-%RANDOM%-%RANDOM%"
mkdir "%work%" || exit /b 1
set "hex=%work%\flash.hex"
set "localhex=%CD%\RC9_6_M32_TC4426.hex"
set "pin=0f35b5abf3cbb5a3b4de7f96552c69b8d2488d1d49dd7f5f105173b1cb351bb2"
if /I "%~1"=="--offline" goto offline
echo Pobieram najnowszy HEX z GitHuba...
powershell.exe -NoProfile -NonInteractive -Command ^
 "$ErrorActionPreference='Stop'; [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12;" ^
 "$repo='SP8RPA/Miernik-lamp-Trioda-Modyfikacja-'; $r=Invoke-RestMethod ('https://api.github.com/repos/'+$repo+'/releases/latest') -TimeoutSec 25; $tag=$r.tag_name;" ^
 "if($r.draft -or $r.prerelease -or $tag -cnotmatch '^RC[0-9]{1,4}\.[0-9]{1,4}$' -or [version]$tag.Substring(2) -lt [version]'9.6'){throw 'Nieobslugiwane wydanie'};" ^
 "$name=$tag.Replace('.','_')+'_M32_TC4426.hex'; $assets=@($r.assets.Where({$_.name -ceq $name})); if($assets.Count -ne 1){throw 'Brak jednoznacznego HEX'}; $a=$assets[0];" ^
 "$url='https://github.com/'+$repo+'/releases/download/'+$tag+'/'+$name; if($a.browser_download_url -cne $url -or $a.state -ne 'uploaded' -or $a.size -lt 1 -or $a.size -gt 131072 -or $a.digest -cnotmatch '^sha256:[0-9a-f]{64}$'){throw 'Nieprawidlowe dane HEX'};" ^
 "$hash=$a.digest.Substring(7); if($tag -eq 'RC9.6' -and $hash -ne $env:pin){throw 'Zmieniony RC9.6'}; Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile $env:hex -TimeoutSec 30;" ^
 "if((Get-Item -LiteralPath $env:hex).Length -ne $a.size){throw 'Niepelny plik'}; Set-Content -LiteralPath ($env:hex+'.sha') -Value $hash -Encoding ASCII; Write-Host $name"
if errorlevel 1 (
 echo Pobieranie nieudane. Aby uzyc lokalnego RC9.6 uruchom OFFLINE.cmd.
 goto end
)
goto verify
:offline
echo Tryb lokalny RC9.6
copy /b "%localhex%" "%hex%" >nul || goto end
>"%hex%.sha" echo %pin%
:verify
call :check || goto fail
echo SHA-256 OK
if /I "%~1"=="--check" (
 set "rc=0"
 goto end
)
echo Odlacz wysokie napiecie i zasilanie stopni mocy. Sprawdz brak napiec.
echo Zapis zastapi Flash i moze skasowac EEPROM.
set "PATH=%CD%;%PATH%"
where avrdude.exe >nul 2>&1 || goto fail
pushd "%work%" || goto fail
call :program
set "rc=%errorlevel%"
popd
if not "%rc%"=="0" goto fail
goto end
:program
echo 1/3 Test USBasp i ATmega32
avrdude.exe -c usbasp -p m32 -B 100 -n -v || exit /b 2
set "reply="
set /p "reply=Wpisz numer z U4 (4426) aby zapisac, albo Enter aby anulowac: "
setlocal EnableDelayedExpansion
if not "!reply!"=="4426" (
 echo Anulowano.
 exit /b 0
)
endlocal
call :check || exit /b 1
echo 2/3 Zapis Flash
avrdude.exe -c usbasp -p m32 -B 100 -U flash:w:flash.hex:i || exit /b 3
echo 3/3 Weryfikacja
avrdude.exe -c usbasp -p m32 -B 100 -U flash:v:flash.hex:i || exit /b 4
echo OK - wgrano i zweryfikowano.
exit /b 0
:check
powershell.exe -NoProfile -NonInteractive -Command "$ErrorActionPreference='Stop'; if((Get-FileHash -LiteralPath $env:hex -Algorithm SHA256).Hash -ne (Get-Content -LiteralPath ($env:hex+'.sha'))){throw 'SHA-256'}"
exit /b %errorlevel%
:fail
echo Blad pliku, AVRDUDE lub USBasp. Nie uruchamiaj miernika.
:end
del /q "%hex%" "%hex%.sha" 2>nul
rmdir "%work%"
popd
if /I not "%~1"=="--check" pause
exit /b %rc%
