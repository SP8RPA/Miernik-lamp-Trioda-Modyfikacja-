#define main runBase96
#include "../CYD/check_web.cpp"
#undef main
int main(){
 using namespace UI;
 online=true;link.state=TRIPPED;link.fault=128;link.second.k=0x9500;
 for(unsigned j=1;j<=7;j++){link.second.s=j;observeAlarm();Results::saveAlarms();}
 alarmCount=0;Results::load();assert(alarmCount==6&&alarms[0].reason==7);
 used=20;for(auto&r:record)memset(&r,255,sizeof r);
 for(int j=0;j<20;j++){numbers[j]=4000000000U-j;hist[j]=4;}
 dump("build/full96.json");puts("PASS alarm ring reboot and max JSON");
}
