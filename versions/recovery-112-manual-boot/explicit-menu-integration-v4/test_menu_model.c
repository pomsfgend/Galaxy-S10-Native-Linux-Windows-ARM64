#include "candidate/settings_menu.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 sm_state s;sm_init(&s,false);assert(s.selected==SM_CONTINUE_LINE&&!sm_step(&s,SM_NO_KEY,90000));
 assert(sm_step(&s,SM_UP,0)&&s.selected==SM_WINDOWS_LINE);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_WINDOWS&&!s.recovery_confirm&&s.action==SM_RUNNING);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_MAIN&&s.action==SM_RUNNING);
 assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_WINDOWS);assert(sm_step(&s,SM_ESCAPE,0)&&s.screen==SM_MAIN);
 assert(sm_step(&s,SM_ENTER,0));assert(sm_step(&s,SM_DOWN,0)&&s.recovery_confirm);assert(sm_step(&s,SM_ENTER,0)&&s.action==SM_WINDOWS_BOOT);
 sm_init(&s,false);assert(sm_step(&s,SM_ENTER,0)&&s.action==SM_CONTINUE);
 sm_init(&s,false);s.selected=SM_RECOVERY_LINE;assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_RECOVERY);assert(sm_step(&s,SM_UP,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_RECOVERY);
 sm_init(&s,false);s.selected=SM_REBOOT_LINE;assert(sm_step(&s,SM_ENTER,0)&&s.screen==SM_CONFIRM_NORMAL_REBOOT);assert(sm_step(&s,SM_UP,0)&&sm_step(&s,SM_ENTER,0)&&s.action==SM_NORMAL_REBOOT);
 puts("PASS: separate Windows selection, default cancel/repeated Enter, Escape, explicit confirmation; diagnostics/recovery/reboot unchanged");
}
