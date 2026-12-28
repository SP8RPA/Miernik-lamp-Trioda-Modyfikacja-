#pragma once
static const char dashboard[] PROGMEM=R"WEB(<!doctype html>
<html lang="pl"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>Miernik lamp PRO · SP8RPA</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#07131f;color:#f0f7fb;font:15px/1.45 system-ui,sans-serif;font-variant-numeric:tabular-nums}main{max-width:980px;margin:auto;padding:20px}
header,.row,footer,summary{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap}
header{padding-bottom:18px;border-bottom:1px solid #264155}header b{font-size:20px;letter-spacing:-.4px}svg{vertical-align:middle;margin-right:8px}em{color:#64e8dc;font-style:normal}
small,footer,.muted{color:#a7bfd2;font-size:13px}.badge{color:#66ecca;background:#133536;border-radius:20px;font-size:14px;padding:6px 13px}.bad{color:#ffbe87;background:#422b23}
section{padding:22px;border:1px solid #294356;border-radius:18px;background:linear-gradient(123deg,#112f43,#0c2131);margin:22px 0 30px}
h1,h2,p{margin:0}h1{font-size:36px;letter-spacing:-1px}h2{font-size:21px}.cap{letter-spacing:1.6px;font-size:11px;font-weight:700;color:#80dce5}
progress{width:100%;height:9px;accent-color:#5ce2cb;margin:12px 0 0}.grid{display:grid;grid-template-columns:repeat(4,1fr);gap:10px;margin-top:18px}.cell{border-radius:11px;background:#081926;padding:13px}.cell b{display:block;font-size:23px;margin-top:4px;font-weight:600}.cell i{font-style:normal;font-size:14px;color:#90b3ca}
button{color:#79ebdf;border:1px solid #39616d;border-radius:9px;background:#12313e;font:inherit;padding:9px 14px;cursor:pointer}button:disabled{opacity:.45}
details{border:1px solid #223c50;border-radius:12px;background:#102537;margin-top:9px;overflow:hidden}
summary{cursor:pointer;list-style:none;padding:15px 17px;flex-wrap:nowrap}summary::-webkit-details-marker{display:none}summary b{font-size:18px}summary span{margin-left:auto;text-align:right}summary:after{content:'+';color:#70e8da;font-size:21px}details[open] summary:after{content:'−'}
.table{overflow:auto}table{width:100%;text-align:right;border-collapse:collapse;white-space:nowrap}td,th{padding:9px 14px;border-top:1px solid #264155}td:first-child,th:first-child{text-align:left}th{font-size:13px;color:#b1cfe0;font-weight:500}footer{margin-top:24px;padding-top:15px;border-top:1px solid #264155}#note{margin:8px 0 12px}#state{max-width:100%}#warn{color:#ffbc77}
@media(max-width:680px){main{padding:14px}.grid{grid-template-columns:1fr 1fr;gap:7px}.cell{padding:10px}.cell b{font-size:20px}section{padding:15px}.cell small{font-size:12px}header b{font-size:17px}summary{padding:12px;gap:8px}summary span{font-size:13px}h1{font-size:30px}h2{font-size:19px}}
</style>
<main><header><b><svg width="35" height="32" viewBox="0 0 36 32" fill="none" stroke="#61e2d6" stroke-width="2.2" stroke-linejoin="round"><path d="M1 17h7l4-11 6 20 6-17 4 8h7"/></svg>Miernik lamp <em>PRO</em></b><span id="state" class="badge bad">Łączenie…</span></header>
<section><div class="row"><div><p id="label" class="cap">PANEL CYD</p><h1 id="lamp">—</h1></div><div id="phase" class="muted"></div></div>
<div id="sockets" style="display:flex;align-items:center;gap:12px;flex-wrap:wrap" class="muted"></div><progress id="progress" max="100" hidden></progress><div id="grid" class="grid"></div><p id="warn"></p></section>
<div class="row"><h2>Historia pomiarów</h2><button id="csv" disabled>Pobierz CSV</button></div>
<p class="muted" id="note">Ostatnie 20 wyników zapisanych w panelu</p><div id="list"></div>
<footer><span>SP8RPA · AVT5229 · RC9.5</span><span id="stamp">Tylko podgląd</span></footer></main>
<script>
const $=s=>document.getElementById(s),set=(s,v)=>$(s).textContent=v;
const names=['Żarzenie','Prąd żarzenia','Siatka G1','Anoda','Prąd anody','Siatka G2','Prąd G2','Nachylenie S','Opór R','Wzmocnienie K'];
const unit=['V','mA','V','V','mA','V','mA','mA/V','kΩ','V/V'];
const scale=[10,0.1,-10,1,100,1,100,10,10,10],digits=[1,0,1,0,2,0,2,1,1,1];
const val=(v,i,id=0)=>!v||i>=7&&(v[i]>=999||id>=98||i===9&&id>=79)?'—':(v[i]/scale[i]).toFixed(digits[i]).replace('.',',');
let rows=[],old='',last=0;
function historyRows(d){
 const key=JSON.stringify(d.history);if(key===old)return;old=key;rows=d.history;
 $('csv').disabled=!rows.length;
 $('list').innerHTML=rows.map((h,j)=>{
 let a=h.sections,columns=a.map((s,k)=>'<th>'+(h.id>=98?'A':'Sekcja ')+(k+1)+'</th>').join('');
 let body=names.map((n,i)=>'<tr><td>'+n+' · '+unit[i]+'</td>'+a.map(s=>'<td>'+val(s.v,i,h.id)+'</td>').join('')+'</tr>').join('');
 return '<details><summary><small>#'+(d.rev-j)+'</small><b>'+h.name+'</b><span>Ia &nbsp;'+a.map(s=>val(s.v,4)).join(' / ')+' mA</span></summary><div class="table"><table><thead><tr><th>Parametr</th>'+columns+'</tr></thead><tbody>'+body+'</tbody></table></div></details>';
 }).join('')||'<p class="muted">Brak zakończonych pomiarów.</p>';
}
$('csv').onclick=()=>{
 let a=[['Lampa','Sekcja',...names.map((n,i)=>n+' ['+unit[i]+']')]];
 for(let h of rows)h.sections.forEach((s,j)=>a.push([h.name,j+1,...names.map((n,i)=>val(s.v,i,h.id))]));
 let el=document.createElement('a');el.href=URL.createObjectURL(new Blob(['\ufeff'+a.map(r=>r.join(';')).join('\r\n')],{type:'text/csv;charset=utf-8'}));el.download='SP8RPA_pomiary.csv';el.click();setTimeout(()=>URL.revokeObjectURL(el.href),5000);
};
function show(d){
 const ok=d&&d.online;
 $('state').className='badge'+(ok&&!d.fault?'':' bad');set('state',d?d.status:'Brak połączenia z CYD');
 set('lamp',d?d.name:'—');set('label',d&&d.run?'TRWA POMIAR':'WYBRANA LAMPA');
 set('phase',!ok?'Dane bieżące niedostępne':d.run?'Sekcja '+d.part+' / '+d.parts+' · '+d.progress+'% · pozostało '+d.left+' s':'Odczyty bieżące');
 const pos=[[20,42],[54,22],[54,62],[88,42],[122,22],[122,62],[177,22],[177,62],[211,42]];
 $('sockets').innerHTML=!d?'':d.socket==='J'?'Adapter J · gniazda bananowe':'Podstawka '+d.socket+' · widok z góry<svg width="231" height="84" viewBox="0 0 231 84">'+pos.map(([x,y],i)=>{
 const l='ABCDEFGHI'[i],on=l===d.socket;
 return '<circle cx="'+x+'" cy="'+y+'" r="'+([0,3,8].includes(i)?19:15)+'" fill="'+(on?'#ffbf5c':'#173248')+'" stroke="'+(on?'#ffbf5c':'#92acbd')+'"/><text x="'+x+'" y="'+(y+5)+'" text-anchor="middle" fill="'+(on?'#07131f':'#e3f2ff')+'">'+l+'</text>'
 }).join('')+'</svg>';
 $('progress').hidden=!(d&&d.run);$('progress').value=d?d.progress:0;
 $('grid').innerHTML=names.slice(0,7).concat('Radiator').map((n,i)=>'<div class="cell"><small>'+n+'</small><b>'+(!ok?'—':i===7?d.temp:val(d.live,i))+' <i>'+(i===7?'°C':unit[i])+'</i></b></div>').join('');
 set('warn',d&&d.fault?'Kod alarmu '+d.fault+' · sprawdź panel miernika.':'');
 if(d){historyRows(d);set('note',d.saved?'Ostatnie 20 wyników · dotknij wpisu, aby zobaczyć szczegóły.':'Błąd zapisu historii w pamięci CYD. Pobierz CSV przed restartem.');set('stamp','Tylko podgląd · '+new Date().toLocaleTimeString('pl-PL'));}
 else set('note','Historia z ostatniego odczytu. Sprawdź Wi-Fi lub tryb serwisowy.');
}
async function refresh(){
 const ac=new AbortController(),timer=setTimeout(()=>ac.abort(),2200);
 try{let r=await fetch('/api/live',{signal:ac.signal,cache:'no-store'});if(!r.ok)throw Error();let d=await r.json();show(d);last=Date.now();}
 catch(e){show(null)}finally{clearTimeout(timer);setTimeout(refresh,1000)}
}
setInterval(()=>{if(last&&Date.now()-last>3500){show(null);last=0}},1000);refresh();
</script></html>)WEB";
