#pragma once
#include <stdint.h>
// Area filter on RGB565. Four source rows become three, three columns become two.
static inline uint16_t mix28(uint16_t a,uint16_t b,int x,int y){
 int d=x+y;
 uint32_t r=(((a>>11)*x+(b>>11)*y+d/2)/d)<<11;
 uint32_t g=((((a>>5)&63)*x+((b>>5)&63)*y+d/2)/d)<<5;
 return r|g|(((a&31)*x+(b&31)*y+d/2)/d);
}
static void compact28(const uint16_t*in,uint16_t*out){
 for(int y=0;y<12;y++){
  int k=y%3;
  const uint16_t *p=in+(y+y/3)*480;
  for(int x=0;x<480;x+=3,p+=3){
   uint16_t a=mix28(p[0],p[480],3-k,k+1),b=mix28(p[1],p[481],3-k,k+1),c=mix28(p[2],p[482],3-k,k+1);
   *out++=mix28(a,b,2,1);*out++=mix28(c,b,2,1);
  }
 }
}
