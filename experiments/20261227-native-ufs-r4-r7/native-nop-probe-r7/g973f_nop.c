/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_nop.h"
#define HCE 0x34u
#define HCS 0x30u
#define IS 0x20u
#define IE 0x24u
#define UTRDB 0x58u
#define UTRRUN 0x60u
#define UTMRDB 0x78u
#define UTMRRUN 0x80u
#define UTR_COMPLETE 1u
#define ERRORS 0x70884u
static int owner(struct g973_native_start *s,uint64_t epoch){return s&&s->state==G973_NATIVE_LISTS_RUNNING&&s->lists.state==G973_QUEUE_RUNNING&&s->workspace.owner_epoch==epoch&&s->queue_ops.owns&&s->queue_ops.irq_ready&&s->queue_ops.owns(s->queue_ops.context,epoch)==1&&s->queue_ops.irq_ready(s->queue_ops.context,epoch)==1;}
static int fail(struct g973_nop_probe *p,struct g973_native_start *s){if(p)p->state=G973_NOP_FAILED;if(s)s->state=G973_NATIVE_FAILED;return -1;}
static ULONG rd(struct g973_native_start *s,ULONG off){uint32_t val=0;return s->queue_ops.read&&s->queue_ops.read(s->queue_ops.context,s->workspace.owner_epoch,off,&val)==1?val:UINT32_MAX;}
static int wr(struct g973_native_start *s,ULONG off,ULONG v){if(!owner(s,s->workspace.owner_epoch)||!((off==IS&&v==UTR_COMPLETE)||(off==UTRDB&&v==1)))return 0;StorPortWriteRegisterUlong(s->queue.adapter,(PULONG)(s->queue.assigned_hci+off),v);return 1;}
static int stable_running(struct g973_native_start *s,uint64_t epoch){if(!owner(s,epoch))return 0;ULONG is=rd(s,IS),hcs=rd(s,HCS);return is!=UINT32_MAX&&!(is&ERRORS)&&hcs!=UINT32_MAX&&!(hcs&0x30)&&(hcs&0xf)==0xf&&rd(s,HCE)==1&&rd(s,UTRRUN)==1&&rd(s,UTMRRUN)==1&&rd(s,UTMRDB)==0&&rd(s,IE)==0;}
int G973fNopBegin(struct g973_nop_probe *p,struct g973_native_start *s,uint64_t now,int (*setup)(void *,uint64_t)){
 if(!p||p->state!=G973_NOP_NEW||!s||!setup||now>UINT64_MAX-1000)return -1;
 uint64_t epoch=s->workspace.owner_epoch;if(!epoch||!stable_running(s,epoch)||rd(s,UTRDB)!=0)return fail(p,s);
 /* The coordinator's verified allocation and plan bind the exact current UCD. */
 volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile ULONG *uc=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[1].address;
 if(utr[4]!=s->queue.prepared.ucd_low||utr[5]!=0||utr[6]!=0x04000400||utr[7]!=0x08000000)return fail(p,s);
 if(rd(s,IS)&UTR_COMPLETE){if(!wr(s,IS,UTR_COMPLETE)||rd(s,IS)&UTR_COMPLETE)return fail(p,s);}
 for(unsigned i=0;i<8;i++){uc[i]=0;uc[256+i]=0;}
 /* NOP_OUT: all-zero UPIU, LUN 0, tag 0. No data direction and zero PRDT. */
 utr[0]=0x11000000;utr[1]=0;utr[2]=0xf;utr[3]=0;KeMemoryBarrier();
 if(setup(s->queue.platform,epoch)!=1||!stable_running(s,epoch)||rd(s,UTRDB)!=0)return fail(p,s);
 p->epoch=epoch;p->deadline_ms=now+1000;p->last_ms=now;p->state=G973_NOP_PENDING;
 if(!wr(s,UTRDB,1))return fail(p,s);return 0;
}
int G973fNopPoll(struct g973_nop_probe *p,struct g973_native_start *s,uint64_t now){
 if(!p||!s||p->state!=G973_NOP_PENDING)return -1;
 if(now<p->last_ms||now>=p->deadline_ms||!stable_running(s,p->epoch))return fail(p,s);
 p->last_ms=now;ULONG is=rd(s,IS),db=rd(s,UTRDB);if(db&~1u)return fail(p,s);if(!(is&UTR_COMPLETE)||db)return 0;
 KeMemoryBarrier();volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile ULONG *rsp=(volatile ULONG *)(ULONG_PTR)(s->workspace.va.region[1].address+1024);
 /* UPIU NOP_IN transaction 0x20, tag 0; no flags or data segment. */
 if((utr[2]&0xf)!=0||rsp[0]!=0x20||rsp[1]!=0||rsp[2]!=0)return fail(p,s);
 if(!wr(s,IS,UTR_COMPLETE)||rd(s,IS)&UTR_COMPLETE)return fail(p,s);p->state=G973_NOP_COMPLETE;return 1;
}
