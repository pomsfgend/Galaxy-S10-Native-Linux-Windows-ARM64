/* SPDX-License-Identifier: GPL-2.0-or-later */
#include "gic_observation_core.h"
int g973_gic_decode(const struct g973_gic_readback *v,struct g973_gic_observation *out) {
    if (!v || !out || v->iid1!=v->iid2 || (v->iid1&0xff0fffu)!=0x02043bu || v->affinity1!=v->affinity2) return 0;
    if (!(v->affinity1<=5 || v->affinity1==0x100 || v->affinity1==0x101)) return 0;
    unsigned int mask=0,actual=0,position=0;
    for (unsigned i=0;i<8;i++) {
        unsigned int word=v->bank1[i];if (word!=v->bank2[i]) return 0;
        for (unsigned j=0;j<4;j++) {
            unsigned int b=(word>>(8*j))&255u;
            if(!b)continue;
            if((b&(b-1)) || (mask&&mask!=b))return 0;
            if(!mask)actual=word;
            mask=b;
        }
    }
    if(!mask)return 0;
    for(unsigned int x=mask;x>1;x>>=1)position++;
    struct g973_gic_observation result={v->affinity1,position,actual};*out=result;return 1;
}
