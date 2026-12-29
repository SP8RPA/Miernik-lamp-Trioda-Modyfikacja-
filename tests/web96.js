const fs=require('fs'),vm=require('vm'),assert=require('assert');
function script(name){return fs.readFileSync('CYD/src/'+name+'.h','utf8').split('<script>')[1].split('</script>')[0]}
const ids={},document={getElementById(id){return ids[id]||(ids[id]={value:'',setAttribute(){},querySelector(){return {outerHTML:'<table></table>'}}})}};
const data=JSON.parse(fs.readFileSync('CYD/build/live.json'));
let content,header={},printed=false;
const context=vm.createContext({document,location:{pathname:'/'},window:{print(){printed=true}},localStorage:{getItem(){return content},setItem(k,v){content=v}},console,assert,data,XMLHttpRequest:class{open(){} setRequestHeader(k,v){header[k]=v}upload={};send(){}},fetch:async(url)=>url.endsWith('latest')?{ok:true,json:async()=>({tag_name:'RC9.8',assets:[{name:'RC9_8_CYD40_APP.bin',size:400000,digest:'sha256:'+'1'.repeat(64)}]})}:{ok:true,arrayBuffer:async()=>new ArrayBuffer(400000)}});
document.querySelectorAll=()=>[];document.getElementById('config').remove=()=>{};
document.getElementById('size').value='2';document.getElementById('tol').value='5';
vm.runInContext(script('dashboard').split('setInterval(')[0],context);
vm.runInContext(`
show(data);assert(rows.length===3&&$('list').innerHTML.includes('Drukuj'));
saveNote(0,'maker','<test>');report96(0,false);assert($('paper').innerHTML.includes('&#60;test&#62;'));
let v=Array.from({length:8},(_,i)=>({...JSON.parse(JSON.stringify(rows[0])),num:i+1}));
assert(groups(v,4,5).length===2);v[0].sections[1].v[7]=999;assert(groups(v,4,5).length===1);
assert(groups(v,2,5).length===3);show(null);
`,context);assert(printed);
vm.runInContext(script('portal'),context);
vm.runInContext(`(async()=>{el('pin').value='12345678';await el('check').onclick();assert(candidate.size===400000);await el('get').onclick()})()`,context).then(()=>{assert(header['X-SHA256']==='1'.repeat(64));console.log('PASS Web history, print, escaping, pair, quartet, stale, mocked update')})
