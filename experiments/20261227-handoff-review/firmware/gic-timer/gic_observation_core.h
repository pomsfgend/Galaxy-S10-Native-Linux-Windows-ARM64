/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973_GIC_OBSERVATION_CORE_H
#define G973_GIC_OBSERVATION_CORE_H
/* No GIC configuration, power or platform owner claim; decode standard samples. */
struct g973_gic_readback { unsigned int iid1,iid2,bank1[8],bank2[8]; unsigned long long affinity1,affinity2; };
struct g973_gic_observation { unsigned long long affinity; unsigned int interface,banked_word; };
int g973_gic_decode(const struct g973_gic_readback *in,struct g973_gic_observation *out);
#endif
