#ifndef G973F_SETTINGS_MENU_UEFI_H
#define G973F_SETTINGS_MENU_UEFI_H
#include <Uefi.h>
#include "settings_menu.h"
/* Must be called at TPL_APPLICATION after existing console/keypad setup and
 * only on explicit menu request. Current DIAG caller sets StockBootAllowed=FALSE.
 * Returns requested action; never reboots, changes a UEFI variable or touches storage.
 * Detail preference is session-only and no change is made when console unavailable.
 */
sm_action G973fSettingsMenu(IN BOOLEAN StockBootAllowed, OUT BOOLEAN *DetailedDiagnostics OPTIONAL, OUT BOOLEAN *NativeOptIn OPTIONAL, IN CONST EFI_STATUS *WindowsLastStatus OPTIONAL, IN CONST EFI_STATUS *LinuxLastStatus OPTIONAL, IN CONST EFI_STATUS *V9LastStatus OPTIONAL);
#endif
