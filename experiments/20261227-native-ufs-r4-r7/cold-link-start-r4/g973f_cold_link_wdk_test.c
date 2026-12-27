/* SPDX-License-Identifier: BSD-2-Clause; host-only doubles */
#include "g973f_cold_link_wdk.h"
#include <assert.h>
#include <stdio.h>
static ULONG regs[0x200/4];static int calls_r,calls_w,calls_p;
ULONG StorPortReadRegisterUlong(PVOID a,PULONG reg){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));calls_r++;return *reg;}
void StorPortWriteRegisterUlong(PVOID a,PULONG reg,ULONG v){assert(a&&reg>=regs&&reg<regs+sizeof(regs)/sizeof(regs[0]));calls_w++;*reg=v;}
static int owns(void *p,uint64_t epoch){return *(int*)p&&epoch==7;}
static int phase(void *p,uint64_t epoch,enum g973_cold_phase v){assert(*(int*)p&&epoch==7&&v<=G973_POST_LINK);calls_p++;return 1;}
int main(void){int adapter=1,platform=1;struct g973_cold_wdk_binding b={&adapter,(PUCHAR)regs,sizeof regs,&platform,owns,phase};struct g973_cold_ops o;uint32_t val=0;unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
T(!G973fMakeColdHciOps(NULL,&o));T(!G973fMakeColdHciOps(&b,NULL));b.mapped_bytes=0x100;T(!G973fMakeColdHciOps(&b,&o));b.mapped_bytes=0x200;T(G973fMakeColdHciOps(&b,&o)&&calls_r==0&&calls_w==0);
T(!o.owner_current(o.context,8));T(o.owner_current(o.context,7));platform=0;T(!o.read(o.context,7,0x34,&val)&&calls_r==0);T(!o.write(o.context,7,0x34,1)&&calls_w==0);T(o.platform_phase(o.context,7,G973_PRE_HCE)==-1&&calls_p==0);platform=1;
T(!o.read(o.context,7,0x100,&val)&&calls_r==0);T(!o.read(o.context,7,0x34,NULL)&&calls_r==0);regs[0x34/4]=1;T(o.read(o.context,7,0x34,&val)&&val==1&&calls_r==1);
T(!o.write(o.context,7,0x34,2)&&calls_w==0);T(!o.write(o.context,7,0x20,0xffffffff)&&calls_w==0);T(!o.write(o.context,7,0x94,1)&&calls_w==0);T(!o.write(o.context,7,0x90,0x17)&&calls_w==0);T(!o.write(o.context,7,0x50,0x1234)&&calls_w==0);
T(o.write(o.context,7,0x34,1)&&calls_w==1);T(o.write(o.context,7,0x20,0x400)&&calls_w==2);T(o.write(o.context,7,0x90,0x16)&&calls_w==3);T(o.platform_phase(o.context,7,G973_PRE_LINK)==1&&calls_p==1);
printf("%u actual WDK cold-link adapter fixture tests PASS\n",n);return 0;}
