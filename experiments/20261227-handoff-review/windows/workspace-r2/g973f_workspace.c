/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_workspace.h"
static const uint64_t lengths[] = {1024, 4096, 128 * 1024, G973F_UTMR_LIST_BYTES};
static const uint64_t alignments[] = {1024, 128, 4096, 1024};
int g973f_limits_valid(const struct g973f_dma_limits *l) {
    return l && l->owner_epoch && l->first && l->first < l->end && l->end <= UINT64_C(0x100000000);
}
int g973f_workspace_layout(uint64_t base, uint64_t bytes, struct g973f_layout *out) {
    struct g973f_layout result = {0};
    if (!base || !out || bytes < G973F_WORKSPACE_BYTES || bytes > UINT64_MAX - base) return 0;
    uint64_t end = base + bytes, cursor = base;
    for (unsigned i=0;i<G973F_REGION_COUNT;i++) {
        uint64_t mask = alignments[i]-1;
        if (cursor > UINT64_MAX-mask) return 0;
        cursor=(cursor+mask)&~mask;
        if (cursor > end || lengths[i] > end-cursor) return 0;
        result.region[i].address=cursor; result.region[i].bytes=lengths[i];
        cursor+=lengths[i];
    }
    *out=result; return 1;
}
int g973f_workspace_dma_valid(const struct g973f_dma_limits *l, const struct g973f_layout *p) {
    if (!g973f_limits_valid(l) || !p) return 0;
    for (unsigned i=0;i<G973F_REGION_COUNT;i++) {
        uint64_t a=p->region[i].address,n=p->region[i].bytes;
        if (!a || n!=lengths[i] || (a&(alignments[i]-1)) || a<l->first || a>=l->end || n>l->end-a) return 0;
        for (unsigned j=0;j<i;j++) {
            uint64_t b=p->region[j].address,m=p->region[j].bytes;
            if (a<b+m && b<a+n) return 0;
        }
    }
    return 1;
}
