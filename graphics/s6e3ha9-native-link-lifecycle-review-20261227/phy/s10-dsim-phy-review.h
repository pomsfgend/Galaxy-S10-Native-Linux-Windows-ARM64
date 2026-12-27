// SPDX-License-Identifier: GPL-2.0-only
#ifndef S10_DSIM_PHY_REVIEW_H
#define S10_DSIM_PHY_REVIEW_H
#include <linux/clk.h>
#include <linux/device.h>
#include <linux/mutex.h>
#include <linux/phy/phy.h>
#include <linux/regmap.h>

/* Native PHY isolation gate owner only. No DPHY PLL/reset programming. */
enum s10_phy_role { S10_PHY_M4S0, S10_PHY_M4S4_TOP, S10_PHY_COUNT };
struct s10_phy_gate_owner {
 int (*claim_cold)(void *ctx, enum s10_phy_role role);
 int (*verify_quiescent)(void *ctx, enum s10_phy_role role);
 void (*release)(void *ctx, enum s10_phy_role role);
};
struct s10_phy_gate {
 struct mutex lock;
 struct regmap *pmu;
 const struct s10_phy_gate_owner *owner;
 void *ctx;
 enum s10_phy_role role;
 bool claimed, powered, fault;
};
struct s10_phy_pair {
 struct s10_phy_gate gate[S10_PHY_COUNT];
 struct phy *phy[S10_PHY_COUNT];
};
int s10_phy_review_create(struct device *dev, struct s10_phy_pair *pair,
 const struct s10_phy_gate_owner *owner, void *ctx);

/* DSIM consumer obtains exact named PHYs and owner-vetted clocks.
 * No assumed DPU parent clock, resets or power-domain operations.
 */
struct s10_dsim_resources {
 struct mutex lock;
 struct device *dev;
 const struct s10_dsim_clock_owner *owner;
 void *ctx;
 struct clk_bulk_data *clks;
 int nclks;
 struct phy *phys[S10_PHY_COUNT];
 unsigned int inited_mask,powered_mask;
 bool clocks_on,claimed,fault;
};
struct s10_dsim_clock_owner {
 int (*claim)(void *ctx);
 int (*verify_quiescent)(void *ctx);
 void (*release)(void *ctx);
};
int s10_dsim_resources_init(struct s10_dsim_resources *r,struct device *dev,
 const struct s10_dsim_clock_owner *owner,void *ctx,
 struct clk_bulk_data *clks,int nclks);
int s10_dsim_resources_start(struct s10_dsim_resources *r);
int s10_dsim_resources_stop(struct s10_dsim_resources *r);
#endif
