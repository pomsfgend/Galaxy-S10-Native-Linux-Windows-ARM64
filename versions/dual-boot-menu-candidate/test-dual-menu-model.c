#include "candidate/Silicon/Silicium/SiliciumPkg/Library/BootManagerLib/settings_menu.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 sm_state s;sm_init(&s,false);assert(s.selected==SM_CONTINUE_LINE&&!sm_step(&s,SM_NO_KEY,90000));
 assert(sm_step(&s,SM_UP,0)&&s.selected==SM_LINUX_LINE);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_LINUX&&!s.recovery_confirm);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_MAIN&&s.action==SM_RUNNING);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_LINUX);assert(sm_step(&s,SM_ESCAPE,0)&&s.screen==SM_MAIN);
 assert(sm_step(&s,SM_ENTER,0)&&sm_step(&s,SM_UP,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_LINUX_BOOT);
 sm_init(&s,false);assert(sm_step(&s,SM_UP,0)&&sm_step(&s,SM_UP,0)&&s.selected==SM_WINDOWS_LINE);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_WINDOWS&&!s.recovery_confirm);assert(sm_step(&s,SM_DOWN,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_WINDOWS_BOOT);
 sm_init(&s,false);assert(sm_step(&s,SM_ENTER,0)&&s.action==SM_CONTINUE);
 sm_init(&s,false);s.selected=SM_RECOVERY_LINE;assert(sm_step(&s,SM_ENTER,0)&&sm_step(&s,SM_UP,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_RECOVERY);
 sm_init(&s,false);s.selected=SM_REBOOT_LINE;assert(sm_step(&s,SM_ENTER,0)&&sm_step(&s,SM_UP,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_NORMAL_REBOOT);
 puts("PASS: independent Linux/Windows explicit confirmation, cancel/Escape, existing diagnostics/recovery/reboot");return 0;
}
