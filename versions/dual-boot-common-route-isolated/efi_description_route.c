/* SPDX-License-Identifier: GPL-2.0-or-later */
/* Isolated exact U-Boot dec4927 ABI consumer. No registration/dispatch callsite.
 * Call only after ordinary EFI initialization and correct per-OS publisher
 * prepared and retained the validated memory. Never bypass image validation. */
#include <efi_loader.h>
#include <efi_api.h>
#include "description_route.h"
static const efi_guid_t route_acpi_guid = EFI_ACPI_TABLE_GUID;
static int uboot_read(void *ctx,struct route_pair *pair)
{
    efi_uintn_t i;
    (void)ctx;pair->fdt=NULL;pair->acpi=NULL;
    for(i=0;i<systab.nr_tables;i++) {
        struct efi_configuration_table *t=&systab.tables[i];
        if(!guidcmp(&t->guid,&efi_guid_fdt)) {
            if(pair->fdt||!t->table)return -1;
            pair->fdt=t->table;
        } else if(!guidcmp(&t->guid,&route_acpi_guid)) {
            if(pair->acpi||!t->table)return -1;
            pair->acpi=t->table;
        }
    }
    return 0;
}
static int uboot_set(void *ctx,enum route_kind kind,void *pointer)
{
    const efi_guid_t *guid=kind==ROUTE_FDT?&efi_guid_fdt:&route_acpi_guid;
    (void)ctx;
    return efi_install_configuration_table(guid,pointer)==EFI_SUCCESS?0:-1;
}
enum route_result efi_select_owned_platform_description(enum route_choice choice,struct route_pair prepared)
{
    static const struct route_ops ops={.read=uboot_read,.set=uboot_set};
    return route_select(choice,prepared,&ops,NULL);
}
