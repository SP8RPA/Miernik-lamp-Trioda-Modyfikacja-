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
input,select{max-width:100%;background:#07131f;color:#fff;padding:9px;border:1px solid #47708a;border-radius:8px;font:inherit}.tools,#alarms{padding:14px}.tools .row,#match{margin-top:12px}.light{background:#edf5fa;color:#15304a}.light section,.light details,.light input,.light select,.light button,.light .cell{background:white;color:#15304a}.light :is(small,.muted,th,footer,em,.cell i,.cap,#warn){color:#245c70}
#paper,[hidden]{display:none!important}
@media print{body{background:white!important;color:black!important}main{display:none}#paper{display:block!important}#paper *{color:black!important}#paper .table{overflow:visible;margin:16px 0}.label96{width:65mm;font-size:9pt}.label96 h2{font-size:12pt}#paper p{overflow-wrap:anywhere}}
</style>
<main><header><b><svg width="35" height="32" viewBox="0 0 36 32" fill="none" stroke="#61e2d6" stroke-width="2.2" stroke-linejoin="round"><path d="M1 17h7l4-11 6 20 6-17 4 8h7"/></svg>Miernik lamp <em>PRO</em></b><button id="theme">Jasny / ciemny</button><span id="state" class="badge bad">Łączenie…</span></header>
<section><div class="row"><div><p id="label" class="cap">PANEL CYD</p><h1 id="lamp">—</h1></div><div id="phase" class="muted"></div></div>
<div id="sockets" style="display:flex;align-items:center;gap:12px;flex-wrap:wrap" class="muted"></div><progress id="progress" max="100" hidden></progress><div id="grid" class="grid"></div><div id="chart" hidden><p id="peak"></p><svg viewBox="0 0 620 96" width="100%"><polyline id="plot" stroke="#159caa" stroke-width="2" fill="none"/></svg></div><p id="warn"></p></section>
<div class="row"><h2>Historia pomiarów</h2><button id="csv" disabled>Pobierz CSV</button></div>
<section><div class="row"><input id="filter" type="search" placeholder="Lampa, numer lub opis"><select id="size"><option value="2">Pary</option><option value="4">Kwartety</option></select><label>Tolerancja <input id="tol" type="number" min="1" max="25" value="5"> %</label></div>
<div id="match"></div><small>Najmniejsze różnice Ia i S wśród widocznych prób. Każda próba tylko raz. Opisy są lokalne dla tej przeglądarki.</small></section>
<details><summary>Dziennik alarmów</summary><div id="alarms"></div></details><p class="muted" id="note">Ostatnie 20 wyników zapisanych w panelu</p><div id="list"></div>
<section><h2>Porównaj dwie próby</h2><p class="muted">Wybierz dwa wyniki tego samego typu lampy.</p><div class="row"><select id="left"></select><select id="right"></select></div><div class="table" id="cmp"></div></section><footer><span>SP8RPA · AVT5229 · RC9.7c</span><span id="stamp">Tylko podgląd</span></footer></main><article id="paper"></article>
<script>
const $=s=>document.getElementById(s),set=(s,v)=>$(s).textContent=v;
const names=['Żarzenie','Prąd żarzenia','Siatka G1','Anoda','Prąd anody','Siatka G2','Prąd G2','Nachylenie S','Opór R','Wzmocnienie K'];
const unit=['V','mA','V','V','mA','V','mA','mA/V','kΩ','V/V'];
const scale=[10,0.1,-10,1,100,1,100,10,10,10],digits=[1,0,1,0,2,0,2,1,1,1];
const ez97=id=>id>=98&&id<108;
const val=(v,i,id=0)=>!v||i>=7&&(v[i]>=999||ez97(id)||i===9&&id>=79&&id<108)?'—':(v[i]/scale[i]).toFixed(digits[i]).replace('.',',');
let rows=[],old='',last=0;
const esc=x=>String(x).replace(/[&<>"']/g,c=>'&#'+c.charCodeAt(0)+';');
function key96(h){return 'sp8rpa96/'+h.num+'/'+h.id+'/'+JSON.stringify(h.sections.map(s=>s.v))}
function memo(h){try{return JSON.parse(localStorage.getItem(key96(h)))||{}}catch{return {}}}
function saveNote(i,field,value){try{let h=rows[i];localStorage.setItem(key96(h),JSON.stringify({...memo(h),[field]:value}))}catch{set('note','Brak pamięci przeglądarki. Opis niezapisany.')}}
function grade(h,s){
 if(ez97(h.id))return 'Test porównawczy DC';
 if(h.id<=-200)return "Archiwum / inny punkt";
 if(!s.ia||!s.s||s.v[7]>=999)return 'Brak oceny';
 let a=Math.round(10*s.v[4]/s.ia),b=Math.round(100*s.v[7]/s.s),m=Math.min(a,b);
 return 'Ia '+a+'% · S '+b+'% · '+(h.id>=79&&h.id<108?'orientacyjnie':Math.max(a,b)>120?'sprawdź':m>=100?'bardzo dobra':m>=85?'dobra':m>=70?'użyteczna':m>=40?'słaba':'bardzo słaba')
}
function diff(a,b){return a+b?200*Math.abs(a-b)/(a+b):Infinity}
function fit(a,b){
 if(a.id!==b.id||ez97(a.id)||a.sections.length!==b.sections.length)return null;
 let ia=0,s=0;
 for(let k=0;k<a.sections.length;k++){
  let x=a.sections[k].v,y=b.sections[k].v;
  if(!x[4]||!y[4]||!x[7]||!y[7]||x[7]>=999||y[7]>=999||!x[3]||!y[3]||diff(x[3],y[3])>3||(x[0]||y[0])&&diff(x[0],y[0])>5||Math.abs(x[2]-y[2])>1||Math.abs(x[5]-y[5])>3)return null;
  ia=Math.max(ia,diff(x[4],y[4]));s=Math.max(s,diff(x[7],y[7]))
 }
 return [ia,s]
}
function groups(data,n,t){
 let candidates=[],picked=[],taken=new Set();
 function find(idx,item,ia,s){
  if(item.length===n){candidates.push({item,ia,s,max:Math.max(ia,s)});return}
  outer:for(let j=idx;j<data.length;j++){
   let x=ia,y=s;
   for(let h of item){let m=fit(h,data[j]);if(!m||Math.max(...m)>t)continue outer;x=Math.max(x,m[0]);y=Math.max(y,m[1])}
   find(j+1,item.concat(data[j]),x,y)
  }
 }
 find(0,[],0,0);
 for(let g of candidates.sort((a,b)=>a.max-b.max||a.ia+a.s-b.ia-b.s)){
  if(g.item.some(h=>taken.has(h)))continue;
  picked.push(g);g.item.forEach(h=>taken.add(h))
 }
 return picked
}
function filter96(){
 let q=$('filter').value.toLowerCase(),visible=rows.filter((h,i)=>{
  let ok=(h.name+' #'+h.num+' '+Object.values(memo(h)).join(' ')).toLowerCase().includes(q);
  $('rec'+i).hidden=!ok;return ok
 });
 let g=groups(visible,+$('size').value,Math.min(25,Math.max(1,+$('tol').value)));
 $('match').innerHTML=g.map(v=>'<p><b>'+v.item[0].name+' &nbsp; '+v.item.map(h=>'#'+h.num).join(' + ')+'</b> · ΔIa '+v.ia.toFixed(2)+'% · ΔS '+v.s.toFixed(2)+'%</p>').join('')||'Brak zestawu w tolerancji.'
}
function bars96(h){
 if(ez97(h.id)||h.id<=-200)return '';
 let chart='';
 for(let s of h.sections){
  for(let [name,v] of [['Ia',s.ia?10*s.v[4]/s.ia:null],['S',s.s&&s.v[7]<999?100*s.v[7]/s.s:null]]){
   if(v===null)continue;
   chart+='<div>'+name+' &nbsp; <svg width="244" height="16"><rect x="1" y="1" width="240" height="14" fill="none" stroke="#667788"/><rect x="1" y="1" width="'+Math.min(240,v*2)+'" height="14" fill="#287c94"/><path d="M201 0v16" stroke="black"/></svg>'+Math.round(v)+'%</div>'
  }
 }
 return chart
}
function report96(i,label){
 let h=rows[i],m=memo(h),r=$('paper');r.className=label?'label96':'';
 r.innerHTML='<h2>'+esc(h.name)+' · #'+h.num+'</h2><p>'+esc(m.maker||'')+' '+esc(m.sn||'')+'</p>'+
 h.sections.map((s,k)=>'<p>'+(k+1)+'. '+grade(h,s)+'</p>').join('')+
 (label?'':bars96(h)+$('rec'+i).querySelector('.table').outerHTML+'<p>'+esc(m.note||'')+'</p><p>Ocena orientacyjna w podanym punkcie pracy.</p>')+
 '<small>SP8RPA · RC9.7c · wydruk '+new Date().toLocaleDateString('pl-PL')+'</small>';
 window.print()
}
function tools96(h,i){
 let m=memo(h);
 return '<div class="tools">'+h.sections.map((s,k)=>'<p>'+(k+1)+'. '+grade(h,s)+'</p>').join('')+'<div class="row">'+
 [['maker','Producent'],['sn','Numer lampy'],['note','Notatka']].map(([key,title])=>'<label>'+title+'<br><input maxlength="90" value="'+esc(m[key]||'')+'" oninput="saveNote('+i+',\''+key+'\',this.value)"></label>').join('')+
 '<button onclick="report96('+i+',false)">Drukuj / PDF</button><button onclick="report96('+i+',true)">Etykieta</button></div></div>'
}
let samples=[],prevRun=false;
function graph(d){
 if(!d)return;
 if(d.run){
  if(!prevRun)samples=[];
  samples.push(d.live[4]/100);if(samples.length>180)samples.shift();
  let peak=Math.max(...samples),max=Math.max(0.1,peak);
  $('plot').setAttribute('points',samples.map((v,i)=>[i*620/Math.max(1,samples.length-1),90-v*84/max].join(',')).join(' '));
  set('peak','Ia · maksimum '+peak.toFixed(2)+' mA · do 180 próbek');
  $('chart').hidden=false
 }
 prevRun=d.run;
 $('alarms').innerHTML=d.alarms.map(([label,h,a,g,ih,ia,temp])=>'<p>'+esc(label)+' · H '+h/10+' V · A '+a+' V · G2 '+g+' V · Ih '+ih*10+' mA · Ia '+ia/100+' mA · '+temp+' °C</p>').join('')||'Brak alarmów'
}
$('filter').oninput=$('size').onchange=$('tol').oninput=filter96;
$('theme').onclick=()=>document.body.classList.toggle('light');

function compareRows(){
 let a=rows[+$('left').value],b=rows[+$('right').value];
 if(!a||!b||a===b||a.id!==b.id){set('cmp','Potrzebne dwie różne próby tego samego typu.');return}
 let t='<table><tr><th>Sekcja</th><th>#'+a.num+'</th><th>#'+b.num+'</th><th>Różnica</th></tr>';
 a.sections.forEach((s,j)=>{
  for(let i of ez97(a.id)?[4]:[4,7]){
   let x=s.v,y=b.sections[j].v,p=diff(x[i],y[i]);
   t+='<tr><td>'+(j+1)+' · '+(i===4?'Ia':'S')+' ['+unit[i]+']</td><td>'+val(x,i,a.id)+'</td><td>'+val(y,i,a.id)+'</td><td>'+(!Number.isFinite(p)||i===7&&Math.max(x[i],y[i])>=999?'—':p.toFixed(2)+'%')+'</td></tr>'
  }
 });
 $('cmp').innerHTML=t+'</table>'+(!fit(a,b)?'<small>Sprawdź warunki pomiaru i dostępność danych. Poza automatycznym doborem.</small>':'')
}
function historyRows(d){
 const key=JSON.stringify(d.history);if(key===old)return;old=key;rows=d.history;
 $('csv').disabled=!rows.length;
 for(let id of ['left','right']){
  $(id).innerHTML=rows.map((h,i)=>'<option value="'+i+'">#'+h.num+' · '+h.name+'</option>').join('');
  $(id).onchange=compareRows
 }
 let j=rows.findIndex((h,i)=>i>0&&h.id===rows[0].id);
 $('right').value=String(j<0?0:j);compareRows();
 $('list').innerHTML=rows.map((h,j)=>{
 let a=h.sections,columns=a.map((s,k)=>'<th>'+(ez97(h.id)?'A':'Sekcja ')+(k+1)+'</th>').join('');
 let body=names.map((n,i)=>'<tr><td>'+n+' · '+unit[i]+'</td>'+a.map(s=>'<td>'+val(s.v,i,h.id)+'</td>').join('')+'</tr>').join('');
 return '<details id="rec'+j+'"><summary><small>#'+h.num+'</small><b>'+h.name+'</b><span>Ia &nbsp;'+a.map(s=>val(s.v,4)).join(' / ')+' mA</span></summary><div class="table"><table><thead><tr><th>Parametr</th>'+columns+'</tr></thead><tbody>'+body+'</tbody></table></div>'+tools96(h,j)+'</details>';
 }).join('')||'<p class="muted">Brak zakończonych pomiarów.</p>';filter96();
}
$('csv').onclick=()=>{
 let a=[['Próba','Lampa','Sekcja',...names.map((n,i)=>n+' ['+unit[i]+']')]];
 for(let h of rows)h.sections.forEach((s,j)=>a.push([h.num,h.name,j+1,...names.map((n,i)=>val(s.v,i,h.id))]));
 let el=document.createElement('a');el.href=URL.createObjectURL(new Blob(['\ufeff'+a.map(r=>r.join(';')).join('\r\n')],{type:'text/csv;charset=utf-8'}));el.download='SP8RPA_pomiary.csv';el.click();setTimeout(()=>URL.revokeObjectURL(el.href),5000);
};
function show(d){
 const ok=d&&d.online;graph(d);
 $('state').className='badge'+(ok&&!d.fault?'':' bad');set('state',d?d.status:'Brak połączenia z CYD');
 set('lamp',d?d.name:'—');set('label',d&&d.run?'TRWA POMIAR':'WYBRANA LAMPA');
 set('phase',!ok?'Dane bieżące niedostępne':d.heat?'Nagrzewanie · '+d.heat+' s':d.run?'Sekcja '+d.part+' / '+d.parts+' · '+d.progress+'% · pozostało '+d.left+' s':'Odczyty bieżące');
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
