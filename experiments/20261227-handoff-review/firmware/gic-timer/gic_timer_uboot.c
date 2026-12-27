/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <dm.h>
#include <dm/read.h>
#include <dm/ofnode.h>
#include <time.h>
#include <asm/system.h>
#include <linux/errno.h>
#include "gic_timer_witness.h"
/* Actual CNTFRQ observation, not the software fallback. Never write CNTFRQ
 * or modify exception level; if Samsung left it invalid, refuse this witness. */
static unsigned long long architectural_cntfrq(void){unsigned long long rate; asm volatile("mrs %0, cntfrq_el0":"=r"(rate));return rate;}
int g973_timer_read_witness(struct g973_timer_sample *out){
    const char *compat="arm,armv8-timer";
    struct g973_timer_sample s={0};u32 rate=0;
    ofnode node=ofnode_by_compatible(ofnode_null(),compat);
    if(!out||!of_machine_is_compatible("samsung,beyond1lte")||!ofnode_valid(node)||!ofnode_is_enabled(node)||ofnode_valid(ofnode_by_compatible(node,compat))||ofnode_read_u32(node,"clock-frequency",&rate))return -ENODEV;
    s.dt_hz=rate;s.uboot_hz=get_tbclk();s.cntfrq_before=architectural_cntfrq();s.count_before=get_ticks();
    for (unsigned i=0;i<32;i++) { s.count_after=get_ticks();if(s.count_after>s.count_before)break; }
    s.cntfrq_after=architectural_cntfrq();
    if(!g973_timer_witness_valid(&s))return -EAGAIN;
    *out=s;return 0;
}
