/* SPDX-License-Identifier: BSD-2-Clause */
#include "g973f_workspace_wdk.h"
NTSTATUS G973fPrepareOsOwnedWorkspace(PVOID adapter, PPORT_CONFIGURATION_INFORMATION config, const struct g973f_dma_limits *limits, struct g973f_wdk_workspace *state) {
    struct g973f_layout virtual_layout = {0}, physical_layout = {0};
    if (!adapter || !config || !state || state->allocation || !g973f_limits_valid(limits)) return STATUS_INVALID_PARAMETER;
    if (!config->Dma32BitAddresses || config->Dma64BitAddresses) return STATUS_NOT_SUPPORTED;
    /* The allocation is owned by StorPort and is not borrowed from firmware. */
    PVOID allocation = StorPortGetUncachedExtension(adapter, config, (ULONG)G973F_WORKSPACE_BYTES);
    if (!allocation) return STATUS_INSUFFICIENT_RESOURCES;
    /* Record allocation even if validation fails: no second allocation attempt
     * on this device extension; the port owns cleanup. No DMA programmed. */
    state->allocation = allocation;
    if (!g973f_workspace_layout((uint64_t)(ULONG_PTR)allocation, G973F_WORKSPACE_BYTES, &virtual_layout)) return STATUS_DATA_ERROR;
    for (unsigned i=0;i<G973F_REGION_COUNT;i++) {
        ULONG length=(ULONG)virtual_layout.region[i].bytes;
        STOR_PHYSICAL_ADDRESS addr=StorPortGetPhysicalAddress(adapter, NULL, (PVOID)(ULONG_PTR)virtual_layout.region[i].address, &length);
        if (addr.QuadPart<=0 || length<virtual_layout.region[i].bytes) return STATUS_DEVICE_CONFIGURATION_ERROR;
        physical_layout.region[i].address=(uint64_t)addr.QuadPart;
        physical_layout.region[i].bytes=virtual_layout.region[i].bytes;
    }
    if (!g973f_workspace_dma_valid(limits, &physical_layout)) return STATUS_DEVICE_CONFIGURATION_ERROR;
    state->va=virtual_layout; state->dma=physical_layout;state->owner_epoch=limits->owner_epoch;
    return STATUS_SUCCESS;
}
