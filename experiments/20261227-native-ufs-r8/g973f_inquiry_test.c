/* SPDX-License-Identifier: BSD-2-Clause; integrated real helpers, host mock WDK only. */
#include "g973f_native_start.h"
#include <assert.h>
#include <stdio.h>
#include <stdalign.h>
#include <string.h>
static alignas(4096) unsigned char memory[G973F_WORKSPACE_BYTES];static ULONG regs[0x200/4];static int live,irq,alloc_fail;static unsigned irql,barrier,reads,writes,allocs,maps,cmds;
unsigned KeGetCurrentIrql(void){return irql;}void KeMemoryBarrier(void){barrier++;}
ULONG StorPortReadRegisterUlong(PVOID a,PULONG reg){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));reads++;return *reg;}
void StorPortWriteRegisterUlong(PVOID a,PULONG reg,ULONG v){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));writes++;unsigned off=(unsigned)(reg-regs)*4;if(off==0x20){assert(v==0x400||v==1);*reg&=~v;return;}if(off==0x90){assert(v==0x16);cmds++;}*reg=v;}
PVOID StorPortGetUncachedExtension(PVOID a,PPORT_CONFIGURATION_INFORMATION cfg,ULONG n){assert(a&&cfg&&n==sizeof memory);allocs++;return alloc_fail?NULL:memory;}
STOR_PHYSICAL_ADDRESS StorPortGetPhysicalAddress(PVOID a,PVOID request,PVOID va,ULONG *n){assert(a&&!request);maps++;size_t off=(unsigned char*)va-memory;assert(off<sizeof memory&&*n<=sizeof memory-off);return (STOR_PHYSICAL_ADDRESS){(int64_t)(0x100000+off)};}
static int owns(void *p,uint64_t epoch){return p&&live&&epoch==7;}
static int irq_ready(void *p,uint64_t epoch){return owns(p,epoch)&&irq;}
static int phase(void *p,uint64_t epoch,enum g973_cold_phase v){assert(owns(p,epoch)&&v<=G973_POST_LINK);if(v==G973_POST_HCE)regs[0x30/4]=8;return 1;}
static void setup(struct g973_native_start *s,struct g973_native_platform *p,struct g973f_dma_limits *l,PORT_CONFIGURATION_INFORMATION *cfg){memset(s,0,sizeof *s);memset(memory,0xa5,sizeof memory);memset(regs,0,sizeof regs);live=irq=1;alloc_fail=0;irql=barrier=reads=writes=allocs=maps=cmds=0;regs[0]=0x100001f;regs[2]=0x210;*cfg=(PORT_CONFIGURATION_INFORMATION){1,0};*p=(struct g973_native_platform){&live,owns,phase,irq_ready};*l=(struct g973f_dma_limits){0x100000,0x200000,7};}
static NTSTATUS prepare(struct g973_native_start *s,PORT_CONFIGURATION_INFORMATION *c,struct g973_native_platform *p,struct g973f_dma_limits *l){return G973fNativePrepare(s,&live,c,(PUCHAR)regs,sizeof regs,p,l);}
static void until_uic(struct g973_native_start *s){assert(G973fNativeStartLink(s,0)==0);for(uint64_t ms=0;ms<5;ms++)assert(G973fNativePollLink(s,ms)==0);assert(cmds==1&&s->link.state==G973_UIC_WAIT);}
static void finish_link(struct g973_native_start *s){regs[0x20/4]=0x400;regs[0x30/4]=0xf;assert(G973fNativePollLink(s,5)==0);assert(G973fNativePollLink(s,6)==0);assert(G973fNativePollLink(s,7)==1&&s->state==G973_NATIVE_LINK_READY);}
int coordinator_test_main(void){struct g973_native_start s;struct g973_native_platform p;struct g973f_dma_limits l;PORT_CONFIGURATION_INFORMATION cfg;unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
 setup(&s,&p,&l,&cfg);live=0;T(prepare(&s,&cfg,&p,&l)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==0&&allocs==0&&writes==0);
 setup(&s,&p,&l,&cfg);regs[0x34/4]=1;T(prepare(&s,&cfg,&p,&l)==STATUS_DEVICE_CONFIGURATION_ERROR&&s.state==G973_NATIVE_FAILED&&reads==20&&allocs==0&&writes==0);
 setup(&s,&p,&l,&cfg);alloc_fail=1;T(prepare(&s,&cfg,&p,&l)==STATUS_INSUFFICIENT_RESOURCES&&s.state==G973_NATIVE_FAILED&&allocs==1&&maps==0&&writes==0);
 setup(&s,&p,&l,&cfg);T(prepare(&s,&cfg,&p,&l)==STATUS_SUCCESS&&s.state==G973_NATIVE_PREPARED&&reads==20&&allocs==1&&maps==4&&writes==0);T(prepare(&s,&cfg,&p,&l)==STATUS_INVALID_PARAMETER&&allocs==1);T(G973fNativePrepareQueues(&s)==STATUS_INVALID_PARAMETER);
 until_uic(&s);T(s.state==G973_NATIVE_LINK_START&&cmds==1);finish_link(&s);T(s.state==G973_NATIVE_LINK_READY&&regs[0x58/4]==0&&regs[0x78/4]==0);
 T(G973fNativePrepareQueues(&s)==STATUS_SUCCESS&&s.state==G973_NATIVE_BUFFERS_READY&&barrier==1);T(G973fNativeBindLists(&s)==1&&s.state==G973_NATIVE_BASES_READY);irq=0;unsigned before=writes;T(G973fNativeStartLists(&s)==0&&s.state==G973_NATIVE_BASES_READY&&before==writes);irq=1;T(G973fNativeStartLists(&s)==1&&s.state==G973_NATIVE_LISTS_RUNNING&&regs[0x60/4]==1&&regs[0x80/4]==1);T(regs[0x58/4]==0&&regs[0x78/4]==0&&regs[0x24/4]==0);T(G973fNativeStartLists(&s)==-1);
 setup(&s,&p,&l,&cfg);T(prepare(&s,&cfg,&p,&l)==STATUS_SUCCESS);until_uic(&s);T(G973fNativePollLink(&s,1004)==-1&&s.state==G973_NATIVE_FAILED&&cmds==1);T(G973fNativePrepareQueues(&s)==STATUS_INVALID_PARAMETER&&barrier==0);
 setup(&s,&p,&l,&cfg);T(prepare(&s,&cfg,&p,&l)==STATUS_SUCCESS);until_uic(&s);regs[0x20/4]=0x400;regs[0x30/4]=0xf;regs[0x98/4]=2;T(G973fNativePollLink(&s,5)==-1&&s.state==G973_NATIVE_FAILED&&barrier==0);
 setup(&s,&p,&l,&cfg);T(prepare(&s,&cfg,&p,&l)==STATUS_SUCCESS);until_uic(&s);finish_link(&s);T(G973fNativePrepareQueues(&s)==STATUS_SUCCESS&&G973fNativeBindLists(&s)==1);live=0;before=writes;T(G973fNativeStartLists(&s)==-1&&writes==before&&s.state==G973_NATIVE_FAILED);
 printf("%u end-to-end cold startup coordinator fixture checks PASS\n",n);return 0;}

#include "g973f_nop.h"
static int tag_ok,tag_calls;
static int tag_setup(void *p,uint64_t epoch){assert(owns(p,epoch));tag_calls++;return tag_ok;}
static void until_lists(struct g973_native_start *s,struct g973_native_platform *p,struct g973f_dma_limits *l,PORT_CONFIGURATION_INFORMATION *cfg){setup(s,p,l,cfg);assert(prepare(s,cfg,p,l)==STATUS_SUCCESS);until_uic(s);finish_link(s);assert(G973fNativePrepareQueues(s)==STATUS_SUCCESS);assert(G973fNativeBindLists(s)==1);assert(G973fNativeStartLists(s)==1);tag_ok=1;tag_calls=0;}
static void complete_nop(struct g973_native_start *s){volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile ULONG *rsp=(volatile ULONG *)(ULONG_PTR)(s->workspace.va.region[1].address+1024);utr[2]=0;rsp[0]=0x20;regs[0x58/4]=0;regs[0x20/4]=1;}
int nop_test_main(void){struct g973_native_start s;struct g973_native_platform p;struct g973f_dma_limits l;PORT_CONFIGURATION_INFORMATION cfg;struct g973_nop_probe q;unsigned n=0,before;
 assert(coordinator_test_main()==0);
#define NEW() do{until_lists(&s,&p,&l,&cfg);memset(&q,0,sizeof q);}while(0)
 NEW();before=writes;T(G973fNopBegin(&q,&s,20,tag_setup)==0&&q.state==G973_NOP_PENDING&&regs[0x58/4]==1&&tag_calls==1&&writes==before+1);volatile ULONG *u=(volatile ULONG *)(ULONG_PTR)s.workspace.va.region[0].address;volatile ULONG *c=(volatile ULONG *)(ULONG_PTR)s.workspace.va.region[1].address;T(u[0]==0x11000000&&u[1]==0&&u[2]==15&&u[3]==0&&u[7]==0x08000000);T(c[0]==0&&c[1]==0&&c[2]==0&&c[256]==0);T(G973fNopPoll(&q,&s,21)==0);regs[0x20/4]=1;T(G973fNopPoll(&q,&s,22)==0);complete_nop(&s);T(G973fNopPoll(&q,&s,23)==1&&q.state==G973_NOP_COMPLETE&&regs[0x20/4]==0);T(G973fNopBegin(&q,&s,24,tag_setup)==-1&&tag_calls==1);
 NEW();regs[0x20/4]=1;before=writes;T(G973fNopBegin(&q,&s,20,tag_setup)==0&&writes==before+2&&regs[0x20/4]==0);complete_nop(&s);T(G973fNopPoll(&q,&s,21)==1);
 NEW();tag_ok=0;before=writes;T(G973fNopBegin(&q,&s,20,tag_setup)==-1&&q.state==G973_NOP_FAILED&&s.state==G973_NATIVE_FAILED&&writes==before);T(G973fNopBegin(&q,&s,21,tag_setup)==-1&&tag_calls==1);
 NEW();regs[0x58/4]=2;before=writes;T(G973fNopBegin(&q,&s,20,tag_setup)==-1&&writes==before&&tag_calls==0);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);complete_nop(&s);((volatile ULONG *)(ULONG_PTR)(s.workspace.va.region[1].address+1024))[0]=0x01000020;T(G973fNopPoll(&q,&s,21)==-1&&s.state==G973_NATIVE_FAILED);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);complete_nop(&s);((volatile ULONG *)(ULONG_PTR)s.workspace.va.region[0].address)[2]=1;T(G973fNopPoll(&q,&s,21)==-1);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);regs[0x58/4]=3;T(G973fNopPoll(&q,&s,21)==-1);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);regs[0x20/4]=4;T(G973fNopPoll(&q,&s,21)==-1);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);live=0;before=writes;T(G973fNopPoll(&q,&s,21)==-1&&writes==before);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);T(G973fNopPoll(&q,&s,1020)==-1&&q.state==G973_NOP_FAILED);T(G973fNopBegin(&q,&s,1021,tag_setup)==-1);
 NEW();T(G973fNopBegin(&q,&s,20,tag_setup)==0);T(G973fNopPoll(&q,&s,19)==-1);
 printf("%u native NOP transit fixture checks PASS\n",n);return 0;}
#include "g973f_inquiry.h"
static void successful_nop(struct g973_native_start *s,struct g973_nop_probe *q,struct g973_native_platform *p,struct g973f_dma_limits *l,PORT_CONFIGURATION_INFORMATION *cfg){until_lists(s,p,l,cfg);memset(q,0,sizeof *q);assert(G973fNopBegin(q,s,20,tag_setup)==0);complete_nop(s);assert(G973fNopPoll(q,s,21)==1);}
static void complete_inquiry(struct g973_native_start *s){volatile ULONG *utr=(volatile ULONG *)(ULONG_PTR)s->workspace.va.region[0].address;volatile uint8_t *rsp=(volatile uint8_t *)(ULONG_PTR)(s->workspace.va.region[1].address+1024);volatile uint8_t *data=(volatile uint8_t *)(ULONG_PTR)s->workspace.va.region[2].address;utr[2]=0;rsp[0]=0x21;data[0]=0;data[4]=31;const char *v="VENDOR  PRODUCT NUMBER  1234";for(unsigned i=0;i<28;i++)data[8+i]=(uint8_t)v[i];regs[0x58/4]=0;regs[0x20/4]=1;}
int main(void){struct g973_native_start s;struct g973_native_platform p;struct g973f_dma_limits l;PORT_CONFIGURATION_INFORMATION cfg;struct g973_nop_probe q;struct g973_inquiry z;unsigned n=0,before;
 assert(nop_test_main()==0);
#define INEW() do{successful_nop(&s,&q,&p,&l,&cfg);memset(&z,0,sizeof z);}while(0)
 INEW();before=writes;T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0&&z.state==G973_INQUIRY_PENDING&&regs[0x58/4]==1&&writes==before+1);volatile ULONG *u=(volatile ULONG *)(ULONG_PTR)s.workspace.va.region[0].address;volatile uint8_t *c=(volatile uint8_t *)(ULONG_PTR)s.workspace.va.region[1].address;volatile ULONG *prd=(volatile ULONG *)(ULONG_PTR)(s.workspace.va.region[1].address+2048);T(u[0]==0x15000000&&u[2]==15&&u[7]==0x08000010);T(c[0]==1&&c[1]==0x40&&c[3]==0&&c[15]==36&&c[16]==0x12&&c[20]==36);T(prd[0]==s.workspace.dma.region[2].address&&prd[1]==0&&prd[2]==0&&prd[3]==35);T(G973fInquiryPoll(&z,&s,23)==0);complete_inquiry(&s);T(G973fInquiryPoll(&z,&s,24)==1&&z.state==G973_INQUIRY_COMPLETE&&z.result.peripheral_type==0);T(!strcmp(z.result.vendor,"VENDOR  ")&&!strcmp(z.result.product,"PRODUCT NUMBER  ")&&!strcmp(z.result.revision,"1234"));T(G973fInquiryBegin(&z,&s,&q,25,tag_setup)==-1);
 INEW();q.state=G973_NOP_PENDING;before=writes;T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==-1&&writes==before);
 INEW();T(G973fInquiryBegin(&z,&s,&q,20,tag_setup)==-1);
 INEW();tag_ok=0;before=writes;T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==-1&&writes==before);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);complete_inquiry(&s);((volatile uint8_t *)(ULONG_PTR)(s.workspace.va.region[1].address+1024))[7]=2;T(G973fInquiryPoll(&z,&s,23)==-1&&z.state==G973_INQUIRY_FAILED);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);complete_inquiry(&s);((volatile uint8_t *)(ULONG_PTR)(s.workspace.va.region[1].address+1024))[15]=1;T(G973fInquiryPoll(&z,&s,23)==-1);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);complete_inquiry(&s);((volatile uint8_t *)(ULONG_PTR)s.workspace.va.region[2].address)[4]=30;T(G973fInquiryPoll(&z,&s,23)==-1);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);complete_inquiry(&s);((volatile uint8_t *)(ULONG_PTR)s.workspace.va.region[2].address)[8]=1;T(G973fInquiryPoll(&z,&s,23)==1&&z.result.vendor[0]=='?');
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);live=0;before=writes;T(G973fInquiryPoll(&z,&s,23)==-1&&writes==before);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);T(G973fInquiryPoll(&z,&s,1022)==-1);
 INEW();T(G973fInquiryBegin(&z,&s,&q,22,tag_setup)==0);complete_inquiry(&s);((volatile ULONG *)(ULONG_PTR)s.workspace.va.region[0].address)[2]=1;T(G973fInquiryPoll(&z,&s,23)==-1);
 printf("%u native INQUIRY transport fixture checks PASS\n",n);return 0;}