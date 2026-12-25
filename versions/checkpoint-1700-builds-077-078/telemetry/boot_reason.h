#ifndef G973F_POWER_BOOT_REASON_H
#define G973F_POWER_BOOT_REASON_H
#include <stdbool.h>
#include <stddef.h>
/* Recognize stock Samsung charge-only boot arguments, only after firmware
 * validated the incoming FDT/bootarg buffer. This is not a batteryless test. */
bool g973f_charger_bootarg(const char*,size_t,bool);
#endif
