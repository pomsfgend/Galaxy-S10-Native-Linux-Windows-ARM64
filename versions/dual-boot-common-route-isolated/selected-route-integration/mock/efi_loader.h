#ifndef MOCK_EFI_LOADER_H
#define MOCK_EFI_LOADER_H
#include <stddef.h>
typedef unsigned long efi_status_t;
typedef void *efi_handle_t;
#define EFI_SUCCESS 0UL
#define EFI_NOT_READY 1UL
#define EFI_INVALID_PARAMETER 2UL
#define EFI_DEVICE_ERROR 3UL
efi_status_t efi_install_fdt(void *fdt);
#endif