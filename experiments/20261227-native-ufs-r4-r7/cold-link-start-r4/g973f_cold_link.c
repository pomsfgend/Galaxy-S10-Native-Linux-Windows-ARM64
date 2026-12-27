/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_link.h"
/* Standard legacy UFSHCI regular host registers, exact verified U-Boot source.
 * No PHY/PMU/FMP/secure access. The required Exynos hooks are supplied by the
 * independently established platform owner, never fabricated by this core. */
#define HCE 0x34u
#define HCS 0x30u
#define IS 0x20u
#define IE 0x24u
#define UTRDB 0x58u
#define UTRRUN 0x60u
#define UTMRDB 0x78u
#define UTMRRUN 0x80u
#define UIC 0x90u
#define ARG1 0x94u
#define ARG2 0x98u
#define ARG3 0x9cu
#define ERRORS 0x70884u
#define UCCS 0x400u
#define UIC_READY 0x8u
#define DEVICE_PRESENT 1u
#define LISTS_READY 0xfu
#define LINK_STARTUP 0x16u
static int ops_ok(const struct g973_cold_ops *o){return o&&o->owner_current&&o->platform_phase&&o->read&&o->write;}
static int fail(struct g973_cold_link *s){if(s)s->state=G973_LINK_FAILED;return -1;}
static int transition(struct g973_cold_link *s,enum g973_cold_state state,uint64_t now,uint64_t ms){if(now>UINT64_MAX-ms)return fail(s);s->state=state;s->deadline_ms=now+ms;return 0;}
static int rd(const struct g973_cold_ops *o,struct g973_cold_link *s,uint32_t offset,uint32_t *v){return o->read(o->context,s->epoch,offset,v)==1;}
static int wr(const struct g973_cold_ops *o,struct g973_cold_link *s,uint32_t offset,uint32_t v){return o->write(o->context,s->epoch,offset,v)==1;}
static int zero(const struct g973_cold_ops *o,struct g973_cold_link *s,uint32_t off){uint32_t v;return rd(o,s,off,&v)&&!v;}
static int queues_off(const struct g973_cold_ops *o,struct g973_cold_link *s){return zero(o,s,IE)&&zero(o,s,UTRDB)&&zero(o,s,UTRRUN)&&zero(o,s,UTMRDB)&&zero(o,s,UTMRRUN);}
static int status(const struct g973_cold_ops *o,struct g973_cold_link *s,uint32_t *is,uint32_t *hcs,uint32_t *hce){return rd(o,s,IS,is)&&rd(o,s,HCS,hcs)&&rd(o,s,HCE,hce)&&*is!=UINT32_MAX&&*hcs!=UINT32_MAX&&*hce<=1&&!(*is&ERRORS)&&!(*hcs&0x30);}
int g973_cold_begin(struct g973_cold_link *s,const struct g973_cold_ops *o,uint64_t epoch,uint64_t now){if(!s||s->state!=G973_NEW||!epoch||!ops_ok(o)||o->owner_current(o->context,epoch)!=1)return -1;s->epoch=epoch;s->last_ms=now;return transition(s,G973_PREPARE,now,1000);}
int g973_cold_step(struct g973_cold_link *s,const struct g973_cold_ops *o,uint64_t now){
 if(!s||!ops_ok(o)||s->state==G973_NEW||s->state==G973_LINK_FAILED)return -1;
 if(s->state==G973_LINK_READY)return o->owner_current(o->context,s->epoch)==1?1:fail(s);
 if(o->owner_current(o->context,s->epoch)!=1||now<s->last_ms||now>=s->deadline_ms)return fail(s);
 s->last_ms=now;uint32_t is=0,hcs=0,hce=0,arg=0;int p;
 switch(s->state){
 case G973_PREPARE:
  p=o->platform_phase(o->context,s->epoch,G973_PRE_HCE);if(p<0||p>1)return fail(s);if(!p)return 0;
  if(!status(o,s,&is,&hcs,&hce)||hce||!queues_off(o,s)||!wr(o,s,HCE,1))return fail(s);
  if(transition(s,G973_HCE_WAIT,now,60)<0)return -1;s->earliest_ms=now+1;return 0;
 case G973_HCE_WAIT:
  if(now<s->earliest_ms)return 0;
  if(!status(o,s,&is,&hcs,&hce)||!queues_off(o,s))return fail(s);if(!hce)return 0;
  return transition(s,G973_HCE_POST,now,1000);
 case G973_HCE_POST:
  p=o->platform_phase(o->context,s->epoch,G973_POST_HCE);if(p<0||p>1)return fail(s);if(!p)return 0;return transition(s,G973_LINK_PRE,now,1000);
 case G973_LINK_PRE:
  p=o->platform_phase(o->context,s->epoch,G973_PRE_LINK);if(p<0||p>1)return fail(s);if(!p)return 0;return transition(s,G973_READY_UIC,now,1000);
 case G973_READY_UIC: case G973_CLEAR_STALE:
  if(!status(o,s,&is,&hcs,&hce)||!hce||!queues_off(o,s))return fail(s);
  if(is&UCCS){if(s->state==G973_CLEAR_STALE)return 0;if(!wr(o,s,IS,UCCS))return fail(s);s->state=G973_CLEAR_STALE;return 0;}
  if(!(hcs&UIC_READY))return 0;
  if(!wr(o,s,ARG1,0)||!wr(o,s,ARG2,0)||!wr(o,s,ARG3,0)||!wr(o,s,UIC,LINK_STARTUP))return fail(s);
  return transition(s,G973_UIC_WAIT,now,1000);
 case G973_UIC_WAIT:
  if(!status(o,s,&is,&hcs,&hce)||!hce||!queues_off(o,s))return fail(s);if(!(is&UCCS))return 0;
  if(!rd(o,s,ARG2,&arg)||(arg&0xff)||!(hcs&DEVICE_PRESENT)||!wr(o,s,IS,UCCS))return fail(s);
  return transition(s,G973_LINK_POST,now,1000);
 case G973_LINK_POST:
  p=o->platform_phase(o->context,s->epoch,G973_POST_LINK);if(p<0||p>1)return fail(s);if(!p)return 0;return transition(s,G973_READY_LISTS,now,1000);
 case G973_READY_LISTS:
  if(!status(o,s,&is,&hcs,&hce)||!hce||!queues_off(o,s))return fail(s);
  if((hcs&LISTS_READY)!=LISTS_READY)return 0;
  s->state=G973_LINK_READY;return 1;
 default:return fail(s);
 }
}
