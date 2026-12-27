// SPDX-License-Identifier: GPL-2.0-only
#ifndef S10_DSIM_RESET_REVIEW_H
#define S10_DSIM_RESET_REVIEW_H
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/regmap.h>
#include <linux/reset-controller.h>
struct s10_dsim_reset_owner {
 int (*verify_transition)(void *ctx,bool asserted);
 int (*verify_status)(void *ctx);
};
struct s10_dsim_reset_review {
 struct reset_controller_dev rcdev;
 struct regmap *map;
 const struct s10_dsim_reset_owner *owner;
 void *ctx;
 struct mutex lock;
 bool fault;
};
int s10_dsim_reset_review_init(struct s10_dsim_reset_review *r,
 struct device *dev,const struct s10_dsim_reset_owner *owner,void *ctx);
#endif
