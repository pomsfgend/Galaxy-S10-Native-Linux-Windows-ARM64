/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_workspace.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void) {
    struct g973f_layout v = {0}, x, bad; unsigned tests=0;
    #define T(c) do { assert(c); tests++; } while(0)
    struct g973f_dma_limits limits={0x100000,0x200000,1};
    T(g973f_limits_valid(&limits)); T(!g973f_limits_valid(NULL));
    struct g973f_dma_limits l=limits; l.owner_epoch=0;T(!g973f_limits_valid(&l));
    l=limits;l.first=l.end;T(!g973f_limits_valid(&l));
    l=limits;l.end=UINT64_C(0x100000001);T(!g973f_limits_valid(&l));
    T(g973f_workspace_layout(0x100001,G973F_WORKSPACE_BYTES,&v));
    T(v.region[0].address%1024==0&&v.region[1].address%128==0&&v.region[2].address%4096==0);
    T(v.region[2].address+v.region[2].bytes<=0x100001+G973F_WORKSPACE_BYTES);
    T(g973f_workspace_dma_valid(&limits,&v));
    x=v;T(!g973f_workspace_layout(0,G973F_WORKSPACE_BYTES,&x)&&memcmp(&x,&v,sizeof x)==0);
    T(!g973f_workspace_layout(0x100001,G973F_WORKSPACE_BYTES-1,&x));
    T(!g973f_workspace_layout(UINT64_MAX-8,G973F_WORKSPACE_BYTES,&x));
    T(!g973f_workspace_layout(0x100001,G973F_WORKSPACE_BYTES,NULL));
    bad=v;bad.region[0].address=0;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[0].address++;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[1].bytes--;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[2].address=limits.end-4096;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[1].address=v.region[0].address;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[0].address=UINT64_MAX-1023;T(!g973f_workspace_dma_valid(&limits,&bad));
    l=limits;l.first=v.region[0].address;l.end=v.region[G973F_UTMR_REGION].address+v.region[G973F_UTMR_REGION].bytes;T(g973f_workspace_dma_valid(&l,&v));
    l.end--;T(!g973f_workspace_dma_valid(&l,&v));
    T(!g973f_workspace_dma_valid(NULL,&v)); T(!g973f_workspace_dma_valid(&limits,NULL));
    T(v.region[G973F_UTMR_REGION].bytes==G973F_UTMR_LIST_BYTES && v.region[G973F_UTMR_REGION].address%1024==0);
    bad=v;bad.region[G973F_UTMR_REGION].bytes--;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[G973F_UTMR_REGION].address++;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[G973F_UTMR_REGION].address=v.region[0].address;T(!g973f_workspace_dma_valid(&limits,&bad));
    bad=v;bad.region[G973F_UTMR_REGION].address=limits.end;T(!g973f_workspace_dma_valid(&limits,&bad));
    for (unsigned i=0;i<4096;i++) { assert(g973f_workspace_layout(0x100000+i,G973F_WORKSPACE_BYTES,&x)); assert(g973f_workspace_dma_valid(&limits,&x)); }
    printf("%u native workspace tests PASS + 4096/4096 alignment offsets\n",tests); return 0;
}
