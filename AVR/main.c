#include <stdbool.h>
#include <stdlib.h>
#include "core.h"
#include <util/atomic.h>
#include "../CYD/src/protocol.h"
#define HOT (TUG+TUA+TUG2+TMAR+TUG+TMAR+TUG+TUA+TMAR+TUA+TMAR+TUA+TMAR+FUG2+FUA+FUG+BIP+FUH+2)
static volatile uint8_t sample_age=255,meas_age=255,phase,trip,half,pair,frozen,mask,send_due;
static volatile uint16_t lease,total,job,quiet;
static volatile Values outcome[2];
static uint16_t seq,echo;

static uint8_t rx[64],fill;
static volatile uint8_t wr,rd;
#include "limits.h"
#include "protect97.h"
static volatile uint32_t iaSum97,iaFull97;
static volatile Block97 block97,previous97;
static volatile uint8_t rawSeq97,done97,age97=255;
static volatile Filter97 filter97;
static volatile Event97 event97;
static volatile Values detail97;
static volatile uint16_t fast97;
#include "adc.h"
// Status.second only when mask==0 and stopped. No change to wire size.
static volatile uint16_t ackSeq95;
static volatile uint8_t ack95;
static volatile Values snap95;
static void cut(uint8_t reason){
 uhset=ihset=uaset=ug2set=PWMUA=PWMUG2=0;
 ug1set=ug1zer;pwm=0;PWMUH=0;TCCR0&=~(BIT(COM01)|BIT(COM00));
 RSTSEL;SPKOFF;
 confirm97(&filter97,done97,0);start=0;frozen=0;mask=0;lease=0;quiet=0;
 detail97=(Values){0};
 if(reason){
  if(reason&7){detail97.k=0x9701;detail97.h=fast97;detail97.ih=(reason&1)?400:1020;}
  snap95.h=uh;snap95.a=ua;snap95.g2=ug2;
  snap95.g=ug1;snap95.ih=ih;snap95.ia=ia;snap95.i2=ig2;
  snap95.s=reason==OUTPUT_ERR?(phase!=RUNNING?(uh>5?1:ua>10?2:3):4):0;
  ack95=0;
 }
 phase=reason?TRIPPED:IDLE;trip=reason;
}
static void limit95(uint8_t kind){cut(OUTPUT_ERR);snap95.s=kind;}
static uint8_t heater_ok(void){
 if(!ih||!uh)return 0;
 uint16_t x=lamptem.uhdef?uh:ih,y=lamptem.uhdef?lamptem.uhdef:lamptem.ihdef;
 return x*10>=y*9 && x*10<=y*11;
}
static uint8_t ready(void){
 return quiet>=1500 && !err && sample_age<200 && meas_age<100 &&
 mrezadc>=640 && mrezadc<LOTEMP && uh<=5 && ua<=10 && ug2<=10 && ug1>=200;
}
static inline uint8_t isEZ(uint8_t id){return id>=100 && id<110;}
_Static_assert(sizeof guards / sizeof guards[0] == FLAMP-2,"guard count");
static void load(uint8_t id){
 if(!isEZ(id))memcpy_P(&guard,guards+id-2,sizeof guard);
 typ=id;memcpy_P((void*)&lamptem,&lamprom[id],sizeof(katalog));
 ug1ref=liczug1(lamptem.ug1def);zersrk();frozen=0;
}
static uint8_t canPair(uint8_t id){
 if(id>=FLAMP-1 || lamptem.nazwa[7]!='1')return 0;
 katalog other;memcpy_P(&other,&lamprom[id+1],sizeof(other));
 return other.nazwa[7]=='2'&&!memcmp((void*)lamptem.nazwa,other.nazwa,7)&&
 other.uhdef==lamptem.uhdef && other.ihdef==lamptem.ihdef;
}
#include "diode.h"
static void step(void){
 if(isEZ(typ)){diodeStep();return;}
 if(start==FUH+2){
  if(!frozen||!heater_ok()||(unsigned)abs((int)ualcd-(int)lamptem.uadef)>3+lamptem.uadef/10||(unsigned)abs((int)ug2lcd-(int)lamptem.ug2def)>3+lamptem.ug2def/10||ua>10||ug2>10){limit95(5);return;}
  outcome[half]=(Values){uhlcd,ihlcd,ug1lcd,ualcd,ialcd*(rangelcd?10U:1U),ug2lcd,ig2lcd,slcd,rlcd,klcd};
  mask|=1<<half;
  if(pair&&!half){half=1;load(typ+1);start=HOT;return;}
  uint8_t done=mask;cut(0);mask=done;phase=COMPLETE;return;
 }
 #include "seq.h"
 if(start)start--;
}
ISR(TIMER2_COMP_vect){
 static uint8_t div;
 if(++div>=100){div=0;send_due=1;}
 if(age97<255)age97++;
 if(sample_age<255)sample_age++;
 if(meas_age<255)meas_age++;
 if(quiet<60000)quiet++;
 if(lease)lease--;
 if(phase!=RUNNING){if(phase!=TRIPPED&&quiet>=1500&&meas_age<100&&(uh>5||ua>10||ug2>10))cut(OUTPUT_ERR);return;}
 if(!lease){cut(LINK_ERR);return;}
 if(err){cut(err);return;}
 if(meas_age>=100||sample_age>=200||mrezadc<640){cut(TEMP_OR_ADC);return;}
 if(uh>155||(lamptem.uhdef&&uh>lamptem.uhdef+8U)||ua>lamptem.uadef+25||
    ug2>lamptem.ug2def+15){limit95(uh>155||(lamptem.uhdef&&uh>lamptem.uhdef+8U)?6:ua>lamptem.uadef+25?7:8);return;}
 if(isEZ(typ)){
  if(ua>110||ug2>5||range||ia>1150){limit95(9);return;}
  if(uaset&&!dHeat()){cut(BIAS_ERR);return;}
 }
 if(!isEZ(typ) && uaset){
  if(ua>guard.ma||ug2>guard.mg){limit95(ua>guard.ma?7:8);return;}
  if(age97>=100){cut(TEMP_OR_ADC);return;}
  if(confirm97(&filter97,done97,event97.kind)){
    limit95(event97.kind);
    detail97.k=0x9701;detail97.h=event97.value;detail97.ih=event97.limit;
    return;
  }
 }else confirm97(&filter97,done97,0);
 if(!isEZ(typ) && uaset){if(ug1+10<lamptem.ug1def){cut(BIAS_ERR);return;}if(!heater_ok()){limit95(!ih?11:12);return;}}
 if(++dziel==MRUG){dziel=0;step();}
}
ISR(USART_RXC_vect){
 uint8_t u=UCSRA,c=UDR,n=(wr+1)&63;
 if(!(u&(BIT(FE)|BIT(DOR)|BIT(PE)))&&n!=rd){rx[wr]=c;wr=n;}
}
static uint16_t corr(uint32_t x,uint32_t y){return x>y?x-y:0;}
static void measure(void){
 uint32_t t,h,b,a,i,g,f;
 if(rawSeq97!=done97){
  Block97 z;uint8_t gen,id;
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){z=block97;gen=rawSeq97;id=typ;}
  uint16_t av97=z.a*1018UL/107436UL,gv97=z.g*1018UL/107436UL;
  uint16_t ai97=ia97(z.i*2,z.a*2UL),gi97=diff97(z.i2*1018UL>>13,z.g*10180UL/4369064UL);
  Event97 e=check97(av97,ai97,gv97,gi97,&guard);
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
   if(id==typ&&gen==rawSeq97){event97=e;age97=0;done97=gen;}
  }
 }
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){t=mug1adc;h=muhadc;b=mihadc;a=muaadc;i=iaFull97;g=mug2adc;f=mig2adc;}
 uint16_t gv= t*725<40960000UL?(((40960000UL-t*725)>>16)*509)/1000:0;
 uint16_t hv=corr(h*509>>14,b*509>>16)/10,hi=b*509>>15,av=a*509/107436UL;
 uint16_t ai=ia97(i,a),g2v=g*509/107436UL,gi=corr(f*509>>13,g*5090/4369064UL);
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
  {ug1=gv;uh=hv;ih=hi;ua=av;ia=ai;ug2=g2v;ig2=gi;meas_age=0;}
 }
}
static void request(Request q){
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
  if(q.op==HALT){if(phase==RUNNING)cut(0);return;}
  if((uint16_t)(seq-q.seq)>3||q.seq==echo||((uint16_t)(seq-echo)<=3 && (uint16_t)(q.seq-echo)>32767U))return;
  echo=q.seq;
  if(phase==RUNNING){
   if(q.op==KEEP&&q.job==job&&q.id==typ-half)lease=800;
   else cut(LINK_ERR);
   return;
  }
  if(q.op==ACK_TRIP&&phase==TRIPPED){
   ackSeq95=q.seq;
   ack95=sample_age>=200||meas_age>=100?2:mrezadc<640?3:mrezadc>=LOTEMP?4:
         uh>5?5:ua>10?6:ug2>10?7:1;
   if(ack95==1){err=0;cut(0);}
   return;
  }
  if(q.op==HELLO){lease=800;return;}
  if(q.op!=8||q.id<2||q.id>=FLAMP||!q.job||q.job==job||phase==TRIPPED||!lease||!ready())return;
  load(q.id);
  if(lamptem.nazwa[7]=='2'&&pgm_read_byte(&lamprom[q.id-1].nazwa[7])=='1'&&
    !memcmp_P((void*)lamptem.nazwa,&lamprom[q.id-1],7))return;
  job=q.job;half=mask=0;pair=canPair(typ);
  tuh=(lamptem.nazwa[8]-'0')*240U;
  dziel=0;start=tuh+(isEZ(typ)?DSEC:HOT);total=start+(pair?(isEZ(typ)?DSEC:HOT):0);lease=800;phase=RUNNING;
 }
}
static void transmit(void){
 Status x={0};x.tag=0xA4;x.proto=8;x.driver=DRIVER-4400;
 x.seq=++seq;x.echo=echo;
 ATOMIC_BLOCK(ATOMIC_RESTORESTATE){
  x.state=phase;x.fault=err|trip;x.id=typ-half;x.part=half;x.mask=mask;
  x.temp=((uint32_t)mrezadc*509)>>16;x.ready=ready()&&phase!=TRIPPED&&phase!=RUNNING;
  x.job=job;x.left=start+(phase==RUNNING&&pair&&!half?(isEZ(typ)?DSEC:HOT):0);x.total=total;
  x.live=(Values){uh,ih,ug1,ua,ia,ug2,ig2,0,0,0};
  x.live.s=0x970C; x.live.k=0x9600U; /* telemetry version, not a result */
  if(phase==RUNNING){uint16_t dwell=isEZ(typ)?DSEC:HOT; x.live.r=start>dwell?start-dwell:0;}
  if(!mask&&(phase==TRIPPED||phase==IDLE)){
   if(phase==TRIPPED)x.first=detail97;
   x.second=snap95;x.second.r=ackSeq95;x.second.k=0x9500U|ack95;
  }
  if(mask&1)x.first=outcome[0];
  if(mask&2)x.second=outcome[1];
 }
 x.crc=SIGN(x);
 for(uint8_t j=0;j<sizeof(x);j++){while(!(UCSRA&BIT(UDRE))){}UDR=((uint8_t*)&x)[j];}
}
int main(void){
 #include "init.h"
 static Request q;
 sei();
 for(;;){
  WDR;measure();
  while(rd!=wr){uint8_t v=rx[rd];rd=(rd+1)&63;
   if(frame(&q,&fill,sizeof q,0xc4,v))request(q);}
  if(send_due){send_due=0;transmit();}
 }
}
