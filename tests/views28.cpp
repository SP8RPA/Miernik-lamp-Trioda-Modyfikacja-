#include "../CYD28/src/scale28.h"
#include <cstdio>
#include <cassert>
#include <cstring>
#include "../CYD28/src/ui.h"
namespace UI {
void sendCmd(int){assert(false);}
void requestStart(){assert(false);}
void shot(const char *tag=nullptr){
 FILE*f=nullptr;if(tag){char name[120];sprintf(name,"build/%s.raw",tag);f=fopen(name,"wb");assert(f);}
 for(int y=0;y<320;y+=16){auto p=draw(y);uint16_t out[320*12];compact28(p,out);if(f)fwrite(out,2,320*12,f);}
 if(f)fclose(f);
}
}
int main(){
 using namespace UI;
 shot("home");go(20);assert(filtered()==90);shot("list");
 assert(tap(163,65)&&page==Types);shot("types");
 for(int cat=0;cat<=10;cat++){
  for(int sort=0;sort<3;sort++){
   pick(cat);sortMode=sort;int n=filtered();assert(n>0);
   if(cat==8)assert(n==19);
   if(cat==6)assert(n==5);
   if(cat==0&&sort==2)shot("sorted");
   if(cat==3&&!sort)shot("pent");
   for(int i=0;i<n;i++){
    int k=ids[i];assert(member(k,cat));if(i)assert(beforeId(ids[i-1],k));
    if(cat||sort)continue;
    base=i/6*6;page=List;shot();assert(tap(40+232*(i%2),123+50*((i%6)/2))&&sel==k&&page==Ready);shot();
    assert(tap(366,72)&&page==Card);shot(k==25?"card":nullptr);
    assert(tap(207,282)&&page==Bounds);shot(k==25?"bounds":nullptr);
    assert(tap(377,282)&&page==Stops);shot(k==25?"stops":nullptr);
    if(doubleTube(k)){assert(tap(400,73)&&cardPart);shot();go(Card);shot(k==62?"second":nullptr);}
    go(Ready);shot();assert(!allowed());
    if(adapter97(k)){assert(tap(350,140)&&page==Bananas);shot();assert(tap(207,281)&&page==Socket);shot();assert(tap(360,285)&&page==Point);shot();}
   }
  }
 }
 pick(0);sortMode=0;for(char c:"12AX7")if(c)go(300+c);assert(filtered()==1&&ids[0]==4);shot("search");
 pick(0);go(500+106);go(30);assert(filtered()==1&&ids[0]==106);
 puts("PASS 90 profiles / 131 sections / 3 sort modes / 11 categories / 25 diagrams / offline / favorites / 12AX7");
}
