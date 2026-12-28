#pragma once
// Service namespace. Keep raw SSIDs separate from the limited UI font.
struct Nearby {
 struct Entry {char name[33]; int db;};
 Entry list[40]{};
 int size=0,base=0,selected=0,layout=0;
 bool reveal=false;
 char key[64]{};
 int used=0;
 void clearKey(){memset(key,0,sizeof key);used=0;reveal=false;layout=0;}
 void clear(){clearKey();size=base=selected=0;}
 void add(const char *s,int db){
  if(!s||!*s||strlen(s)>32||strpbrk(s,"\r\n"))return;
  int i=0;
  while(i<size && strcmp(list[i].name,s)!=0)i++;
  if(i<size && list[i].db>=db)return;
  if(i==size){
   if(size<40)size++;
   else if(db<=list[39].db)return;
   else i=39;
  }
  while(i>0 && list[i-1].db<db){list[i]=list[i-1];--i;}
  strcpy(list[i].name,s);list[i].db=db;
 }
 static void nameText(char *out,const char *raw,int limit){
  int j=0;
  while(*raw){
   uint8_t c=*raw++;
   if(c>=32&&c<=126)out[j++]=c;
   else if(c>=194&&c<=223&&*raw && (uint8_t(*raw)&192)==128){
    char pair[]={char(c),*raw++,0};const char *q=pair;
    if(UI::next(q)){out[j++]=pair[0];out[j++]=pair[1];}else out[j++]='?';
   }else if((c&192)!=128)out[j++]='?';
   out[j]=0;
   if(UI::width(out,1)>limit-20){if(j>1&&(uint8_t(out[j-1])&192)==128)--j;strcpy(out+j-1,"...");return;}
  }
  out[j]=0;
 }
 static const char *row(int layout,int r){
  static const char *rows[3][4]={
   {"1234567890","qwertyuiop","asdfghjkl.","zxcvbnm-_@"},
   {"1234567890","QWERTYUIOP","ASDFGHJKL.","ZXCVBNM-_@"},
   {"!@#$%^&*()","-_=+[]{}|~",";:'\",.<>/?","\\`12345678"}
  };
  return rows[layout][r];
 }
 void edit(int x,int y){
  if(y>=84&&y<260){
   int r=(y-84)/44,k=(x-12)/46;
   if(k<10&&used<63){key[used++]=row(layout,r)[k];key[used]=0;}
  }else if(y>=43&&y<82&&x>=376)reveal=!reveal;
  else if(y>=264&&y<316){
   if(x<99)layout=layout==1?0:1;
   else if(x<181)layout=layout==2?0:2;
   else if(x<283){if(used<63){key[used++]=' ';key[used]=0;}}
   else if(x<359&&used)key[--used]=0;
  }
 }
 void drawList(){
  using namespace UI;
  char b[48];
  txt(12,21,"Sieci 2,4 GHz",2,white);
  snprintf(b,sizeof b,"%d / %d",size?base/4+1:0,(size+3)/4);txt(464,21,b,1,cyan,1);
  if(!size){
   txt(240,110,"Brak sieci z hasłem",2,white,2);
   txt(240,155,"Sprawdź zasięg lub użyj własnej sieci CYD.",1,dim,2);
  }
  for(int j=0;j<4&&base+j<size;j++){
   const Entry &e=list[base+j];int y=44+52*j;
   rect(12,y,456,47,panel,6);
   nameText(b,e.name,304);txt(23,y+23,b,1);
   snprintf(b,sizeof b,"%d dBm",e.db);txt(420,y+23,b,0,dim,1);
   for(int i=0;i<4;i++)rect(430+7*i,y+33-5*(i+1),5,5*(i+1),i==0||e.db>=-90+i*10?green:button);
  }
  btn(12,257,100,53,"Wróć",0);
  btn(118,257,132,53,"Odśwież",0,cyan);
  btn(256,257,101,53,"Poprz.",0,base?button:panel);
  btn(363,257,105,53,"Dalej",0,base+4<size?button:panel);
 }
 void drawKey(){
  using namespace UI;
  char b[68];nameText(b,list[selected].name,321);
  btn(12,3,80,37,"Wróć",0);txt(103,21,b,1,cyan);
  snprintf(b,sizeof b,"%d",used);txt(464,21,b,0,dim,1);
  rect(12,43,358,37,panel,5);
  if(!used)txt(22,61,"Hasło sieci (8-63 znaki)",1,dim);
  else{
   memset(b,'*',used);if(reveal)memcpy(b,key,used);b[used]=0;
   char *v=b;while(width(v,1)>333)v++;
   txt(22,61,v,1,white);
  }
  btn(376,43,92,37,reveal?"Ukryj":"Pokaż",0);
  for(int r=0;r<4;r++)for(int k=0;k<10;k++){
   char s[]={row(layout,r)[k],0};btn(12+46*k,84+44*r,42,40,s,0,button,2);
  }
  btn(12,264,83,50,layout==1?"abc":"ABC",0);
  btn(99,264,78,50,layout==2?"abc":"#+=",0);
  btn(181,264,98,50,"Spacja",0);
  btn(283,264,72,50,"Kasuj",0);
  btn(359,264,109,50,"Połącz",0,used>=8?green:panel);
 }
};
static Nearby nearNet;
