#ifndef G973F_MANUAL_WINDOWS_BOOT_H
#define G973F_MANUAL_WINDOWS_BOOT_H
#include <Uefi.h>
// Caller supplies an existing BDS selection and expected GPT identities.
typedef struct { EFI_GUID PartitionId; EFI_LBA First; EFI_LBA Last; UINT32 PartitionNumber; } G973F_BOOT_VOLUME_ID;
EFI_STATUS G973fManualWindowsBoot(BOOLEAN ExplicitSelected, UINT16 OptionNumber,
   EFI_HANDLE Esp, EFI_HANDLE Windows, CONST G973F_BOOT_VOLUME_ID *EspId,
   CONST G973F_BOOT_VOLUME_ID *WindowsId);
#endif
