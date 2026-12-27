/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "gic_timer_witness.h"
int g973_timer_witness_valid(const struct g973_timer_sample *s){
    return s && s->dt_hz==26000000ULL && s->uboot_hz==s->dt_hz && s->cntfrq_before==s->dt_hz && s->cntfrq_after==s->cntfrq_before && s->count_after>s->count_before;
}
