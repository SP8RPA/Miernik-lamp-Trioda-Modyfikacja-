#pragma once
namespace Results {
// One independent NVS entry per completed measurement. Never save an interrupted run.
struct Item {uint32_t serial;uint16_t type;UI::ResultPair data;uint16_t crc;};
static_assert(sizeof(Item)==48,"NVS v1");
static uint32_t serial=0;
static bool saved=true;
struct Log96{uint16_t count;UI::Alarm96 items[6];uint16_t crc;};
static void saveAlarms(){
 if(!UI::alarmChanged||UI::pending||UI::page==UI::Run||UI::link.state==RUNNING)return;
 Log96 log{};log.count=UI::alarmCount;memcpy(log.items,UI::alarms,sizeof log.items);
 log.crc=SIGN(log);UI::alarmChanged=false;
 prefs.putBytes("alarms97",&log,sizeof log);
}
static void load(){
 Log96 log{};
 if(prefs.isKey("alarms97")&&prefs.getBytesLength("alarms97")==sizeof log&&prefs.getBytes("alarms97",&log,sizeof log)==sizeof log&&log.count<=6&&log.crc==SIGN(log)){
  UI::alarmCount=log.count;memcpy(UI::alarms,log.items,sizeof log.items);
 }
 else if(!prefs.isKey("alarms97")){
  struct OldLog {uint16_t count,items[6][8],crc;} old{};
  if(prefs.isKey("alarms96")&&prefs.getBytesLength("alarms96")==sizeof old&&prefs.getBytes("alarms96",&old,sizeof old)==sizeof old&&old.count<=6&&old.crc==SIGN(old)){
   UI::alarmCount=old.count;
   for(int i=0;i<old.count;i++)memcpy(&UI::alarms[i],old.items[i],sizeof old.items[i]);
  }
 }
 using namespace UI;
 for(int k=0;k<20;k++){
  char key[12];snprintf(key,sizeof key,"r93_%02d",k);Item r{};
  if(!prefs.isKey(key)||prefs.getBytesLength(key)!=sizeof r||prefs.getBytes(key,&r,sizeof r)!=sizeof r)continue;
  if(!r.serial||r.serial%20!=k||(r.type&0x7fff)>=lampCount||r.crc!=checksum((const uint8_t*)&r,46))continue;
  if(r.serial>serial)serial=r.serial;
 }
 for(int j=0;j<20&&serial>(uint32_t)j;j++){
  char key[12];snprintf(key,sizeof key,"r93_%02u",unsigned((serial-j)%20));Item r{};
  if(!prefs.isKey(key)||prefs.getBytesLength(key)!=sizeof r||prefs.getBytes(key,&r,sizeof r)!=sizeof r)continue;
  if(r.serial!=serial-j||(r.type&0x7fff)>=lampCount||r.crc!=checksum((const uint8_t*)&r,46))continue;
  numbers[used]=r.serial;hist[used]=r.type&0x7fff;prior97[used]=!(r.type&0x8000);record[used]=r.data;used++;
 }
}
static void save(){
 Item r={++serial,uint16_t((revised97(UI::hist[0])?0x8000:0)|UI::hist[0]),UI::record[0],0};
 UI::numbers[0]=serial; r.crc=checksum((const uint8_t*)&r,46);
 char key[12];snprintf(key,sizeof key,"r93_%02u",unsigned(serial%20));
 saved=prefs.putBytes(key,&r,sizeof r)==sizeof r;
}
struct Reading {
 Status st;uint32_t last,rev;
 int type,progress,count;
 bool online,run,pending,cancel,sd,persist;
 UI::Alarm96 logs[6];int nlogs;uint32_t nums[20];int ids[20];bool prior[20];UI::ResultPair pairs[20];
};
static void capture(Reading &r){
 using namespace UI;
 r.st=UI::link;r.last=lastRx;r.rev=serial;r.type=sel;r.count=used;
 r.online=online;r.run=page==Run;r.pending=pending;r.cancel=page==Cancel;
 r.progress=progress;r.sd=sdok;r.persist=saved;
 r.nlogs=alarmCount;memcpy(r.logs,alarms,sizeof alarms);memcpy(r.nums,numbers,sizeof numbers);memcpy(r.ids,hist,sizeof hist);memcpy(r.prior,prior97,sizeof prior97);memcpy(r.pairs,record,sizeof record);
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
  add(",\"heat\":%u,\"alarms\":[",active&&s.live.k==0x9600?(s.live.r+3)/4:0);
  for(int z=0;z<r.nlogs;z++){
   const auto &v=r.logs[z];
   add("%s[\"%s\",%u,%u,%u,%u,%u,%u]",z?",":"",UI::reason96(v.fault,v.reason),v.h,v.a,v.g2,v.ih,v.ia,v.temp);
  }
  add("]");
  add(",\"rev\":%lu,\"history\":[",(unsigned long)r.rev);
  for(int j=0;j<r.count;j++){
   int id=r.ids[j];bool old=r.prior[j]&&revised97(id);bool old84=UI::legacy84(id,r.pairs[j]);bool two=UI::doubleTube(id);
   add("%s{\"num\":%lu,\"name\":\"%s\",\"id\":%d,\"sections\":[",j?",":"",(unsigned long)r.nums[j],old84?"EL84 48mA" : ::db[id].name,old84?-25:old?-200-id:id);
   for(int k=0;k<=int(two);k++){
    const auto &d=::db[id+k];
    add("%s{\"code\":\"%s\",\"ia\":%d,\"s\":%d,\"v\":",k?",":"",d.code,old84?480:old||model97(id+k)?0:d.ia,old84?113:old||model97(id+k)?0:d.s);
    values(r.pairs[j].value[k]);add("}");
   }
   add("]}");
  }
  add("]}");return room!=0;
 }
};
}
