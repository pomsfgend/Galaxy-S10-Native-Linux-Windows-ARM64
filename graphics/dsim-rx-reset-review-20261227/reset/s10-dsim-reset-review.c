// SPDX-License-Identifier: GPL-2.0-only
/*
 * Exynos9820 DSIM0 module reset review, exact Samsung OEM dpu20 source.
 * OEM disp_ss resource 0x19011000 + DISP_DPU_MIPI_PHY_CON 0x8,
 * cf43 sysreg_dpu base 0x19010000: offset 0x1008. DSIM0 module bit1
 * only; DSIM1/top bit0 and selectors untouched. No provider registration.
 */
#include <linux/bitops.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/mfd/syscon.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_address.h>
#include <linux/string.h>
#include "s10-dsim-reset-review.h"
#define S10_DPU_PHY_CON 0x1008
#define S10_DSIM0_MODULE_RESETN BIT(1)

static int s10_reset_change(struct s10_dsim_reset_review *r,bool asserted)
{
 unsigned int val;
 int ret;
 if (r->fault) return -EIO;
 if (!r->owner || !r->owner->verify_transition || !r->map) return -EOPNOTSUPP;
 ret=r->owner->verify_transition(r->ctx,asserted);
 if (ret) return ret;
 ret=regmap_update_bits(r->map,S10_DPU_PHY_CON,S10_DSIM0_MODULE_RESETN,
                       asserted ? 0 : S10_DSIM0_MODULE_RESETN);
 if (!ret) {
  ret=regmap_read(r->map,S10_DPU_PHY_CON,&val);
  if (!ret && (!!(val&S10_DSIM0_MODULE_RESETN)==asserted)) ret=-EIO;
 }
 if (ret) r->fault=true;
 return ret;
}
static int s10_reset_status(struct s10_dsim_reset_review *r)
{
 unsigned int val;int ret;
 if (r->fault) return -EIO;
 if (!r->owner || !r->owner->verify_status || !r->map) return -EOPNOTSUPP;
 ret=r->owner->verify_status(r->ctx);if (ret)return ret;
 ret=regmap_read(r->map,S10_DPU_PHY_CON,&val);
 return ret?:!(val&S10_DSIM0_MODULE_RESETN);
}
static int s10_rc_assert(struct reset_controller_dev *rc,unsigned long id)
{
 struct s10_dsim_reset_review *r=container_of(rc,struct s10_dsim_reset_review,rcdev);int ret;
 if (id) return -EINVAL;
 mutex_lock(&r->lock);ret=s10_reset_change(r,true);mutex_unlock(&r->lock);return ret;
}
static int s10_rc_deassert(struct reset_controller_dev *rc,unsigned long id)
{
 struct s10_dsim_reset_review *r=container_of(rc,struct s10_dsim_reset_review,rcdev);int ret;
 if (id) return -EINVAL;
 mutex_lock(&r->lock);ret=s10_reset_change(r,false);mutex_unlock(&r->lock);return ret;
}
static int s10_rc_status(struct reset_controller_dev *rc,unsigned long id)
{
 struct s10_dsim_reset_review *r=container_of(rc,struct s10_dsim_reset_review,rcdev);int ret;
 if (id) return -EINVAL;
 mutex_lock(&r->lock);ret=s10_reset_status(r);mutex_unlock(&r->lock);return ret;
}
static const struct reset_control_ops s10_reset_ops={
 .assert=s10_rc_assert,.deassert=s10_rc_deassert,.status=s10_rc_status,
};
int s10_dsim_reset_review_init(struct s10_dsim_reset_review *r,
 struct device *dev,const struct s10_dsim_reset_owner *owner,void *ctx)
{
 struct device_node *np;struct resource res;struct regmap *map;int ret;
 if (!r || !dev || !dev->of_node || !owner ||
     !owner->verify_transition || !owner->verify_status) return -EINVAL;
 /* Require explicit syscon phandle from the future exact binding; no lookup by
  * arbitrary address or fallback. Validate resource identity before acquiring. */
 np=of_parse_phandle(dev->of_node,"samsung,reset-sysreg",0);
 if (!np) return -ENODEV;
 if (!of_device_is_compatible(np,"samsung,exynos9820-dpu-sysreg")) {
  of_node_put(np);return -EINVAL;
 }
 ret=of_address_to_resource(np,0,&res);
 if (ret || res.start!=0x19010000 || resource_size(&res)<S10_DPU_PHY_CON+4) {
  of_node_put(np);return ret?:-EINVAL;
 }
 map=syscon_node_to_regmap(np);of_node_put(np);
 if (IS_ERR(map)) return PTR_ERR(map);
 memset(r,0,sizeof(*r));mutex_init(&r->lock);
 r->map=map;r->owner=owner;r->ctx=ctx;
 r->rcdev.ops=&s10_reset_ops;r->rcdev.owner=THIS_MODULE;
 r->rcdev.nr_resets=1;r->rcdev.dev=dev;r->rcdev.of_node=dev->of_node;
 /* Not registered: CONFIG_RESET_CONTROLLER currently unset, owner absent. */
 return 0;
}
