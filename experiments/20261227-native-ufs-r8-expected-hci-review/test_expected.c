/* SPDX-License-Identifier: BSD-2-Clause; host fixture only. */
#include "g973f_cold_hci.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 struct g973f_hci_snapshot a={0x100001f,0x210,0,0,0,0,0,0,0,0},b=a;unsigned n=0;
 #define T(x) do{assert(x);++n;}while(0)
 T(g973f_hci_cold_valid_expected(&a,&b,0x210));
 T(!g973f_hci_cold_valid_expected(&a,&b,0x300));
 T(!g973f_hci_cold_valid_expected(&a,&b,0));
 T(!g973f_hci_cold_valid_expected(&a,&b,UINT32_MAX));
 a.version=b.version=0x300;T(g973f_hci_cold_valid_expected(&a,&b,0x300));T(!g973f_hci_cold_valid_expected(&a,&b,0x210));
 a.version=b.version=0xdead;T(!g973f_hci_cold_valid_expected(&a,&b,0xdead));
 a.version=b.version=0x210;b.cap^=3;b.is=1;T(!g973f_hci_cold_valid_expected(&a,&b,0x210));
 b=a;a.hce=b.hce=1;a.ie=b.ie=1;T(!g973f_hci_cold_valid_expected(&a,&b,0x210));
 a.hce=b.hce=a.ie=b.ie=0;a.cap=b.cap=UINT32_MAX;T(!g973f_hci_cold_valid_expected(&a,&b,0x210));
 a.cap=b.cap=0x100001f;a.is=b.is=UINT32_MAX;a.hcs=b.hcs=UINT32_MAX;T(!g973f_hci_cold_valid_expected(&a,&b,0x210));
 T(!g973f_hci_cold_valid_expected(0,&b,0x210));
 printf("%u expected-version multi-field assertions PASS\n",n);return 0;
}