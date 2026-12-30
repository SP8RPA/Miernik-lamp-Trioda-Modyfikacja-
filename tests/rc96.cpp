#include <cassert>
#include <cstdio>
#include "../CYD/src/ui.h"
namespace UI {
void sendCmd(int){assert(false);}
void requestStart(){assert(false);}
void output96(const char*name){
 FILE*f=fopen(name,"wb");assert(f);
 for(int y=0;y<320;y+=16)fwrite(draw(y),2,480*16,f);
 fclose(f);
}
}
int main(){
 using namespace UI;
 online=true;link.driver=26;used=20;sel=4;
 for(int k=0;k<20;k++){
  hist[k]=4;numbers[k]=25-k;
  for(Values &v:record[k].value)v={126,15,20,250,(uint16_t)(120+k),0,0,16,625,999};
 }
 go(24);output96("build/pair.raw");assert(best.ids[1]==1&&best.ia==83);
 assert(tap(40,70)&&howMany==4);output96("build/quad.raw");assert(best.ids[3]==3&&best.ia==247);
 record[1].value[1].s=999;record[2].value[0].g=22;hist[3]=0;record[4].value[1].a=220;
 draw(0);assert(best.ids[1]==5);
 assert(tap(300,282)&&anchor==1);draw(0);assert(best.ia==30000);
 for(int i=0;i<30;i++)go(61);assert(tol==1);
 for(int i=0;i<30;i++)go(62);assert(tol==25);
 go(63);assert(tol==5);
 online=true;link.state=TRIPPED;link.fault=128;link.second.a=250;link.second.h=63;link.second.g2=215;link.temp=32;link.second.ia=1250;link.second.ih=30;
 link.second.k=0x9500;link.second.s=11;
 observeAlarm();observeAlarm();assert(alarmCount==1&&alarms[0].reason==11);
 for(int n=0;n<8;n++){link.second.s=n+1;observeAlarm();}
 assert(alarmCount==6&&alarms[0].reason==8);
 go(65);output96("build/alarms.raw");
 link.fault=0;link.state=IDLE;go(400);record[0].value[1].s=5;output96("build/result.raw");
 sel=25;link.ready=1;assert(!allowed());link.live.s=0x970A;assert(!allowed());link.live.s=0x970B;assert(allowed());assert(db[25].g==84&&db[25].ia==360&&db[25].s==100);link.second.k=0;savePair();assert(!legacy84(25,record[0]));assert(legacy84(25,record[1]));
 puts("PASS RC96 selection, mismatch, missing data, alarms and touch");
}
