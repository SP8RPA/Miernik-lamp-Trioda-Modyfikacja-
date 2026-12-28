// Quarter-second ticks. Heater remains enabled only for EZ. No G1/G2 sweep.
#define DSEC 36
static uint8_t dHeat(void){
 static const uint8_t nominal[] PROGMEM={60,100,58,40,60};
 unsigned int n=pgm_read_byte(nominal+(typ-100)/2);
 return uh>=60 && uh<=66 && ih*10>=n*7 && ih*10<=n*13;
}
static void diodeStep(void){
 static uint16_t sumV,sumI;
 if(start==tuh+DSEC)uhset=lamptem.uhdef;
 if(start<=DSEC&&!dHeat()){limit95(!ih?11:12);return;}
 if(start==DSEC){
  if(ua>3||ug2>3){cut(OUTPUT_ERR);return;}
  if(half){SETSEL;}else{RSTSEL;}
  sumV=sumI=0;
 }
 if(start==32)uaset=100;
 if(start<=17&&start>=14){
  if(ua<97||ua>103||range||ia>1080||ug2>3){cut(OUTPUT_ERR);return;}
  sumV+=ua;sumI+=ia;
 }
 if(start==13)uaset=0;
 if(start==1){
  if(ua>3||ug2>3||PWMUA){cut(OUTPUT_ERR);return;}
  outcome[half]=(Values){uh,ih,0,(sumV+2)/4,(sumI+2)/4,0,0,999,999,999};
  if(!half){mask=1;half=1;load(typ+1);start=DSEC;return;}
  cut(0);mask=3;phase=COMPLETE;return;
 }
 start--;
}
