#include <Arduino.h>
#include <SPI.h>
#include <Preferences.h>
#include "ui.h"
// ESP32-2432S028 dual USB. P3 RX 35 TX 22 via ISO7721.
#include "scale28.h"
static uint16_t smallTile[320*12];
static uint8_t style28;
static const int TCLK=25,TDIN=32,TDOUT=39;
static SPIClass bus(HSPI);
static const int LCD=15,DC=2,BL=21,TOUCH=33,IRQ=36;
static Preferences prefs;
struct Pt{int x,y;};
static Pt raw[3];
static bool busy=false;
static int cal=0;
static uint32_t lastTick,bootAt;
static void cmd(uint8_t c){digitalWrite(DC,LOW);bus.transfer(c);digitalWrite(DC,HIGH);}
static void styleDisplay(){
 cmd(0x36);bus.transfer((style28&4?0xe0:0x20)|(style28&2?8:0));
 cmd(style28&1?0x20:0x21);
}
static void initDisplay(){
 pinMode(BL,OUTPUT);digitalWrite(BL,LOW);
 for(int pin:{LCD,TOUCH,DC,5,16,17,4}){pinMode(pin,OUTPUT);digitalWrite(pin,HIGH);}
 pinMode(TCLK,OUTPUT);digitalWrite(TCLK,LOW);pinMode(TDIN,OUTPUT);pinMode(TDOUT,INPUT);
 pinMode(IRQ,INPUT);pinMode(0,INPUT_PULLUP);
 bus.begin(14,12,13,-1);
 bus.beginTransaction(SPISettings(10000000,MSBFIRST,SPI_MODE0));digitalWrite(LCD,LOW);
 cmd(1);delay(155);cmd(0x11);delay(135);
 cmd(0x3A);bus.transfer(0x55);
 cmd(0xB2);for(int b:{12,12,0,0x33,0x33})bus.transfer(b);
 cmd(0xB7);bus.transfer(0x35);cmd(0xBB);bus.transfer(0x19);
 cmd(0xC0);bus.transfer(0x2c);cmd(0xC2);bus.transfer(1);
 cmd(0xC3);bus.transfer(0x12);cmd(0xC4);bus.transfer(0x20);cmd(0xC6);bus.transfer(15);
 cmd(0xD0);bus.transfer(0xa4);bus.transfer(0xa1);
 styleDisplay();cmd(0x13);cmd(0x29);delay(35);
 digitalWrite(LCD,HIGH);bus.endTransaction();
}
// XPT2046 on separate GPIOs, leaving VSPI available for microSD.
static uint8_t touchByte(uint8_t v){
 uint8_t r=0;
 for(int i=7;i>=0;i--){
  digitalWrite(TDIN,(v>>i)&1);digitalWrite(TCLK,HIGH);delayMicroseconds(1);
  r=(r<<1)|digitalRead(TDOUT);digitalWrite(TCLK,LOW);delayMicroseconds(1);
 }
 return r;
}
static int readAxis(uint8_t op){
 touchByte(op);uint16_t high=touchByte(0);return ((high<<8)|touchByte(0))>>3;
}
static bool sample(Pt &p){
 if(digitalRead(IRQ))return false;

 digitalWrite(TOUCH,LOW);readAxis(0xd0);int x=0,y=0;
 for(int k=0;k<8;k++){x+=readAxis(0xd0);y+=readAxis(0x90);}
 digitalWrite(TOUCH,HIGH);delay(2);
 p={x/8,y/8};return !digitalRead(IRQ)&&p.x>40&&p.y>40&&p.x<4055&&p.y<4055;
}
static int cross(Pt u,Pt v){return u.x*v.y-u.y*v.x;}
static Pt diff(Pt a,Pt b){return {a.x-b.x,a.y-b.y};}
static bool project(Pt &p){
 Pt a=diff(raw[1],raw[0]),b=diff(raw[2],raw[0]),v=diff(p,raw[0]);int det=cross(a,b);
 if(abs(det)<2000000)return false;
 p={30+int(420LL*cross(v,b)/det),30+int(260LL*cross(a,v)/det)};return true;
}
static void wireOut(uint8_t*p,size_t n){Serial2.write(p,n);}
static uint32_t clockMs(){return millis();}
#include "client.h"
static void render();
#include "service.h"
#include "results.h"
#include "monitor.h"
static void render(){
 for(int y=0;y<320;y+=16){
 if(cal){
 using namespace UI;
 top=y;rect(0,0,480,320,bg);txt(240,110,"Kalibracja dotyku",2,cyan,2);
 txt(240,153,"Dotknij krzyżyka i puść.",1,white,2);
 txt(240,225,"BOOT / kolory i obrót",0,dim,2);
 txt(240,190,fmt(cal,0," / 4"),1,dim,2);
 int u=(cal%2)?30:450,v=cal<=2?30:290;
 rect(u-16,v-1,33,3,gold);rect(u-1,v-16,3,33,gold);
 }else if(UI::page==UI::Wireless){UI::top=y;Service::paint();}else UI::draw(y);
 compact28(UI::tile,smallTile);
 bus.beginTransaction(SPISettings(27000000,MSBFIRST,SPI_MODE0));digitalWrite(LCD,LOW);
 cmd(0x2a);bus.transfer16(0);bus.transfer16(319);
 cmd(0x2b);bus.transfer16(3*y/4);bus.transfer16(3*y/4+11);
 cmd(0x2c);bus.writePixels(smallTile,sizeof(smallTile));
 digitalWrite(LCD,HIGH);bus.endTransaction();yield();
 }
}
#include <SD.h>
static bool logResults(){
 using namespace UI;
 if(!sdok)return false;
 File f=SD.open("/AVT5229.csv",FILE_APPEND);if(!f)return false;
 if(!f.size())f.println("job;type;section;Uh_dV;Ih_10mA;minusUg_dV;Ua_V;Ia_0.01mA;Ug2_V;Ig2_0.01mA;S_0.1mAV;R_0.1kOhm;K_0.1");
 bool ok=true;
 for(int j=0;j<=(int)doubleTube(sel);j++){
 Values v=record[0].value[j];
 if(!f.printf("%u;%s;%s;%u;%u;%u;%u;%u;%u;%u;%u;%u;%u\r\n",myJob,db[sel+j].name,db[sel+j].code,v.h,v.ih,v.g,v.a,v.ia,v.g2,v.i2,v.s,v.r,v.k))ok=false;
 }
 f.flush();ok=ok&&!f.getWriteError();f.close();return ok;
}
void setup(){
 prefs.begin("sp8rpa-28",false);style28=prefs.getUChar("lcd",0)&7;initDisplay();
 Results::load();
 cal=prefs.getBytes("touch",raw,sizeof(raw))==sizeof(raw)?0:1;
 SPI.begin(18,19,23,5);UI::sdok=SD.begin(5,SPI,4000000);
 Serial2.setRxBufferSize(1024);Serial2.begin(38400,SERIAL_8N1,35,22);
 render();digitalWrite(BL,HIGH);Mesh::saved();
}
static void poll(){
 static Status p;static uint8_t fill;
 UI::checkTime();
 for(int n=0;n<512&&Serial2.available();n++){
  uint8_t c=Serial2.read();
  if(frame(&p,&fill,sizeof p,0xa4,c))UI::packet(p);
 }
 Results::saveAlarms();
 if(UI::writeLog){UI::writeLog=false;Results::save();UI::sdok=logResults();}
}
void loop(){
 static int released=0;uint32_t t=millis();
 if(UI::page==UI::Wireless){
  for(int j=0;j<1024&&Serial2.available();j++)Serial2.read();
  Monitor::stop();
  Service::Mode old=Service::mode;
  Service::tick();
  if(old!=Service::mode){busy=true;released=0;}
 }else{
  poll();
  static uint32_t lastPublish;
  if(t-lastPublish>=100){lastPublish=t;Monitor::publish();}
  static uint32_t lastNet;
  if(t-lastNet>=250){lastNet=t;Mesh::tick(UI::page==UI::Run||UI::pending||(UI::online&&UI::link.state==RUNNING));Monitor::tick();}
 }
 static bool bootHeld=false;
 if(cal && !digitalRead(0) && !bootHeld){
  style28=(style28+1)&7;cal=1;
  bus.beginTransaction(SPISettings(10000000,MSBFIRST,SPI_MODE0));digitalWrite(LCD,LOW);
  styleDisplay();digitalWrite(LCD,HIGH);bus.endTransaction();UI::dirty=true;
 }
 bootHeld=!digitalRead(0);
 if(bootHeld && !cal){
  if(UI::page==UI::Run){UI::go(UI::Cancel);UI::dirty=true;bootAt=t;}
  if(!bootAt)bootAt=t;
  if(t-bootAt>2000&&UI::page==UI::Home){cal=1;bootAt=t;UI::dirty=true;}
 }else bootAt=0;
 if(digitalRead(IRQ)){if(++released>=6){busy=false;released=6;}}
 else if(!busy){
  Pt p;if(sample(p)){
   busy=true;released=0;
   if(cal){
    if(cal<=3){raw[cal-1]=p;++cal;}
    else if(project(p)&&abs(p.x-450)<28&&abs(p.y-290)<28){
     prefs.putUChar("lcd",style28);prefs.putBytes("touch",raw,sizeof(raw));cal=0;
    }else cal=1;
    UI::dirty=true;
   }else if(project(p)){
    if(UI::page==UI::Wireless)Service::tapAt(p.x,p.y);
    else if(UI::tap(p.x,p.y))UI::dirty=true;
   }
  }
 }else released=0;
 if(UI::dirty||(!cal&&(UI::page==UI::Run||UI::page==UI::More)&&millis()-lastTick>=250)){
  UI::dirty=false;render();lastTick=millis();
 }
 delay(5);
}
