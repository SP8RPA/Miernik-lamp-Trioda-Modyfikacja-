#pragma once
#include <esp_wifi.h>
// Same SSID on multiple radios. BSSIDs exist in RAM only during one round.
namespace Mesh {
struct Node {uint8_t mac[6]; int channel,db;};
struct Candidates {
 Node nodes[5];int n=0;
 void add(const uint8_t *mac,int channel,int db){
  if(!mac||channel<1||channel>14)return;
  int i=0;
  while(i<n && memcmp(nodes[i].mac,mac,6))++i;
  if(i<n && nodes[i].db>=db)return;
  if(i==n){
   if(n<5)n++;
   else if(db<=nodes[4].db)return;
   else i=4;
  }
  while(i>0 && nodes[i-1].db<db){nodes[i]=nodes[i-1];--i;}
  memcpy(nodes[i].mac,mac,6);nodes[i].db=db;nodes[i].channel=channel;
 }
};
static Candidates aps;
enum State {OFF,SEARCH,PAUSE,JOIN,UP,WAIT,FAIL};
static State state=OFF;
static uint32_t at,waitTime,ipAt;
static int pick,rounds;
static bool associated,manual,dhcpTimeout;
static String name,pwd;
static const char *reason="";
static bool connected(){
 return WiFi.status()==WL_CONNECTED && uint32_t(WiFi.localIP())!=0;
}
static void status(const char *v){
 if(strcmp(v,UI::wifiInfo)){
  snprintf(UI::wifiInfo,sizeof UI::wifiInfo,"%s",v);
  if(UI::page==UI::Home)UI::dirty=true;
 }
}
static void reset(){
 if(state==SEARCH){esp_wifi_scan_stop();WiFi.scanDelete();}
 state=OFF;name=pwd="";manual=false;rounds=0;
 status("Wi-Fi wyłączone");
}
static void failed(const char *s){
 reason=s;
 if(manual){state=FAIL;return;}
 waitTime=rounds==0?5000:rounds==1?15000:60000;
 if(rounds<3)rounds++;
 state=WAIT;at=millis();status(s);
}
static void search(){
 WiFi.persistent(false);WiFi.setAutoReconnect(false);
 if(!WiFi.mode(WIFI_STA)){failed("Błąd radia Wi-Fi");return;}
 WiFi.setMinSecurity(WIFI_AUTH_WPA2_PSK);
 WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
 WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
 dhcpTimeout=false;aps.n=0;pick=0;state=SEARCH;at=millis();status("Wi-Fi: szukanie");
 if(WiFi.scanNetworks(true,false,false,300)==WIFI_SCAN_FAILED){
  WiFi.scanDelete();state=PAUSE;at=millis();
 }
}
static void begin(String ss,String pw,bool foreground){
 reset();name=ss;pwd=pw;manual=foreground;search();
}
static void saved(){
 String v=prefs.getString("wifi9","");int i=v.indexOf('\n');
 if(i<1){reset();status("Wi-Fi: brak sieci");return;}
 begin(v.substring(0,i),v.substring(i+1),false);
}
static void attempt(){
 // Last attempt is unrestricted, including directed discovery for hidden SSIDs.
 const Node *ap=pick<aps.n?&aps.nodes[pick]:nullptr;
 WiFi.begin(name.c_str(),pwd.c_str(),ap?ap->channel:0,ap?ap->mac:nullptr,true);
 state=JOIN;at=millis();associated=false;
 char label[40];snprintf(label,sizeof label,"Wi-Fi: próba %d/%d",pick+1,aps.n+1);status(label);
}
static void tick(bool defer=false){
 uint32_t now=millis();
 if(state==OFF||state==FAIL)return;
 if(state==UP){
  if(connected()){status(WiFi.localIP().toString().c_str());return;}
  state=WAIT;at=now;waitTime=1500;status("Wi-Fi: utrata sieci");
 }
 if(defer)return;
 if(state==WAIT){
  if(now-at>=waitTime)search();
 }else if(state==SEARCH){
  int n=WiFi.scanComplete();
  if(n==WIFI_SCAN_RUNNING&&now-at<9000)return;
  if(n==WIFI_SCAN_RUNNING)esp_wifi_scan_stop();
  for(int j=0;j<n&&j<256;j++){
   int a=WiFi.encryptionType(j);
   if(WiFi.SSID(j)==name&&(a==WIFI_AUTH_WPA2_PSK||a==WIFI_AUTH_WPA_WPA2_PSK||a==WIFI_AUTH_WPA2_WPA3_PSK||a==WIFI_AUTH_WPA3_PSK))
    aps.add(WiFi.BSSID(j),WiFi.channel(j),WiFi.RSSI(j));
  }
  WiFi.scanDelete();attempt();
 }else if(state==PAUSE){
  if(now-at>=400)attempt();
 }else if(state==JOIN){
  if(connected()&&WiFi.SSID()==name){
   state=UP;rounds=0;status(WiFi.localIP().toString().c_str());return;
  }
  wifi_ap_record_t info{};
  if(!associated&&esp_wifi_sta_get_ap_info(&info)==ESP_OK){
   associated=true;ipAt=now;status("Wi-Fi: czekam na IP");
  }
  if(associated?now-ipAt<15000:now-at<9500)return;
  dhcpTimeout|=associated;WiFi.disconnect(false,false);++pick;
  if(pick>aps.n)failed(dhcpTimeout?"Brak adresu DHCP":aps.n?"Brak połączenia":"Nie widać sieci");
  else {state=PAUSE;at=now;}
 }
}
}
