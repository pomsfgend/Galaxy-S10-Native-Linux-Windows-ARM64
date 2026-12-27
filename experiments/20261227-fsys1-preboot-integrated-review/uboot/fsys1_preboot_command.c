/* SPDX-License-Identifier: GPL-2.0-only */
#include <command.h>
#include <dm.h>
#include <dm/device.h>
#include <dm/uclass.h>
#include <dm/uclass-internal.h>
#include <linux/errno.h>
#include <linux/string.h>
#include "fsys1_preboot_observe.h"
/* Offline review only: explicit U-Boot console command. No automatic boot
 * hooks, protocol changes, storage output, probing or mode changes. */
static int do_g973_fsys1(struct cmd_tbl *cmdtp,int flag,int argc,char *const argv[])
{
    struct uclass *uc=uclass_find(UCLASS_CLK);
    struct udevice *dev,*owner=NULL;
    struct g973f_fsys1_snapshot snapshot;
    unsigned int i;
    int ret;
    (void)cmdtp;(void)flag;(void)argc;(void)argv;
    if(uc)uclass_foreach_dev(dev,uc){
        if(!device_active(dev)||!dev->driver||!dev->driver->name||strcmp(dev->driver->name,"exynos9820-cmu-fsys1"))continue;
        if(owner){puts("G973-FSYS1 AMBIGUOUS\n");return CMD_RET_FAILURE;}
        owner=dev;
    }
    if(!owner){puts("G973-FSYS1 OWNER_NOT_ACTIVE\n");return CMD_RET_FAILURE;}
    ret=g973f_fsys1_snapshot(owner,&snapshot);
    printf("G973-FSYS1 v%u lookup=%x configured=%x gate_valid=%x rate_valid=%x driver_manual=%u hw_mode=UNKNOWN\n",snapshot.version,snapshot.registered_mask,snapshot.configured_mask,snapshot.valid_gate_mask,snapshot.valid_rate_mask,snapshot.manual_driver);
    for(i=0;i<3;i++){
        const struct g973f_fsys1_leaf *l=&snapshot.leaf[i];
        printf("G973-FSYS1 leaf=%u lookup=%d gate=%d rate_status=%d rate_hz=%lu refs=%d\n",l->binding_id,l->lookup_status,l->gate_status,l->rate_status,l->rate_hz,l->refcount);
    }
    return ret?CMD_RET_FAILURE:CMD_RET_SUCCESS;
}
U_BOOT_CMD(g973_fsys1,1,0,do_g973_fsys1,"read existing G973F clock owner status (review only)","");
