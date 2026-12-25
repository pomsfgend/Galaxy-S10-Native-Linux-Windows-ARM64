#include "dp_mode.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void sum(uint8_t*p){unsigned s=0;for(unsigned i=0;i<127;i++)s+=p[i];p[127]=(uint8_t)(0-s);}
int main(void){
 uint8_t e[128]={0},d[16]={0x14,0x14,4};dp_mode m;
 memset(e+1,255,6);e[18]=1;e[19]=4;e[20]=0x80;
 uint8_t timing[18]={0x02,0x3a,0x80,0x18,0x71,0x38,0x2d,0x40,0x58,0x2c,0x45,0,0,0,0,0,0,0x1e};
 memcpy(e+54,timing,18);sum(e);
 assert(g973f_select_dp_mode(e,sizeof(e),d,sizeof(d),4,&m)&&m.width==1920&&m.height==1080&&m.pclk_khz==148500&&m.lanes==4);
 assert(g973f_select_dp_mode(e,sizeof(e),d,sizeof(d),8,&m)&&m.lanes==2);
 d[1]=6;assert(!g973f_select_dp_mode(e,sizeof(e),d,sizeof(d),8,&m));d[1]=0x14;
 assert(!g973f_select_dp_mode(e,127,d,sizeof(d),4,&m));assert(!g973f_select_dp_mode(e,128,d,15,4,&m));assert(!g973f_select_dp_mode(e,128,d,16,12,&m));
 e[60]^=1;assert(!g973f_select_dp_mode(e,128,d,16,4,&m));e[60]^=1;sum(e);
 for(unsigned i=0;i<128;i++){uint8_t c=e[i];e[i]^=1;assert(!g973f_select_dp_mode(e,128,d,16,4,&m));e[i]=c;}
 puts("PASS EDID exact timing, checksum mutations all 128 bytes, physical pin and link bandwidth gates");
}
