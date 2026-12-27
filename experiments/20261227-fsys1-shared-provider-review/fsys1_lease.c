/* SPDX-License-Identifier: GPL-2.0-only */
#include "fsys1_lease.h"
static const ULONG ids[]={FSYS1_CORE,FSYS1_UNIPRO,FSYS1_FMP};
static NTSTATUS release_held(FSYS1_LEASE *l)
{
    NTSTATUS st;
    for (int i=2;i>=0;--i) {
        ULONG bit=1u<<i;
        if (!(l->Held&bit)) continue;
        st=l->Provider->Release(l->Provider->Context,ids[i]);
        /* Stop on failure: retain lower dependencies and every unreleased ref. */
        if(st!=STATUS_SUCCESS)return st;
        l->Held &= ~bit;
    }
    l->Provider=NULL;
    return STATUS_SUCCESS;
}
NTSTATUS Fsys1AcquireUfsClocks(FSYS1_LEASE *l,const FSYS1_PROVIDER *p)
{
    NTSTATUS st,undo;
    if(!l||!p||!p->Acquire||!p->Release)return STATUS_INVALID_PARAMETER;
    if(l->Provider||l->Held)return STATUS_INVALID_DEVICE_STATE;
    l->Provider=p;
    for(unsigned i=0;i<3;++i){
        st=p->Acquire(p->Context,ids[i]);
        if(st!=STATUS_SUCCESS){
            undo=release_held(l);
            /* Original acquire failure is returned; Held records any cleanup debt. */
            (void)undo;
            return st;
        }
        l->Held|=1u<<i;
    }
    return STATUS_SUCCESS;
}
NTSTATUS Fsys1ReleaseUfsClocks(FSYS1_LEASE *l)
{
    if(!l)return STATUS_INVALID_PARAMETER;
    if(!l->Provider)return l->Held?STATUS_INVALID_DEVICE_STATE:STATUS_SUCCESS;
    if(!l->Provider->Release || (l->Held&~7u))return STATUS_INVALID_DEVICE_STATE;
    return release_held(l);
}
