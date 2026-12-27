/* SPDX-License-Identifier: BSD-2-Clause; mock HCI, no hardware. */
#include "g973f_cold_link.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct fixture{uint32_t r[0x200/4];int owner,phase[4],writes,link_count,fail_write,sticky_is;};
static int owner(void *c,uint64_t epoch){return ((struct fixture*)c)->owner&&epoch==7;}
static int phase(void *c,uint64_t epoch,enum g973_cold_phase p){assert(epoch==7&&p<=G973_POST_LINK);return ((struct fixture*)c)->phase[p];}
static int rd(void *c,uint64_t epoch,uint32_t off,uint32_t *v){struct fixture *f=c;assert(epoch==7&&!(off&3)&&off<0x200);*v=f->r[off/4];return 1;}
static int wr(void *c,uint64_t epoch,uint32_t off,uint32_t v){struct fixture *f=c;assert(epoch==7);++f->writes;if(f->fail_write==f->writes)return 0;switch(off){case 0x34:assert(v==1);break;case 0x20:assert(v==0x400);if(!f->sticky_is)f->r[off/4]&=~v;return 1;case 0x94:case 0x98:case 0x9c:assert(!v);break;case 0x90:assert(v==0x16);f->link_count++;break;default:assert(0);}f->r[off/4]=v;return 1;}
static void setup(struct fixture *f,struct g973_cold_link *s,struct g973_cold_ops *o){memset(f,0,sizeof *f);memset(s,0,sizeof *s);f->owner=1;for(int i=0;i<4;i++)f->phase[i]=1;f->r[0x30/4]=8;*o=(struct g973_cold_ops){f,owner,phase,rd,wr};}
static void until_ready_uic(struct g973_cold_link *s,struct g973_cold_ops *o){assert(g973_cold_begin(s,o,7,0)==0);assert(g973_cold_step(s,o,0)==0&&s->state==G973_HCE_WAIT);assert(g973_cold_step(s,o,0)==0&&s->state==G973_HCE_WAIT);assert(g973_cold_step(s,o,1)==0&&s->state==G973_HCE_POST);assert(g973_cold_step(s,o,2)==0&&s->state==G973_LINK_PRE);assert(g973_cold_step(s,o,3)==0&&s->state==G973_READY_UIC);}
static void start_link(struct g973_cold_link *s,struct g973_cold_ops *o){until_ready_uic(s,o);assert(g973_cold_step(s,o,4)==0&&s->state==G973_UIC_WAIT);}
int main(void){struct fixture f;struct g973_cold_link s;struct g973_cold_ops o;unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
 setup(&f,&s,&o);f.owner=0;T(g973_cold_begin(&s,&o,7,0)==-1&&f.writes==0);
 setup(&f,&s,&o);T(g973_cold_begin(&s,&o,0,0)==-1&&f.writes==0);
 setup(&f,&s,&o);f.phase[G973_PRE_HCE]=0;T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==0&&f.writes==0);T(g973_cold_step(&s,&o,1000)==-1&&f.writes==0);
 setup(&f,&s,&o);f.phase[G973_PRE_HCE]=-1;T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==-1&&f.writes==0);
 setup(&f,&s,&o);f.r[0x78/4]=1;T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==-1&&f.writes==0);
 setup(&f,&s,&o);f.r[0x34/4]=1;T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==-1&&f.writes==0);
 setup(&f,&s,&o);f.fail_write=1;T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==-1&&s.state==G973_LINK_FAILED);
 setup(&f,&s,&o);T(g973_cold_begin(&s,&o,7,0)==0&&g973_cold_step(&s,&o,0)==0);f.r[0x34/4]=0;T(g973_cold_step(&s,&o,1)==0&&s.state==G973_HCE_WAIT);T(g973_cold_step(&s,&o,60)==-1);
 setup(&f,&s,&o);T(g973_cold_begin(&s,&o,7,10)==0&&g973_cold_step(&s,&o,9)==-1&&f.writes==0);
 setup(&f,&s,&o);until_ready_uic(&s,&o);f.r[0x20/4]=0x400;T(g973_cold_step(&s,&o,4)==0&&s.state==G973_CLEAR_STALE&&f.link_count==0);T(g973_cold_step(&s,&o,5)==0&&f.link_count==1);
 setup(&f,&s,&o);until_ready_uic(&s,&o);f.r[0x20/4]=0x400;f.sticky_is=1;T(g973_cold_step(&s,&o,4)==0&&g973_cold_step(&s,&o,5)==0&&f.link_count==0);T(g973_cold_step(&s,&o,1003)==-1&&f.link_count==0);
 setup(&f,&s,&o);until_ready_uic(&s,&o);f.r[0x30/4]=0;T(g973_cold_step(&s,&o,4)==0&&f.link_count==0);T(g973_cold_step(&s,&o,1003)==-1&&f.link_count==0);
 setup(&f,&s,&o);start_link(&s,&o);f.r[0x20/4]=0x100;T(g973_cold_step(&s,&o,5)==0&&s.state==G973_UIC_WAIT);T(g973_cold_step(&s,&o,1004)==-1&&f.link_count==1);
 setup(&f,&s,&o);start_link(&s,&o);f.r[0x20/4]=0x400|4;T(g973_cold_step(&s,&o,5)==-1);
 setup(&f,&s,&o);start_link(&s,&o);f.r[0x20/4]=0x400;f.r[0x30/4]=0xf;f.r[0x98/4]=1;T(g973_cold_step(&s,&o,5)==-1);
 setup(&f,&s,&o);start_link(&s,&o);f.r[0x20/4]=0x400;T(g973_cold_step(&s,&o,5)==-1);
 setup(&f,&s,&o);start_link(&s,&o);f.owner=0;int writes=f.writes;T(g973_cold_step(&s,&o,5)==-1&&f.writes==writes);f.owner=1;T(g973_cold_step(&s,&o,6)==-1&&f.link_count==1);
 setup(&f,&s,&o);start_link(&s,&o);f.r[0x20/4]=0x400;f.r[0x30/4]=0xf;T(g973_cold_step(&s,&o,5)==0&&s.state==G973_LINK_POST);T(g973_cold_step(&s,&o,6)==0&&s.state==G973_READY_LISTS);T(g973_cold_step(&s,&o,7)==1&&s.state==G973_LINK_READY&&f.link_count==1);T(g973_cold_step(&s,&o,8)==1&&f.link_count==1);f.owner=0;T(g973_cold_step(&s,&o,9)==-1);
 printf("%u nonblocking HCI cold link tests PASS\n",n);return 0;}
