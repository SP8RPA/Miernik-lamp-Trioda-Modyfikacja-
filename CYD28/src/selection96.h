// History index zero is the most recent completed measurement.
uint32_t numbers[20]={};
struct Alarm96 {uint16_t fault,reason,h,a,g2,ih,ia,temp,actual,limit;};
Alarm96 alarms[6]={};
int alarmCount=0,alarmAt=0;
uint16_t alarmKey=0;
bool alarmChanged=false;
void observeAlarm(){
 if(!online)return;
 if(link.state!=TRIPPED){alarmKey=0;return;}
 const Values& v=diag95()?link.second:link.live;
 int reason=diag95()?v.s:0;
 uint16_t key=(link.fault<<8)|reason;
 if(!key||key==alarmKey)return;
 alarmKey=key;
 for(int k=5;k>0;k--)alarms[k]=alarms[k-1];
 alarms[0]={link.fault,(uint16_t)reason,v.h,v.a,v.g2,v.ih,v.ia,link.temp,0,0};
 if(diag95()&&link.first.k==0x9701){
  alarms[0].actual=link.first.h;alarms[0].limit=link.first.ih;
 }
 if(alarmCount<6)++alarmCount;
 alarmChanged=true;
}
const char* reason96(int f,int s){
 if(f&32)return "Utrata łączności podczas pomiaru";
 if(f&128){
  const char* names[]={"Przekroczony limit","Żarzenie w spoczynku","Anoda w spoczynku","G2 w spoczynku","Limit podczas pomiaru","Błąd końca pomiaru","Limit żarzenia","Limit napięcia anody","Limit napięcia G2","Limit prostownika","Limit prądu lub mocy","Brak prądu żarzenia","Żarzenie poza zakresem","Prąd anody Ia","Prąd siatki Ig2","Prąd Ia + Ig2","Moc anody Pa","Moc siatki Pg2","Moc Pa + Pg2"};
  return names[s>=0&&s<=18?s:0];
 }
 if(f&64)return "Błąd polaryzacji lub żarzenia";
 if(f&16)return "Czujnik LM35 lub pomiar ADC";
 if(f&8)return "Przegrzanie radiatora";
 if(f&4)return "Przeciążenie G2";
 if(f&2)return "Przeciążenie anody";
 if(f&1)return "Przeciążenie żarzenia";
 return "";
}
void threshold97(int y,int reason,int actual,int limit){
 const char*unit=reason>=16?" W":reason>=13?" mA":" ADC";
 int d=reason>=13?2:0;
 txt(18,y,"Odczyt",0,dim);txt(91,y,fmt(actual,d,unit),0,white);
 txt(249,y,"Próg",0,dim);txt(311,y,fmt(limit,d,unit),0,gold);
}
void alarmPage(){
 head("Dziennik alarmów");
 if(!alarmCount)txt(240,150,"Brak zapisanych alarmów",1,dim,2);
 else{
 const auto &v=alarms[alarmAt];
 txt(240,68,reason96(v.fault,v.reason),1,gold,2);
 metric(12,89,"Żarzenie",fmt(v.h,1," V"));metric(166,89,"Anoda",fmt(v.a,0," V"));metric(320,89,"G2",fmt(v.g2,0," V"));
 metric(12,158,"Prąd żarzenia",fmt(v.ih*10,0," mA"));metric(166,158,"Ia",fmt(v.ia,2," mA"));metric(320,158,"LM35",fmt(v.temp,0," °C"));
 if(v.limit)threshold97(237,v.reason,v.actual,v.limit);else txt(240,237,alarmAt?fmt(alarmAt,0," alarmów wstecz"):"Ostatni alarm",0,dim,2);
 }
 foot("Wstecz",Back97,alarmAt+1<alarmCount?"Starszy":"Najnowszy",66);
}
int tol=5,howMany=2,anchor=0;
int diff96(int a,int b){return a+b?(20000*(a>b?a-b:b-a)+a+b-1)/(a+b):20000;}
struct Fit{int ids[4],ia,s;};
Fit best;
int peak(int a,int b){return a>b?a:b;}
bool compare96(Fit&g,int j,int k){
 int id=hist[j];if(id!=hist[k]||rectifier97(id)||(revised97(id)&&prior97[j]!=prior97[k])||legacy84(id,record[j])!=legacy84(id,record[k]))return false;
 for(int h=0;h<=int(doubleTube(id));h++){
  auto &a=record[j].value[h],&b=record[k].value[h];
  if(!a.ia||!b.ia||!a.s||!b.s||a.s>=999||b.s>=999||!a.a||!b.a)return false;
  if((a.h||b.h)&&diff96(a.h,b.h)>500)return false;
  if(diff96(a.a,b.a)>300||abs(int(a.g)-int(b.g))>1||abs(int(a.g2)-int(b.g2))>3)return false;
  g.ia=peak(g.ia,diff96(a.ia,b.ia));g.s=peak(g.s,diff96(a.s,b.s));
 }
 return true;
}
void find96(Fit g,int size,int first){
 if(size==howMany){
  if(peak(g.ia,g.s)<peak(best.ia,best.s)||(peak(g.ia,g.s)==peak(best.ia,best.s)&&g.ia+g.s<best.ia+best.s))best=g;
  return;
 }
 for(int j=first;j<used;j++)if(j!=anchor){
  Fit next=g;bool ok=true;
  for(int i=0;i<size;i++)if(!compare96(next,g.ids[i],j)){ok=false;break;}
  if(ok){next.ids[size]=j;find96(next,size+1,j+1);}
 }
}
void matchPage(){
 head("Dobierz lampy");
 if(!used){txt(240,146,"Najpierw wykonaj pomiary",1,dim,2);foot("Menu",Home,"Wybierz lampę",List);return;}
 if(!top){best.ia=best.s=30000;Fit g={};g.ids[0]=anchor;find96(g,1,0);}
 btn(12,52,134,46,howMany==2?"Para":"Kwartet",60,cyan);
 btn(155,52,62,46,"-",61);txt(277,75,fmt(tol,0,"%"),1,white,2);btn(338,52,62,46,"+",62);btn(407,52,61,46,"5%",63,button,0);
 txt(12,120,"Wzorzec",0,dim);txt(110,120,fmt(numbers[anchor]),1,cyan);txt(464,120,db[hist[anchor]].name,2,white,1);
 if(best.ia>20000)txt(240,181,"Brak porównywalnych prób",1,gold,2);
 else{
 for(int i=0;i<howMany;i++){int x=12+i*115;rect(x,140,109,38,panel,6);txt(x+55,159,fmt(numbers[best.ids[i]]),1,white,2);}
 txt(12,201,"Ia",1,dim);txt(52,201,fmt(best.ia,2,"%"),1,cyan);
 txt(248,201,"S",1,dim);txt(280,201,fmt(best.s,2,"%"),1,cyan);
 bool ok=peak(best.ia,best.s)<=100*tol;
 txt(240,234,ok?"W tolerancji":"Poza tolerancją",1,ok?green:gold,2);
 }
 foot("Menu",Home,"Zmień wzorzec",64);
}
