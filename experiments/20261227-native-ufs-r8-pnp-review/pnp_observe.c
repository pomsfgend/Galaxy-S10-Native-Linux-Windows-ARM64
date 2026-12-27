/* SPDX-License-Identifier: BSD-2-Clause */
/* Inspection-only WDK boundary. Not an owner, mapping, I/O, or driver entry. */
#include <ntddk.h>
#include <storport.h>
#define G973F_PNP_MAX_RANGES 16u
struct G973fPnpObservation { ULONG count; ULONG memory_count; ULONG port_count; ULONG interrupt_level; ULONG interrupt_vector; KINTERRUPT_MODE interrupt_mode; struct { ULONGLONG base; ULONG length; BOOLEAN memory; } range[G973F_PNP_MAX_RANGES]; };
/* Call from HwStorFindAdapter with actual StorPort configuration, before any
 * hardware acquisition. Output is diagnostic evidence, never authority. */
NTSTATUS G973fObserveAssignedResources(const PORT_CONFIGURATION_INFORMATION *cfg, struct G973fPnpObservation *out)
{
    ULONG i,j,n; struct G973fPnpObservation state;
    if (!out) return STATUS_INVALID_PARAMETER;
    RtlZeroMemory(out,sizeof(*out)); RtlZeroMemory(&state,sizeof(state));
    if (!cfg || cfg->Length < sizeof(*cfg) || !cfg->AccessRanges) return STATUS_INVALID_PARAMETER;
    n=cfg->NumberOfAccessRanges;
    if (!n || n>G973F_PNP_MAX_RANGES) return STATUS_INVALID_PARAMETER;
    for (i=0;i<n;++i) {
        const ACCESS_RANGE *r=&(*cfg->AccessRanges)[i];
        ULONGLONG a=(ULONGLONG)r->RangeStart.QuadPart, z=r->RangeLength;
        if (!z || a>MAXULONGLONG-z) return STATUS_INVALID_PARAMETER;
        for (j=0;j<i;++j) {
            ULONGLONG b=state.range[j].base, m=state.range[j].length;
            if ((r->RangeInMemory!=FALSE)==(state.range[j].memory!=FALSE) && a<b+m && b<a+z) return STATUS_INVALID_PARAMETER;
        }
        state.range[i].base=a; state.range[i].length=r->RangeLength; state.range[i].memory=(BOOLEAN)(r->RangeInMemory!=FALSE);
        if (r->RangeInMemory) ++state.memory_count; else ++state.port_count;
    }
    state.count=n;state.interrupt_level=cfg->BusInterruptLevel;state.interrupt_vector=cfg->BusInterruptVector;state.interrupt_mode=cfg->InterruptMode; *out=state;
    return STATUS_SUCCESS;
}
