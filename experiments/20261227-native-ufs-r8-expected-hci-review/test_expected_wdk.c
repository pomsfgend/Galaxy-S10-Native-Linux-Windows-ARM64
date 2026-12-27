/* SPDX-License-Identifier: BSD-2-Clause; host fixture only, no register calls. */
#include "g973f_cold_hci_wdk.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
NTSTATUS G973fObserveColdHciExpected(PVOID,PUCHAR,ULONG,uint64_t,uint32_t,struct g973f_hci_snapshot *);
static unsigned calls;static NTSTATUS result;static struct g973f_hci_snapshot next={0x100001f,0x210,0,0,0,0,0,0,0,0};
NTSTATUS G973fObserveColdHci(PVOID a,PUCHAR b,ULONG n,uint64_t e,struct g973f_hci_snapshot *o){assert(a&&b&&n&&e&&o);++calls;*o=next;return result;}
int main(void){struct g973f_hci_snapshot o=next,zero={0};int a=1;unsigned char fake[512]={0};unsigned n=0;
 #define T(x) do{assert(x);++n;}while(0)
 T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0xdead,&o)==STATUS_INVALID_PARAMETER&&calls==0&&memcmp(&o,&zero,sizeof o)==0);
 T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0x210,&o)==STATUS_SUCCESS&&calls==1&&o.version==0x210);
 T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0x300,&o)==STATUS_DEVICE_CONFIGURATION_ERROR&&calls==2&&memcmp(&o,&zero,sizeof o)==0);
 result=STATUS_DEVICE_CONFIGURATION_ERROR;o=next;T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0x210,&o)==result&&calls==3&&memcmp(&o,&zero,sizeof o)==0);
 result=STATUS_SUCCESS;next.ie=1;T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0x210,&o)==STATUS_DEVICE_CONFIGURATION_ERROR&&calls==4&&memcmp(&o,&zero,sizeof o)==0);
 next.ie=0;T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),0,0x210,&o)==STATUS_INVALID_PARAMETER&&calls==4);
 T(G973fObserveColdHciExpected(&a,fake,sizeof(fake),1,0x210,NULL)==STATUS_INVALID_PARAMETER&&calls==4);
 printf("%u expected-version delegated observer assertions PASS\n",n);return 0;}