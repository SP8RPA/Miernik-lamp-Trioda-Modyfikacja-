void diodeSocket(int n,const char*pins){
 if(page==Point){
  txt(240,73,"Dwie anody / 100 V DC przed rezystorem",1,cyan,2);
  txt(240,111,"A1 i A2 osobno przez 10 kOhm / 25 W",1,white,2);
  txt(240,149,"H1 i H2 z AVT / 6,3 V",1,gold,2);
  txt(240,187,"G1 i G2 pozostają wolne",1,white,2);
  txt(240,226,"Tylko porównanie przy małym prądzie",0,dim,2);
  foot("Gniazda",Bananas,"Wstecz",Back97);return;
 }
 {
  for(int j=0;j<n;j++){auto o=pos[n-7][j];int k=pins[j]=='-'?0:pins[j]-'0';
   rect(102+o[0],129+o[1],29,29,panel,8);txt(116+o[0],143+o[1],fmt(j+1),1,white,2);
   txt(116+o[2],143+o[3],labels[k],0,signalColor(k),2);}
  txt(116,143,"LUTY",0,cyan,2);txt(116,232,n==8?"klucz":"przerwa",0,gold,2);
  txt(227,76,"Widok od spodu",1,cyan);
  txt(227,118,"A1 przez 10 kOhm",1);txt(227,151,"A2 przez 10 kOhm",1);
  txt(227,192,"Żarzenie z AVT",1,gold);txt(227,223,"G1 i G2 wolne",0,dim);
 }
 btn(12,259,118,51,"Wstecz",Back97);btn(137,259,174,51,"Gniazda",Bananas);btn(318,259,150,51,"Nastawy",Point);
}
void diodeResult(){
 head(db[sel].name);txt(150,22,"Test DC",1,cyan);
 auto v=record[sampleId].value;
 for(int j=0;j<2;j++){
  int x=12+j*232;rect(x,56,224,112,panel,7);
  txt(x+14,77,j?"A2":"A1",1,cyan);txt(x+205,77,fmt(v[j].a,0," V"),1,dim,1);
  txt(x+14,111,fmt(v[j].ia,2," mA"),2);
  int dv=v[j].a*10-v[j].ia;
  txt(x+14,146,"Uf ok.",0,dim);txt(x+205,146,!v[j].ia?"--":dv<=0?"sprawdź":fmt((dv+5)/10,0," V"),1,gold,1);
 }
 int a=v[0].ia,b=v[1].ia;
 txt(240,193,!a||!b?"Sprawdź przewodzenie i adapter":"Różnica prądu anod",1,white,2);
 txt(240,220,delta(a,b),1,cyan,2);
 txt(240,242,"Test porównawczy przy małym prądzie",0,gold,2);
 resultFooter97(true);
}
