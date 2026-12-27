/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_queue_base.h"
#define HCE 0x34u
#define HCS 0x30u
#define IS 0x20u
#define IE 0x24u
#define UTRDB 0x58u
#define UTRRUN 0x60u
#define UTMRDB 0x78u
#define UTMRRUN 0x80u
#define UTRLBA 0x50u
#define UTRLBAU 0x54u
#define UTMRLBA 0x70u
#define UTMRLBAU 0x74u
static int ops_ok(const struct g973_queue_ops *o){return o&&o->owns&&o->irq_ready&&o->read&&o->write;}
int g973f_make_queue_plan(const struct g973f_dma_limits *l,const struct g973f_layout *d,const struct g973_cold_link *link,struct g973_queue_plan *out){
 if(!out||!link||!l||link->state!=G973_LINK_READY||link->epoch!=l->owner_epoch||!g973f_workspace_dma_valid(l,d))return 0;
 struct g973_queue_plan q={l->owner_epoch,(uint32_t)d->region[0].address,(uint32_t)d->region[G973F_UTMR_REGION].address,(uint32_t)d->region[1].address};*out=q;return 1;
}
static int fail(struct g973_queue_progress *s){if(s)s->state=G973_QUEUE_FAILED;return 0;}
static int eq(const struct g973_queue_ops *o,uint64_t e,uint32_t off,uint32_t value){uint32_t v;return o->read(o->context,e,off,&v)==1&&v==value;}
static int readout(const struct g973_queue_ops *o,uint64_t e,uint32_t off,uint32_t *v){return o->read(o->context,e,off,v)==1;}
static int writeout(const struct g973_queue_ops *o,uint64_t e,uint32_t off,uint32_t value){return o->write(o->context,e,off,value)==1;}
static int link_idle(const struct g973_queue_ops *o,uint64_t e){uint32_t is,hcs;return o->owns(o->context,e)==1&&eq(o,e,HCE,1)&&eq(o,e,IE,0)&&readout(o,e,IS,&is)&&is!=UINT32_MAX&&!(is&0x70884u)&&readout(o,e,HCS,&hcs)&&hcs!=UINT32_MAX&&!(hcs&0x30u)&&(hcs&0xf)==0xf&&eq(o,e,UTRDB,0)&&eq(o,e,UTMRDB,0)&&eq(o,e,UTRRUN,0)&&eq(o,e,UTMRRUN,0);}
static int bases_match(const struct g973_queue_ops *o,const struct g973_queue_plan *q){return eq(o,q->epoch,UTRLBA,q->utr_low)&&eq(o,q->epoch,UTRLBAU,0)&&eq(o,q->epoch,UTMRLBA,q->utmr_low)&&eq(o,q->epoch,UTMRLBAU,0);}
int g973f_bind_queue_bases(struct g973_queue_progress *s,const struct g973_queue_ops *o,const struct g973_queue_plan *q){
 if(!s||s->state!=G973_QUEUE_NEW||!q||!ops_ok(o)||!q->epoch||!q->utr_low||!q->utmr_low||!q->ucd_low||(q->utr_low&1023)||(q->utmr_low&1023)||(q->ucd_low&127))return 0;
 s->plan=*q;
 if(!link_idle(o,q->epoch))return fail(s);
 if(!writeout(o,q->epoch,UTRLBA,q->utr_low)||!writeout(o,q->epoch,UTRLBAU,0)||!writeout(o,q->epoch,UTMRLBA,q->utmr_low)||!writeout(o,q->epoch,UTMRLBAU,0)||!bases_match(o,q))return fail(s);
 s->state=G973_QUEUE_BASES;return 1;
}
int g973f_start_idle_lists(struct g973_queue_progress *s,const struct g973_queue_ops *o){
 if(!s||s->state!=G973_QUEUE_BASES||!ops_ok(o))return 0;
 uint64_t e=s->plan.epoch;
 if(!link_idle(o,e)||!bases_match(o,&s->plan))return fail(s);
 if(o->irq_ready(o->context,e)!=1)return 0; /* no writes until owner confirms IRQ */
 if(!writeout(o,e,UTMRRUN,1)||!writeout(o,e,UTRRUN,1)||!eq(o,e,UTMRRUN,1)||!eq(o,e,UTRRUN,1)||!eq(o,e,UTRDB,0)||!eq(o,e,UTMRDB,0))return fail(s);
 s->state=G973_QUEUE_RUNNING;return 1;
}
