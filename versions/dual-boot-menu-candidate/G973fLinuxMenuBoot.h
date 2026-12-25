#ifndef G973F_LINUX_MENU_BOOT_H
#define G973F_LINUX_MENU_BOOT_H
#include "G973fWindowsMenuBoot.h"
/* Approved self-contained EFI UKI under standard EFI\Linux namespace.
 * Actual DTB/initrd/cmdline are supplied by the accepted UKI, not injected here.
 */
EFI_STATUS G973fBootSelectedLinux(BOOLEAN ExplicitSelected,CONST G973F_BOOT_VOLUME_ID *EspId,
 CONST G973F_BOOT_VOLUME_ID *RootId,CONST EFI_GUID *RootType,CONST CHAR16 *UkiPath);
EFI_STATUS G973fLinuxMenuBoot(BOOLEAN ExplicitSelected);
#endif
