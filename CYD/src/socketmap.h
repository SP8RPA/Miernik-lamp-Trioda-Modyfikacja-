#pragma once
static const int socketXY[9][2]={{20,42},{54,22},{54,62},{88,42},{122,22},{122,62},{177,22},{177,62},{211,42}};
static void socketMap(char selected){
 for(int i=0;i<9;i++){
  int x=238+socketXY[i][0],y=102+socketXY[i][1],r=(i==0||i==3||i==8)?19:15;
  bool active=selected=='A'+i;
  for(int j=top;j<top+16;j++){
   int dy=j-y;
   if(dy<-r||dy>r)continue;
   for(int a=-r;a<=r;a++){
    int q=a*a+dy*dy;
    if(q<=r*r)tile[(j-top)*480+x+a]=active?gold:q>=(r-1)*(r-1)?dim:button;
   }
  }
  char c[]={char('A'+i),0};txt(x,y,c,1,active?bg:white,2);
 }
}
