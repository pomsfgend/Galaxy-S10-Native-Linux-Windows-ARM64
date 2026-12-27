/* SPDX-License-Identifier: GPL-2.0-only */
#include <efi_loader.h>
#include <dm.h>
#include <dm/device.h>
#include <dm/uclass.h>
#include <dm/uclass-internal.h>
#include <linux/string.h>
#include "fsys1_preboot_observe.h"
/* New independent read-only diagnostic protocol; no boot or owner grant. */
struct g973_clock_wire { u32 version,size,registered,configured,gate_valid,rate_valid,manual_driver,mode_known; u64 rate[3]; s32 refs[3]; s32 lookup[3]; s32 gate[3]; s32 rate_status[3]; };
struct g973_clock_service { u32 version,size; efi_status_t (EFIAPI *read)(struct g973_clock_wire*,u32); };
static const efi_guid_t clock_guid=EFI_GUID(0x0c15a693,0xa182,0x4f31,0xa1,0xc0,0x12,0x8e,0x32,0xc5,0x81,0xd3);
static struct udevice *existing_owner(void){
    struct uclass *uc=uclass_find(UCLASS_CLK);struct udevice *dev,*one=NULL;
    if(!uc)return NULL;
    uclass_foreach_dev(dev,uc){
        if(!device_active(dev)||!dev->driver||!dev->driver->name||strcmp(dev->driver->name,"exynos9820-cmu-fsys1"))continue;
        if(one)return NULL;one=dev;
    }
    return one;
}
static efi_status_t EFIAPI clock_read(struct g973_clock_wire *out,u32 bytes){
    struct g973f_fsys1_snapshot s;struct udevice *owner;unsigned i;
    EFI_ENTRY("%p %u",out,bytes);
    if(!out||bytes!=sizeof(*out))return EFI_EXIT(EFI_INVALID_PARAMETER);
    memset(out,0,sizeof(*out));out->version=1;out->size=sizeof(*out);
    owner=existing_owner();if(!owner)return EFI_EXIT(EFI_NOT_READY);
    (void)g973f_fsys1_snapshot(owner,&s);
    out->registered=s.registered_mask;out->configured=s.configured_mask;out->gate_valid=s.valid_gate_mask;out->rate_valid=s.valid_rate_mask;out->manual_driver=s.manual_driver;out->mode_known=0;
    for(i=0;i<3;i++){out->rate[i]=s.leaf[i].rate_hz;out->refs[i]=s.leaf[i].refcount;out->lookup[i]=s.leaf[i].lookup_status;out->gate[i]=s.leaf[i].gate_status;out->rate_status[i]=s.leaf[i].rate_status;}
    return EFI_EXIT(EFI_SUCCESS); /* observation only, never readiness */
}
efi_status_t g973_fsys1_install_review(void){
    static struct g973_clock_service service={1,sizeof(service),clock_read};
    if(!existing_owner())return EFI_NOT_READY;
    return efi_add_protocol(efi_root,&clock_guid,&service);
}
