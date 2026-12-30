#define main runBase
#include "../CYD/check_web.cpp"
#undef main
#define PROGMEM
#include "../AVR/limits.h"
#include "../AVR/protect97.h"
int main(){
 using namespace UI;
 for(auto q:{"6N8S","6H8C","6N9S","6H9S","6P6S","6P6C","ZSRR"}){
  pick(0);for(auto p=q;*p;++p)go(300+*p);
  if(*q=='Z'){assert(filtered()==13);continue;}
  assert(filtered()==1&&ids[0]>=108&&!adapter97(ids[0])&&!rectifier97(ids[0]));
  assert(doubleTube(ids[0])==(ids[0]!=112));
 }
 for(int id=0;id<lampCount;id++){
  const auto& d=db[id];const auto& g=guards[id];
  if(rectifier97(id))continue;
  assert(!check97(d.a,d.ia*10,d.g2,d.i2,&g).kind);
  if(revised97(id)||id>=108)assert(!check97(d.a,d.ia*12,d.g2,(6*d.i2+4)/5,&g).kind);
 }
 sel=0;savePair();Results::save();
 Results::Item a; prefs.getBytes("r93_01",&a,sizeof a);assert(a.type==0x8000);
 a.type=0;a.crc=checksum(&a,46);prefs.putBytes("r93_01",&a,sizeof a);
 savePair();Results::save();sel=112;savePair();Results::save();
 used=0;Results::load();assert(used==3&&hist[0]==112&&hist[1]==0&&hist[2]==0&&!prior97[1]&&prior97[2]);
 dump("build/check97b.json");puts("PASS 97b history, Latin aliases, +20% nominal current, ZSRR");
}
