#ifndef G973F_MANUAL_WINDOWS_BOOT_H
#define G973F_MANUAL_WINDOWS_BOOT_H
#include <Uefi.h>
// Caller must be the normal BDS menu with genuine active volume ownership.
// This callback is an integration dependency, NOT a proof of native ownership.
typedef EFI_STATUS (EFIAPI *G973F_NORMAL_OWNER_READY)(EFI_HANDLE Esp, EFI_HANDLE Windows);
typedef struct { EFI_GUID PartitionId; EFI_LBA First; EFI_LBA Last; } G973F_BOOT_VOLUME_ID;
EFI_STATUS G973fManualWindowsBoot(BOOLEAN ExplicitSelected, UINT16 OptionNumber,
   EFI_HANDLE Esp, EFI_HANDLE Windows, CONST G973F_BOOT_VOLUME_ID *EspId,
   CONST G973F_BOOT_VOLUME_ID *WindowsId, G973F_NORMAL_OWNER_READY OwnerReady);
#endif
