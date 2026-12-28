#include <cassert>
#include <cstdio>
#include <cstdarg>
#include <map>
#include <string>
#include <cstring>
#include "src/ui.h"
namespace UI {
void sendCmd(int){assert(false);}
void requestStart(){assert(false);}
uint32_t lastRx=1000;
}
struct Store {
 std::map<std::string,std::string> files;
 bool isKey(const char*k){return files.count(k);}
 size_t getBytesLength(const char*k){return files[k].size();}
 size_t getBytes(const char*k,void *b,size_t n){assert(files[k].size()==n);memcpy(b,files[k].data(),n);return n;}
 size_t putBytes(const char*k,const void *b,size_t n){files[k]=std::string((const char*)b,n);return n;}
}prefs;
#include "src/results.h"
void dump(const char*name,int now=1100){
 Results::Reading r;
 Results::capture(r);
 char buf[12288];Results::Json j{buf,sizeof buf};assert(j.make(r,now));
 FILE*f=fopen(name,"wb");assert(f);fputs(buf,f);fclose(f);
}
int main(){
 using namespace UI;
 Results::load();assert(!used);dump("build/empty.json");
 Values a{126,15,20,250,124,0,0,16,625,999},b{126,15,20,250,118,0,0,15,633,999};
 UI::link.first=a;UI::link.second=b;
 for(int k=0;k<23;k++){
  sel=k==21?0:k==20?2:4;savePair();Results::save();
 }
 assert(used==20&&prefs.files.size()==20);
 used=0;Results::serial=0;Results::load();
 assert(used==20&&Results::serial==23&&hist[0]==4&&hist[1]==0&&hist[2]==2&&record[0].value[1].ia==118);
 UI::link.state=RUNNING;UI::link.live=a;UI::link.left=92;UI::link.temp=34;UI::link.part=1;
 page=Run;online=true;progress=67;
 used=3;dump("build/live.json");dump("build/stale.json",1501);used=20;
 for(auto &r:record)memset(&r,255,sizeof r);
 dump("build/max.json");
 prefs.files["r93_03"][7]^=1;Results::serial=0;used=0;Results::load();assert(used==19&&Results::serial==22);
 puts("PASS NVS empty, wraparound, reboot, invalid CRC, live and stale, worst case size");return 0;
}
