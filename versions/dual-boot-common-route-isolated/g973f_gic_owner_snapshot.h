/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973F_GIC_OWNER_SNAPSHOT_H
#define G973F_GIC_OWNER_SNAPSHOT_H
#include "g973f_up_acpi_builder.h"
/* No hardware reader. Mirrors only the portable validation concept of the
 * prior Mu GicV2BootCpuTarget helper: existing banked target observation from
 * a real normal GIC owner, not a DT sequence number or inferred AP startup. */
struct g973f_owner_observation {
    unsigned long long mpidr_affinity;
    unsigned int banked_word; /* existing ordinary owner observation only */
    unsigned int timer_hz;
    unsigned long long gicd,gicc,gich,gicv;
};
static inline int up_identity_from_owner(const struct g973f_owner_observation *s,struct up_identity *out)
{
    unsigned int mask=0;
    if(!out)return 0;
    *out=(struct up_identity){0};
    if(!s)return 0;
    for(unsigned int i=0;i<4;i++){
        unsigned int lane=(s->banked_word>>(8*i))&255;
        if(!lane)continue;
        if((lane&(lane-1))||(mask&&mask!=lane))return 0;
        mask=lane;
    }
    struct up_identity v={s->mpidr_affinity,mask,s->timer_hz,s->gicd,s->gicc,s->gich,s->gicv};
    if(!up_identity_valid(&v))return 0;
    *out=v;
    return 1;
}
#endif
