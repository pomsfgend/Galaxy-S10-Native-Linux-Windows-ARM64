/* SPDX-License-Identifier: BSD-2-Clause */
/* Compile/link review only. No driver entry or activation path. */
#include <ntddk.h>
#include <storport.h>
#define G973F_PNP_MAX_RANGES 16u
struct G973fPnpObservation { ULONG count; ULONG memory_count; ULONG port_count; ULONG interrupt_level; ULONG interrupt_vector; KINTERRUPT_MODE interrupt_mode; struct { ULONGLONG base; ULONG length; BOOLEAN memory; } range[G973F_PNP_MAX_RANGES]; };
NTSTATUS G973fObserveAssignedResources(const PORT_CONFIGURATION_INFORMATION *, struct G973fPnpObservation *);
/* Review contract: called only within a genuine HwStorFindAdapter, using that
 * adapter's StorPort-assigned configuration. No mapped pointer escapes; no
 * register access. This only tests ordinary mapping availability and cannot
 * establish platform power, device readiness or a storage owner. */
NTSTATUS G973fReviewHciMappingInFindAdapter(PVOID adapter, PPORT_CONFIGURATION_INFORMATION cfg)
{
    struct G973fPnpObservation obs;
    ULONG i, found=MAXULONG;
    PVOID mapped;
    NTSTATUS st;
    if (!adapter || !cfg) return STATUS_INVALID_PARAMETER;
    st=G973fObserveAssignedResources(cfg,&obs);
    if (!NT_SUCCESS(st)) return st;
    if (obs.memory_count!=5 || obs.port_count!=0) return STATUS_DEVICE_CONFIGURATION_ERROR;
    for (i=0;i<obs.count;++i) {
        /* Identity check against exact disabled G973F ACPI HCI descriptor;
         * address passed to StorPort is exclusively the assigned resource. */
        if (obs.range[i].memory && obs.range[i].base==0x13d60000ULL && obs.range[i].length==0x200u) {
            if (found!=MAXULONG) return STATUS_DEVICE_CONFIGURATION_ERROR;
            found=i;
        }
    }
    if (found==MAXULONG) return STATUS_DEVICE_CONFIGURATION_ERROR;
    /* The other four ranges, including the protector, are not mapped. */
    const ACCESS_RANGE *range=&(*cfg->AccessRanges)[found];
    mapped=StorPortGetDeviceBase(adapter,cfg->AdapterInterfaceType,cfg->SystemIoBusNumber,range->RangeStart,range->RangeLength,FALSE);
    if (!mapped) return STATUS_INSUFFICIENT_RESOURCES;
    /* FreeDeviceBase is allowed in FindAdapter; never move this to StopAdapter. */
    StorPortFreeDeviceBase(adapter,mapped);
    return STATUS_SUCCESS;
}
