// SPDX-License-Identifier: GPL-2.0-only
/*
 * Native MIPI DSI host-ops review. Standard Linux packet API, exact S6E3HA9
 * command-mode scope. No platform driver registration, MMIO or clock change.
 */
#include <linux/errno.h>
#include <linux/kernel.h>
#include <linux/string.h>
#include <video/mipi_display.h>
#include "s10-dsim-host-transfer-review.h"

static int s10_validate_msg(const struct mipi_dsi_msg *m)
{
 const u8 *p;
 if (!m || m->channel!=0 || !m->tx_buf || !m->tx_len) return -EINVAL;
 if (m->flags & ~(MIPI_DSI_MSG_USE_LPM | MIPI_DSI_MSG_REQ_ACK))
  return -EOPNOTSUPP;
 if (m->type==MIPI_DSI_DCS_READ)
  return m->tx_len==1 && m->rx_buf && m->rx_len && m->rx_len<=128 ? 0 : -EINVAL;
 if (m->rx_len || m->rx_buf)
  return -EOPNOTSUPP;
 p=m->tx_buf;
 switch(m->type) {
 case MIPI_DSI_DCS_SHORT_WRITE:
  if (m->tx_len!=1) return -EINVAL;
  break;
 case MIPI_DSI_DCS_SHORT_WRITE_PARAM:
  if (m->tx_len!=2) return -EINVAL;
  break;
 case MIPI_DSI_DCS_LONG_WRITE:
  if (m->tx_len<2 || m->tx_len>128) return -EMSGSIZE;
  break;
 case MIPI_DSI_COMPRESSION_MODE:
  /* Linux mipi_dsi_compression_mode() supplies two bytes.
   * Exact OEM DSC selector zero, reserved second byte zero.
   */
  if (m->tx_len!=2 || p[0]>1 || p[1]) return -EINVAL;
  break;
 case MIPI_DSI_PICTURE_PARAMETER_SET:
  if (m->tx_len!=128) return -EINVAL;
  break;
 default:
  return -EOPNOTSUPP;
 }
 return 0;
}
static struct s10_host_review *s10_to_host(struct mipi_dsi_host *host)
{
 return container_of(host,struct s10_host_review,host);
}
static int s10_host_attach(struct mipi_dsi_host *host,struct mipi_dsi_device *dsi)
{
 struct s10_host_review *h=s10_to_host(host);int ret=0;
 if (!dsi || dsi->channel!=0 || dsi->lanes!=4 ||
     dsi->format!=MIPI_DSI_FMT_RGB888 || (dsi->mode_flags&MIPI_DSI_MODE_VIDEO))
  return -EINVAL;
 mutex_lock(&h->lock);
 if (h->peripheral) ret=-EBUSY;
 else h->peripheral=dsi;
 mutex_unlock(&h->lock);
 return ret;
}
static int s10_host_detach(struct mipi_dsi_host *host,struct mipi_dsi_device *dsi)
{
 struct s10_host_review *h=s10_to_host(host);int ret=0;
 mutex_lock(&h->lock);
 if (h->peripheral!=dsi || !dsi) ret=-EINVAL;
 else h->peripheral=NULL;
 mutex_unlock(&h->lock);
 return ret;
}
static ssize_t s10_host_transfer(struct mipi_dsi_host *host,const struct mipi_dsi_msg *m)
{
 struct s10_host_review *h=s10_to_host(host);
 struct mipi_dsi_packet packet;int ret;
 ret=s10_validate_msg(m);if (ret) return ret;
 mutex_lock(&h->lock);
 if (!h->peripheral || m->channel!=h->peripheral->channel) {
  ret=-ENODEV;goto out;
 }
 if (!h->backend || !h->backend->link_ready || !h->backend->write_packet) {
  ret=-EOPNOTSUPP;goto out;
 }
 ret=h->backend->link_ready(h->ctx);
 if (ret) goto out;
 ret=mipi_dsi_create_packet(&packet,m);if (ret) goto out;
 if (m->type==MIPI_DSI_DCS_READ) {
  if (!h->backend->read_packet) {ret=-EOPNOTSUPP;goto out;}
  ret=h->backend->read_packet(h->ctx,&packet,!!(m->flags&MIPI_DSI_MSG_USE_LPM),m->rx_buf,m->rx_len);
  if (!ret) ret=-ENODATA;
  else if (ret>0 && (size_t)ret>m->rx_len) ret=-EPROTO;
  goto out;
 }
 if (m->flags&MIPI_DSI_MSG_REQ_ACK) {
  /* No claim of write ACK support until an actual owner provides it. */
  if (!h->backend->write_ack_packet) {ret=-EOPNOTSUPP;goto out;}
  ret=h->backend->write_ack_packet(h->ctx,&packet,!!(m->flags&MIPI_DSI_MSG_USE_LPM));
 } else {
  ret=h->backend->write_packet(h->ctx,&packet,!!(m->flags&MIPI_DSI_MSG_USE_LPM));
 }
 if (ret>0) ret=-EIO; /* backend contract: zero or negative errno */
 if (!ret) ret=m->tx_len;
out:
 mutex_unlock(&h->lock);
 return ret;
}
static const struct mipi_dsi_host_ops s10_host_ops={
 .attach=s10_host_attach,.detach=s10_host_detach,.transfer=s10_host_transfer,
};
int s10_host_review_init(struct s10_host_review *h,struct device *dev,
 const struct s10_host_backend *backend,void *ctx)
{
 if (!h || !dev) return -EINVAL;
 memset(h,0,sizeof(*h));mutex_init(&h->lock);
 h->host.dev=dev;h->host.ops=&s10_host_ops;
 h->backend=backend;h->ctx=ctx;
 return 0; /* no mipi_dsi_host_register: native FIFO/LPM backend missing */
}
