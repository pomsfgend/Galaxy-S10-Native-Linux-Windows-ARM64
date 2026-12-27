/* SPDX-License-Identifier: GPL-2.0-only */
#include "fsys1_shared.h"
/* Linux exact topology: ACLK and FMP use dout_fsys1_bus; UniPro uses
 * mout_fsys1_ufs_embd_user. The parent provider chooses/manage upstream sources.
 * No write to mux/divider/PLL, CMU critical clocks, or unrelated clients here. */
static const ULONG parent_index[3]={FSYS1_BUS_DIV,FSYS1_EMBEDDED_MUX,FSYS1_BUS_DIV};
static NTSTATUS drain_unused(FSYS1_SHARED *s,ULONG p){
    NTSTATUS st;
    if(s->ParentUsers[p] || !(s->ParentHeld&(1u<<p)))return STATUS_SUCCESS;
    st=s->Backend.DropParent(s->Backend.Context,p);
    if(st==STATUS_SUCCESS)s->ParentHeld&=~(1u<<p);
    return st;
}
static NTSTATUS acquire(PVOID context,ULONG id){
    FSYS1_SHARED *s=context; ULONG i,p; NTSTATUS st;
    if(!s||!s->Initialized||id<48u||id>50u)return STATUS_INVALID_PARAMETER;
    i=id-48u;p=parent_index[i];
    if(s->LeafRefs[i]==0xffffffffu)return STATUS_INVALID_DEVICE_STATE;
    if(s->LeafRefs[i]){++s->LeafRefs[i];return STATUS_SUCCESS;}
    /* Do not reuse debt after a failed rollback: first recover explicitly. */
    if(!s->ParentUsers[p]&&(s->ParentHeld&(1u<<p)))return STATUS_INVALID_DEVICE_STATE;
    if(!s->ParentUsers[p]){
        st=s->Backend.HoldParent(s->Backend.Context,p);
        if(st!=STATUS_SUCCESS)return st;
        s->ParentHeld|=1u<<p;
    }
    st=s->Backend.HoldGate(s->Backend.Context,id,TRUE);
    if(st!=STATUS_SUCCESS){(void)drain_unused(s,p);return st;}
    s->LeafRefs[i]=1; ++s->ParentUsers[p];return STATUS_SUCCESS;
}
static NTSTATUS release(PVOID context,ULONG id){
    FSYS1_SHARED *s=context; ULONG i,p; NTSTATUS st;
    if(!s||!s->Initialized||id<48u||id>50u)return STATUS_INVALID_PARAMETER;
    i=id-48u;p=parent_index[i];if(!s->LeafRefs[i])return STATUS_INVALID_DEVICE_STATE;
    if(s->LeafRefs[i]>1){--s->LeafRefs[i];return STATUS_SUCCESS;}
    st=s->Backend.HoldGate(s->Backend.Context,id,FALSE);
    if(st!=STATUS_SUCCESS)return st;
    s->LeafRefs[i]=0;--s->ParentUsers[p];
    /* Leaf ref release committed. If parent drop fails, independently owned
     * parent cleanup debt remains in ParentHeld; stop/drain reports failure.
     * Returning a leaf error here would falsely tell the client it still owns it. */
    (void)drain_unused(s,p);return STATUS_SUCCESS;
}
NTSTATUS Fsys1SharedInit(FSYS1_SHARED *s,const FSYS1_BACKEND *b){
    if(!s||!b||!b->HoldParent||!b->DropParent||!b->HoldGate)return STATUS_INVALID_PARAMETER;
    if(s->Initialized||s->ParentHeld||s->LeafRefs[0]||s->LeafRefs[1]||s->LeafRefs[2]||s->ParentUsers[0]||s->ParentUsers[1])return STATUS_INVALID_DEVICE_STATE;
    s->Backend=*b;s->Consumer.Context=s;s->Consumer.Acquire=acquire;s->Consumer.Release=release;s->Initialized=TRUE;
    return STATUS_SUCCESS;
}
NTSTATUS Fsys1SharedDrain(FSYS1_SHARED *s){NTSTATUS st;
    if(!s||!s->Initialized)return STATUS_INVALID_PARAMETER;
    st=drain_unused(s,0);if(st!=STATUS_SUCCESS)return st;return drain_unused(s,1);
}
NTSTATUS Fsys1SharedStop(FSYS1_SHARED *s){NTSTATUS st;
    if(!s||!s->Initialized)return STATUS_INVALID_PARAMETER;
    if(s->LeafRefs[0]||s->LeafRefs[1]||s->LeafRefs[2]||s->ParentUsers[0]||s->ParentUsers[1])return STATUS_INVALID_DEVICE_STATE;
    st=Fsys1SharedDrain(s);if(st!=STATUS_SUCCESS)return st;
    s->Consumer.Context=NULL;s->Consumer.Acquire=NULL;s->Consumer.Release=NULL;
    s->Backend.Context=NULL;s->Backend.HoldParent=NULL;s->Backend.DropParent=NULL;s->Backend.HoldGate=NULL;s->Initialized=FALSE;
    return STATUS_SUCCESS;
}
