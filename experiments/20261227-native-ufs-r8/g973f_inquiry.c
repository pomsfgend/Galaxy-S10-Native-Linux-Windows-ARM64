/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_inquiry.h"
#define HCE 0x34u
#define HCS 0x30u
#define IS 0x20u
#define IE 0x24u
#define UTRDB 0x58u
#define UTRRUN 0x60u
#define UTMRDB 0x78u
#define UTMRRUN 0x80u
#define COMPLETE 1u
#define ERRORS 0x70884u
#define INQUIRY_BYTES 36u
static int owner(struct g973_native_start *s,uint64_t e){return s&&s->state==G973_NATIVE_LISTS_RUNNING&&s->lists.state==G973_QUEUE_RUNNING&&s->workspace.owner_epoch==e&&s->queue_ops.owns&&s->queue_ops.irq_ready&&s->queue_ops.owns(s->queue_ops.context,e)==1&&s->queue_ops.irq_ready(s->queue_ops.context,e)==1;}
static int fail(struct g973_inquiry *p,struct g973_native_start *s){if(p)p->state=G973_INQUIRY_FAILED;if(s)s->state=G973_NATIVE_FAILED;return -1;}
static ULONG rd(struct g973_native_start *s,ULONG off){uint32_t val=0;return s->queue_ops.read&&s->queue_ops.read(s->queue_ops.context,s->workspace.owner_epoch,off,&val)==1?val:UINT32_MAX;}
static int wr(struct g973_native_start *s,ULONG off,ULONG v){if(!owner(s,s->workspace.owner_epoch)||!((off==IS&&v==COMPLETE)||(off==UTRDB&&v==1)))return 0;StorPortWriteRegisterUlong(s->queue.adapter,(PULONG)(s->queue.assigned_hci+off),v);return 1;}
static int running(struct g973_native_start *s,uint64_t e){if(!owner(s,e))return 0;ULONG is=rd(s,IS),hcs=rd(s,HCS);return is!=UINT32_MAX&&!(is&ERRORS)&&hcs!=UINT32_MAX&&!(hcs&0x30)&&(hcs&0xf)==0xf&&rd(s,HCE)==1&&rd(s,UTRRUN)==1&&rd(s,UTMRRUN)==1&&rd(s,UTMRDB)==0&&rd(s,IE)==0;}
static void ascii_copy(char *out,volatile const uint8_t *data,unsigned count){for(unsigned i=0;i<count;i++){uint8_t c=data[i];out[i]=(c>=32&&c<=126)?(char)c:'?';}out[count]=0;}
int G973fInquiryBegin(struct g973_inquiry *p,struct g973_native_start *s,const struct g973_nop_probe *nop,uint64_t now,int (*platform)(void *,uint64_t)){
 if(!p||p->state!=G973_INQUIRY_NEW||!s||!nop||!platform||now>UINT64_MAX-1000)return -1;
 uint64_t e=s->workspace.owner_epoch;if(!e||nop->state!=G973_NOP_COMPLETE||nop->epoch!=e||now<nop->last_ms||!running(s,e)||rd(s,UTRDB)!=0)return fail(p,s);
 if(!g973f_workspace_dma_valid(&s->limits,&s->workspace.dma)||s->workspace.va.region[2].bytes<INQUIRY_BYTES||s->workspace.dma.region[2].address>UINT32_MAX)return fail(p,s);
 volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile uint8_t *uc=(volatile uint8_t *)(ULONG_PTR)s->workspace.va.region[1].address;volatile ULONG *prd=(volatile ULONG *)(ULONG_PTR)(s->workspace.va.region[1].address+2048);volatile uint8_t *data=(volatile uint8_t *)(ULONG_PTR)s->workspace.va.region[2].address;
 if(utr[4]!=s->queue.prepared.ucd_low||utr[5]!=0||utr[6]!=0x04000400||utr[7]!=0x08000000)return fail(p,s);
 if(rd(s,IS)&COMPLETE){if(!wr(s,IS,COMPLETE)||rd(s,IS)&COMPLETE)return fail(p,s);}
 for(unsigned i=0;i<32;i++){uc[i]=0;uc[1024+i]=0;}for(unsigned i=0;i<INQUIRY_BYTES;i++)data[i]=0;
 /* UPIU command, device-to-host, LUN 0/tag 0, expected transfer length 36,
  * standard INQUIRY CDB, one standard 16-byte PRDT, byte-granular offsets. */
 uc[0]=1;uc[1]=0x40;uc[15]=INQUIRY_BYTES;uc[16]=0x12;uc[20]=INQUIRY_BYTES;
 prd[0]=(ULONG)s->workspace.dma.region[2].address;prd[1]=0;prd[2]=0;prd[3]=INQUIRY_BYTES-1;
 utr[0]=0x15000000;utr[1]=0;utr[2]=0xf;utr[3]=0;utr[7]=0x08000010;KeMemoryBarrier();
 if(platform(s->queue.platform,e)!=1||!running(s,e)||rd(s,UTRDB)!=0)return fail(p,s);
 p->epoch=e;p->deadline_ms=now+1000;p->last_ms=now;p->state=G973_INQUIRY_PENDING;
 if(!wr(s,UTRDB,1))return fail(p,s);return 0;
}
int G973fInquiryPoll(struct g973_inquiry *p,struct g973_native_start *s,uint64_t now){
 if(!p||!s||p->state!=G973_INQUIRY_PENDING)return -1;
 if(now<p->last_ms||now>=p->deadline_ms||!running(s,p->epoch))return fail(p,s);
 p->last_ms=now;ULONG is=rd(s,IS),db=rd(s,UTRDB);if(db&~1u)return fail(p,s);if(!(is&COMPLETE)||db)return 0;
 KeMemoryBarrier();volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile uint8_t *rsp=(volatile uint8_t *)(ULONG_PTR)(s->workspace.va.region[1].address+1024);volatile uint8_t *data=(volatile uint8_t *)(ULONG_PTR)s->workspace.va.region[2].address;
 /* Expect ordinary, GOOD response with no residual or sense payload. Data
  * is limited to standard fixed-size INQUIRY; reject missing/truncated data. */
 if((utr[2]&0xf)!=0||rsp[0]!=0x21||rsp[1]!=0||rsp[2]!=0||rsp[3]!=0||rsp[6]!=0||rsp[7]!=0||rsp[8]!=0||rsp[10]!=0||rsp[11]!=0||rsp[12]||rsp[13]||rsp[14]||rsp[15]||(data[0]&0xe0)||data[4]<31)return fail(p,s);
 if(!wr(s,IS,COMPLETE)||rd(s,IS)&COMPLETE)return fail(p,s);
 p->result.peripheral_type=data[0]&31;ascii_copy(p->result.vendor,data+8,8);ascii_copy(p->result.product,data+16,16);ascii_copy(p->result.revision,data+32,4);p->state=G973_INQUIRY_COMPLETE;return 1;
}