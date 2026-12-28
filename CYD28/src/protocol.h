#pragma once
#include <stdint.h>
#include <string.h>
enum {IDLE=0,RUNNING=1,COMPLETE=2,TRIPPED=3};
enum {HELLO=1,BEGIN_TEST=2,KEEP=3,HALT=4,ACK_TRIP=5};
enum {TEMP_OR_ADC=16,LINK_ERR=32,BIAS_ERR=64,OUTPUT_ERR=128};
typedef struct __attribute__((packed)){uint16_t h,ih,g,a,ia,g2,i2,s,r,k;} Values;
typedef struct __attribute__((packed)){
 uint8_t tag,proto;uint16_t seq,echo;uint8_t driver,state,fault,id,part,mask,temp,ready;
 uint16_t job,left,total;Values live,first,second;uint16_t crc;
} Status;
typedef struct __attribute__((packed)){uint8_t tag,proto,op,id;uint16_t seq,job,crc;} Request;
static uint16_t checksum(const void* ptr,uint8_t n){
 const uint8_t*p=(const uint8_t*)ptr;uint16_t a=0xffff;
 while(n--){a^=(uint16_t)*p++<<8;for(uint8_t bit=0;bit<8;bit++)a=a&0x8000?(a<<1)^0x1021:a<<1;}
 return a;
}
#define SIGN(p) checksum(&(p),sizeof(p)-2)
static uint8_t frame(void *dst,uint8_t *fill,uint8_t n,uint8_t magic,uint8_t v){
 uint8_t*p=(uint8_t*)dst;if(!*fill&&v!=magic)return 0;
 p[(*fill)++]=v;if(*fill<n)return 0;
 *fill=0;if(p[1]==8&&checksum(p,n-2)==(uint16_t)(p[n-2]|((uint16_t)p[n-1]<<8)))return 1;
 for(uint8_t j=1;j<n;j++)if(p[j]==magic){memmove(p,p+j,n-j);*fill=n-j;break;}
 return 0;
}

// Dwa identyfikatory ramek zgodne z protokołem RC9.
static inline bool validBoard(uint8_t id){return id == 26 || id == 27;}
