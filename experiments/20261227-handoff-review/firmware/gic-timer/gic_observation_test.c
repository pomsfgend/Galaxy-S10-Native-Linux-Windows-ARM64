/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "gic_observation_core.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void){
    struct g973_gic_readback v={.iid1=0x02043b,.iid2=0x02043b,.affinity1=0,.affinity2=0};struct g973_gic_observation o={0};unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
    T(!g973_gic_decode(&v,&o));
    for(unsigned x=0;x<8;x++){v.bank1[2]=v.bank2[2]=1u<<x;T(g973_gic_decode(&v,&o)&&o.interface==x&&o.banked_word==(1u<<x));}
    v.bank1[2]=v.bank2[2]=0x04000400;T(g973_gic_decode(&v,&o)&&o.interface==2&&o.banked_word==0x04000400);
    v.bank1[3]=v.bank2[3]=4;T(g973_gic_decode(&v,&o));v.bank1[3]=v.bank2[3]=8;T(!g973_gic_decode(&v,&o));v.bank1[3]=v.bank2[3]=0;
    v.bank1[2]=v.bank2[2]=3;T(!g973_gic_decode(&v,&o));v.bank1[2]=v.bank2[2]=4;
    v.bank2[2]=8;T(!g973_gic_decode(&v,&o));v.bank2[2]=4;
    v.iid2=0;T(!g973_gic_decode(&v,&o));v.iid2=v.iid1=0xffffffff;T(!g973_gic_decode(&v,&o));v.iid2=v.iid1=0x02043b;
    v.affinity2=1;T(!g973_gic_decode(&v,&o));v.affinity1=v.affinity2=0x102;T(!g973_gic_decode(&v,&o));v.affinity1=v.affinity2=0x101;T(g973_gic_decode(&v,&o)&&o.affinity==0x101);
    T(!g973_gic_decode(NULL,&o));T(!g973_gic_decode(&v,NULL));
    printf("%u banked GIC observation tests PASS\n",n);return 0;
}
