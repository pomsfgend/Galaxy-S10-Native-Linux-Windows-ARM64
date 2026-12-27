/* SPDX-License-Identifier: BSD-2-Clause; host-only fixtures, no target. */
#include "g973f_queue_base_wdk.h"
#include <assert.h>
#include <stdio.h>
#include <stdalign.h>
#include <string.h>
static alignas(4096) unsigned char memory[G973F_WORKSPACE_BYTES];static ULONG regs[0x200/4];static unsigned irql,barrier,reads,writes,drop_reg,irq,live;
unsigned KeGetCurrentIrql(void){return irql;}void KeMemoryBarrier(void){barrier++;}
ULONG StorPortReadRegisterUlong(PVOID a,PULONG reg){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));reads++;return *reg;}
void StorPortWriteRegisterUlong(PVOID a,PULONG reg,ULONG v){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));writes++;if((unsigned)(reg-regs)*4!=drop_reg)*reg=v;}
static int owns(void *p,uint64_t epoch){return p&&live&&epoch==7;}
static int ready(void *p,uint64_t epoch){return owns(p,epoch)&&irq;}
static void setup(struct g973_queue_wdk_binding *b,struct g973f_wdk_workspace *w,struct g973f_dma_limits *l,struct g973_cold_link *link,struct g973_queue_progress *s){
 memset(memory,0xa5,sizeof memory);memset(regs,0,sizeof regs);memset(w,0,sizeof *w);memset(b,0,sizeof *b);memset(s,0,sizeof *s);irql=barrier=reads=writes=drop_reg=0;irq=live=1;regs[0x34/4]=1;regs[0x30/4]=0xf;
 w->allocation=memory;w->owner_epoch=7;assert(g973f_workspace_layout((uint64_t)(uintptr_t)memory,sizeof memory,&w->va));assert(g973f_workspace_layout(0x100000,sizeof memory,&w->dma));*l=(struct g973f_dma_limits){0x100000,0x200000,7};*link=(struct g973_cold_link){.state=G973_LINK_READY,.epoch=7};*b=(struct g973_queue_wdk_binding){.adapter=&live,.assigned_hci=(PUCHAR)regs,.mapped_bytes=sizeof regs,.platform=&live,.owns=owns,.irq_ready=ready,.workspace=w,.limits=l,.link=link};}
int main(void){struct g973_queue_wdk_binding b;struct g973f_wdk_workspace w;struct g973f_dma_limits l;struct g973_cold_link link;struct g973_queue_progress s;struct g973_queue_ops o;struct g973_queue_plan q;unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
 setup(&b,&w,&l,&link,&s);T(g973f_make_queue_plan(&l,&w.dma,&link,&q)&&q.epoch==7);link.epoch=8;T(!g973f_make_queue_plan(&l,&w.dma,&link,&q));link.epoch=7;link.state=G973_READY_LISTS;T(!g973f_make_queue_plan(&l,&w.dma,&link,&q));link.state=G973_LINK_READY;
 T(!G973fMakeQueueOps(&b,&o));irql=1;T(G973fPrepareIdleQueueBuffers(&b)==STATUS_INVALID_PARAMETER&&memory[0]==0xa5&&writes==0);irql=0;live=0;T(G973fPrepareIdleQueueBuffers(&b)==STATUS_INVALID_PARAMETER&&memory[0]==0xa5);live=1;
 w.va.region[1].address++;T(G973fPrepareIdleQueueBuffers(&b)==STATUS_INVALID_PARAMETER&&writes==0);w.va.region[1].address--;T(G973fPrepareIdleQueueBuffers(&b)==STATUS_SUCCESS&&barrier==1&&!writes&&b.prepared_valid);
 ULONG *utr=(ULONG*)(uintptr_t)w.va.region[0].address;ULONG *utm=(ULONG*)(uintptr_t)w.va.region[3].address;T(utr[4]==b.prepared.ucd_low&&utr[5]==0&&utr[6]==0x04000400&&utr[7]==0x08000000);for(unsigned i=0;i<32;i++)assert(utr[i*8+2]==0xf);for(unsigned i=0;i<8;i++)assert(utm[i*20+2]==0xf);T(*(ULONG*)(uintptr_t)w.va.region[1].address==0&&*(ULONG*)(uintptr_t)w.va.region[2].address==0);
 T(G973fPrepareIdleQueueBuffers(&b)==STATUS_INVALID_PARAMETER&&barrier==1);
 T(G973fMakeQueueOps(&b,&o));T(!o.write(o.context,7,0x50,0x1234)&&!writes);T(!o.write(o.context,7,0x54,1)&&!writes);T(!o.write(o.context,7,0x58,1)&&!writes);T(!o.write(o.context,7,0x24,1)&&!writes);
 T(g973f_bind_queue_bases(&s,&o,&b.prepared)&&s.state==G973_QUEUE_BASES&&writes==4);T(regs[0x50/4]==b.prepared.utr_low&&regs[0x70/4]==b.prepared.utmr_low&&regs[0x60/4]==0&&regs[0x80/4]==0);irq=0;T(!g973f_start_idle_lists(&s,&o)&&s.state==G973_QUEUE_BASES&&writes==4);irq=1;T(g973f_start_idle_lists(&s,&o)&&s.state==G973_QUEUE_RUNNING&&writes==6);T(regs[0x60/4]==1&&regs[0x80/4]==1&&regs[0x58/4]==0&&regs[0x78/4]==0);T(!g973f_start_idle_lists(&s,&o)&&writes==6);
 setup(&b,&w,&l,&link,&s);T(G973fPrepareIdleQueueBuffers(&b)==STATUS_SUCCESS&&G973fMakeQueueOps(&b,&o));regs[0x78/4]=1;T(!g973f_bind_queue_bases(&s,&o,&b.prepared)&&s.state==G973_QUEUE_FAILED&&writes==0);
 setup(&b,&w,&l,&link,&s);T(G973fPrepareIdleQueueBuffers(&b)==STATUS_SUCCESS&&G973fMakeQueueOps(&b,&o));drop_reg=0x70;T(!g973f_bind_queue_bases(&s,&o,&b.prepared)&&s.state==G973_QUEUE_FAILED&&writes==4);T(!g973f_start_idle_lists(&s,&o)&&writes==4);
 setup(&b,&w,&l,&link,&s);T(G973fPrepareIdleQueueBuffers(&b)==STATUS_SUCCESS&&G973fMakeQueueOps(&b,&o)&&g973f_bind_queue_bases(&s,&o,&b.prepared));drop_reg=0x60;T(!g973f_start_idle_lists(&s,&o)&&s.state==G973_QUEUE_FAILED&&writes==6);T(!g973f_start_idle_lists(&s,&o)&&writes==6);
 setup(&b,&w,&l,&link,&s);T(G973fPrepareIdleQueueBuffers(&b)==STATUS_SUCCESS&&G973fMakeQueueOps(&b,&o));live=0;T(!g973f_bind_queue_bases(&s,&o,&b.prepared)&&writes==0&&s.state==G973_QUEUE_FAILED);
printf("%u native queue-plan and actual WDK mock tests PASS\n",n);return 0;}
