#include <stdio.h>
#include <assert.h>
#include "g973f_bootmgr_route.h"
static int fdt_calls,prepare_calls,route_calls,restore_calls,discard_calls;
static efi_status_t fdt_rc,prepare_rc,restore_rc,discard_rc;
static enum route_result route_rc;
static struct route_pair offered;
static int fdt,acpi,image;
efi_status_t efi_install_fdt(void *p){assert(p==&fdt);fdt_calls++;return fdt_rc;}
enum route_result efi_select_owned_platform_description(enum route_choice choice,struct route_pair p){
 assert(choice==ROUTE_WINDOWS_CHOICE&&p.fdt==&fdt&&p.acpi==&acpi);route_calls++;return route_rc;
}
static efi_status_t prepare(efi_handle_t h,void *p,struct route_pair *q,void *ctx){
 assert(h==&image&&p==&fdt&&!ctx);prepare_calls++;*q=offered;return prepare_rc;
}
static efi_status_t discard(struct route_pair p,void *ctx){ assert(!ctx&&p.fdt==&fdt);discard_calls++;return discard_rc; }
static efi_status_t restore(struct route_pair p,void *ctx){
 assert(p.fdt==&fdt&&p.acpi==&acpi&&!ctx);restore_calls++;return restore_rc;
}
int main(void){
 struct g973f_bootmgr_provider provider={prepare,discard,restore,NULL},bad={prepare,discard,NULL,NULL};
 struct route_pair p={&fdt,&acpi};
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_DEFAULT,NULL,&p)==EFI_SUCCESS);
 assert(fdt_calls==1&&!prepare_calls&&!route_calls&&!p.fdt&&!p.acpi);
 fdt_rc=EFI_DEVICE_ERROR;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_LINUX_CHOICE,&provider,&p)==EFI_DEVICE_ERROR);
 assert(fdt_calls==2&&!prepare_calls&&!route_calls);
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,NULL,&p)==EFI_NOT_READY);
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&bad,&p)==EFI_NOT_READY);
 assert(g973f_bootmgr_install_description(&fdt,NULL,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_NOT_READY);
 assert(!prepare_calls&&!route_calls);
 prepare_rc=EFI_DEVICE_ERROR;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_DEVICE_ERROR);
 assert(prepare_calls==1&&!route_calls);
 prepare_rc=EFI_SUCCESS;offered.fdt=&fdt;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_NOT_READY);
 assert(prepare_calls==2&&!route_calls&&discard_calls==1);
 offered.acpi=&acpi;route_rc=ROUTE_CONFLICT;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_NOT_READY);
 assert(prepare_calls==3&&route_calls==1&&discard_calls==2&&!p.fdt&&!p.acpi);
 route_rc=ROUTE_ROLLBACK_FAILED;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_DEVICE_ERROR);
 assert(prepare_calls==4&&route_calls==2&&discard_calls==2);
 route_rc=ROUTE_CONFLICT;discard_rc=EFI_DEVICE_ERROR;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_DEVICE_ERROR);
 assert(prepare_calls==5&&route_calls==3&&discard_calls==3);
 discard_rc=EFI_SUCCESS;route_rc=ROUTE_READY;
 assert(g973f_bootmgr_install_description(&fdt,&image,ROUTE_WINDOWS_CHOICE,&provider,&p)==EFI_SUCCESS);
 assert(prepare_calls==6&&route_calls==4&&p.fdt==&fdt&&p.acpi==&acpi);
 assert(g973f_bootmgr_restore_description(ROUTE_WINDOWS_CHOICE,&provider,p)==EFI_SUCCESS&&restore_calls==1);
 restore_rc=EFI_DEVICE_ERROR;
 assert(g973f_bootmgr_restore_description(ROUTE_WINDOWS_CHOICE,&provider,p)==EFI_DEVICE_ERROR&&restore_calls==2);
 assert(g973f_bootmgr_restore_description(ROUTE_DEFAULT,NULL,p)==EFI_SUCCESS&&restore_calls==2);
 assert(g973f_bootmgr_restore_description(ROUTE_WINDOWS_CHOICE,NULL,p)==EFI_NOT_READY);
 printf("PASS: default/explicit FDT propagation, missing provider/actual image, preparation error, incomplete pair, route conflict, discard/rollback failure, restore success/failure; 15 cases\n");
 return 0;
}