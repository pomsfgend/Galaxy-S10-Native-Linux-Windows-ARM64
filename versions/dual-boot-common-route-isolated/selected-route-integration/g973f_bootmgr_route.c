/* SPDX-License-Identifier: GPL-2.0-or-later */
#include <efi_loader.h>
#include "g973f_bootmgr_route.h"
extern enum route_result efi_select_owned_platform_description(enum route_choice,
 struct route_pair);
efi_status_t g973f_bootmgr_install_description(void *normal_fdt,
 efi_handle_t selected,enum route_choice choice,
 const struct g973f_bootmgr_provider *provider,struct route_pair *publication)
{
 efi_status_t ret;
 enum route_result result;
 struct route_pair ready={0};
 if(!publication)return EFI_INVALID_PARAMETER;
 publication->fdt=NULL;publication->acpi=NULL;
 /* Historical default path invokes the exact existing U-Boot FDT install. */
 if(choice==ROUTE_DEFAULT||choice==ROUTE_LINUX_CHOICE)
  return efi_install_fdt(normal_fdt);
 if(choice!=ROUTE_WINDOWS_CHOICE)return EFI_INVALID_PARAMETER;
 /* The actual ordinary selected image plus validated board owner are required.
  * A label, GUID alone, or synthetic table cannot provide that authority. */
 if(!selected||!provider||!provider->prepare_for_loaded_image||
    !provider->discard_unpublished||!provider->restore_after_return)return EFI_NOT_READY;
 ret=provider->prepare_for_loaded_image(selected,normal_fdt,&ready,provider->context);
 if(ret!=EFI_SUCCESS)return ret;
 if(!ready.fdt||!ready.acpi){
  ret=provider->discard_unpublished(ready,provider->context);
  return ret==EFI_SUCCESS?EFI_NOT_READY:EFI_DEVICE_ERROR;
 }
 result=efi_select_owned_platform_description(ROUTE_WINDOWS_CHOICE,ready);
 /* Do not free uncertain table pointers after rollback failure. */
 if(result==ROUTE_ROLLBACK_FAILED)return EFI_DEVICE_ERROR;
 if(result!=ROUTE_READY){
  ret=provider->discard_unpublished(ready,provider->context);
  return ret==EFI_SUCCESS?EFI_NOT_READY:EFI_DEVICE_ERROR;
 }
 *publication=ready;
 return EFI_SUCCESS;
}
efi_status_t g973f_bootmgr_restore_description(enum route_choice choice,
 const struct g973f_bootmgr_provider *provider,struct route_pair publication)
{
 if(choice==ROUTE_DEFAULT||choice==ROUTE_LINUX_CHOICE)return EFI_SUCCESS;
 if(choice!=ROUTE_WINDOWS_CHOICE||!provider||!provider->restore_after_return||
    !publication.fdt||!publication.acpi)return EFI_NOT_READY;
 return provider->restore_after_return(publication,provider->context);
}