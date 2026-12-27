/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_cold_hci.h"
#include <assert.h>
#include <stdio.h>
int main(void){
    unsigned n=0; struct g973f_hci_snapshot a={0x100001f,0x210,0,0,0,0,0,0,0,0},b=a;
    #define T(c) do{assert(c);n++;}while(0)
    T(g973f_hci_cold_valid(&a,&b));T(!g973f_hci_cold_valid(NULL,&b));T(!g973f_hci_cold_valid(&a,NULL));
    b=a;b.cap=0;T(!g973f_hci_cold_valid(&a,&b));b.cap=0xffffffff;T(!g973f_hci_cold_valid(&a,&b));b=a;b.cap++;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.version=0;T(!g973f_hci_cold_valid(&a,&b));b=a;b.version=0x300;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.ie=1;T(!g973f_hci_cold_valid(&a,&b));b=a;b.hce=1;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.utr_db=1;T(!g973f_hci_cold_valid(&a,&b));b=a;b.utr_run=1;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.utmr_db=1;T(!g973f_hci_cold_valid(&a,&b));b=a;b.utmr_run=1;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.is=0x800;T(!g973f_hci_cold_valid(&a,&b));b=a;b.is=4;T(!g973f_hci_cold_valid(&a,&b));b=a;b.is=0xffffffff;T(!g973f_hci_cold_valid(&a,&b));
    b=a;b.hcs=0x10;T(!g973f_hci_cold_valid(&a,&b));b.hcs=0x20;T(!g973f_hci_cold_valid(&a,&b));b.hcs=0xffffffff;T(!g973f_hci_cold_valid(&a,&b));b=a;b.hcs=1;T(!g973f_hci_cold_valid(&a,&b));
    struct g973f_hci_snapshot zero={0};T(!g973f_hci_cold_valid(&zero,&zero));
    printf("%u cold HCI snapshot tests PASS\n",n);return 0;
}
