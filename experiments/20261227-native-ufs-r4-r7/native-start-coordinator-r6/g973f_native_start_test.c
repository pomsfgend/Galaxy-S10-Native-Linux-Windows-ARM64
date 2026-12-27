/* SPDX-License-Identifier: BSD-2-Clause; integrated real helpers, host mock WDK only. */
#include "g973f_native_start.h"
#include <assert.h>
#include <stdio.h>
#include <stdalign.h>
#include <string.h>
static alignas(4096) unsigned char memory[G973F_WORKSPACE_BYTES];static ULONG regs[0x200/4];static int live,irq,alloc_fail;static unsigned irql,barrier,reads,writes,allocs,maps,cmds;
unsigned KeGetCurrentIrql(void){return irql;}void KeMemoryBarrier(void){barrier++;}
ULONG StorPortReadRegisterUlong(PVOID a,PULONG reg){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));reads++;return *reg;}
void StorPortWriteRegisterUlong(PVOID a,PULONG reg,ULONG v){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));writes++;unsigned off=(unsigned)(reg-regs)*4;if(off==0x20){assert(v==0x400);*reg&=~v;return;}if(off==0x90){assert(v==0x16);cmds++;}*reg=v;}
PVOID StorPortGetUncachedExtension(PVOID a,PPORT_CONFIGURATION_INFORMATION cfg,ULONG n){assert(a&&cfg&&n==sizeof memory);allocs++;return alloc_fail?NULL:memory;}
STOR_PHYSICAL_ADDRESS StorPortGetPhysicalAddress(PVOID a,PVOID request,PVOID va,ULONG *n){assert(a&&!request);maps++;size_t off=(unsigned char*)va-memory;assert(off<sizeof memory&&*n<=sizeof memory-off);return (STOR_PHYSICAL_ADDRESS){(int64_t)(0x100000+off)};}
static int owns(void *p,uint64_t epoch){return p&&live&&epoch==7;}
static int irq_ready(void *p,uint64_t epoch){return owns(p,epoch)&&irq;}
static int phase(void *p,uint64_t epoch,enum g973_cold_phase v){assert(owns(p,epoch)&&v<=G973_POST_LINK);if(v==G973_POST_HCE)regs[0x30/4]=8;return 1;}
static void setup(struct g973_native_start *s,struct g973_native_platform *p,struct g973f_dma_limits *l,PORT_CONFIGURATION_INFORMATION *cfg){memset(s,0,sizeof *s);memset(memory,0xa5,sizeof memory);memset(regs,0,sizeof regs);live=irq=1;alloc_fail=0;irql=barrier=reads=writes=allocs=maps=cmds=0;regs[0]=0x100001f;regs[2]=0x210;*cfg=(PORT_CONFIGURATION_INFORMATION){1,0};*p=(struct g973_native_platform){&live,owns,phase,irq_ready};*l=(struct g973f_dma_limits){0x100000,0x200000,7};}
static NTSTATUS prepare(struct g973_native_start *s,PORT_CONFIGURATION_INFORMATION *c,struct g973_native_platform *p,struct g973f_dma_limits *l){return G973fNativePrepare(s,&live,c,(PUCHAR)regs,sizeof regs,p,l);}
static void until_uic(struct g973_native_start *s){assert(G973fNativeStartLink(s,0)==0);for(uint64_t ms=0;ms<5;ms++)assert(G973fNativePollLink(s,ms)==0);assert(cmds==1&&s->link.state==G973_UIC_WAIT);}
static void finish_link(struct g973_native_start *s){regs[0x20/4]=0x400;regs[0x30/4]=0xf;assert(G973fNativePollLink(s,5)==0);assert(G973fNativePollLink(s,6)==0);assert(G973fNativePollLink(s,7)==1&&s->state==G973_NATIVE_LINK_READY);}
int main(void){struct g973_native_start s;struct g973_native_platform p;struct g973f_dma_limits l;PORT_CONFIGURATION_INFORMATION cfg;unsigned n=0;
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
