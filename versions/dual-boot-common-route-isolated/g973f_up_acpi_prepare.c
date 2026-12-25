/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Disabled source candidate. No actual current Exynos U-Boot GIC owner exists.
 * Do not pass synthetic identity or automatically call from board init. */
#include <efi_loader.h>
#include <efi_api.h>
#include <mapmem.h>
#include <acpi/acpi_table.h>
#include "g973f_up_acpi_builder.h"
#include "g973f_up_dsdt_data.h"
#include "g973f_gic_owner_snapshot.h"
_Static_assert(EFI_PAGE_SIZE==UP_PAGE_BYTES,"EFI page size mismatch");
_Static_assert(sizeof(struct acpi_rsdp)==36,"RSDP ABI");
_Static_assert(sizeof(struct acpi_fadt)==276,"FADT ABI");
_Static_assert(sizeof(struct acpi_madt)==44,"MADT header ABI");
_Static_assert(sizeof(struct acpi_madt_gicc)==80,"GICC ABI");
_Static_assert(sizeof(struct acpi_madt_gicd)==24,"GICD ABI");
_Static_assert(sizeof(struct acpi_gtdt)==104,"GTDT ABI");
static uint64_t owned_page; /* one retained allocation; only ordinary boot-services context */
/* Caller supplies actual BSP/GIC/timer identity from existing normal owners.
 * Allocates one retained ACPI reclaim EFI page, writes only that page, and
 * returns a prepared RSDP. No configuration-table install or image launch. */
efi_status_t g973f_prepare_up_acpi(const struct up_identity *observed,void **rsdp)
{
    uint64_t address=0;
    efi_status_t status;
    void *page;
    if(!rsdp)return EFI_INVALID_PARAMETER;
    *rsdp=NULL;
    if(!up_identity_valid(observed))return EFI_NOT_READY;
    if(owned_page)return EFI_ALREADY_STARTED;
    status=efi_allocate_pages(EFI_ALLOCATE_ANY_PAGES,EFI_ACPI_RECLAIM_MEMORY,1,&address);
    if(status!=EFI_SUCCESS)return status;
    owned_page=address;
    page=(void *)(uintptr_t)address;
    /* ACPI embedded addresses must describe the actual physical allocation. */
    if(map_to_sysmem(page)!=address||up_build(page,address,observed,g973f_up_dsdt,sizeof(g973f_up_dsdt))) {
        if(efi_free_pages(address,1)==EFI_SUCCESS)owned_page=0;
        return EFI_COMPROMISED_DATA;
    }
    *rsdp=page;
    return EFI_SUCCESS;
}

/* Optional cleanup after the explicit candidate was uninstalled or never
 * published. Refuse an address not owned by this exact publisher, or a page
 * still referenced by any system configuration table. No use after EBS. */
efi_status_t g973f_discard_unpublished_up_acpi(void *rsdp)
{
    efi_uintn_t i;
    efi_status_t status;
    if(!owned_page||(uintptr_t)rsdp!=owned_page)return EFI_INVALID_PARAMETER;
    for(i=0;i<systab.nr_tables;i++) {
        uint64_t p=(uintptr_t)systab.tables[i].table;
        if(p>=owned_page&&p-owned_page<UP_PAGE_BYTES)return EFI_ACCESS_DENIED;
    }
    status=efi_free_pages(owned_page,1);
    if(status==EFI_SUCCESS)owned_page=0;
    return status;
}
/* Standard provider entry: consumes only the observation already produced by
 * a genuine ordinary GIC/CPU/timer owner. No current owner/callsite exists. */
efi_status_t g973f_prepare_up_acpi_from_owner(const struct g973f_owner_observation *snapshot,void **rsdp)
{
    struct up_identity id;
    if(!rsdp)return EFI_INVALID_PARAMETER;
    *rsdp=NULL;
    if(!up_identity_from_owner(snapshot,&id))return EFI_NOT_READY;
    return g973f_prepare_up_acpi(&id,rsdp);
}