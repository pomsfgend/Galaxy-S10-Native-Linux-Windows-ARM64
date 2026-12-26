#ifndef G973F_SETTINGS_MENU_H
#define G973F_SETTINGS_MENU_H
#include <stdbool.h>
#include <stdint.h>
typedef enum {
 SM_NO_KEY, SM_UP, SM_DOWN, SM_ENTER, SM_ESCAPE
} sm_key;
typedef enum {
 SM_RUNNING, SM_CONTINUE, SM_RECOVERY, SM_STOCK_BOOT_MANAGER, SM_NORMAL_REBOOT, SM_WINDOWS_BOOT, SM_LINUX_BOOT, SM_V9_BOOT, SM_V9_SEMCO_BOOT
} sm_action;
typedef enum {
 SM_MAIN, SM_INFO, SM_POWER_INFO, SM_EXTERNAL_INFO, SM_CONFIRM_RECOVERY, SM_CONFIRM_NORMAL_REBOOT, SM_CONFIRM_WINDOWS, SM_CONFIRM_LINUX, SM_CONFIRM_V9, SM_CONFIRM_V9_SEMCO
} sm_screen;
enum { SM_MAIN_ENTRIES=12, SM_CONTINUE_LINE=0, SM_DETAIL_LINE=1,
 SM_INFORMATION_LINE=2, SM_BOOT_LINE=3, SM_RECOVERY_LINE=4, SM_POWER_LINE=5, SM_EXTERNAL_LINE=6, SM_REBOOT_LINE=7, SM_EXIT_LINE=8, SM_WINDOWS_LINE=9, SM_V9_LINE=10, SM_V9_SEMCO_LINE=11 };
typedef struct {
 sm_screen screen; sm_action action; uint8_t selected;
 bool recovery_confirm; bool details; bool stock_boot_allowed;
} sm_state;
void sm_init(sm_state *s, bool stock_boot_allowed);
bool sm_step(sm_state *s, sm_key key, uint32_t elapsed_ms);
#endif
