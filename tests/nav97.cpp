#include <cassert>
#include <cstdio>
#ifdef MINI
#include "../CYD28/src/scale28.h"
#include "../CYD28/src/ui.h"
#else
#include "../CYD/src/ui.h"
#endif
namespace UI{
int starts;
void sendCmd(int){assert(false);}
void requestStart(){starts++;}
void show(const char*name=nullptr){
 FILE*f=nullptr;
 if(name){char file[128];
#ifdef MINI
 sprintf(file,"build/mini-%s.raw",name);
#else
 sprintf(file,"build/%s.raw",name);
#endif
 f=fopen(file,"wb");assert(f);}
 for(int y=0;y<320;y+=16){auto p=draw(y);
#ifdef MINI
 uint16_t small[320*12];compact28(p,small);if(f)fwrite(small,2,320*12,f);
#else
 if(f)fwrite(p,2,480*16,f);
#endif
 }if(f)fclose(f);
}
void press(int key,int expected){
 show();for(int i=0;i<count;i++)if(areas[i].key==key){
 auto a=areas[i];assert(tap(a.x+a.w/2,a.y+a.h/2));assert(page==expected);return;}
 fprintf(stderr,"Missing key %d page %d\n",key,page);assert(false);
}
}
int main(){
 using namespace UI;
 online=true;link.driver=26;link.ready=true;link.state=IDLE;
 press(20,List);show("katalog");press(Back97,Home);
 press(20,List);press(33,List);press(Types,Types);press(Back97,List);assert(base==6);
 press(Search,Search);press(300+'A',Search);assert(len==1);press(Back97,List);assert(!len&&base==6);
 int id=ids[6];press(100+id,Ready);press(45,Card);press(Bounds,Bounds);press(47,Stops);
 press(Back97,Bounds);press(Back97,Card);press(Back97,Ready);press(Back97,List);assert(base==6);
 press(32,List);assert(!base);press(Back97,Home);press(25,Settings);press(More,More);
 press(Back97,Settings);press(65,AlarmPage);press(Back97,Settings);press(Home,Home);
 sel=80;press(21,Ready);press(Bananas,Bananas);press(Socket,Socket);press(Point,Point);
 press(Back97,Socket);press(Back97,Bananas);press(Back97,Ready);press(Back97,Home);
 sel=4;link.first={126,15,20,250,120,0,0,16,625,999};link.second=link.first;link.second.ia=116;
 savePair();show("wynik");press(Repeat97,Confirm);show("start");assert(!starts&&sel==4);
 press(Back97,Result);detail=true;show("detal");press(Info,Info);press(Back97,Result);
 press(Repeat97,Confirm);link.fault=1;go(40);assert(!starts);link.fault=0;online=false;go(40);assert(!starts);
 online=true;press(40,Confirm);assert(starts==1);
 go(Home);used=6;hist[4]=36;press(23,History);press(37,History);press(69,History);assert(base==0);press(37,History);press(404,Result);
 press(Repeat97,Confirm);assert(sel==36&&starts==1);press(Back97,Result);press(Back97,History);assert(base==4);
 press(Back97,Home);sel=98;savePair();press(Repeat97,Confirm);assert(sel==98&&starts==1);
 puts("PASS navigation, history, repeat, alarms, offline, rectifier");
}
