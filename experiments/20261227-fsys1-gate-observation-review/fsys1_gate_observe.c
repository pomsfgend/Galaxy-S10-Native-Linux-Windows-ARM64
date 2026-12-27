/* SPDX-License-Identifier: GPL-2.0-only */
#include "fsys1_gate_observe.h"
/* Exact cf43 Samsung clock driver and U-Boot dec4927 agree on the three
 * ordinary CMU leaf register identities. Linux auto-mode uses a separate
 * debug-state register bank; merely observing it is NOT power readiness. */
static const ULONG manual[3]={0x2094u,0x2098u,0x209cu};
NTSTATUS Fsys1ObserveGateWords(ULONG mode,ULONG length,FSYS1_READ_WORD read,PVOID context,FSYS1_GATE_OBSERVATION*out){
    ULONG active=0,word,off;NTSTATUS st;
    if(!out)return STATUS_INVALID_PARAMETER;
    out->observedMask=0;out->activeMask=0;
    if(!read||length!=0x10000u)return STATUS_INVALID_PARAMETER;
    if(mode!=FSYS1_MANUAL&&mode!=FSYS1_AUTO)return STATUS_INVALID_DEVICE_STATE;
    for(ULONG i=0;i<3;++i){
        off=manual[i]+(mode==FSYS1_AUTO?0x4000u:0u);
        if(off>length-sizeof(ULONG))return STATUS_INVALID_PARAMETER;
        st=read(context,off,&word);if(st!=STATUS_SUCCESS)return st;
        if(mode==FSYS1_AUTO?((word&0x70u)!=0x30u):((word&(1u<<21))!=0))active|=1u<<i;
    }
    out->activeMask=active;out->observedMask=7u;return STATUS_SUCCESS;
}
#ifdef _KERNEL_MODE
static NTSTATUS ReadMappedWord(PVOID context,ULONG offset,ULONG *word){
    const volatile ULONG *mapping=(const volatile ULONG*)context;
    *word=READ_REGISTER_ULONG((volatile ULONG*)(mapping+offset/sizeof(ULONG)));
    return STATUS_SUCCESS;
}
NTSTATUS Fsys1ObserveOwnedMappedGates(const CM_PARTIAL_RESOURCE_DESCRIPTOR*raw,const CM_PARTIAL_RESOURCE_DESCRIPTOR*translated,const volatile ULONG*mapped,ULONG mode,FSYS1_GATE_OBSERVATION*out){
    if(!out)return STATUS_INVALID_PARAMETER;
    out->observedMask=0;out->activeMask=0;
    if(!raw||!translated||!mapped||raw->Type!=CmResourceTypeMemory||translated->Type!=CmResourceTypeMemory||raw->u.Memory.Start.QuadPart!=0x13c00000LL||raw->u.Memory.Length!=0x10000u||translated->u.Memory.Length!=0x10000u||((ULONG_PTR)mapped%sizeof(ULONG)))return STATUS_INVALID_PARAMETER;
    return Fsys1ObserveGateWords(mode,translated->u.Memory.Length,ReadMappedWord,(PVOID)mapped,out);
}
#endif
