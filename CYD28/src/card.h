void categories(){
 head("Rodzaj lampy");
 for(int k=0;k<10;k++){
  int x=12+k%2*232,y=49+k/2*44,n=0;
  for(int j=0;j<lampCount;j++){if(member(j,k))n++;if(doubleTube(j))j++;}
  rect(x,y,224,40,k==category?cyan:panel,6);
  txt(x+11,y+20,types[k],1,k==category?bg:white);
  txt(x+212,y+20,fmt(n),1,k==category?bg:cyan,1);hit(x,y,224,40,50+k);
 }
 btn(12,271,144,43,"Wstecz",Back97);btn(164,271,304,43,types[10],86,cyan);
}
const char* val(int x,int dec,const char*unit){return x?fmt(x,dec,unit):"--";}
void card(){
 bool ez=rectifier97(sel);int i=sel+(doubleTube(sel)?cardPart:0);
 auto &d=db[i];auto &m=meta[i];head(d.name);
 txt(i>=113?194:145,22,i>=113?d.code[0]=='J'?"J":"":m.alias[0]?m.alias:shortType[m.group],1,cyan);
 if(doubleTube(sel))btn(327,50,141,42,cardPart?"Anoda 2 / 2":"Anoda 1 / 2",46,button);
 txt(15,70,page==Card?"Punkt pomiarowy":page==Bounds?"Granice z karty":"Progi programu",1,gold);
 auto row=[](int j,const char*a,const char*b,const char*c,const char*d){
  int y=113+37*j;
  for(int h=0;h<2;h++){int x=12+h*232;rect(x,y-17,224,34,panel,4);txt(x+8,y,h?c:a,0,dim);txt(x+215,y,h?d:b,1,white,1);}
 };
 if(page==Card){
  row(0,"Żarzenie",d.h?fmt(d.h,1," V"):fmt(d.ih*10,0," mA"),"Grzanie",fmt((d.code[2]-48)*60,0," s"));
  row(1,ez?"Zasilacz":"Ua",fmt(d.a,0," V"),ez?"Szeregowo":model97(i)?"Ia szac.":"Ia ref.",ez?"10 kOhm":fmt(d.ia,1," mA"));
  row(2,"G1 (-V)",val(d.g,1," V"),"G2",val(d.g2,0," V"));
  row(3,model97(i)?"Ig2 szac.":"Ig2 ref.",val(d.i2,2," mA"),model97(i)?"S szac.":"S ref.",d.s>=999?"--":val(d.s,1," mA/V"));
  txt(240,245,i==118?"Ig2 do 1 mA / bez oceny":model97(i)?"Model / Ia, Ig2 i S szacowane / bez oceny":i==35?"G1 z Rk 230 Ohm / bez oceny S":i>=108?"Sprawdź oznaczenie i podstawkę":revised97(i)?"RC9.7c / obniżony punkt pomiarowy":ez?"Test DC / po jednym rezystorze na anodę":i>=79?"Punkt z RC6 / wartości orientacyjne":"Punkt z RC7 / sprawdź odmianę",0,dim,2);
 }else if(page==Bounds){
  if(ez){
   txt(240,123,"Test przewodzenia DC",2,white,2);
   txt(240,161,"100 V przed rezystorem / do ok. 10 mA",1,cyan,2);
   txt(240,195,"Nie ocenia pełnego obciążenia ani przebicia",0,dim,2);
  }else{
   row(0,"Ua",val(m.ma,0," V"),"Pa",val(m.pa,2," W"));
   row(1,"Ug2",val(m.mg,0," V"),"Pg2",val(m.pg,2," W"));
   row(2,"Ik",val(m.ik,1," mA"),model97(i)?"Pa szac.":"Pa ref.",fmt((d.a*d.ia+50)/100,2," W"));
   txt(240,219,"Dla wersji ze źródła / sprawdź odmianę",0,gold,2);
  }
  txt(114,245,"Źródło",0,dim);txt(360,245,m.source,1,cyan,1);
 }else{
  row(0,"Ia",val(m.ca,2," mA"),"Ig2",val(m.cg,2," mA"));
  row(1,"Pa",val(m.cp,2," W"),"Pg2",val(m.cpg,2," W"));
  if(!ez)row(2,"Ik",val(m.ik,1," mA"),"Zwłoka","50 ms");
  else txt(240,188,"Wyłączenie po wykryciu przekroczenia",0,dim,2);
  txt(240,222,"Pierwszy przekroczony próg przerywa pomiar",0,gold,2);
  txt(240,245,"Pozostałe zabezpieczenia opisano w instrukcji",0,dim,2);
 }
 btn(12,262,123,49,"Wstecz",Back97);
 btn(141,262,153,49,page==Card?"Granice":"Parametry",page==Card?Bounds:Card,cyan);
 btn(300,262,168,49,page==Stops?"Granice":"Progi STOP",page==Stops?Bounds:47);
}
