// SPDX-License-Identifier: GPL-2.0-only
/*
 * Native S6E3HA9 beyond1lte panel-lifecycle review, intentionally unregistered.
 * Board data derived from Samsung Electronics GPLv2 sources, exact rev26.
 * No undocumented commands, register access, GPIO toggles, or mode advert.
 */
#include <linux/bitops.h>
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include "s10-panel-lifecycle-review.h"

const struct s10_panel_mode_data s10_panel_modes[2] = {
 {1440,3040,60,2,2,2,3,1,15,720,40,2,4},
 {1080,2280,60,2,2,2,3,1,15,540,40,2,4},
};

/* OEM enum order: DDI 3p0, DDI 1p8, DDR 1p6; reverse on release. */
static const char * const s10_supply_names[] = {"ddi-3p0","ddi-1p8","ddr-1p6"};

static int s10_release_rails(struct s10_panel_review *p)
{
 int i, ret;
 for (i=ARRAY_SIZE(p->supplies)-1; i>=0; i--) {
  if (!(p->enabled_mask & BIT(i)))
   continue;
  ret=regulator_disable(p->supplies[i].consumer);
  if (ret)
   return ret; /* preserve remaining references for explicit recovery */
  p->enabled_mask &= ~BIT(i);
 }
 return 0;
}

static int s10_acquire_rails(struct s10_panel_review *p)
{
 unsigned int i;
 int ret;
 for (i=0;i<ARRAY_SIZE(p->supplies);i++) {
  ret=regulator_enable(p->supplies[i].consumer);
  if (ret)
   return ret;
  p->enabled_mask |= BIT(i);
 }
 return 0;
}

/* Requires real owner-confirmed quiescence before releasing resources. */
static int s10_finish_off(struct s10_panel_review *p)
{
 int ret;
 ret=p->ops->quiesce_verify(p->ctx);
 if (ret)
  goto fault;
 ret=s10_release_rails(p);
 if (ret)
  goto fault;
 if (p->acquired) {
  regulator_bulk_free(ARRAY_SIZE(p->supplies),p->supplies);
  p->acquired=false;
 }
 if (p->claimed) {
  p->ops->release(p->ctx);
  p->claimed=false;
 }
 p->prepared=false;
 p->enabled=false;
 return 0;
fault:
 p->fault=true;
 return ret;
}
static bool s10_complete_ops(const struct s10_panel_link_ops *o)
{
 return o && o->claim && o->pre_power && o->cold_prepare &&
  o->display_enable && o->display_disable && o->quiesce_verify && o->release;
}

/* Future binding owns the embedded DRM panel.
 * No caller currently creates it. Helpers use an explicit context rather
 * than inventing a registered panel driver or an owner pointer in DRM.
 */
static int s10_prepare(struct s10_panel_review *p)
{
 int ret, restore;
 mutex_lock(&p->lock);
 if (!s10_complete_ops(p->ops) || !p->dsi) {
  ret=-EOPNOTSUPP;
  goto out;
 }
 if (p->fault) {ret=-EIO;goto out;}
 if (p->prepared) {ret=0;goto out;}
 ret=p->ops->claim(p->ctx);
 if (ret) goto out;
 p->claimed=true;
 ret=regulator_bulk_get(p->dev,ARRAY_SIZE(p->supplies),p->supplies);
 if (ret) {
  p->ops->release(p->ctx);
  p->claimed=false;
  goto out;
 }
 p->acquired=true;
 /* Owner must complete exact panel identity/ELVSS prerequisites here. */
 ret=p->ops->pre_power(p->ctx);
 if (!ret) ret=s10_acquire_rails(p);
 if (!ret) ret=p->ops->cold_prepare(p->ctx,p->dsi);
 if (ret) {
  restore=s10_finish_off(p);
  if (restore) ret=restore;
  goto out;
 }
 p->prepared=true;
out:
 mutex_unlock(&p->lock);
 return ret;
}
static int s10_enable(struct s10_panel_review *p)
{
 int ret=0;
 mutex_lock(&p->lock);
 if (p->fault || !p->prepared) ret=-EIO;
 else if (!p->enabled) {
  ret=p->ops->display_enable(p->ctx);
  if (!ret) p->enabled=true;
  else p->fault=true;
 }
 mutex_unlock(&p->lock);
 return ret;
}
static int s10_disable(struct s10_panel_review *p)
{
 int ret=0;
 mutex_lock(&p->lock);
 if (p->fault) ret=-EIO;
 else if (p->enabled) {
  ret=p->ops->display_disable(p->ctx);
  if (!ret) p->enabled=false;
  else p->fault=true;
 }
 mutex_unlock(&p->lock);
 return ret;
}
static int s10_unprepare(struct s10_panel_review *p)
{
 int ret=0;
 mutex_lock(&p->lock);
 if (p->fault) ret=-EIO;
 else if (p->enabled) ret=-EBUSY;
 else if (p->claimed) ret=s10_finish_off(p);
 mutex_unlock(&p->lock);
 return ret;
}

/* Future exact panel binding will allocate a wrapper via normal DRM.
 * This review is deliberately not bound, not registered and advertises no modes.
 */
static struct s10_panel_review *s10_panel_context(struct drm_panel *panel)
{
 return container_of(panel,struct s10_panel_review,panel);
}
static int s10_drm_prepare(struct drm_panel *panel)
{
 return s10_prepare(s10_panel_context(panel));
}
static int s10_drm_enable(struct drm_panel *panel)
{
 return s10_enable(s10_panel_context(panel));
}
static int s10_drm_disable(struct drm_panel *panel)
{
 return s10_disable(s10_panel_context(panel));
}
static int s10_drm_unprepare(struct drm_panel *panel)
{
 return s10_unprepare(s10_panel_context(panel));
}
static int s10_drm_get_modes(struct drm_panel *panel,struct drm_connector *connector)
{
 return 0; /* no native 1080/1440 owner admission yet */
}
static const struct drm_panel_funcs s10_review_funcs = {
 .prepare=s10_drm_prepare,.enable=s10_drm_enable,.disable=s10_drm_disable,
 .unprepare=s10_drm_unprepare,.get_modes=s10_drm_get_modes,
};
const struct drm_panel_funcs *s10_panel_review_funcs(void)
{
 return &s10_review_funcs;
}
int s10_panel_review_init(struct s10_panel_review *p,
 struct device *dev,struct mipi_dsi_device *dsi,
 const struct s10_panel_link_ops *ops,void *ctx)
{
 unsigned int i;
 if (!p || !dev) return -EINVAL;
 /* Caller allocates zeroed state with devm_drm_panel_alloc; panel is initialized. */
 p->dev=dev;p->dsi=dsi;p->ops=ops;p->ctx=ctx;
 mutex_init(&p->lock);
 for (i=0;i<ARRAY_SIZE(p->supplies);i++)
  p->supplies[i].supply=s10_supply_names[i];
 /* No panel registration: future exact binding owns the embedded drm_panel. */
 return 0;
}
