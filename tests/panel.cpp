extern "C" int mode;
#include <cstdio>
#include <cassert>
#include "../CYD/src/protocol.h"
extern "C" void inject(uint8_t c);
static uint32_t t;
static uint32_t clockMs(){return t;}
static void wireOut(uint8_t*p,size_t n){
 assert(n==sizeof(Request));
 for(unsigned i=0;i<n;i++)inject(p[i]);
}
#include "../CYD/src/client.h"
static void capture(int page){if(UI::link.driver!=26){UI::page=page;UI::draw(0);return;}
 UI::page=page;char fn[64];sprintf(fn,"build/page%d-%d.raw",mode,page);FILE*f=fopen(fn,"wb");
 for(int y=0;y<320;y+=16)fwrite(UI::draw(y),2,480*16,f);
 fclose(f);
}
extern "C" void panel(Status*x){
 Status dst={};uint8_t fill=0; t+=100;
 for(unsigned i=0;i<sizeof(dst);i++)if(frame(&dst,&fill,sizeof dst,0xa4,((uint8_t*)x)[i]))UI::packet(dst);
 if(mode==80){
  using namespace UI;
  if(x->seq==19||x->seq==32){
   if(x->seq==32)assert(ackView==11);
   assert(x->state==TRIPPED&&diag95()&&x->second.s==1&&x->second.h>5);
   capture(More);assert(tap(355,282)&&ackView==8);
  }
  if(x->seq==23){printf("refusal %d snap=%d live=%d\n",ackView,x->second.h,x->live.h);assert(ackView==5&&x->state==TRIPPED);capture(More);}
  if(x->seq==35){printf("response %d live=%d\n",ackView,x->live.h);assert(ackView==1&&x->state==IDLE&&!x->fault);}
  return;
 }
 if(x->seq==19){assert(UI::online&&UI::allowed());if(mode){UI::go(20);UI::go(mode>=100?43:42);capture(UI::List);int count=UI::filtered();assert(count==(mode>=100?5:19));int j=0;while(j<count&&UI::ids[j]!=mode-2)j++;assert(j<count);UI::go(100+mode-2);assert(UI::sel==mode-2);}else UI::sel=0;capture(UI::Home);UI::go(21);capture(UI::Ready);if(mode){assert(UI::tap(344,143)&&UI::page==UI::Bananas);capture(UI::Bananas);assert(UI::tap(205,282)&&UI::page==UI::Socket);capture(UI::Socket);UI::go(UI::Ready);};UI::go(UI::Confirm);capture(UI::Confirm);UI::go(40);assert(UI::pending);}
 if(x->seq==50||x->seq==745||x->seq==800)capture(UI::Run);
}
extern "C" void finish(){if(mode==80){assert(UI::ackView==1);return;}
 assert(UI::used==1&&UI::writeLog&&UI::page==UI::Result&&(mode>=100?UI::record[0].value[1].ia>850:mode?UI::record[0].value[0].s<999:UI::record[0].value[1].s>45));
 capture(UI::Result);
 puts("PASS CYD -> AVR -> CYD");
}
