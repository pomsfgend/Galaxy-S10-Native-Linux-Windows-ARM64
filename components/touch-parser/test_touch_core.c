#include "touch_core.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static void event(uint8_t*p,unsigned id,unsigned a,unsigned x,unsigned y,unsigned t){memset(p,0,8);p[0]=(uint8_t)(a<<6|id<<2);p[1]=x>>4;p[2]=y>>4;p[3]=(uint8_t)((x&15)<<4|(y&15));p[6]=(uint8_t)((t>>2)<<6);p[7]=(uint8_t)((t&3)<<6);}
static unsigned get16(uint8_t*p){return p[0]|(unsigned)p[1]<<8;}
/* Independent short-item parser: global report ID/size/count stack, input and feature bit totals. */
static void descriptor_check(const uint8_t*d,unsigned n){
 unsigned ids[3]={0},in[3]={0},feat[3]={0},size=0,count=0,id=0,depth=0,collections=0;
 struct {unsigned size,count,id;} stack[16];
 (void)ids;
 for(unsigned i=0;i<n;){
  unsigned tag=d[i++],len=tag&3;if(len==3)len=4;assert(i+len<=n&&tag!=0xfe);unsigned value=0;
  for(unsigned j=0;j<len;j++)value|=(unsigned)d[i++]<<(8*j);
  unsigned type=(tag>>2)&3,item=tag>>4;
  if(type==1){
   if(item==7)size=value;else if(item==8){id=value;assert(id==1||id==2);}
   else if(item==9)count=value;else if(item==10){assert(depth<16);stack[depth].size=size;stack[depth].count=count;stack[depth++].id=id;}
   else if(item==11){assert(depth);--depth;size=stack[depth].size;count=stack[depth].count;id=stack[depth].id;}
  }else if(type==0){
   if(item==8){assert(id==1&&size&&count);in[id]+=size*count;}
   else if(item==11){assert(id==2&&size&&count);feat[id]+=size*count;}
   else if(item==10)++collections;
   else if(item==12){assert(collections);--collections;}
  }
 }
 assert(!depth&&!collections&&in[1]==(TG_REPORT_SIZE-1)*8&&feat[2]==8&&!in[2]&&!feat[1]);
}
int main(void){
 tg_cal cal={{{4095,0},{4095,4095},{0,0},{0,4095}},680,1440,8};tg_state s;
 assert(tg_init(&s,&cal));assert(s.geometry.swap&&!s.geometry.revx&&s.geometry.revy);
 uint8_t d[TG_DESC_MAX],r[TG_REPORT_SIZE],p[8];unsigned n=tg_descriptor(&s.geometry,d,sizeof(d));assert(n&&n<sizeof(d));descriptor_check(d,n);
 assert(tg_descriptor(&s.geometry,d,16)==0);
 event(p,1,1,4095,0,0);assert(tg_event(&s,p,r)==TG_REPORT);assert(r[0]==1&&r[1]==1&&r[2]==0&&get16(r+3)==0&&get16(r+5)==0&&r[61]==1);
 event(p,2,1,0,4095,0);assert(tg_event(&s,p,r)==TG_REPORT);assert(r[7]==1&&r[8]==1&&get16(r+9)==4095&&get16(r+11)==4095&&r[61]==2);
 event(p,1,2,4095,1000,0);assert(tg_event(&s,p,r)==TG_REPORT&&get16(r+3)==1000);
 event(p,1,3,0,0,0);assert(tg_event(&s,p,r)==TG_REPORT&&r[1]==0&&get16(r+3)==1000&&r[7]==1&&r[61]==2);
 event(p,2,3,0,0,0);assert(tg_event(&s,p,r)==TG_REPORT&&r[1]==0&&r[2]==1&&r[61]==1);
 event(p,1,1,2000,2000,5);assert(tg_event(&s,p,r)==TG_NO_REPORT);
 event(p,1,3,2000,2000,5);assert(tg_event(&s,p,r)==TG_NO_REPORT);
 event(p,1,2,2000,2000,0);assert(tg_event(&s,p,r)==TG_BAD&&s.poisoned);
 assert(tg_init(&s,&cal));
 for(unsigned i=1;i<=10;i++){event(p,i,1,1000,2000,0);assert(tg_event(&s,p,r)==TG_REPORT&&r[61]==i);}
 event(p,11,1,1000,1000,0);assert(tg_event(&s,p,r)==TG_BAD);
 cal.corner[3].x=500;assert(!tg_init(&s,&cal));
 puts("Y771_VHF_CORE_TEST_PASS");return 0;
}
