#ifndef G973F_LINUX_MENU_BOOT_H
#define G973F_LINUX_MENU_BOOT_H
#include <Uefi.h>
EFI_STATUS G973fLinuxMenuBoot(BOOLEAN ExplicitSelected);
BOOLEAN G973fLinuxDescriptionClean(VOID);
EFI_STATUS G973fResolveExactLinuxEsp(OUT EFI_HANDLE *Esp);
#endif
