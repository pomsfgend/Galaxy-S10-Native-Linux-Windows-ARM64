// SPDX-License-Identifier: GPL-2.0-only
#ifndef S10_DSIM_HOST_TRANSFER_REVIEW_H
#define S10_DSIM_HOST_TRANSFER_REVIEW_H
#include <linux/mutex.h>
#include <drm/drm_mipi_dsi.h>

/* Owner supplies the real native link and serialized FIFO / LPM transfer.
 * A success result means packet transmission completed, not panel acceptance.
 */
struct s10_host_backend {
 int (*link_ready)(void *ctx);
 int (*write_packet)(void *ctx,const struct mipi_dsi_packet *packet,bool lpm);
 int (*read_packet)(void *ctx,const struct mipi_dsi_packet *packet,bool lpm,void *rx,size_t len);
 int (*write_ack_packet)(void *ctx,const struct mipi_dsi_packet *packet,bool lpm);
};
struct s10_host_review {
 struct mipi_dsi_host host;
 struct mutex lock;
 struct mipi_dsi_device *peripheral;
 const struct s10_host_backend *backend;
 void *ctx;
};
int s10_host_review_init(struct s10_host_review *h,struct device *dev,
 const struct s10_host_backend *backend,void *ctx);
#endif
