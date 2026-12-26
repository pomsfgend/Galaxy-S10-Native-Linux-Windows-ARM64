/* SPDX-License-Identifier: GPL-2.0-or-later */
#ifndef G973F_BOOTMGR_ROUTE_H
#define G973F_BOOTMGR_ROUTE_H
#include <efi_loader.h>
#include "description_route.h"
/*
 * Source-only contract. A real, independently validated board provider must
 * bind the explicit request to the actual selected loaded image, reserve
 * platform memory using normal firmware ownership, and own both retained
 * descriptors. No provider is registered by this patch.
 */
struct g973f_bootmgr_provider {
 efi_status_t (*prepare_for_loaded_image)(efi_handle_t selected, void *normal_fdt,
                                        struct route_pair *prepared,void *context);
 efi_status_t (*discard_unpublished)(struct route_pair prepared,void *context);
 efi_status_t (*restore_after_return)(struct route_pair prepared,void *context);
 void *context;
};
efi_status_t g973f_bootmgr_install_description(void *normal_fdt,
 efi_handle_t selected,enum route_choice choice,
 const struct g973f_bootmgr_provider *provider,struct route_pair *publication);
efi_status_t g973f_bootmgr_restore_description(enum route_choice choice,
 const struct g973f_bootmgr_provider *provider,struct route_pair publication);
#endif