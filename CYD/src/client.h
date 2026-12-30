#pragma once
#include "ui.h"
namespace UI {
static uint32_t lastRx=0,issued=0;
static uint16_t lastSeq=0;
static bool startSent=false;static bool dirty=true,accepted=false;
static bool writeLog=false;
static uint8_t good=0;static bool lastConfirmed=false;
void sendCmd(int cmd){
 Request q={0xc4,8,(uint8_t)cmd,(uint8_t)(sel+2),link.seq,myJob,0};
 q.crc=SIGN(q);wireOut((uint8_t*)&q,sizeof q);
}
void requestStart(){
 if(!allowed()||clockMs()-lastRx>350)return;
 myJob=link.job+1;if(!myJob)myJob=1;
 issued=clockMs();accepted=false;pending=true;progress=0;page=Run;startSent=false;
}
void lost(){
 if(ackView==8||ackView==9)ackView=10;else ackView=0;
 ackRequested=false;good=0;online=false;dirty=true;
 if(page==Run){pending=false;page=Cancel;sendCmd(HALT);}
 if(page==Confirm){page=Ready;depth97=0;}
}
void packet(const Status &in){
 if(!validBoard(in.driver)||in.state>3||in.part>1)return;
 if(received&&in.driver!=link.driver)lost();
 if(received&&in.seq==lastSeq)return;
 uint32_t now=clockMs();
 if(received&&(now-lastRx>500 || (uint16_t)(in.seq-lastSeq)>5))lost();
 bool before=online;uint8_t prevFault=link.fault,prevReady=link.ready;
 link=in;lastSeq=in.seq;received=true;lastRx=now;
 if((in.echo||lastConfirmed)&&(uint16_t)(in.seq-in.echo)>0&&(uint16_t)(in.seq-in.echo)<=4){
  if(good<5)good++;
 }else good=0;
 lastConfirmed=good>0;online=good>=3;observeAlarm();
 if(before!=online||prevFault!=link.fault||prevReady!=link.ready)dirty=true;
 if(page!=Run){
  if(ackView==9){
   if(diag95()&&link.second.r==ackSent&&(uint8_t)link.second.k>=1&&(uint8_t)link.second.k<=7){
    ackView=(uint8_t)link.second.k;dirty=true;
   }else if((uint16_t)(in.seq-ackSent)>=8){ackView=10;dirty=true;}
  }else if(ackView==1&&in.state==TRIPPED){ackView=0;dirty=true;}
  if(ackView>=5&&ackView<=7&&in.state==TRIPPED&&in.live.h<=5&&in.live.a<=10&&in.live.g2<=10){ackView=11;dirty=true;}
  if(ackView==11&&(in.live.h>5||in.live.a>10||in.live.g2>10)){ackView=0;dirty=true;}
  if(ackRequested){
   ackRequested=false;dirty=true;
   if(in.state==TRIPPED&&online&&page==More){
    ackSent=in.seq;ackView=9;sendCmd(ACK_TRIP);return;
   }
   ackView=10;
  }
  if(in.state==RUNNING){sendCmd(HALT);page=Cancel;dirty=true;return;}
  if(in.state==TRIPPED&&prevFault!=link.fault&&page!=More){page=Cancel;dirty=true;}
  sendCmd(HELLO);return;
 }
 if(!online||in.fault||in.state==TRIPPED||!validBoard(in.driver)){page=Cancel;pending=false;sendCmd(HALT);dirty=true;return;}
 if(pending&&!startSent){if(now-issued>350||!allowed()||in.job==myJob){page=Cancel;pending=false;sendCmd(HALT);dirty=true;return;}sendCmd(sel==25?6:BEGIN_TEST);startSent=true;return;}
 if(in.job!=myJob||in.id!=sel+2){
  if(!pending||now-issued>550||in.state==RUNNING){page=Cancel;sendCmd(HALT);pending=false;dirty=true;}
  return;
 }
 if(in.state==RUNNING){
  pending=false;accepted=true;sendCmd(KEEP);
  if(in.total>=in.left&&in.total)progress=100-(100UL*in.left)/in.total;
 }else if(accepted&&in.state==COMPLETE&&in.mask==(doubleTube(sel)?3:1)){
  savePair();accepted=false;writeLog=true;sendCmd(HELLO);dirty=true;
 }else{pending=false;sendCmd(HALT);page=Cancel;dirty=true;}
}
void checkTime(){
 if((online||page==Run||good)&&clockMs()-lastRx>500)lost();
}
}
