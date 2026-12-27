// SPDX-License-Identifier: GPL-2.0-only
/*
 * Exynos9820 DSIM0 M4S0 + M4S4-top review, never registered.
 * Exact isolation resource data from Samsung Electronics (C) 2018,
 * OEM exynos9820.dts and phy-exynos-mipi.c at LineageOS a412cfaf.
 * Normal regmap API only, no raw MMIO, reset/PLL or power-domain operation.
 * Cold owner and shared-client proof are prerequisites; no adoption of
 * bootloader live state. This is not a complete D-PHY provider.
 */
#include <linux/bitops.h>
#include <linux/err.h>
#include <linux/errno.h>
#include <linux/mfd/syscon.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/string.h>
#include "s10-dsim-phy-review.h"

#define S10_PHY_ACTIVE BIT(0)
static const unsigned int s10_iso_reg[S10_PHY_COUNT] = {0x0710,0x070c};

/* Caller provides exact owner proofs, including all M4S4-top consumers.
 * Generic PHY framework holds first/last consumer references on each PHY.
 */
static int s10_gate_claim(struct s10_phy_gate *g)
{
 unsigned int v;
 int ret;
 if (!g->owner || !g->owner->claim_cold || !g->owner->verify_quiescent ||
     !g->owner->release || !g->pmu || g->role>=S10_PHY_COUNT)
  return -EOPNOTSUPP;
 if (g->fault) return -EIO;
 if (g->claimed) return 0;
 ret=g->owner->claim_cold(g->ctx,g->role);
 if (ret) return ret;
 ret=regmap_read(g->pmu,s10_iso_reg[g->role],&v);
 if (ret || (v & S10_PHY_ACTIVE)) {
  g->owner->release(g->ctx,g->role);
  return ret ?: -EBUSY; /* already live; never silently adopt */
 }
 g->claimed=true;
 return 0;
}
static int s10_gate_on(struct s10_phy_gate *g)
{
 unsigned int v;
 int ret;
 if (!g->claimed || g->fault) return -EIO;
 if (g->powered) return 0;
 /* Claim must still be valid. Verify cold state before gate transition. */
 ret=regmap_read(g->pmu,s10_iso_reg[g->role],&v);
 if (ret || (v & S10_PHY_ACTIVE))
  return ret ?: -EBUSY;
 ret=regmap_update_bits(g->pmu,s10_iso_reg[g->role],
                        S10_PHY_ACTIVE,S10_PHY_ACTIVE);
 if (!ret) {
  ret=regmap_read(g->pmu,s10_iso_reg[g->role],&v);
  if (!ret && !(v&S10_PHY_ACTIVE)) ret=-EIO;
 }
 if (ret) {g->fault=true; return ret;}
 g->powered=true;
 return 0;
}
static int s10_gate_off(struct s10_phy_gate *g)
{
 unsigned int v;
 int ret;
 if (!g->claimed || g->fault) return -EIO;
 if (!g->powered) return 0;
 ret=g->owner->verify_quiescent(g->ctx,g->role);
 if (ret) return ret; /* preserve reference on busy shared client */
 ret=regmap_update_bits(g->pmu,s10_iso_reg[g->role],S10_PHY_ACTIVE,0);
 if (!ret) {
  ret=regmap_read(g->pmu,s10_iso_reg[g->role],&v);
  if (!ret && (v&S10_PHY_ACTIVE)) ret=-EIO;
 }
 if (ret) {g->fault=true; return ret;}
 g->powered=false;
 return 0;
}
static int s10_gate_release(struct s10_phy_gate *g)
{
 if (g->fault) return -EIO;
 if (g->powered) return -EBUSY;
 if (g->claimed) {
  g->owner->release(g->ctx,g->role);
  g->claimed=false;
 }
 return 0;
}
static int s10_phy_init(struct phy *phy)
{
 struct s10_phy_gate *g=phy_get_drvdata(phy);int ret;
 mutex_lock(&g->lock);ret=s10_gate_claim(g);mutex_unlock(&g->lock);return ret;
}
static int s10_phy_exit(struct phy *phy)
{
 struct s10_phy_gate *g=phy_get_drvdata(phy);int ret;
 mutex_lock(&g->lock);ret=s10_gate_release(g);mutex_unlock(&g->lock);return ret;
}
static int s10_phy_on(struct phy *phy)
{
 struct s10_phy_gate *g=phy_get_drvdata(phy);int ret;
 mutex_lock(&g->lock);ret=s10_gate_on(g);mutex_unlock(&g->lock);return ret;
}
static int s10_phy_off(struct phy *phy)
{
 struct s10_phy_gate *g=phy_get_drvdata(phy);int ret;
 mutex_lock(&g->lock);ret=s10_gate_off(g);mutex_unlock(&g->lock);return ret;
}
static const struct phy_ops s10_phy_ops={
 .init=s10_phy_init,.exit=s10_phy_exit,.power_on=s10_phy_on,.power_off=s10_phy_off,
 .owner=THIS_MODULE,
};
int s10_phy_review_create(struct device *dev,struct s10_phy_pair *pair,
 const struct s10_phy_gate_owner *owner,void *ctx)
{
 struct regmap *pmu;unsigned int i;
 if (!dev || !dev->of_node || !pair || !owner || !owner->claim_cold ||
     !owner->verify_quiescent || !owner->release) return -EINVAL;
 /* Require the explicit OEM syscon property: no global PMU fallback. */
 pmu=syscon_regmap_lookup_by_phandle(dev->of_node,"samsung,pmu-syscon");
 if (IS_ERR(pmu)) return PTR_ERR(pmu);
 for (i=0;i<S10_PHY_COUNT;i++) {
  struct s10_phy_gate *g=&pair->gate[i];
  memset(g,0,sizeof(*g));mutex_init(&g->lock);
  g->pmu=pmu;g->owner=owner;g->ctx=ctx;g->role=i;
  pair->phy[i]=devm_phy_create(dev,NULL,&s10_phy_ops);
  if (IS_ERR(pair->phy[i])) return PTR_ERR(pair->phy[i]);
  phy_set_drvdata(pair->phy[i],g);
 }
 return 0; /* not a registered OF provider */
}

static const char * const s10_dsim_phy_names[]={"dsim_dphy","dsim_dphy_extra"};
static int s10_dsim_unwind(struct s10_dsim_resources *r)
{
 int i,ret;
 for (i=S10_PHY_COUNT-1;i>=0;i--) {
  if (r->powered_mask & BIT(i)) {
   ret=phy_power_off(r->phys[i]);if (ret) goto fault;
   r->powered_mask &= ~BIT(i);
  }
  if (r->inited_mask & BIT(i)) {
   ret=phy_exit(r->phys[i]);if (ret) goto fault;
   r->inited_mask &= ~BIT(i);
  }
 }
 if (r->clocks_on) {
  clk_bulk_disable_unprepare(r->nclks,r->clks);r->clocks_on=false;
 }
 if (r->claimed) {r->owner->release(r->ctx);r->claimed=false;}
 return 0;
fault:
 r->fault=true;return ret;
}
int s10_dsim_resources_init(struct s10_dsim_resources *r,struct device *dev,
 const struct s10_dsim_clock_owner *owner,void *ctx,
 struct clk_bulk_data *clks,int nclks)
{
 unsigned int i;
 if (!r || !dev || !owner || !owner->claim || !owner->verify_quiescent ||
     !owner->release || !clks || nclks<=0) return -EINVAL;
 memset(r,0,sizeof(*r));mutex_init(&r->lock);
 r->dev=dev;r->owner=owner;r->ctx=ctx;r->clks=clks;r->nclks=nclks;
 for (i=0;i<S10_PHY_COUNT;i++) {
  r->phys[i]=devm_phy_get(dev,s10_dsim_phy_names[i]);
  if (IS_ERR(r->phys[i])) return PTR_ERR(r->phys[i]);
 }
 return 0;
}
int s10_dsim_resources_start(struct s10_dsim_resources *r)
{
 unsigned int i;int ret,restore;
 mutex_lock(&r->lock);
 if (r->fault) {ret=-EIO;goto out;}
 if (r->claimed) {ret=-EBUSY;goto out;}
 ret=r->owner->claim(r->ctx);if (ret) goto out;
 r->claimed=true;
 ret=clk_bulk_prepare_enable(r->nclks,r->clks);
 if (ret) goto rollback;
 r->clocks_on=true;
 for (i=0;i<S10_PHY_COUNT;i++) {
  ret=phy_init(r->phys[i]);if (ret) goto rollback;
  r->inited_mask |= BIT(i);
  ret=phy_power_on(r->phys[i]);if (ret) goto rollback;
  r->powered_mask |= BIT(i);
 }
 goto out;
rollback:
 restore=s10_dsim_unwind(r);if (restore) ret=restore;
out:
 mutex_unlock(&r->lock);return ret;
}
int s10_dsim_resources_stop(struct s10_dsim_resources *r)
{
 int ret=0;
 mutex_lock(&r->lock);
 if (r->fault) ret=-EIO;
 else if (r->claimed) {
  ret=r->owner->verify_quiescent(r->ctx);
  if (!ret) ret=s10_dsim_unwind(r);
 }
 mutex_unlock(&r->lock);return ret;
}
