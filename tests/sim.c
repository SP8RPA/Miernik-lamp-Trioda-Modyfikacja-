#include "model.h"
#include <stdlib.h>
#include "sim_avr.h"
#include "avr_ioport.h"
#include "sim_elf.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
avr_t *m; char lcd[256]; int addr=0,n=0,hi,old;
#include "avr_adc.h"
#include "avr_eeprom.h"
#include "vars.h"
#include "avr_uart.h"
int values[8],last,counts;
void onadc(struct avr_irq_t *irq,uint32_t v,void *param){
 int ch=(v>>19)&7;
 for(int k=0;k<8;k++)avr_raise_irq(avr_io_getirq(m,AVR_IOCTL_ADC_GETIRQ,k),values[last]);
 last=ch;counts++;
}
void model(void){
 for(avr_io_t *p=m->io_port;p;p=p->next){
  if(!strcmp(p->kind,"adc")){
   avr_adc_t*t=(avr_adc_t*)p;
   t->adate=(avr_regbit_t){.reg=0x26,.bit=5,.mask=1};
   t->adts_op[0]=avr_adts_free_running;
  }
 }
 avr_irq_register_notify(avr_io_getirq(m,AVR_IOCTL_ADC_GETIRQ,ADC_IRQ_OUT_TRIGGER),onadc,NULL);
}
#define B(x) m->data[V_##x]
#define W(x) (B(x)+256*m->data[V_##x+1])
#include "../CYD/src/protocol.h"
Status x,p;uint8_t fill;int mode=0,nframes=0;
void sendop(uint8_t op,int bad){
 Request q={0xc4,8,op,mode==13?82:2,x.seq,99,0};q.crc=SIGN(q)^bad;
 for(int k=0;k<sizeof q;k++)avr_raise_irq(avr_io_getirq(m,AVR_IOCTL_UART_GETIRQ('0'),UART_IRQ_INPUT),((uint8_t*)&q)[k]);
}
void output(avr_irq_t*a,uint32_t b,void*c){
 if(!frame(&p,&fill,sizeof p,0xa4,b))return;
 x=p;nframes++;assert(x.driver==DRIVER-4400);
 if(mode==0||mode>=80){extern void panel(Status*);panel(&x);return;}
 if(x.seq%50==0||x.seq==19||x.state>=2)printf("seq=%d echo=%d state=%d ready=%d err=%d shot=%d mask=%d temp=%u H=%u IH=%u G=%u A=%u IA=%u left=%u\n",x.seq,x.echo,x.state,x.ready,x.fault,x.part,x.mask,x.temp,x.live.h,x.live.ih,x.live.g,x.live.a,x.live.ia,x.left);
 if(x.seq<20)sendop(HELLO,0);
 else if(x.seq==20)sendop(BEGIN_TEST,mode==3);
 else if(x.seq>27&&mode==1)return;
 else if(x.seq>27&&mode==2)sendop(HALT,0);
 else if(x.seq>27&&mode==9)sendop(HELLO,0);
 else sendop(x.state==RUNNING?KEEP:HELLO,0);
}
int main(int argc,char**argv){
 mode=atoi(argv[2]);setbuf(stdout,NULL);
 elf_firmware_t f={0};elf_read_firmware(argv[1],&f);m=avr_make_mcu_by_name("atmega32");avr_init(m);avr_load_firmware(m,&f);m->frequency=16000000;m->vcc=m->avcc=m->aref=5090;
 model();uint32_t flags=0;avr_ioctl(m,AVR_IOCTL_UART_SET_FLAGS('0'),&flags);
 avr_irq_register_notify(avr_io_getirq(m,AVR_IOCTL_UART_GETIRQ('0'),UART_IRQ_OUTPUT),output,NULL);
 for(int ms=0;ms<(mode>=81?100000:mode>=11?100000:mode?4400:130000);ms+=10){
    int ua=W(uaset),g=W(ug1set),ug=(int)(3181.25-3.604*g);
    int ia=10000+(200-ug)*55+(ua-250)*90;
    if(mode>=81&&mode<100){const int *v=models[mode-81];ia=v[2]*100+(v[0]*10-ug)*v[5];}
    if(mode>=100)ia=ua?(B(half)?9000:9400):0;
    if(mode==12)ia=12000;if(mode==13)ia=7000;
    if(!ua||ia<0)ia=0;
    values[0]=250;values[1]=B(pwm)?75:0;values[2]=18*B(pwm);values[3]=(ua*1000)/61;
    values[4]=(ia+ua*1000/407)/(B(range)?40:4);values[7]=(g*5090+1022)/1023;
    if(mode>=81&&mode<100){const int *v=models[mode-81];values[1]=B(pwm)?v[6]/2:0;values[5]=W(ug2set)*1000/61;values[6]=W(ug2set)?(v[4]*10+W(ug2set)*1000/407)/8:0;}
    if(mode>=100){static const int h[]={600,1000,580,400,600,0,0};values[1]=B(pwm)?h[(mode-100)/2]/2:0;if(mode>=110)assert(!B(pwm));assert(!W(ug2set));if(ua){assert(ua==100);assert(!!(m->data[0x38]&2)==!!B(half));}}
    if(mode==13){values[1]=B(pwm)?150:0;values[5]=W(ug2set)*1000/61;values[6]=W(ug2set)?(4200+W(ug2set)*1000/407)/8:0;}
    if(mode==80)values[2]=ms<2600?1600:0;
    if(mode==10)values[2]=4450; if(mode==11)values[3]=0;
    if(ms>2650){if(mode==4)values[0]=980;if(mode==5)values[1]=2150;if(mode==6)values[4]=5090;if(mode==7)values[6]=5090;}
    uint64_t end=m->cycle+160000;while(m->cycle<end){avr_run(m);assert(m->state!=cpu_Crashed);}
    if(ms>100&&!B(pwm))assert(((m->data[0x38]&8)==0)&&(m->data[0x37]&8)&&!(m->data[0x53]&48));
    if(B(pwm))assert((m->data[0x53]&48)==32);
    if(mode==80){if(ms==4350)break;continue;}
    if(ms==2500)assert((x.state==RUNNING)==(mode!=3&&mode!=10));
    if((!mode||mode>=11)&&x.state>=2)break;
 }
 printf("end %d frames=%d state=%d err=%d mask=%d A=%d S=%d R=%d Ia=%d S2=%d\n",mode,nframes,x.state,x.fault,x.mask,x.first.a,x.first.s,x.first.r,x.first.ia,x.second.s);
 assert(nframes>22&&x.echo&&W(uaset)==0&&W(ug2set)==0&&!W(uhset)&&!B(pwm));
 if(mode>=100)assert(x.state==COMPLETE&&x.mask==3&&x.id==mode&&abs(x.first.ia-940)<12&&abs(x.second.ia-900)<12&&x.first.s==999);
 if(mode>=81&&mode<100){assert(abs(x.first.a-models[mode-81][1])<=3&&abs(x.first.g2-models[mode-81][3])<=3);assert(abs(x.first.ia-models[mode-81][2]*10)<85);}
 if(mode>=81&&mode<100)assert(x.state==COMPLETE&&x.mask==1&&x.id==mode&&x.first.s<999);
 if(!mode||mode>=80){extern void finish(void);finish();}
 if(!mode)assert(x.state==COMPLETE&&x.mask==3&&x.first.a>240&&x.second.s>45&&x.second.s<65);
 if(mode==12||mode==13)assert(nframes>640&&nframes<750);
 if(mode==10||mode==11||mode==12||mode==13)assert(x.state==TRIPPED&&x.fault==128&&!x.mask);
 if(mode==1||mode==9)assert(x.state==TRIPPED&&x.fault==32);
 if(mode==2||mode==3||mode==8)assert(x.state==IDLE&&!x.mask);
 if(mode>=4&&mode<=7)assert(x.state==TRIPPED&&(x.fault&(mode==4?8:1<<(mode-5))));
}
void inject(uint8_t c){avr_raise_irq(avr_io_getirq(m,AVR_IOCTL_UART_GETIRQ('0'),UART_IRQ_INPUT),c);}
