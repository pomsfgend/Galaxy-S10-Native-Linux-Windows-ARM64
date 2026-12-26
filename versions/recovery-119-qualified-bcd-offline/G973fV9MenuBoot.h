#ifndef G973F_V9_MENU_BOOT_H
#define G973F_V9_MENU_BOOT_H
#include <Uefi.h>
EFI_STATUS G973fV9MenuBoot(BOOLEAN ExplicitSelected);
EFI_STATUS G973fV9SemcoMenuBoot(BOOLEAN ExplicitSelected);
BOOLEAN G973fV9DescriptionClean(VOID);
#endif
