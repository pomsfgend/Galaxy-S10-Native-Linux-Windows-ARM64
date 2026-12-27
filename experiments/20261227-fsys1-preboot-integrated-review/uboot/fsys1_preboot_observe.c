/* SPDX-License-Identifier: GPL-2.0-only */
#include <clk.h>
#include <dm.h>
#include <dm/device.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/string.h>
#include <dt-bindings/clock/exynos9820.h>
#include "fsys1_preboot_observe.h"
/* Canonical gate-driver read-only operation from drivers/clk/clk-gate.c.
 * It is not in the generic clk_ops table; call ONLY for matching gate driver. */
int clk_gate_is_enabled(struct clk *clk);
static const unsigned int ids[]={CLK_GOUT_FSYS1_UFS_EMBD_I_ACLK,CLK_GOUT_FSYS1_UFS_EMBD_I_CLK_UNIPRO,CLK_GOUT_FSYS1_UFS_EMBD_I_FMP_CLK};
static const char * const names[]={"gout_fsys1_ufs_embd_i_aclk","gout_fsys1_ufs_embd_i_clk_unipro","gout_fsys1_ufs_embd_i_fmp_clk"};
int g973f_fsys1_snapshot(struct udevice *owner,struct g973f_fsys1_snapshot *out)
{
    unsigned int i;
    if(!out)return -EINVAL;
    memset(out,0,sizeof(*out));out->version=1;
    if(!owner||!owner->driver||!owner->driver->name||strcmp(owner->driver->name,"exynos9820-cmu-fsys1")||!device_active(owner))return -ENODEV;
    /* exact Exynos9820 CMU_FSYS1 enum=1; lookup of existing canonical clocks,
     * not clk_get_by_name which can probe/request devices. */
    for(i=0;i<3;i++){
        struct clk *c=NULL;struct g973f_fsys1_leaf *l=&out->leaf[i];
        unsigned long rate;
        l->binding_id=ids[i];l->gate_status=-ENODEV;l->rate_status=-ENODEV;
        l->lookup_status=clk_get_by_id((1ul<<8)|ids[i],&c);
        if(l->lookup_status)continue;
        if(!c||!c->dev||!c->dev->driver||!c->dev->driver->name||strcmp(c->dev->driver->name,"clk_gate")||!c->dev->name||strcmp(c->dev->name,names[i])||!(dev_get_flags(c->dev)&DM_FLAG_BOUND)){
            l->lookup_status=-ENODEV;continue;
        }
        out->registered_mask|=1u<<i;l->refcount=c->enable_count;
        l->gate_status=clk_gate_is_enabled(c);
        if(l->gate_status==0||l->gate_status==1){out->valid_gate_mask|=1u<<i;if(l->gate_status)out->configured_mask|=1u<<i;}
        rate=clk_get_rate(c); /* existing driver rate API; not a measured frequency */
        if(IS_ERR_VALUE(rate))l->rate_status=(int)(long)rate;
        else if(!rate)l->rate_status=-ENODATA;
        else {l->rate_hz=rate;l->rate_status=0;out->valid_rate_mask|=1u<<i;}
    }
    out->manual_driver=out->registered_mask==7u;
    /* No hardware actual mode API in this branch; never infer mode from registration. */
    return out->registered_mask==7u?0:-ENODEV;
}
