#include "charge_evidence.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 uint8_t r[8]={0x67,0x83,1,0,0,0x40,0x60,5};
 assert(g973f_charge_classify(r,255,true,false)==2);
 g973f_charge_filter f={0};assert(!g973f_charge_update(&f,2));assert(!g973f_charge_update(&f,2));assert(g973f_charge_update(&f,2)==2);
 assert(!g973f_charge_update(&f,0));assert(!g973f_charge_update(&f,2));
 assert(!g973f_charge_classify(r,0,true,false));assert(!g973f_charge_classify(r,255,true,true));
 assert(!g973f_charge_classify(r,255,false,false));
 r[0]=0x27;assert(g973f_charge_classify(r,255,true,false)==1);
 r[0]=0x6f;assert(!g973f_charge_classify(r,255,true,false));
 r[0]=0xf7;assert(!g973f_charge_classify(r,255,true,false));
 puts("CHARGE MENU PASS");
}
