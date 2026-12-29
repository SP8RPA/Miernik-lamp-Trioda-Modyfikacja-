#pragma once
// Socket contacts as seen by number. Pin 10 is a full decimal number.
// Display-only atlas. Never dispatch a test or mutate the active measurement.
struct Patch97 {const char *name,*baseName,*section,*contact[7],*profile;};
static const Patch97 atlas[]={
 {"PCL86","Noval","Trioda",{"9","-","-","1","2","4","5"},"PCL86T"},
 {"PCL86","Noval","Pentoda",{"-","6","3","8","7","4","5"},"PCL86P"},
 {"PCF80","Noval","Trioda",{"1","-","-","9","8","4","5"},""},
 {"PCF80","Noval","Pentoda",{"-","6","3","2","7","4","5"},""},
 {"PFL200","Decal","Pentoda F",{"4","-","3","1","2","5","6"},""},
 {"PFL200","Decal","Pentoda L",{"-","10","9","8","7","5","6"},""},
 {"ECL86","Noval","Trioda",{"9","-","-","1","2","4","5"},"ECL86T"},
 {"ECL86","Noval","Pentoda",{"-","6","3","8","7","4","5"},"ECL86P"},
 {"ECL82","Noval","Trioda",{"9","-","-","1","8","4","5"},"ECL82T"},
 {"ECL82","Noval","Pentoda",{"-","6","7","3","2","4","5"},"ECL82P"},
 {"PCL82","Noval","Trioda",{"9","-","-","1","8","4","5"},""},
 {"PCL82","Noval","Pentoda",{"-","6","7","3","2","4","5"},""},
 {"ECL80","Noval","Trioda",{"1","-","-","2","3,7,9","4","5"},"ECL80T"},
 {"ECL80","Noval","Pentoda",{"6","-","8","9","2,3,7","4","5"},"ECL80P"},
 {"ECH81","Noval","Trioda",{"8","-","-","9","2,3,7","4","5"},"ECH81T"},
 {"ECH81","Noval","Heptoda DC",{"6","-","1","2","3,7,9","4","5"},"ECH81H"},
 {"EL508","Magnoval","Pentoda",{"6","-","3","1,8","7","4","5"},""},
 {"PL508","Magnoval","Pentoda",{"6","-","3","1,8","7","4","5"},""},
 {"EF22","Loctal","Pentoda",{"2","-","3","6","4,7","1","8"},""},
 {"EL34","Octal","Pentoda",{"3","-","4","5","1,8","2","7"},""},
 {"EL41","Rimlock","Pentoda",{"2","-","5","6","7","1","8"},"EL41"},
 {"EF95","Heptal","Pentoda",{"5","-","6","1","2,7","3","4"},"EF95"}
};
constexpr int atlasSize=sizeof(atlas)/sizeof(atlas[0]);
bool direct97=false;int patchId=0,patchBase=0;
int mapFor97(int index){
 for(int i=0;i<atlasSize;i++)if(equal(atlas[i].profile,db[index].name))return i;
 return -1;
}
const int patchRows[]={0,2,4,6,8,10,12,14,16,17,18,19,20,21};
constexpr int patchCount=sizeof(patchRows)/sizeof(patchRows[0]);
int other97(){
 if(patchId+1<atlasSize&&equal(atlas[patchId].name,atlas[patchId+1].name))return patchId+1;
 if(patchId&&equal(atlas[patchId].name,atlas[patchId-1].name))return patchId-1;
 return -1;
}
void patchPaint(){
 if(page==PatchMenu){
  head("Krosowanie");txt(218,22,fmt(1+patchBase/6,0," / 3"),1,dim);
  for(int j=0;j<6&&patchBase+j<patchCount;j++){
   const auto &p=atlas[patchRows[patchBase+j]];
   int x=12+j%2*232,y=51+j/2*67;
   rect(x,y,224,61,panel,6);txt(x+12,y+30,p.name,1);txt(x+212,y+30,p.baseName,1,cyan,1);
   hit(x,y,224,61,80+j);
  }
  btn(12,257,142,53,"Wstecz",Back97);
  btn(163,257,148,53,"Poprz.",patchBase?74:0,patchBase?button:panel);
  bool more=patchBase+6<patchCount;btn(320,257,148,53,"Dalej",more?75:0,more?button:panel);
  return;
 }
 const auto &p=atlas[patchId];head(p.name);txt(153,22,p.baseName,1,cyan);
 txt(12,69,p.section,1);
 const bool ref=!p.profile[0];
 txt(467,69,ref?"Tylko wyprowadzenia":p.profile,1,ref?gold:cyan,1);
 const int order[]={2,7,3,1,6,4,5};
 for(int j=0;j<7;j++){
  int x=44+65*j,s=order[j];bool used=p.contact[j][0]!='-';
  rect(x-30,91,60,88,panel,6);rect(x-25,92,50,5,used?signalColor(s):button);
  txt(x,118,ref&&j<2?(used?"A":"-"):labels[s],1,used?signalColor(s):dim,2);
  txt(x,154,p.contact[j],strlen(p.contact[j])>3?0:p.contact[j][1]?1:2,used?white:dim,2);
 }
 const char *desc=(equal(p.name,"PFL200")||equal(p.name,"PL508"))?"17 V przekracza limit 15,5 V":equal(p.name,"PCL82")?"16 V przekracza limit 15,5 V":equal(p.name,"EL508")?"6,3 V / 825 mA. Styki 2 i 9 wolne.":ref?"A = anoda sekcji. Bez pomiaru.":"G1 przez 10 kOhm przy nóżce.  -  wolne";
 txt(240,202,desc,0,ref?gold:dim,2);
 txt(240,232,"Jedna lampa! Przepinaj bez napięcia",1,gold,2);
 int nextPart=other97();
 if(nextPart<0||direct97)btn(12,257,456,53,"Wstecz",Back97);
 else foot("Wstecz",Back97,atlas[nextPart].section,73);
}
