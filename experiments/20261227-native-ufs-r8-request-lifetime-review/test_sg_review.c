/* SPDX-License-Identifier: BSD-2-Clause */
#include "sg_review.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 struct g973f_sg_review s; struct g973f_sg_summary o={9,9,9}; unsigned n=0;
 #define T(x) do{assert(x);++n;}while(0)
 T(!g973f_sg_begin(0,4096,65536,16));T(!g973f_sg_begin(&s,0,65536,16));T(!g973f_sg_begin(&s,65537,65536,16));T(!g973f_sg_begin(&s,1,65536,65));
 T(g973f_sg_begin(&s,4096,65536,16));T(g973f_sg_add(&s,0,4096));T(g973f_sg_end(&s,&o)&&o.count==1&&o.total==4096&&o.max_segment==4096);T(!g973f_sg_end(&s,&o)&&o.count==0);
 T(g973f_sg_begin(&s,4096,65536,16));T(g973f_sg_add(&s,0x1000,2048));T(g973f_sg_add(&s,0x3000,2048));T(g973f_sg_end(&s,&o)&&o.count==2&&o.total==4096&&o.max_segment==2048);
 T(g973f_sg_begin(&s,4096,65536,16));T(!g973f_sg_add(&s,0x1000,0));T(!g973f_sg_end(&s,&o)&&o.total==0);
 T(g973f_sg_begin(&s,4096,65536,16));T(!g973f_sg_add(&s,UINT64_MAX,2));T(!g973f_sg_end(&s,&o));
 T(g973f_sg_begin(&s,4096,65536,16));T(!g973f_sg_add(&s,0x1000,4097));T(!g973f_sg_end(&s,&o));
 T(g973f_sg_begin(&s,4096,65536,1));T(g973f_sg_add(&s,0x1000,2048));T(!g973f_sg_add(&s,0x2000,2048));T(!g973f_sg_end(&s,&o));
 T(g973f_sg_begin(&s,4096,65536,16));T(g973f_sg_add(&s,0x1000,2048));T(!g973f_sg_end(&s,&o)&&o.total==0);T(!g973f_sg_add(&s,0x3000,2048));
 T(g973f_sg_begin(&s,1,65536,16));T(g973f_sg_add(&s,UINT64_MAX,1));T(g973f_sg_end(&s,&o)&&o.total==1);
 printf("%u assertions PASS, no hardware or DDI exercised\n",n);return 0;
}