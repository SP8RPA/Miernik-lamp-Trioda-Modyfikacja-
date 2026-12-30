#include "meta.h"
static_assert(sizeof(meta)/sizeof(meta[0])==sizeof(db)/sizeof(db[0]),"metadata");
int category=0,sortMode=0,cardPart=0;
const char *types[]={"Wszystkie","Triody","Triody podwójne","Pentody","Strumieniowe","Heptody","Prostowniki","Kombinowane","Radiowe","Mocy","Lampy radzieckie"};
const char *shortType[]={"","Trioda","2 triody","Pent.","Strum.","Hept.","2 diody"};
const char *sortNames[]={"A-Z","Z-A","Typ"};
bool prefix(const char*s){for(int j=0;j<len;j++)if(!s[j]||s[j]!=query[j])return false;return true;}
bool russian97(int i);
bool member(int i,int cat){
 if(cat==10)return russian97(i);
 if(!cat)return true;
 if(cat==7)return meta[i].combo;
 if(cat==8)return i>=79&&i<98;
 if(cat==9)return (i>=113&&i<=117)||i==123|| (db[i].name[0]=='K'&&db[i].name[1]=='T')||strstr(db[i].name,"EL")==db[i].name||strstr(db[i].name,"L8")&&meta[i].group==3||meta[i].group==4||equal(db[i].name,"6F6S")||equal(db[i].name,"6AS7")||equal(db[i].name,"6N5S")||equal(db[i].name,"6S19P");
 return cat==meta[i].group;
}
bool russian97(int i){
  return (i>=8&&i<=15)||i==22||i==33||(i>=72&&i<=78)||i>=108;
}
bool latin97(int i){
 if(!russian97(i))return false;
 if(len==4&&prefix("ZSRR"))return true;
 const char* name=db[i].name;
 int pos=0;
 for(int k=0;k<len;k++){
  if(name[pos]=='-')pos++;
  char c=name[pos++],q=query[k];
  if(!c)return false;
  if(c==q||(c=='N'&&q=='H')||(c=='S'&&q=='C'))continue;
  return false;
 }
 return true;
}
bool match(int i){return member(i,category)&&(!only||fav[i])&&(prefix(db[i].name)||prefix(meta[i].alias)||latin97(i));}
bool beforeId(int i,int j){
 if(sortMode==2&&meta[i].group!=meta[j].group)return meta[i].group<meta[j].group;
 int c=strcmp(db[i].name,db[j].name);return sortMode==1?c>0:c<0;
}
int ids[lampCount];
int filtered(){
 int n=0;
 for(int i=0;i<lampCount;i++){
  if(match(i)){int j=n++;while(j&&beforeId(i,ids[j-1])){ids[j]=ids[j-1];j--;}ids[j]=i;}
  if(doubleTube(i))i++;
 }
 return n;
}
void pick(int cat){category=cat;only=false;base=len=0;query[0]=0;page=List;}
