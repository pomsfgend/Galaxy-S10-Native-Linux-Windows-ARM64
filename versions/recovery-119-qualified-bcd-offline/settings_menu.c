#include "settings_menu.h"
#include <stddef.h>
void sm_init(sm_state*s,bool stock_boot_allowed){
 if(!s)return;
 *s=(sm_state){.screen=SM_MAIN,.action=SM_RUNNING,.details=true,.stock_boot_allowed=stock_boot_allowed};
}
static void back(sm_state*s){s->screen=SM_MAIN;s->recovery_confirm=false;}
bool sm_step(sm_state*s,sm_key key,uint32_t elapsed_ms){
 if(!s||s->action!=SM_RUNNING)return false;
 (void)elapsed_ms; /* explicit visible menu never exits on time */
 if(key==SM_NO_KEY)return false;
 if(s->screen==SM_INFO||s->screen==SM_POWER_INFO||s->screen==SM_EXTERNAL_INFO){
  if(key==SM_ESCAPE||key==SM_ENTER){back(s);return true;}
  return false;
 }
 if(s->screen==SM_CONFIRM_RECOVERY||s->screen==SM_CONFIRM_NORMAL_REBOOT||s->screen==SM_CONFIRM_WINDOWS||s->screen==SM_CONFIRM_LINUX||s->screen==SM_CONFIRM_V9||s->screen==SM_CONFIRM_V9_SEMCO){
  if(key==SM_ESCAPE){back(s);return true;}
  /* Explicit navigation to Yes is required. Repeated Enter initially cancels. */
  if(key==SM_UP||key==SM_DOWN){s->recovery_confirm=!s->recovery_confirm;return true;}
  if(key==SM_ENTER){
   if(s->recovery_confirm)s->action=s->screen==SM_CONFIRM_V9_SEMCO?SM_V9_SEMCO_BOOT:s->screen==SM_CONFIRM_V9?SM_V9_BOOT:s->screen==SM_CONFIRM_LINUX?SM_LINUX_BOOT:s->screen==SM_CONFIRM_WINDOWS?SM_WINDOWS_BOOT:(s->screen==SM_CONFIRM_RECOVERY?SM_RECOVERY:SM_NORMAL_REBOOT);
   else back(s);
   return true;
  }
  return false;
 }
 if(key==SM_ESCAPE)return false; /* explicit Continue/Exit on main screen */
 if(key==SM_UP){s->selected=(s->selected+SM_MAIN_ENTRIES-1)%SM_MAIN_ENTRIES;return true;}
 if(key==SM_DOWN){s->selected=(s->selected+1)%SM_MAIN_ENTRIES;return true;}
 if(key!=SM_ENTER)return false;
 switch(s->selected){
 case SM_CONTINUE_LINE: case SM_EXIT_LINE:s->action=SM_CONTINUE;break;
 case SM_DETAIL_LINE:s->details=!s->details;break;
 case SM_INFORMATION_LINE:s->screen=SM_INFO;break;
 case SM_POWER_LINE:s->screen=SM_POWER_INFO;break;
 case SM_EXTERNAL_LINE:s->screen=SM_EXTERNAL_INFO;break;
 case SM_BOOT_LINE:if(s->stock_boot_allowed){s->screen=SM_CONFIRM_LINUX;s->recovery_confirm=false;}else return false;break;
 case SM_V9_SEMCO_LINE:if(s->stock_boot_allowed){s->screen=SM_CONFIRM_V9_SEMCO;s->recovery_confirm=false;}else return false;break;
 case SM_V9_LINE:if(s->stock_boot_allowed){s->screen=SM_CONFIRM_V9;s->recovery_confirm=false;}else return false;break;
 case SM_WINDOWS_LINE:s->screen=SM_CONFIRM_WINDOWS;s->recovery_confirm=false;break;
 case SM_REBOOT_LINE:s->screen=SM_CONFIRM_NORMAL_REBOOT;s->recovery_confirm=false;break;
 case SM_RECOVERY_LINE:s->screen=SM_CONFIRM_RECOVERY;s->recovery_confirm=false;break;
 default:return false;
 }
 return true;
}
