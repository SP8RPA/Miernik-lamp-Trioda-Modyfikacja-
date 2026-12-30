#include <stdint.h>
#include <assert.h>
#include <stdio.h>
#define PROGMEM
#include "../AVR/limits.h"
#include "../AVR/protect97.h"
int main(void){
 guard=guards[25];
 assert(!check97(250,3600,250,410,&guard).kind);assert(!check97(250,4320,250,492,&guard).kind);
 assert(guard.ca==7730&&guard.cg==960&&guard.cp==1200&&guard.cpg==200&&guard.ik==6500);
 assert(!check97(250,4800,250,550,&guard).kind);
 Event97 e=check97(250,4810,250,550,&guard);
 assert(e.kind==16&&e.value==1203&&e.limit==1200);
 assert(check97(250,4800,250,801,&guard).kind==17);
 assert(check97(250,4800,250,961,&guard).kind==14);
 assert(check97(100,6100,100,401,&guard).kind==15);
 assert(check97(100,7731,100,0,&guard).kind==13);
 guard.both=1200;assert(check97(250,4700,250,500,&guard).kind==18);
 Filter97 f={0};
 for(int i=0;i<100;i++)assert(!confirm97(&f,1,16));
 assert(!confirm97(&f,2,0));
 for(int i=0;i<49;i++)assert(!confirm97(&f,i<47?3:4,16));
 assert(confirm97(&f,4,16));
 uint32_t mix=32*norm97(900,0)+32*norm97(90,1);
 assert(ia97(mix,52000)==ia97(64UL*900,52000));
 assert(ia97(64*norm97(1023,1),0)==20340);
 puts("PASS EL84 boundary, all 6 limits, fresh readings and mixed ranges");
}
