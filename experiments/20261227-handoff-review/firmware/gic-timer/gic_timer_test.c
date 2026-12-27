/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "gic_timer_witness.h"
#include <assert.h>
#include <stdio.h>
int main(void){struct g973_timer_sample s={26000000,26000000,26000000,26000000,1,2},v;unsigned n=0;
#define T(c) do{assert(c);n++;}while(0)
T(g973_timer_witness_valid(&s));T(!g973_timer_witness_valid(NULL));v=s;v.dt_hz=0;T(!g973_timer_witness_valid(&v));v=s;v.uboot_hz=24000000;T(!g973_timer_witness_valid(&v));v=s;v.cntfrq_before=v.cntfrq_after=0;T(!g973_timer_witness_valid(&v));v=s;v.cntfrq_before=v.cntfrq_after=24000000;T(!g973_timer_witness_valid(&v));v=s;v.cntfrq_after=0;T(!g973_timer_witness_valid(&v));v=s;v.count_after=v.count_before;T(!g973_timer_witness_valid(&v));v=s;v.count_after=0;T(!g973_timer_witness_valid(&v));printf("%u actual timer witness model tests PASS\n",n);return 0;}
