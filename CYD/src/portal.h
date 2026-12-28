#pragma once
static const char portal[] PROGMEM=R"PAGE(<!doctype html><html lang="pl"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Miernik lamp PRO · SP8RPA</title>
<style>
*{box-sizing:border-box}body{background:#071420;color:#eff8ff;font:16px/1.45 system-ui;margin:28px auto;padding:0 16px;max-width:580px}small{color:#55dfdb;font-weight:bold;letter-spacing:2px}h1{font-size:28px;margin:6px 0 16px}section{border:1px solid #264559;border-radius:15px;background:#102537;padding:18px;margin:14px 0}h2{font-size:20px;margin:0 0 6px}p,label{color:#bfd2e3}input,button{width:100%;margin:6px 0 10px;padding:12px;border-radius:8px;font-size:16px;border:1px solid #34546b;color:white;background:#071420}button{background:#57e4c4;color:#082126;font-weight:bold;cursor:pointer}button:disabled{opacity:.5}#msg{color:#ffca72;position:sticky;top:0;background:#071420;padding:8px 0;overflow-wrap:any}summary{cursor:pointer;font-weight:bold}
</style><small>SP8RPA &nbsp; / &nbsp; RC9.5</small><h1>Miernik lamp PRO</h1>
<label>Kod z ekranu CYD<input id="pin" inputmode="numeric" maxlength="8" autocomplete="off" placeholder="8 cyfr"></label>
<div id="msg" role="status">Tryb serwisowy. Pomiar wyłączony.</div>
<section><h2>Aktualizacja panelu</h2>Wybierz plik APP.bin dla CYD 4″. Po przesłaniu sprawdź sumę SHA-256 i zatwierdź na panelu.
<input type="file" id="file" accept=".bin"><button id="flash">Prześlij do CYD</button></section>
<section id="config"><details><summary>Połącz z domowym Wi-Fi</summary><p>Sieć 2,4 GHz. Po wysłaniu danych połącz telefon z domową siecią i otwórz nowy adres z ekranu CYD.</p>
<label>Nazwa sieci (SSID)<input id="ssid" autocomplete="off"></label>
<label>Hasło sieci<input type="password" id="pass" autocomplete="new-password"></label>
<button id="save">Połącz i zapamiętaj</button></details></section>
<script>
const el=id=>document.getElementById(id),msg=t=>el('msg').textContent=t;
if(!location.pathname.startsWith('/setup'))el('config').remove();
function send(path,data){
 const code=el('pin').value;if(!/^[0-9]{8}$/.test(code))return msg('Przepisz 8 cyfr z ekranu.');
 let x=new XMLHttpRequest();x.open('POST',path);x.setRequestHeader('X-CYD',code);
 let lock=b=>document.querySelectorAll('button').forEach(e=>e.disabled=b);lock(true);
 x.upload.onprogress=e=>{if(e.lengthComputable)msg('Wysyłanie '+Math.round(100*e.loaded/e.total)+'%')};
 x.onload=()=>{msg(x.responseText);if(x.status!=200)lock(false)};
 x.onerror=()=>{msg('Sprawdź ekran CYD i adres sieci.');lock(false)};
 x.send(data)
}
el('flash').onclick=()=>{let f=el('file').files[0];if(!f||!f.name.toLowerCase().endsWith('.bin')||f.size>1310720||f.size<300000)return msg('Wybierz plik APP.bin');send('/ota',f)};
if(el('save'))el('save').onclick=()=>send('/wifi',el('ssid').value+'\n'+el('pass').value);
</script></html>)PAGE";
