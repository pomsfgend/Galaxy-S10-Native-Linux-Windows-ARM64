#include "boot_reason.h"
#include <assert.h>
#include <stdio.h>
#define CHECK(x) g973f_charger_bootarg(x,sizeof(x),true)
int main(void){
 assert(CHECK("console=none lpcharge=1"));
 assert(CHECK("androidboot.mode=charger console=tty0"));
 assert(!CHECK("prefixlpcharge=1"));
 assert(!CHECK("lpcharge=10"));
 assert(!CHECK("androidboot.mode=charger-test"));
 assert(!g973f_charger_bootarg("lpcharge=1",10,false));
 assert(!g973f_charger_bootarg("lpcharge=1",10,true)); /* truncated buffer */
 puts("BOOT REASON PASS");
}
