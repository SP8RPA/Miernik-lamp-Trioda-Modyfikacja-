#pragma once
#include <stdlib.h>
#include "protocol.h"
#include "fonts.h"
#include "catalog.h"
#include "pins.h"
// RC8 CYD controller
namespace UI {
using Color=unsigned short;
constexpr Color rgb(unsigned v){return ((v>>8)&0xf800)|((v>>5)&0x7e0)|((v>>3)&31);}
const Color bg=rgb(0x07121e),panel=rgb(0x11283a),button=rgb(0x1b3950),white=rgb(0xf2f9ff),dim=rgb(0xa6c2d4),cyan=rgb(0x52dfe8),green=rgb(0x57edb7),gold=rgb(0xffbf5c),red=rgb(0xff796d);
Color tile[480*16];int top;
struct Area{int x,y,w,h,key;};Area areas[55];int count;
void hit(int x,int y,int w,int h,int key){if(top==0&&key&&count<55)areas[count++]={x,y,w,h,key};}
void rect(int x,int y,int w,int h,Color c,int r=0){
 if(y>=top+16||y+h<=top)return;
 for(int j=y<top?top:y;j<y+h&&j<top+16;j++){
 int k=j-y<h-1-j+y?j-y:h-1-j+y;
 int d=k>=r?0:k==0?4:k==1?2:1;
 for(int i=x+d;i<x+w-d;i++)if(i>=0&&i<480)tile[(j-top)*480+i]=c;
 }}
int next(const char *&s){int a=(unsigned char)*s++;if(a<128)return a>=32?a-32:0;
 const char *x="ĄĆĘŁŃÓŚŹŻąćęłńóśźż°";int b=(unsigned char)*s++;
 for(int j=0;j<19;j++)if((unsigned char)x[2*j]==a&&(unsigned char)x[2*j+1]==b)return 95+j;
 return 0;}
int width(const char*s,int n){int w=0;while(*s)w+=glyphs[n*114+next(s)].w;return w;}
Color blend(Color a,Color b,int v){
 int t=255-v;
 return ((((a>>11)*t+(b>>11)*v)/255)<<11)|(((((a>>5)&63)*t+((b>>5)&63)*v)/255)<<5)|(((a&31)*t+(b&31)*v)/255);
}
void txt(int x,int y,const char*s,int n=1,Color c=white,int align=0){
 if(y+20<top||y-20>=top+16)return;
 if(align)x-=width(s,n)/align;
 while(*s){
 auto g=glyphs[n*114+next(s)];int yy=y-g.h/2;
 for(int j=0;j<16;j++){int row=top+j-yy;if(row<0||row>=g.h)continue;
 for(int i=0;i<g.w;i++)if(x+i>=0&&x+i<480){
 int v=pixels[g.off+row*g.w+i];Color &p=tile[j*480+x+i];if(v)p=v==255?c:blend(p,c,v);
 }}x+=g.w;}}
const char *fmt(int a,int decimals=0,const char*unit=""){
 static char strings[16][24];static unsigned idx;char *s=strings[++idx%16]+23;*s=0;
 int n=0;while(unit[n])n++;while(n)*--s=unit[--n];
 int i=0;do{if(decimals&&i==decimals)*--s=',';*--s='0'+a%10;a/=10;i++;}while(a||i<=decimals);return s;}
void btn(int x,int y,int w,int h,const char*s,int key,Color c=button,int n=1){
 rect(x,y,w,h,c,6);txt(x+w/2,y+h/2,s,n,(c==button||c==panel)?white:bg,2);hit(x,y,w,h,key);}
void line(int x,int y,int dx,int dy,Color c){int steps=32;for(int j=0;j<=steps;j++)rect(x+dx*j/steps,y+dy*j/steps,2,2,c);}
void icon(int x,int y,int i,Color c){
 if(i==0){rect(x+6,y,18,23,c,6);rect(x+8,y+2,14,19,panel,5);for(int k=0;k<3;k++){rect(x+10+k*5,y+24,2,5,c);rect(x+10,y+6+k*4,10,2,c);}}
 if(i==1)for(int j=0;j<14;j++)rect(x+9+j,y+3+j,2,28-2*j,c);
 if(i==2)for(int j=0;j<3;j++)rect(x+3+j*9,y+16-7*j,6,11+7*j,c);
 if(i==3){rect(x,y+1,28,27,c,6);rect(x+2,y+3,24,23,panel,6);rect(x+13,y+6,2,10,c);line(x+13,y+15,6,3,c);}
 if(i==4)for(int j=0;j<2;j++){rect(x+j*16,y+2,12,24,c,5);rect(x+2+j*16,y+4,8,20,panel,4);rect(x+5+j*16,y+10,2,9,c);}
 if(i==5)for(int j=0;j<3;j++){rect(x,y+4+j*9,28,2,c);rect(x+(j==1?17:5),y+1+j*9,6,8,c);}
}
enum Page{Home=1,List,Ready,Run,Result,History,Pairs,Settings,More,Search,Cancel,Info,Confirm,Socket,Point,Bananas,Types,Card,Bounds,Stops,AlarmPage,Wireless=48,PatchMenu=70,PatchView=71};
enum Navigation { Back97=67, Repeat97=68 };
struct Return97 { int page,base; };
Return97 trail97[16];
unsigned depth97=0;
char savedQuery97[8]={};int savedLen97=0;
int page=Home,sel=4,base=0,hist[20],used=0,progress=0,active=0,which=0;
bool fav[lampCount],only=false,detail=false;char query[8]={};int len=0;
bool equal(const char*a,const char*b){while(*a&&*a==*b){a++;b++;}return *a==*b;}
bool doubleTube(int i){return i+1<lampCount&&db[i].code[1]=='1'&&db[i+1].code[1]=='2'&&equal(db[i].name,db[i+1].name);}
#include "browse.h"
Status link={};bool online=false,sdok=false,pending=false,received=false;
uint16_t myJob=0;
uint8_t ackView=0;
uint16_t ackSent=0;
bool diag95(){return !link.mask&&(link.state==TRIPPED||link.state==IDLE)&&(link.second.k>>8)==0x95;}
const char*ackMsg(){
 switch(ackView){
 case 1:return "ATmega potwierdza skasowanie alarmu";
 case 2:return "Odmowa: brak aktualnej próbki ADC";
 case 3:return "Odmowa: niski sygnał LM35";
 case 4:return "Odmowa: temperatura za wysoka";
 case 11:return "Napięcie spadło / ponów kasowanie";
 case 5:return "Odmowa: żarzenie powyżej 0,5 V";
 case 6:return "Odmowa: anoda powyżej 10 V";
 case 7:return "Odmowa: G2 powyżej 10 V";
 case 8:return "Dotyk OK / oczekiwanie na UART";
 case 9:return "Wysłano / czekam na ATmegę";
 case 10:return "Brak potwierdzenia z ATmegi";
 default:return "";
 }}
bool ackRequested=false;void sendCmd(int cmd);
void requestStart();
char wifiInfo[48]="Wi-Fi";
void head(const char*s){txt(13,22,s,2);rect(303,9,83,26,panel,5);
 txt(345,22,!online?"BRAK":link.fault?"ALARM":"UART",0,online&&!link.fault?cyan:red,2);txt(466,22,"SP8RPA",1,cyan,1);rect(12,43,456,1,button);}
void foot(const char*a,int k,const char*b,int l,Color c=cyan){btn(12,257,220,53,a,k);btn(240,257,228,53,b,l,c);}
void bar(int x,int y,int w,int value,Color c){rect(x,y,w,12,button);rect(x,y,w*(value>100?100:value)/100,12,c);for(int i=10;i<w;i+=12)rect(x+i,y,2,12,bg);}
void metric(int x,int y,const char*k,const char*v){rect(x,y,147,62,panel,6);txt(x+9,y+15,k,0,dim);txt(x+9,y+41,v,2);}

struct ResultPair{Values value[2];};
bool legacy84(int id,const ResultPair &p){return id==25&&p.value[1].k!=0x970A;}
bool prior97[20]={};
ResultPair record[20];int sampleId=0;
int amps(int i,int slot){return record[slot].value[i-sel].ia;}
int slope(int i,int slot){return record[slot].value[i-sel].s;}
int ia(int i){return amps(i,sampleId);}
int gm(int i){return slope(i,sampleId);}
#include "selection96.h"
const char *faultText(){
 if(!online)return "Brak łączności z ATmegą";
 if(link.live.s!=0x970B&&!link.fault)return "Wgraj RC9.7b na ATmega32";
 if(link.fault)return reason96(link.fault,diag95()?link.second.s:0);
 return link.ready?"Sprawdź podstawkę i lampę":"Sprawdź napięcia i LM35";
}
bool allowed(){return (link.live.s==0x970B)&&online&&validBoard(link.driver)&&link.ready&&!link.fault&&
 (link.state==IDLE||link.state==COMPLETE);}
int pct(int x,int y){return y?(100*x+y/2)/y:-1;}
const char*ratio(int n){return n<0?"--":fmt(n,0,"%");}
const char*delta(int a,int b){return ratio(a+b?(200*(a>b?a-b:b-a)+(a+b)/2)/(a+b):-1);}
bool triodeRadio(int i){return i>=79&&i<98&&wiring[i-79].section[0]=='T';}
const char* adapter(int i){
 if(i<79)return "";
 return i>=80&&i<=85&&i!=83?"J / EF":db[i].name;
}
const char* socketType(int n){return n==8?"B8A Rimlock":n==7?"B7G Heptal":"B9A Noval";}
const char* note(int i){if(i>=98)return "EZ: 2 x 10 kOhm / 100 V DC";
 if(i==92)return "Heptoda DC - bez testu przemiany";
 if(i==93)return "Trioda - bez testu oscylatora";
 if(i==90||i==91)return "ECL80 - osobny adapter sekcji";
 if(i==79||i==83||i==86||i==87||i==97)return "Diody poza zakresem pomiaru";
 return "Sprawdź połączenia przy wył. WN";
}
static const short pos[3][9][4]={
{{-45,45,-64,64},{-63,0,-90,0},{-45,-45,-64,-64},{0,-63,0,-90},{45,-45,64,-64},{63,0,90,0},{45,45,64,64}},
{{-24,58,-34,83},{-58,24,-83,34},{-58,-24,-83,-34},{-24,-58,-34,-83},{24,-58,34,-83},{58,-24,83,-34},{58,24,83,34},{24,58,34,83}},
{{-37,51,-53,73},{-60,19,-86,28},{-60,-19,-86,-28},{-37,-51,-53,-73},{0,-63,0,-90},{37,-51,53,-73},{60,-19,86,-28},{60,19,86,28},{37,51,53,73}}
};
const char *labels[]={"-","G1","A1","G2","H1","H2","K","A2"};
Color signalColor(int k){return k==0?dim:k==1?gold:(k==2||k==7)?red:k==3?green:k==6?rgb(0x79acff):white;}
void resultFooter97(bool diode){
 bool history=depth97&&trail97[depth97-1].page==History;
 btn(12,257,100,53,history?"Wstecz":"Menu",history?int(Back97):int(Home));
 if(detail||diode){
  btn(120,257,136,53,diode?"Historia":"Szczegóły",diode?History:Info);
  btn(264,257,204,53,"Powtórz pomiar",Repeat97,cyan);
 }else btn(120,257,348,53,"Powtórz pomiar",Repeat97,cyan);
}
#include "diode_ui.h"
void socketPage(){
 const Wiring &v=wiring[sel<98?sel-79:19+(sel-98)/2];const char *pins=v.pins;int n=0;while(pins[n])n++;
 head(db[sel].name);txt(155,22,socketType(n),1,dim);
 if(page==Bananas){
  const int seq[]={2,7,3,1,6,4,5};
  txt(240,63,"Panel J od przodu   /   numery nóżek lampy",1,white,2);
  for(int j=0;j<7;j++){
   int k=seq[j],cx=44+65*j;
   Color ink=k?signalColor(k):red;
   rect(cx-30,84,60,108,panel,6);
   for(int a=-16;a<=16;a++)for(int b=-16;b<=16;b++){
    int r=a*a+b*b;if(r<=255)rect(cx+a,108+b,1,1,r<60?bg:r<105?button:ink);
   }
   txt(cx,141,k?labels[k]:"A2",1,ink,2);
   char dest[21];int l=0;
   for(int i=0;i<n;i++)if(k&&pins[i]==k+'0'){if(l)dest[l++]=',';dest[l++]='1'+i;}
   dest[l]=0;txt(cx,173,l?dest:"-",l>4?0:1,l?white:dim,2);
  }
  txt(240,210,rectifier97(sel)?"A1 i A2 przez osobne 10 kOhm":"G1 przez 10 kOhm przy nóżce.  -  wolne",0,dim,2);
  txt(240,235,"Przepinaj tylko bez napięcia",1,gold,2);
  btn(12,259,118,51,"Wstecz",Back97);btn(137,259,174,51,"Podstawka",Socket,cyan);btn(318,259,150,51,"Nastawy",Point);
  return;
 }
 if(rectifier97(sel)){diodeSocket(n,pins);return;}
 if(page==Point){
 const Lamp &d=db[sel];txt(240,67,note(sel),1,gold,2);
 metric(12,86,"Żarzenie",fmt(d.h,1," V"));metric(166,86,"Anoda",fmt(d.a,0," V"));metric(320,86,"G2",d.g2?fmt(d.g2,0," V"):"--");
 metric(12,154,"G1 (-V)",fmt(d.g,1," V"));metric(166,154,"Ia ref.",fmt(d.ia,1," mA"));metric(320,154,"S ref.",fmt(d.s,1," mA/V"));
 txt(240,236,model97(sel)?"Ia i S szacowane / bez oceny":"Punkt odniesienia - ocena orientacyjna",0,dim,2);
 foot("Gniazda",Bananas,"Wstecz",Back97);return;}
 const int cx=116,cy=143;
 for(int i=0;i<n;i++){
 const short*o=pos[n-7][i];int k=pins[i]=='-'?0:pins[i]-'0';
 rect(cx+o[0]-14,cy+o[1]-14,29,29,k?button:panel,8);
 txt(cx+o[0],cy+o[1],fmt(i+1),1,k?white:dim,2);
 txt(cx+o[2],cy+o[3],labels[k],0,signalColor(k),2);}
 txt(cx,cy-11,"LUTY",0,cyan,2);txt(cx,cy+9,"od dołu",0,white,2);
 txt(cx,232,n==8?"klucz":"przerwa",0,gold,2);
 rect(226,49,1,196,button);
 const int order[]={2,3,1,6,4,5};const int j5[]={2,3,5,6,7,8};
 for(int j=0;j<6;j++){int k=order[j],y=65+26*j;char list[22];int a=0;
 for(int i=0;i<n;i++)if(pins[i]=='0'+k){if(a)list[a++]=',';list[a++]='1'+i;}
 list[a]=0;txt(239,y,fmt(j5[j]),0,dim);txt(264,y,labels[k],1,signalColor(k));txt(319,y,a?list:"-",1);
 if(k==1)txt(464,y,"10 kOhm",0,green,1);}
 txt(238,220,"J5    Sygnał     Nóżki lampy",0,dim);
 txt(238,241,"A2 wolne.  -  bez połączenia",0,gold);
 btn(12,259,118,51,"Wstecz",Back97);btn(137,259,174,51,"Gniazda",Bananas);btn(318,259,150,51,"Nastawy",Point);
}
#include "card.h"
#include "socketmap.h"
#include "patch97.h"
void paint(){
 rect(0,0,480,320,bg);const Lamp &d=db[sel];bool two=doubleTube(sel);
 if(page==PatchMenu||page==PatchView){patchPaint();return;}
 if(page==AlarmPage){alarmPage();return;}if(page==Pairs){matchPage();return;}
 if(page==Types){categories();return;}if(page==Card||page==Bounds||page==Stops){card();return;}
 if(rectifier97(sel)&&used&&(page==Result)){diodeResult();return;}
 if((page==Socket||page==Point||page==Bananas)&&adapter97(sel)){socketPage();return;}
 if(page==Home){
 txt(12,22,"AVT5229 RC9.7b",2);
 bool ip=wifiInfo[0]>='0'&&wifiInfo[0]<='9';
 if(ip)txt(455-width(wifiInfo,1),22,"IP",0,dim,1);
 txt(465,22,wifiInfo,1,ip?green:dim,1);
 rect(12,43,456,1,button);txt(14,65,"Wybrana lampa",0,dim);txt(142,65,d.name,2);txt(466,65,!online?"Sprawdź UART":link.fault?"Alarm":link.ready?"Gotowy":"Kontrola",0,cyan,1);
 const char*names[]={"Wybierz lampę","Rozpocznij","Wyniki","Historia","Dobierz lampy","Ustawienia"};
 const char*sub[]={"Katalog i ulubione","Sprawdź podstawkę","Ostatnia próba","Ostatnie 20 prób","Pary i kwartety","Wi-Fi i diagnostyka"};
 for(int i=0;i<6;i++){int x=12+i%2*232,y=86+i/2*77;
 Color c=i==1?green:panel;rect(x,y,224,69,c,7);icon(x+12,y+19,i,i==1?bg:i==0?gold:cyan);
 txt(x+50,y+25,names[i],1,i==1?bg:white);txt(x+50,y+48,sub[i],0,i==1?bg:dim);hit(x,y,224,69,20+i);}
 }else if(page==List){
 head("Wybierz lampę");btn(292,1,176,42,"Krosowanie",70,cyan);int n=filtered();
 btn(12,51,110,45,len?query:"Szukaj",Search,len?gold:button,len?0:1);
 btn(128,51,154,45,category==2?"2 triody":category?types[category]:"Rodzaj",Types,category?cyan:button);
 btn(288,51,73,45,sortNames[sortMode],44,sortMode?gold:button);
 btn(367,51,101,45,"Ulubione",30,only?gold:button);
 for(int j=0;j<6&&base+j<n;j++){int i=ids[base+j];int x=12+j%2*232,y=102+j/2*50;rect(x,y,224,45,panel,6);txt(x+7,y+22,db[i].name,1);txt(x+165,y+23,len&&prefix(meta[i].alias)&&!prefix(db[i].name)?meta[i].alias:shortType[meta[i].group],0,dim,1);hit(x,y,164,45,100+i);btn(x+171,y,53,45,fav[i]?"Tak":"+",220+i,fav[i]?gold:button,2);}
 if(!n){txt(240,151,only?"Dodaj lampy przyciskiem +":"Brak pasujących lamp",1,dim,2);btn(94,185,292,46,"Wyczyść filtry",31);}
 btn(12,257,116,53,"Wstecz",Back97);btn(136,257,96,53,"Poprz.",base?32:0,base?button:panel);txt(286,284,fmt(n?base/6+1:0),1,white,1);txt(291,284,"/",1,dim);txt(302,284,fmt((n+5)/6));btn(350,257,118,53,"Dalej",base+6<n?33:0,base+6<n?button:panel);
 }else if(page==Search){
 head("Szukaj A-Z / 0-9");txt(15,69,len?query:"Typ lub ZSRR",1,cyan);btn(225,48,111,42,"Wstecz",Back97);btn(341,48,127,42,"Usuń",34);
 const char*keys="1234567890QWERTYUIOPASDFGHJKLZXCVBNM";
 for(int i=0;i<36;i++){char a[]={keys[i],0};btn(11+i%10*46,94+i/10*54,42,50,a,300+keys[i]);}
 btn(287,256,181,50,"Pokaż listę",List,green);
 }else if(page==Ready){
 head("Przed pomiarem");txt(16,74,d.name,3);txt(140,74,shortType[meta[sel].group],0,dim);btn(263,49,205,47,"Karta lampy",45,button);
 rect(12,102,456,85,panel,7);rect(23,111,66,66,button,7);char code[]={d.code[0],0};txt(56,143,code,3,gold,2);
 if(adapter97(sel)){
 const char* pins=wiring[sel<98?sel-79:19+(sel-98)/2].pins;int n=0;while(pins[n])n++;
 txt(101,125,socketType(n),1);txt(101,156,"Adapter J",0,dim);
 btn(266,113,190,62,"Schemat",Bananas,cyan,2);
 }else if(mapFor97(sel)>=0){
  txt(101,125,atlas[mapFor97(sel)].baseName,1);txt(101,156,"Adapter J",0,dim);
  btn(266,113,190,62,"Schemat",72,cyan,2);
 }else if(d.code[0]>='A' &&d.code[0]<='I'){
  txt(101,128,"Podstawka",1);txt(101,157,"Widok z góry",0,dim);socketMap(d.code[0]);
 }else{txt(103,125,"Adapter J",1);txt(103,156,"Wymaga osobnego adaptera",0,dim);}
 txt(240,211,faultText(),1,allowed()?green:gold,2);
 txt(240,236,adapter97(sel)?note(sel):"Nie dotykaj układu pod napięciem.",0,dim,2);
 foot("Wstecz",Back97,allowed()?"Dalej":"Diagnostyka",allowed()?Confirm:More,allowed()?green:button);
 }else if(page==Confirm){
 head("Potwierdź pomiar");txt(240,85,d.name,3,white,2);
 txt(240,133,adapter97(sel)?note(sel):model97(sel)?"Punkt obniżony / bez oceny":"START włącza napięcia pomiarowe.",1,gold,2);
 txt(240,174,allowed()?rectifier97(sel)?"Adapter z rezystorami?":"Sprawdź lampę":faultText(),1,white,2);
 if(allowed())btn(65,207,350,48,"START",40,green,2);
 btn(12,264,456,46,"Wstecz",Back97);
 }else if(page==Run){
 head(pending?"Oczekiwanie":link.live.k==0x9600&&link.live.r?"Nagrzewanie":"Pomiar");txt(12,69,d.name,2);
 txt(180,69,two?(link.part?"Sekcja 2 / 2":"Sekcja 1 / 2"):"Jedna sekcja",1,cyan);
 txt(466,69,fmt((link.left+3)/4,0," s"),2,white,1);
 bar(12,92,456,progress,gold);
 Values u=link.live;
 metric(12,115,"Żarzenie",fmt(u.h,1," V"));metric(166,115,"Anoda",fmt(u.a,0," V"));metric(320,115,"Prąd anody",fmt(u.ia,2," mA"));
 if(rectifier97(sel))txt(240,211,"Test DC / 10 kOhm na anodę",1,gold,2);else
  {metric(12,182,"Prąd żarzenia",fmt(u.ih*10,0," mA"));metric(166,182,"G1 (-V)",fmt(u.g,1," V"));metric(320,182,"G2",fmt(u.g2,0," V"));}
 btn(12,253,456,57,"STOP",Cancel,red,2);
 }else if(page==Cancel){head("Pomiar przerwany");txt(240,100,link.fault||!online?faultText():"Brak pełnego wyniku",1,gold,2);
 txt(240,148,"Sprawdź rzeczywiste napięcia.",1,white,2);
 txt(240,187,"Nie wyjmuj lampy pod napięciem.",1,red,2);foot("Menu",Home,"Diagnostyka",More);}
 else if(page==Result){
 head(triodeRadio(sel)?"Wynik triody":"Wyniki");
 if(!used){txt(240,110,"Nie masz jeszcze wyników",1,white,2);foot("Menu",Home,"Wybierz lampę",List);}
 else {
 int i=sel+which;bool old84=legacy84(sel,record[sampleId]);const auto &u=db[i];bool prior=prior97[sampleId]&&revised97(i);bool uncertain=prior||model97(i);int a=uncertain?-1:pct(ia(i),old84?4800:10*u.ia),s=uncertain||gm(i)>=999?-1:pct(gm(i),old84?113:u.s),m=a<s?a:s;
 txt(13,69,d.name,2);txt(468,69,prior?"Archiwum":model97(i)||!u.s?"Bez oceny":adapter97(sel)?"Orientacyjnie":m<0?"Brak oceny":a>120||s>120?"Sprawdź":m>=100?"Bardzo dobra":m>=85?"Dobra":m>=70?"Użyteczna":m>=40?"Słaba":"Bardzo słaba",2,m>=0&&m<40?red:m<85||a>120||s>120||adapter97(sel)?gold:green,1);
 for(int j=0;j<2;j++){int y=103+j*33;txt(13,y,j?"S":"Ia",1,cyan);txt(51,y,j?gm(i)>=999?"--":fmt(gm(i),1," mA/V"):fmt(ia(i),2," mA"));int val=j?s:a;bar(175,y-6,218,val<0?0:val,j?cyan:green);txt(467,y,ratio(val),1,white,1);}
 bool same=two&&d.s==db[sel+1].s&&d.ia==db[sel+1].ia&&d.g==db[sel+1].g;
 if(two){btn(12,161,219,43,"Sekcja 1",35,which?button:cyan);btn(240,161,228,43,"Sekcja 2",36,which?cyan:button);
 if(same){txt(13,218,"Różnica sekcji",0,dim);txt(178,218,"Ia");txt(207,218,delta(ia(sel),ia(sel+1)),1,cyan);txt(332,218,"S");txt(355,218,d.s&&gm(sel)<999&&gm(sel+1)<999?delta(gm(sel),gm(sel+1)):"--",1,cyan);
 bool asym=(ia(sel)+ia(sel+1)&&diff96(ia(sel),ia(sel+1))>2000)||(d.s&&gm(sel)<999&&gm(sel+1)<999&&gm(sel)+gm(sel+1)&&diff96(gm(sel),gm(sel+1))>2000);
 txt(240,242,asym?"Duża asymetria / powtórz pomiar":"Ocena orientacyjna",0,asym?gold:dim,2);}
 else txt(240,230,"Różne parametry sekcji",1,dim,2);
 } else txt(240,198,sel==25?(old84?"Archiwum 48 mA / powtórka 36 mA":"EL84   36 mA   /   G1 -8,4 V"):adapter97(sel)?note(sel):model97(i)?"Punkt obniżony / bez oceny":"Jedna sekcja - bez porównania",1,dim,2);
 resultFooter97(false);
 }}
 else if(page==History){head("Historia pomiarów");
 if(!used)txt(240,148,"Brak pomiarów",1,dim,2);
 for(int j=0;j<4&&base+j<used;j++){int z=base+j;rect(12,53+j*50,456,45,panel,6);txt(25,75+j*50,fmt(numbers[z]),1,dim);txt(126,75+j*50,db[hist[z]].name,1);txt(295,75+j*50,fmt(record[z].value[0].ia,2," mA"),0,dim,2);txt(447,75+j*50,"Wynik  >",1,cyan,1);hit(12,53+j*50,456,45,400+z);}
 btn(12,257,116,53,"Wstecz",Back97);btn(136,257,96,53,"Poprz.",base?69:0,base?button:panel);
 txt(286,284,fmt(used?base/4+1:0),1,white,1);txt(291,284,"/",1,dim);txt(302,284,fmt((used+3)/4));btn(350,257,118,53,"Dalej",base+4<used?37:0,base+4<used?button:panel);}
 else if(page==Settings){head("Ustawienia");btn(12,62,456,56,detail?"Tryb zaawansowany":"Tryb podstawowy",38,detail?gold:cyan);
 txt(15,143,detail?"Dostęp do parametrów i diagnostyki":"Tylko wybór lampy, pomiar i wyniki",1,dim);
 btn(12,175,220,60,"Wi-Fi i OTA",48,button);btn(240,175,228,60,"Alarmy",65,button);
 foot("Menu",Home,"Diagnostyka",More);}
 else if(page==More){
 head("Diagnostyka RC9.7b");
 bool snap=online&&diag95()&&link.state==TRIPPED;
 txt(240,snap?55:65,ackView?ackMsg():faultText(),snap?0:1,ackView==1?green:gold,2);
 if(snap){
  txt(12,75,"Alarm",0,red);txt(89,75,"H",0,dim);txt(107,75,fmt(link.second.h,1," V"),0);
  txt(197,75,"A",0,dim);txt(217,75,fmt(link.second.a,0," V"),0);
  txt(312,75,"G2",0,dim);txt(345,75,fmt(link.second.g2,0," V"),0);
 }
 if(online){
 metric(12,87,"Żarzenie",fmt(link.live.h,1," V"));metric(166,87,"LM35",fmt(link.temp,0," °C"));metric(320,87,"G1 (-V)",fmt(link.live.g,1," V"));
 metric(12,155,"Anoda",fmt(link.live.a,0," V"));metric(166,155,"Siatka G2",fmt(link.live.g2,0," V"));metric(320,155,"Interfejs","UART");
 }else txt(240,140,"Sprawdź zasilanie i przewody TX / RX",1,dim,2);
 if(snap&&link.first.k==0x9701)threshold97(237,link.second.s,link.first.h,link.first.ih);
 else{
 txt(12,237,sdok?"SD: zapis CSV":"SD: brak zapisu",0,dim);
 txt(467,237,online?fmt(link.echo,0,"  RX"):"Dane nieaktualne",0,dim,1);
 }
 bool ack=online&&link.state==TRIPPED;
 bool waiting=ackView==8||ackView==9;
 foot("Wstecz",Back97,waiting?"Kasowanie...":ack?"Skasuj alarm":"Wybór lampy",waiting?0:ack?41:List,waiting?cyan:ack?(ackView?red:gold):button);}
 else if(page==Info){head("Szczegóły wyniku");Values u=record[sampleId].value[which];
 metric(12,52,"Żarzenie",fmt(u.h,1," V"));metric(166,52,"Prąd żarzenia",fmt(u.ih*10,0," mA"));metric(320,52,"G1 (-V)",fmt(u.g,1," V"));
 metric(12,119,"Anoda",fmt(u.a,0," V"));metric(166,119,"G2",fmt(u.g2,0," V"));metric(320,119,"Prąd G2",fmt(u.i2,2," mA"));
 metric(12,186,"S (mA/V)",u.s>=999?"--":fmt(u.s,1));metric(166,186,"R (kOhm)",u.r>=999?"--":fmt(u.r,1));metric(320,186,"K (V/V)",adapter97(sel)?"--":u.k>=999?">=99,9":fmt(u.k,1));
 foot("Menu",Home,"Wstecz",Back97);}
}
void dispatch97(int key){
 if(key>=70&&key<=85){
  if(page==List&&key==70){patchBase=0;direct97=false;page=PatchMenu;}
  else if(page==Ready&&key==72&&mapFor97(sel)>=0){patchId=mapFor97(sel);direct97=true;page=PatchView;}
  else if(page==PatchMenu){
   if(key==74&&patchBase>=6)patchBase-=6;
   if(key==75&&patchBase+6<patchCount)patchBase+=6;
   if(key>=80&&patchBase+key-80<patchCount){patchId=patchRows[patchBase+key-80];page=PatchView;}
  }else if(page==PatchView&&!direct97&&key==73&&other97()>=0)patchId=other97();
  return;
 }
 if(key==Repeat97){
  if(page==Result && used && sampleId>=0 && sampleId<used && hist[sampleId]==sel)
   page=Confirm; // always show a separate START, never energize on this tap
  return;
 }
 if(key>=400){sampleId=key-400;sel=hist[key-400];which=0;active=1;page=Result;}
 else if(key>=348){if(len<6){query[len++]=key-300;query[len]=0;}base=0;}
 else if(key>=220&&key<220+lampCount){fav[key-220]=!fav[key-220];if(base>=filtered())base=0;}
 else if(key>=100&&key<100+lampCount){sel=key-100;page=Ready;}
 else if(key>=50&&key<=59)pick(key-50);
 else if(key>=20){
 switch(key){
 case 20:pick(0);break;
 case 21:page=Ready;break;
 case 22:if(used){sel=hist[0];sampleId=0;}which=0;page=Result;break;
 case 23:base=0;page=History;break;
 case 24:anchor=0;page=Pairs;break;
 case 60:howMany=6-howMany;break;
 case 61:if(tol>1)tol--;break;
 case 62:if(tol<25)tol++;break;
 case 63:tol=5;break;
 case 64:if(used)anchor=(anchor+1)%used;break;
 case 65:alarmAt=0;page=AlarmPage;break;
 case 66:alarmAt=alarmAt+1<alarmCount?alarmAt+1:0;break;
 case 25:page=Settings;break;
 case 43:pick(6);break;
 case 42:pick(8);break;
 case 44:sortMode=(sortMode+1)%3;base=0;break;
 case 48:if(page==Settings&&!pending&&(!online||link.state!=RUNNING))page=Wireless;break;
 case 47:page=Stops;break;
 case 45:cardPart=0;page=Card;break;
 case 46:cardPart^=1;break;
 case 30:only=!only;base=0;break;
 case 31:pick(0);break;
 case 32:if(base>=6)base-=6;break;
 case 33:if(base+6<filtered())base+=6;break;
 case 34:if(len)query[--len]=0;base=0;break;
 case 35:case 36:which=key-35;break;
 case 69:if(base>=4)base-=4;break;
 case 37:if(base+4<used)base+=4;break;
 case 40:if(page==Confirm&&allowed())requestStart();break;
 case 41:if(online&&link.state==TRIPPED){ackRequested=true;ackView=8;}break;
 case 38:detail=!detail;break;
 }}
 else{if(page==More){ackRequested=false;ackView=0;}page=key;if(page==History||page==List)base=0;if(page==Cancel){pending=false;sendCmd(HALT);}}
}
void go(int key){
 int before=page,oldBase=base;
 if(before==Home||before==Cancel)depth97=0;
 if(key==Back97){
  if(before==Run||pending)return;
  if(before==Search){memcpy(query,savedQuery97,sizeof query);len=savedLen97;}
  if(before==More){ackRequested=false;ackView=0;}
  if(depth97){auto prev=trail97[--depth97];page=prev.page;base=prev.base;}
  else page=Home;
  return;
 }
 if(key==Search){memcpy(savedQuery97,query,sizeof query);savedLen97=len;}
 dispatch97(key);
 if(page==before)return;
 if(page==Home||page==Run||page==Cancel){depth97=0;return;}
 if(page==Wireless)return; // service owns navigation within Wi-Fi
 if(before==Cancel||before==Run)return;
 if((before==Search||before==Types)&&page==List){
  if(depth97&&trail97[depth97-1].page==List)--depth97;
  return;
 }
 if(page==List){depth97=0;return;}
 if(page==History&&before==Result){depth97=0;return;}

 if(depth97==16){for(int i=1;i<16;++i)trail97[i-1]=trail97[i];--depth97;}
 trail97[depth97++]={before,oldBase};
}
bool tap(int x,int y){for(int i=0;i<count;i++){Area a=areas[i];if(x>=a.x&&x<a.x+a.w&&y>=a.y&&y<a.y+a.h){go(a.key);return true;}}return false;}
void savePair(){
 depth97=0;
 for(int j=19;j>0;--j){numbers[j]=numbers[j-1];hist[j]=hist[j-1];record[j]=record[j-1];prior97[j]=prior97[j-1];}
 prior97[0]=false;hist[0]=sel;record[0].value[0]=link.first;record[0].value[1]=link.second;if(sel==25)record[0].value[1].k=0x970A;
 if(used<20)used++;
 sampleId=0;which=doubleTube(sel)?1:0;active=1;page=Result;
}
Color* draw(int y){top=y;if(!y)count=0;paint();return tile;}
}
