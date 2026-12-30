#pragma once
#include <WiFi.h>
#include <esp_ota_ops.h>
#include <mbedtls/sha256.h>
#include "portal.h"
#include "mesh.h"
namespace Service {
#include "nearby.h"
enum Mode {MENU,SCANNING,NETWORKS,KEYS,CONNECTING,AP,LAN,VERIFY,ERRORMSG};
static Mode mode=MENU;
static WiFiServer server(80,2);
static String pin,pass,ssid,url,msg,newName,newPass;
static const esp_partition_t *target=nullptr;
static uint32_t since,start;
static int fails;
static char digest[65];
// Keep RC9.5 upload compatibility. Require a second board-specific tag thereafter.
static const volatile char legacy[]="SP8RPA_AVT5229_E32R40T_RC8UART_OTA_V1";
static const char marker[]="SP8RPA_AVT5229_OTA2_CYD40";

static void redraw(){UI::dirty=true;}
static void stop(){
 nearNet.clearKey();server.stop();Mesh::reset();WiFi.mode(WIFI_OFF);mode=MENU;target=nullptr;
 pin=pass=ssid=url=newName=newPass="";msg="";redraw();
}
static void error(const char *s){stop();mode=ERRORMSG;msg=s;}
static String number(){char b[10];snprintf(b,sizeof b,"%08u",unsigned(esp_random()%100000000));return b;}
static void serve(Mode m,IPAddress addr){
 pin=number();fails=0;mode=m;url="http://"+addr.toString();server.begin();since=millis();msg="";redraw();
}
static void access(){
 stop();WiFi.persistent(false);
 if(!WiFi.mode(WIFI_AP)){error("Błąd radia Wi-Fi");return;}
 ssid="SP8RPA-"+String(uint32_t(ESP.getEfuseMac())&65535,HEX);
 pass=number()+number().substring(0,4);
 if(!WiFi.softAP(ssid.c_str(),pass.c_str(),1,false,1)){error("Błąd punktu dostępu");return;}
 serve(AP,WiFi.softAPIP());
}
static void connectNet(String name,String pwd,bool save){
 stop();WiFi.persistent(false);
 if(!name.length()){error("Najpierw skonfiguruj sieć");return;}
 if(save){newName=name;newPass=pwd;}
 mode=CONNECTING;Mesh::begin(name,pwd,true);redraw();
}
static void answer(WiFiClient &c,int status,const char *body,bool html=false){
 c.printf("HTTP/1.1 %d %s\r\nConnection: close\r\nCache-Control: no-store\r\nX-Frame-Options: DENY\r\nContent-Type: %s; charset=utf-8\r\nContent-Length: %u\r\n\r\n",status,status==200?"OK":"Error",html?"text/html":"text/plain",unsigned(strlen(body)));
 c.print(body);
}
static bool line(WiFiClient &c,String &out,uint32_t t){
 out="";
 while(millis()-t<2200 && out.length()<1024){
  int b=c.read();if(b<0){if(!c.connected())break;delay(2);continue;}
  if(b=='\n')return true;
  if(b!='\r')out+=char(b);
 }return false;
}
static bool getBytes(WiFiClient &c,uint8_t *p,size_t n,uint32_t t){
 uint32_t last=millis();
 while(n && millis()-last<5000 && millis()-t<120000){
  int got=c.read(p,n);if(got<=0){if(!c.connected())break;delay(1);continue;}
  last=millis();n-=got;p+=got;
 }return !n;
}
static bool upload(WiFiClient &c,uint32_t n){
 target=esp_ota_get_next_update_partition(nullptr);
 if(legacy[0]!=83||!target||target==esp_ota_get_running_partition()||n<300000||n>target->size)return false;
 static uint8_t bytes[2048+sizeof marker];
 uint32_t t=millis(),offset=0;size_t carry=0;bool found=false;
 esp_ota_handle_t h=0;
 mbedtls_sha256_context sha;mbedtls_sha256_init(&sha);mbedtls_sha256_starts_ret(&sha,0);
 bool ok=true;
 while(offset<n){
  size_t take=min(uint32_t(2048),n-offset);uint8_t *p=bytes+carry;
  if(!getBytes(c,p,take,t)){ok=false;break;}
  if(!offset && (p[0]!=0xe9||p[12]!=0||p[13]!=0||p[32]!=0x32||p[33]!=0x54||p[34]!=0xcd||p[35]!=0xab||esp_ota_begin(target,n,&h)!=ESP_OK)){ok=false;break;}
  if(esp_ota_write(h,p,take)!=ESP_OK||mbedtls_sha256_update_ret(&sha,p,take)!=0){ok=false;break;}
  if(!found && memmem(bytes,carry+take,marker,sizeof(marker)-1))found=true;
  size_t total=carry+take;carry=min(sizeof marker,total);memmove(bytes,bytes+total-carry,carry);offset+=take;
  delay(1);
 }
 uint8_t sum[32];if(mbedtls_sha256_finish_ret(&sha,sum))ok=false;mbedtls_sha256_free(&sha);
 if(!ok||!found){if(h)esp_ota_abort(h);return false;}
 if(esp_ota_end(h)!=ESP_OK)return false;
 for(int i=0;i<32;i++)sprintf(digest+2*i,"%02x",sum[i]);
 return true;
}
static void request(WiFiClient &c){
 uint32_t t=millis();String first,s,code,host,expected;long n=0;
 if(!line(c,first,t))return;
 int count=0;
 do{
  if(++count>40||!line(c,s,t))return;
  int k=s.indexOf(':');if(k<=0)continue;
  String key=s.substring(0,k),v=s.substring(k+1);v.trim();key.toLowerCase();
  if(key=="x-sha256")expected=v;
  if(key=="host")host=v;
  if(key=="x-cyd")code=v;
  if(key=="content-length")n=v.toInt();
  if(key=="transfer-encoding")return;
 }while(s.length());
 if("http://"+host!=url && "http://"+host!=url+":80")return;
 if(first.startsWith("GET / ")||first.startsWith("GET /setup ")){
  if(mode==AP&&first.startsWith("GET / "))c.print("HTTP/1.1 302 Found\r\nLocation: /setup\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
  else answer(c,200,portal,true);
  return;
 }
 if(!first.startsWith("POST /")){answer(c,404,"Brak strony");return;}
 if(code!=pin){fails++;answer(c,403,"Błędny kod. Sprawdź ekran CYD.");return;}
 if(mode==AP&&first.startsWith("POST /wifi ")&&n>=10&&n<=96){
  uint8_t b[97]={};if(!getBytes(c,b,n,t))return;
  String data((char*)b);int sep=data.indexOf('\n');
  if(sep>0&&sep<=32&&n-sep-1>=8&&n-sep-1<=63&&data.length()==n){
   answer(c,200,"Łączenie. Sprawdź nowy adres na ekranie CYD.");delay(350);c.stop();
   connectNet(data.substring(0,sep),data.substring(sep+1),true);return;
  }
 }
 if(first.startsWith("POST /ota ")&&n>0){
  msg="Trwa przesyłanie. Nie wyłączaj zasilania.";render();
  if(upload(c,n)){
   if(expected.length()&&expected!=digest){target=nullptr;msg="Niezgodna suma pliku";redraw();answer(c,400,"Błąd SHA-256. Instalacja anulowana.");return;}
   mode=VERIFY;since=millis();redraw();
   answer(c,200,"Plik odebrany. Porównaj SHA-256 z oryginałem i zatwierdź na ekranie CYD.");return;
  }
  msg="Błąd pliku lub transmisji";redraw();
  answer(c,400,"Błąd. Wymagany zgodny plik APP.bin dla CYD40 RC9.6 lub nowszy.");return;
 }
 answer(c,400,"Sprawdź nazwę sieci i hasło (8-63 bajty).");
}
static void scan(){
 stop();nearNet.clear();WiFi.persistent(false);
 if(!WiFi.mode(WIFI_STA)){error("Błąd radia Wi-Fi");return;}
 mode=SCANNING;start=millis();redraw();
 if(WiFi.scanNetworks(true,false,false,300)==WIFI_SCAN_FAILED)error("Błąd skanowania. Spróbuj ponownie.");
}
static void scanTick(){
 int n=WiFi.scanComplete();
 if(n==WIFI_SCAN_RUNNING&&millis()-start<10000)return;
 if(n<0){error("Błąd skanowania. Spróbuj ponownie.");return;}
 for(int j=0;j<n&&j<256;j++){
  int a=WiFi.encryptionType(j);
  if(a==WIFI_AUTH_WPA2_PSK||a==WIFI_AUTH_WPA_WPA2_PSK||a==WIFI_AUTH_WPA2_WPA3_PSK||a==WIFI_AUTH_WPA3_PSK)
   nearNet.add(WiFi.SSID(j).c_str(),WiFi.RSSI(j));
 }
 WiFi.scanDelete();mode=NETWORKS;since=millis();redraw();
}
static void tick(){
 if(mode==MENU){
  Mesh::State old=Mesh::state;Mesh::tick();
  if(old!=Mesh::state)redraw();
  return;
 }
 if(mode==SCANNING){scanTick();return;}
 if(mode==NETWORKS||mode==KEYS){if(millis()-since>300000)stop();return;}
 if(mode==CONNECTING){
  Mesh::tick();
  if(msg!=UI::wifiInfo){msg=UI::wifiInfo;redraw();}
  if(Mesh::state==Mesh::UP){
   if(newName.length()){
    String saved=newName+"\n"+newPass;
    if(!prefs.putString("wifi9",saved)){error("Błąd zapisu sieci");return;}
    newPass=newName="";
   }
   Mesh::manual=false;serve(LAN,WiFi.localIP());
  }else if(Mesh::state==Mesh::FAIL)error(Mesh::reason);
 }else if(mode==AP||mode==LAN){
  if(mode==LAN && (!Mesh::connected() || url!="http://"+WiFi.localIP().toString())){error("Zmiana sieci. Otwórz sesję ponownie.");return;}
  if(millis()-since>600000||fails>=5){error("Sesja zakończona");return;}
  WiFiClient c=server.available();if(c){request(c);delay(10);c.stop();if(mode==VERIFY)server.stop();}
 }else if(mode==VERIFY&&millis()-since>120000)error("Aktualizacja anulowana");
}
static void paint(){
 using namespace UI;
 if(!top)count=0;
 rect(0,0,480,320,bg);
 if(mode==NETWORKS){nearNet.drawList();return;}
 if(mode==KEYS){nearNet.drawKey();return;}
 if(mode==SCANNING){txt(240,150,"Szukam sieci 2,4 GHz...",2,cyan,2);return;}
 txt(14,24,"Wi-Fi  /  RC9.7b",2);txt(465,24,"SERWIS",1,gold,1);
 rect(12,46,456,1,button);
 if(mode==MENU){
  txt(240,70,"Wyłącz WN. Pomiar jest zablokowany.",1,gold,2);
  btn(12,90,456,50,"Wyszukaj sieci Wi-Fi",0,cyan);
  btn(12,146,456,50,Mesh::state==Mesh::UP?"Aktualizacja przez Wi-Fi":"Połącz z zapisaną siecią",0,button);
  btn(12,202,456,47,"Własna sieć CYD  /  konfiguracja",0,button);
  btn(12,257,220,53,"Wróć",0);btn(240,257,228,53,"Usuń sieć",0);
 }else if(mode==VERIFY){
  txt(240,73,"Porównaj SHA-256 z plikiem",1,gold,2);
  for(int j=0;j<4;j++){char part[17]={};memcpy(part,digest+16*j,16);txt(240,110+31*j,part,1,white,2);}
  btn(12,257,220,53,"Anuluj",0);btn(240,257,228,53,"Instaluj",0,green);
 }else{
  if(mode==AP||mode==LAN){
   txt(240,69,mode==AP?"Połącz telefon z siecią CYD":"Połączono z siecią lokalną",1,cyan,2);
   if(mode==AP){txt(14,104,ssid.c_str(),1);txt(466,104,("Hasło "+pass).c_str(),1,white,1);}
   else txt(240,104,"Otwórz adres w tej samej sieci",1,dim,2);
   txt(240,143,url.c_str(),2,white,2);
   txt(240,187,("Kod  "+pin).c_str(),2,green,2);
   txt(240,228,msg.length()?msg.c_str():"Sesja 10 min. Nie odłączaj zasilania.",0,gold,2);
  }else txt(240,134,mode==CONNECTING&&!msg.length()?"Łączenie z Wi-Fi...":msg.c_str(),1,white,2);
  btn(12,257,456,53,"Wróć",0);
 }
}
static void tapAt(int x,int y){
 if(x<12||x>=468)return;
 if(mode==SCANNING)return;
 if(mode==NETWORKS){
  since=millis();
  if(y>=44&&y<252){
   int i=nearNet.base+(y-44)/52;
   if(i<nearNet.size && (y-44)%52<47){nearNet.selected=i;nearNet.clearKey();mode=KEYS;}
  }else if(y>=257&&y<310){
   if(x<112)stop();
   else if(x>=118&&x<250)scan();
   else if(x>=256&&x<357&&nearNet.base)nearNet.base-=4;
   else if(x>=363&&nearNet.base+4<nearNet.size)nearNet.base+=4;
  }
  redraw();return;
 }
 if(mode==KEYS){
  since=millis();
  if(y<42&&x<95){nearNet.clearKey();mode=NETWORKS;}
  else if(y>=264&&y<315&&x>=359&&nearNet.used>=8){
   String selectedName(nearNet.list[nearNet.selected].name),pwd(nearNet.key);
   connectNet(selectedName,pwd,true);
  }else nearNet.edit(x,y);
  redraw();return;
 }
 if(mode==MENU && y>=90&&y<140)scan();
 else if(mode==MENU && y>=202&&y<249)access();
 else if(mode==MENU && y>=146&&y<196){
  if(Mesh::state==Mesh::UP&&Mesh::connected()){serve(LAN,WiFi.localIP());return;}
  String net=prefs.getString("wifi9","");int i=net.indexOf('\n');
  if(i<1)error("Najpierw skonfiguruj sieć");else connectNet(net.substring(0,i),net.substring(i+1),false);
 }else if(y>=257&&y<310){
  if(mode==VERIFY&&x>=240){
   if(target && esp_ota_set_boot_partition(target)==ESP_OK){delay(100);ESP.restart();}
   else error("Błąd ustawienia partycji");
  }else if(mode==MENU&&x>=240){prefs.remove("wifi9");error("Brak zapisanej sieci");}
  else if(mode==MENU&&x<232){if(Mesh::state==Mesh::OFF)Mesh::saved();redraw();UI::page=UI::Settings;UI::good=0;UI::online=UI::received=UI::lastConfirmed=false;}
  else if((mode==LAN||mode==VERIFY)&&Mesh::state==Mesh::UP&&Mesh::connected()&&(mode!=VERIFY||x<232)){
   server.stop();target=nullptr;pin=url=msg="";mode=MENU;redraw();
  }
  else if(mode!=MENU && (mode!=VERIFY||x<232))stop();
 }
}
}
