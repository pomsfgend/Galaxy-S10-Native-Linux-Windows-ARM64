# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import difflib,sys
src=Path(sys.argv[1]);dst=Path(sys.argv[2])
old=src.read_text()
a="#include <drm/drm_managed.h>"
b=a+"\n#include <drm/drm_mipi_dsi.h>"
assert old.count(a)==1
new=old.replace(a,b)
a="#define DSIM_PKTHDR\t\t\t0x0058"
b="""/* Exact OEM cal_9820/regs-dsim.h: observe command LP mode and FIFO. */
#define DSIM_ESCMODE\t\t\t0x002c
#define DSIM_ESCMODE_CMD_LPDT\t\tBIT(7)
#define DSIM_FIFOCTRL_EMPTY_PL_SFR\tBIT(8)
"""+a
assert new.count(a)==1
new=new.replace(a,b)
i=new.index("/* s6e3ha9 (beyond1")
native="""/*
 * Standard native host packet sender review. The live v9 DCS path does
 * not call it. A future native owner must verify link/clock/PHY state
 * and hold panel serialization before invoking it. No LP/HS changes
 * or read turnaround: mismatch or nonempty FIFO is a real rejection.
 */
static int __maybe_unused
s10_dsim_native_packet_write(struct s10_decon *priv,
\t\t\t    const struct mipi_dsi_packet *packet, bool lpm,
\t\t\t    int (*verify_link)(void *ctx), void *ctx)
{
\tu8 type, data[2];
\tsize_t len;
\tint ret;
\tu32 fifo;

\tif (!packet || !verify_link || packet->header[0] & 0xc0 ||
\t    packet->header[3] || packet->payload_length > 128 ||
\t    packet->size != sizeof(packet->header) + packet->payload_length)
\t\treturn -EINVAL;
\ttype = packet->header[0] & 0x3f;
\tif (type == MIPI_DSI_DCS_LONG_WRITE ||
\t    type == MIPI_DSI_PICTURE_PARAMETER_SET) {
\t\tlen = (size_t)packet->header[1] | (size_t)packet->header[2] << 8;
\t\tif (!packet->payload || len != packet->payload_length ||
\t\t    (type == MIPI_DSI_PICTURE_PARAMETER_SET ? len != 128 : len < 2))
\t\t\treturn -EINVAL;
\t} else {
\t\tif (packet->payload_length || packet->payload)
\t\t\treturn -EINVAL;
\t\tswitch (type) {
\t\tcase MIPI_DSI_DCS_SHORT_WRITE:
\t\t\tif (packet->header[2])
\t\t\t\treturn -EINVAL;
\t\t\tlen = 1;
\t\t\tbreak;
\t\tcase MIPI_DSI_DCS_SHORT_WRITE_PARAM:
\t\t\tlen = 2;
\t\t\tbreak;
\t\tcase MIPI_DSI_COMPRESSION_MODE:
\t\t\tif (packet->header[1] > 1 || packet->header[2])
\t\t\t\treturn -EINVAL;
\t\t\tlen = 2;
\t\t\tbreak;
\t\tdefault:
\t\t\treturn -EOPNOTSUPP;
\t\t}
\t}
\tlockdep_assert_held(&priv->panel_lock);
\tret = verify_link(ctx);
\tif (ret)
\t\treturn ret;
\tif (!!(readl(priv->dsim + DSIM_ESCMODE) & DSIM_ESCMODE_CMD_LPDT) != lpm)
\t\treturn -EAGAIN;
\tfifo = readl(priv->dsim + DSIM_FIFOCTRL);
\tif (!(fifo & DSIM_FIFOCTRL_EMPTY_PH_SFR) ||
\t    !(fifo & DSIM_FIFOCTRL_EMPTY_PL_SFR))
\t\treturn -EBUSY;
\tif (packet->payload_length)
\t\treturn s10_dsim_write(priv, type, packet->payload, len);
\tdata[0] = packet->header[1];
\tdata[1] = packet->header[2];
\treturn s10_dsim_write(priv, type, data, len);
}

"""
new=new[:i]+native+new[i:]
(dst/"exynos9820-decon.c").write_text(new)
(dst/"0004-decon-native-packet-lpm-review.patch").write_text("".join(difflib.unified_diff(old.splitlines(True),new.splitlines(True),fromfile="a/exynos9820-decon.c",tofile="b/exynos9820-decon.c")))
