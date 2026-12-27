/* SPDX-License-Identifier: BSD-2-Clause; host-only fixture. */
#include "g973f_cold_hci_wdk.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
static ULONG regs[0x200/4]; static unsigned reads,change;static const unsigned offsets[]={0,8,0x20,0x24,0x30,0x34,0x58,0x60,0x78,0x80};
ULONG StorPortReadRegisterUlong(PVOID a,PULONG reg){ assert(a&&reads<20&&reg==&regs[offsets[reads%10]/4]);unsigned seq=reads++;if(change&&seq==18)return 1;return *reg;}
static void reset(void){memset(regs,0,sizeof regs);regs[0]=0x100001f;regs[2]=0x210;reads=change=0;}
int main(void){int adapter=1;PUCHAR base=(PUCHAR)regs;struct g973f_hci_snapshot s={0};unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
reset();T(G973fObserveColdHci(NULL,base,sizeof regs,1,&s)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,NULL,sizeof regs,1,&s)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,base,sizeof regs,0,&s)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,base,0x100,1,&s)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,base+1,sizeof regs,1,&s)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,base,sizeof regs,1,NULL)==STATUS_INVALID_PARAMETER && reads==0);
T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_SUCCESS && reads==20&&s.version==0x210);
reset();change=1;struct g973f_hci_snapshot prev=s;T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==20&&memcmp(&s,&prev,sizeof s)==0);
reset();regs[0]=0;T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==20);
reset();regs[0x34/4]=1;T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==20);
reset();regs[0x78/4]=1;T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==20);
reset();regs[0x20/4]=0x10000;T(G973fObserveColdHci(&adapter,base,sizeof regs,1,&s)==STATUS_DEVICE_CONFIGURATION_ERROR&&reads==20);
printf("%u actual cold HCI WDK-wrapper fixture tests PASS\n",n);return 0;}
