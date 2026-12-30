#pragma once
static const char portal[] PROGMEM=R"PAGE(<!doctype html><html lang="pl"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Miernik lamp PRO · SP8RPA</title>
<style>
*{box-sizing:border-box}body{background:#071420;color:#eff8ff;font:16px/1.45 system-ui;margin:28px auto;padding:0 16px;max-width:580px}small{color:#55dfdb;font-weight:bold;letter-spacing:2px}h1{font-size:28px;margin:6px 0 16px}section{border:1px solid #264559;border-radius:15px;background:#102537;padding:18px;margin:14px 0}h2{font-size:20px;margin:0 0 6px}p{overflow-wrap:anywhere}p,label{color:#bfd2e3}input,button{width:100%;margin:6px 0 10px;padding:12px;border-radius:8px;font-size:16px;border:1px solid #34546b;color:white;background:#071420}button{background:#57e4c4;color:#082126;font-weight:bold;cursor:pointer}button:disabled{opacity:.5}#msg{color:#ffca72;position:sticky;top:0;background:#071420;padding:8px 0;overflow-wrap:any}summary{cursor:pointer;font-weight:bold}
</style><small>SP8RPA &nbsp; / &nbsp; RC9.7b</small><h1>Miernik lamp PRO</h1>
<label>Kod z ekranu CYD<input id="pin" inputmode="numeric" maxlength="8" autocomplete="off" placeholder="8 cyfr"></label>
<div id="msg" role="status">Tryb serwisowy. Pomiar wyłączony.</div>
<section><h2>Aktualizacja panelu</h2>Wybierz plik APP.bin dla CYD 2,8″. Po przesłaniu sprawdź sumę SHA-256 i zatwierdź na panelu.
<input type="file" id="file" accept=".bin"><button id="flash">Prześlij do CYD</button></section>
<section id="github"><h2>GitHub · CYD28</h2><p id="release">RC9.7b · Sprawdź aktualizację przez przeglądarkę z dostępem do internetu.</p><button id="check">Sprawdź wersję</button><button id="get" hidden>Pobierz i prześlij</button></section>
<section id="config"><details><summary>Połącz z domowym Wi-Fi</summary><p>Sieć 2,4 GHz. Po wysłaniu danych połącz telefon z domową siecią i otwórz nowy adres z ekranu CYD.</p>
<label>Nazwa sieci (SSID)<input id="ssid" autocomplete="off"></label>
<label>Hasło sieci<input type="password" id="pass" autocomplete="new-password"></label>
<button id="save">Połącz i zapamiętaj</button></details></section>
<script>
const el=id=>document.getElementById(id),msg=t=>el('msg').textContent=t;
if(!location.pathname.startsWith('/setup'))el('config').remove();
const repo='SP8RPA/Miernik-lamp-Trioda-Modyfikacja-', board='CYD28';
let candidate=null;
el('check').onclick=async()=>{
 candidate=null;el('get').hidden=true;
 const status=t=>el('release').textContent=t;
 status('Sprawdzam GitHub…');
 try{
  const github=async path=>{let r=await fetch('https://api.github.com/repos/'+repo+path,{cache:'no-store',credentials:'omit'});if(!r.ok)throw Error();return r.json()};
  let release=await github('/releases/latest'),tag=release.tag_name;
  let m=/^RC([0-9]+)[.]([0-9]+)$/.exec(tag);
  if(!m)throw Error();
  if(+m[1]<9||+m[1]===9&&+m[2]<=7)return status('Brak nowszego wydania. GitHub · '+tag);
  const name=tag.replace('.','_')+'_'+board+'_APP.bin';
  const asset=release.assets.find(a=>a.name===name);
  if(!asset||!/^sha256:[a-f0-9]{64}$/.test(asset.digest))return status(tag+' · brak zgodnego APP z SHA-256.');
  candidate={url:'https://raw.githubusercontent.com/'+repo+'/'+tag+'/OTA/'+name,hash:asset.digest.slice(7),size:asset.size};
  status(tag+' · '+(release.body||'').slice(0,480)+' · SHA-256 '+candidate.hash);el('get').hidden=false
 }catch{status('Nie udało się sprawdzić wydania. Sprawdź internet lub wybierz plik ręcznie.')}
};
el('get').onclick=async()=>{
 const c=candidate;if(!c)return;
 try{
  let r=await fetch(c.url,{credentials:'omit',cache:'no-store'});if(!r.ok)throw Error();
  let body=await r.arrayBuffer();if(body.byteLength!==c.size||body.byteLength>1310720)throw Error();
  send('/ota',body,c.hash)
 }catch{msg('Błąd pobierania APP. Użyj pliku z Releases.')}
};
function send(path,data,expected){
 const code=el('pin').value;if(!/^[0-9]{8}$/.test(code))return msg('Przepisz 8 cyfr z ekranu.');
 let x=new XMLHttpRequest();x.open('POST',path);x.setRequestHeader('X-CYD',code);if(expected)x.setRequestHeader('X-SHA256',expected);
 let lock=b=>document.querySelectorAll('button').forEach(e=>e.disabled=b);lock(true);
 x.upload.onprogress=e=>{if(e.lengthComputable)msg('Wysyłanie '+Math.round(100*e.loaded/e.total)+'%')};
 x.onload=()=>{msg(x.responseText);if(x.status!=200)lock(false)};
 x.onerror=()=>{msg('Sprawdź ekran CYD i adres sieci.');lock(false)};
 x.send(data)
}
el('flash').onclick=()=>{let f=el('file').files[0];if(!f||!f.name.toLowerCase().endsWith('.bin')||f.size>1310720||f.size<300000)return msg('Wybierz plik APP.bin');send('/ota',f)};
if(el('save'))el('save').onclick=()=>send('/wifi',el('ssid').value+'\n'+el('pass').value);
</script></html>)PAGE";
