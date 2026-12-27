// SPDX-License-Identifier: GPL-2.0-only
#ifndef S10_PANEL_LIFECYCLE_REVIEW_H
#define S10_PANEL_LIFECYCLE_REVIEW_H
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/regulator/consumer.h>
#include <drm/drm_panel.h>
#include <drm/drm_mipi_dsi.h>

/*
 * No registered driver or OF match. The real Exynos9820 DSIM/PHY owner must
 * provide these operations, including physical panel identity, cold/wake
 * calibration, ELVSS policy and quiescence. It must not be S-Boot takeover.
 */
struct s10_panel_link_ops {
 int (*claim)(void *ctx);
 int (*pre_power)(void *ctx);
 int (*cold_prepare)(void *ctx, struct mipi_dsi_device *dsi);
 int (*display_enable)(void *ctx);
 int (*display_disable)(void *ctx);
 int (*quiesce_verify)(void *ctx);
 void (*release)(void *ctx);
};
struct s10_panel_review {
 struct drm_panel panel;
 struct device *dev;
 struct mipi_dsi_device *dsi;
 const struct s10_panel_link_ops *ops;
 void *ctx;
 struct mutex lock;
 struct regulator_bulk_data supplies[3];
 unsigned int enabled_mask;
 bool claimed, acquired, prepared, enabled, fault;
};
struct s10_panel_mode_data {
 unsigned int width, height, refresh, hfp, hsa, hbp, vfp, vsa, vbp;
 unsigned int slice_width, slice_height, slices, lanes;
};
extern const struct s10_panel_mode_data s10_panel_modes[2];
int s10_panel_review_init(struct s10_panel_review *p,
 struct device *dev, struct mipi_dsi_device *dsi,
 const struct s10_panel_link_ops *ops, void *ctx);
const struct drm_panel_funcs *s10_panel_review_funcs(void);
#endif
