#pragma once
namespace Results {
// One independent NVS entry per completed measurement. Never save an interrupted run.
struct Item {uint32_t serial;uint16_t type;UI::ResultPair data;uint16_t crc;};
static_assert(sizeof(Item)==48,"NVS v1");
static uint32_t serial=0;
static bool saved=true;
static void load(){
 using namespace UI;
 for(int k=0;k<20;k++){
  char key[12];snprintf(key,sizeof key,"r93_%02d",k);Item r{};
  if(!prefs.isKey(key)||prefs.getBytesLength(key)!=sizeof r||prefs.getBytes(key,&r,sizeof r)!=sizeof r)continue;
  if(!r.serial||r.serial%20!=k||r.type>=108||r.crc!=checksum((const uint8_t*)&r,46))continue;
  if(r.serial>serial)serial=r.serial;
 }
 for(int j=0;j<20&&serial>(uint32_t)j;j++){
  char key[12];snprintf(key,sizeof key,"r93_%02u",unsigned((serial-j)%20));Item r{};
  if(!prefs.isKey(key)||prefs.getBytesLength(key)!=sizeof r||prefs.getBytes(key,&r,sizeof r)!=sizeof r)continue;
  if(r.serial!=serial-j||r.type>=108||r.crc!=checksum((const uint8_t*)&r,46))continue;
  hist[used]=r.type;record[used]=r.data;used++;
 }
}
static void save(){
 Item r={++serial,uint16_t(UI::hist[0]),UI::record[0],0};
 r.crc=checksum((const uint8_t*)&r,46);
 char key[12];snprintf(key,sizeof key,"r93_%02u",unsigned(serial%20));
 saved=prefs.putBytes(key,&r,sizeof r)==sizeof r;
}
struct Reading {
 Status st;uint32_t last,rev;
 int type,progress,count;
 bool online,run,pending,cancel,sd,persist;
 int ids[20];UI::ResultPair pairs[20];
};
static void capture(Reading &r){
 using namespace UI;
 r.st=UI::link;r.last=lastRx;r.rev=serial;r.type=sel;r.count=used;
 r.online=online;r.run=page==Run;r.pending=pending;r.cancel=page==Cancel;
 r.progress=progress;r.sd=sdok;r.persist=saved;
 memcpy(r.ids,hist,sizeof hist);memcpy(r.pairs,record,sizeof record);
}
struct Json{
 char *buf;size_t room;
 void add(const char *fmt,...){
  if(!room)return;
  va_list a;va_start(a,fmt);int n=vsnprintf(buf,room,fmt,a);va_end(a);
  if(n<0||size_t(n)>=room){room=0;return;}
  buf+=n;room-=n;
 }
 void values(const Values &v){
  add("[%u,%u,%u,%u,%u,%u,%u,%u,%u,%u]",v.h,v.ih,v.g,v.a,v.ia,v.g2,v.i2,v.s,v.r,v.k);
 }
 bool make(const Reading&r,uint32_t now){
  const Status&s=r.st;
  bool good=r.online && now-r.last<=500;
  bool active=good&&r.run&&!r.pending&&s.state==RUNNING&&!s.fault;
  int i=r.type;
  const char*status=!good?"Brak łączności z ATmegą":s.fault||s.state==TRIPPED?"Alarm":r.cancel?"Pomiar przerwany":r.pending?"Oczekiwanie":active?"Pomiar trwa":s.ready?"Gotowy":"Kontrola";
  add("{\"status\":\"%s\",\"online\":%d,\"run\":%d,\"fault\":%u,\"name\":\"%s\",\"socket\":\"%c\",\"parts\":%u,\"part\":%u,\"left\":%u,\"progress\":%d,\"temp\":%u,\"sd\":%d,\"saved\":%d,\"live\":",status,good,active,good?s.fault:0,::db[i].name,::db[i].code[0],UI::doubleTube(i)?2:1,1+s.part,(s.left+3)/4,r.progress,s.temp,r.sd,r.persist);
  if(good)values(s.live);else add("null");
  add(",\"rev\":%lu,\"history\":[",(unsigned long)r.rev);
  for(int j=0;j<r.count;j++){
   int id=r.ids[j];bool two=UI::doubleTube(id);
   add("%s{\"name\":\"%s\",\"id\":%d,\"sections\":[",j?",":"",::db[id].name,id);
   for(int k=0;k<=int(two);k++){
    const auto &d=::db[id+k];
    add("%s{\"code\":\"%s\",\"ia\":%d,\"s\":%d,\"v\":",k?",":"",d.code,d.ia,d.s);
    values(r.pairs[j].value[k]);add("}");
   }
   add("]}");
  }
  add("]}");return room!=0;
 }
};
}
