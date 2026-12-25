#include "gauge.h"
#include <assert.h>
#include <stdio.h>
int main(void){gauge_raw r={0,0x6401,0xcc00,0x0164,3400,3200,0,0x40,0x60,1,5};gauge_sample s;
 assert(g973f_gauge_decode(&r,&s)==GAUGE_OK&&s.cap==1000&&s.voltage==4080&&s.rate==34&&s.state==(G_ONLINE|G_CHARGING));
 r.avg=0xff00;r.input=0;r.details0=0;r.details1=8;r.mode=4;assert(g973f_gauge_decode(&r,&s)==GAUGE_OK&&s.rate==-25&&s.state==G_DISCHARGING);
 r.input=0x40;r.details0=0x60;r.details1=4;assert(g973f_gauge_decode(&r,&s)==GAUGE_OK&&s.state==(G_ONLINE|G_DISCHARGING));
 r.avg=0;r.details1=4;assert(g973f_gauge_decode(&r,&s)==GAUGE_OK&&s.state==G_ONLINE&&s.rate==0);
 r.avg=0x0164;assert(g973f_gauge_decode(&r,&s)==GAUGE_OK&&s.state==G_ONLINE&&s.cap==1000&&s.rate==INT32_MIN);
 r.mode=14;assert(g973f_gauge_decode(&r,&s)==GAUGE_UNKNOWN);r.mode=5;r.status0=8;assert(g973f_gauge_decode(&r,&s)==GAUGE_UNKNOWN);r.status1=8;assert(g973f_gauge_decode(&r,&s)==GAUGE_ABSENT);
 r.status0=r.status1=0;r.soc=0xffff;assert(g973f_gauge_decode(&r,&s)==GAUGE_UNKNOWN);r.soc=0x6400;r.full=0;assert(g973f_gauge_decode(&r,&s)==GAUGE_UNKNOWN);
 puts("PASS G973F signed relative battery, stable presence, invalid source gates");return 0;}

