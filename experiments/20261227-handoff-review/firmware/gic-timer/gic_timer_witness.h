/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973_TIMER_WITNESS_H
#define G973_TIMER_WITNESS_H
struct g973_timer_sample { unsigned long long dt_hz,uboot_hz,cntfrq_before,cntfrq_after,count_before,count_after; };
int g973_timer_witness_valid(const struct g973_timer_sample *s);
#endif
