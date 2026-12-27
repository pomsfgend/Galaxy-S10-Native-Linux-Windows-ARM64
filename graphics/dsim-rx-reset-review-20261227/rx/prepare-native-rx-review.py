# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import difflib,sys
src=Path(sys.argv[1]);dst=Path(sys.argv[2])
old=src.read_text()
a="#define DSIM_PKTHDR\t\t\t0x0058"
b="""/* Exact OEM cal_9820/regs-dsim.h and DPU20 dsim.h RX definitions. */
#define DSIM_INTSRC\t\t\t0x0050
#define DSIM_INTSRC_BTA_TOUT\t\tBIT(20)
#define DSIM_INTSRC_RX_DATA_DONE\tBIT(18)
#define DSIM_INTSRC_ERR_RX_ECC\t\tBIT(15)
#define DSIM_INTSRC_RX_CRC\t\tBIT(14)
#define DSIM_RXFIFO\t\t\t0x0060
#define DSIM_FIFOCTRL_EMPTY_RX\t\tBIT(12)
#define DSIM_RX_FIFO_MAX_DEPTH\t\t64
#define DSIM_PKTHDR_BTA\t\t\tBIT(24)
#define S10_DSIM_RX_EVENTS\t\t(DSIM_INTSRC_BTA_TOUT | DSIM_INTSRC_RX_DATA_DONE | \\
\t\t\t\t\t DSIM_INTSRC_ERR_RX_ECC | DSIM_INTSRC_RX_CRC)
"""+a
assert old.count(a)==1
new=old.replace(a,b)
i=new.index("/* s6e3ha9 (beyond1")
native="""/*
 * Bounded RX framing. Accept a single DCS response with optional zero-error
 * ACK and trailing EoT. Never expose an incomplete/oversize frame to caller.
 * A failed parser leaves recovery to the acknowledged exclusive owner.
 * ACK-only is a parser contract; no write force-BTA path is enabled here.
 */
struct s10_rx_fifo {
 bool (*empty)(void *ctx);
 u32 (*read)(void *ctx);
 void *ctx;
};
static int s10_dsim_rx_parse(struct s10_rx_fifo *f, u8 *out,
\t\t\t     size_t cap, bool ack_only)
{
 u8 tmp[128];
 size_t received = 0, words = 0, i, j;
 bool ack = false, response = false, eot = false;

 if (!f || !f->empty || !f->read ||
     (ack_only ? cap != 0 : (!out || !cap || cap > sizeof(tmp))))
  return -EINVAL;
 while (!f->empty(f->ctx)) {
  u32 w;
  u8 type;
  size_t len;
  if (words >= DSIM_RX_FIFO_MAX_DEPTH || eot)
   return -EPROTO;
  w = f->read(f->ctx);
  words++;
  if (w & 0xc0) return -EPROTO;
  type = w & 0x3f;
  switch (type) {
  case MIPI_DSI_RX_ACKNOWLEDGE_AND_ERROR_REPORT:
   if (ack || response || ((w >> 8) & 0xffff)) return -EPROTO;
   ack = true;
   continue;
  case MIPI_DSI_RX_END_OF_TRANSMISSION:
   if (!ack && !response) return -EPROTO;
   eot = true;
   continue;
  case MIPI_DSI_RX_DCS_SHORT_READ_RESPONSE_1BYTE:
  case MIPI_DSI_RX_DCS_SHORT_READ_RESPONSE_2BYTE:
   len = type == MIPI_DSI_RX_DCS_SHORT_READ_RESPONSE_1BYTE ? 1 : 2;
   if (ack_only || response || len > cap) return -EMSGSIZE;
   for (i = 0; i < len; i++) tmp[i] = w >> (8 + 8*i);
   break;
  case MIPI_DSI_RX_DCS_LONG_READ_RESPONSE:
   len = (w >> 8) & 0xffff;
   if (ack_only || response || !len || len > cap ||
       DIV_ROUND_UP(len, 4) > DSIM_RX_FIFO_MAX_DEPTH - words)
    return -EMSGSIZE;
   for (i = 0; i < len; i += 4) {
    if (f->empty(f->ctx)) return -EPROTO;
    w = f->read(f->ctx);
    words++;
    for (j = 0; j < 4 && i+j < len; j++)
     tmp[i+j] = w >> (8*j);
   }
   break;
  default:
   return -EPROTO;
  }
  response = true;
  received = len;
 }
 if (ack_only) return ack ? 0 : -ENODATA;
 if (!response) return -ENODATA;
 memcpy(out, tmp, received);
 return received;
}
static bool s10_dsim_rx_empty(void *ctx)
{
 struct s10_decon *priv = ctx;
 return !!(readl(priv->dsim + DSIM_FIFOCTRL) & DSIM_FIFOCTRL_EMPTY_RX);
}
static u32 s10_dsim_rx_word(void *ctx)
{
 struct s10_decon *priv = ctx;
 return readl(priv->dsim + DSIM_RXFIFO);
}
/*
 * Source-derived OEM sequence: clear owned RX completion flags, transmit
 * SET_MAXIMUM_RETURN_PACKET_SIZE, DCS read with header BTA, bounded wait,
 * error/length checked FIFO parser. This dormant helper requires exclusive
 * native RX/IRQ/link ownership. It never resets or drains a live FIFO.
 */
static int __maybe_unused
s10_dsim_native_dcs_read(struct s10_decon *priv, u8 command, u8 *out,
\t\t\t size_t cap, bool lpm,
\t\t\t int (*verify_rx_owner)(void *ctx),
\t\t\t void (*mark_fault)(void *ctx), void *ctx)
{
 struct s10_rx_fifo f = { s10_dsim_rx_empty, s10_dsim_rx_word, priv };
 u32 fifo, status, hdr;
 int ret;

 if (!out || !cap || cap > 128 || !verify_rx_owner || !mark_fault)
  return -EINVAL;
 lockdep_assert_held(&priv->panel_lock);
 ret = verify_rx_owner(ctx);
 if (ret) return ret;
 if (!!(readl(priv->dsim + DSIM_ESCMODE) & DSIM_ESCMODE_CMD_LPDT) != lpm)
  return -EAGAIN;
 fifo = readl(priv->dsim + DSIM_FIFOCTRL);
 if (!(fifo & DSIM_FIFOCTRL_EMPTY_PH_SFR) ||
     !(fifo & DSIM_FIFOCTRL_EMPTY_PL_SFR) ||
     !(fifo & DSIM_FIFOCTRL_EMPTY_RX))
  return -EBUSY;

 /* Native owner has excluded every other DSIM RX/IRQ consumer. */
 writel(S10_DSIM_RX_EVENTS, priv->dsim + DSIM_INTSRC);
 hdr = MIPI_DSI_SET_MAXIMUM_RETURN_PACKET_SIZE | (u32)cap << 8;
 writel((readl(priv->dsim + DSIM_PKTHDR) & ~DSIM_PKTHDR_DATA) | hdr,
        priv->dsim + DSIM_PKTHDR);
 ret = s10_dsim_wait_ph_empty(priv);
 if (ret) goto fault;
 hdr = MIPI_DSI_DCS_READ | (u32)command << 8 | DSIM_PKTHDR_BTA;
 writel((readl(priv->dsim + DSIM_PKTHDR) & ~DSIM_PKTHDR_DATA) | hdr,
        priv->dsim + DSIM_PKTHDR);
 ret = readl_poll_timeout(priv->dsim + DSIM_INTSRC, status,
                         status & S10_DSIM_RX_EVENTS, 100,
                         100 * USEC_PER_MSEC);
 if (ret) goto fault;
 writel(status & S10_DSIM_RX_EVENTS, priv->dsim + DSIM_INTSRC);
 if (status & (DSIM_INTSRC_BTA_TOUT | DSIM_INTSRC_ERR_RX_ECC | DSIM_INTSRC_RX_CRC)) {
  ret = (status & DSIM_INTSRC_BTA_TOUT) ? -ETIMEDOUT : -EPROTO;
  goto fault;
 }
 ret = s10_dsim_rx_parse(&f, out, cap, false);
 if (ret < 0) goto fault;
 return ret;
fault:
 mark_fault(ctx); /* no blind retries, no silent FIFO reset */
 return ret;
}

"""
new=new[:i]+native+new[i:]
(dst/"exynos9820-decon.c").write_text(new)
(dst/"0005-decon-native-rx-ack-review.patch").write_text("".join(difflib.unified_diff(old.splitlines(True),new.splitlines(True),fromfile="a/exynos9820-decon.c",tofile="b/exynos9820-decon.c")))
