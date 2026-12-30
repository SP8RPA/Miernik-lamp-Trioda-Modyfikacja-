#pragma once
#include <stdint.h>
typedef struct {uint16_t a,g,i2;uint32_t i;} Block97;
typedef struct {uint16_t kind,value,limit;} Event97;
// One unit of Ia equals 0.01 mA. Accumulate in low-range ADC units.
static inline uint32_t norm97(uint16_t raw,uint8_t high){return high?10UL*raw:raw;}
static inline uint16_t diff97(uint32_t x,uint32_t y){return x>y?x-y:0;}
static inline uint16_t ia97(uint32_t sum,uint32_t voltage){
 return diff97(sum*509UL>>14,voltage*5090UL/4369064UL);
}
static inline Event97 check97(uint16_t a,uint16_t i,uint16_t g,uint16_t j,const Guard *p){
 uint32_t pa=(uint32_t)i*a,pg=(uint32_t)j*g;
 if(i>p->ca)return (Event97){13,i,p->ca};
 if(p->cg&&j>p->cg)return (Event97){14,j,p->cg};
 if(p->ik&&(uint32_t)i+j>p->ik)return (Event97){15,i+j,p->ik};
 // Round up to the next 0.01 W only for display. Compare unrounded products.
 if(pa>1000UL*p->cp)return (Event97){16,(pa+999)/1000,p->cp};
 if(p->cpg&&pg>1000UL*p->cpg)return (Event97){17,(pg+999)/1000,p->cpg};
 if(p->both&&pa+pg>1000UL*p->both)return (Event97){18,(pa+pg+999)/1000,p->both};
 return (Event97){0,0,0};
}
typedef struct {uint8_t last,count,ms;} Filter97;
static inline uint8_t confirm97(volatile Filter97 *p,uint8_t seq97,uint8_t kind){
 if(!kind){p->last=seq97;p->count=p->ms=0;return 0;}
 if(p->last!=seq97){
  if((uint8_t)(seq97-p->last)!=1)p->count=p->ms=0;
  p->last=seq97;if(p->count<2)p->count++;
 }
 if(p->count&&p->ms<50)p->ms++;
 return p->count>=2&&p->ms>=50;
}
