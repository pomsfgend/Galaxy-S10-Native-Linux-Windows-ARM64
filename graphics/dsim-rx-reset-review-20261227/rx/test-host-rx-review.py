# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess
s=Path(__file__).with_name("s10-dsim-host-transfer-review.c").read_text()
body=s[s.index("static int s10_validate_msg"):]
head=r'''
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <sys/types.h>
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#define MIPI_DSI_DCS_READ 0x06
#define MIPI_DSI_DCS_SHORT_WRITE 0x05
#define MIPI_DSI_DCS_SHORT_WRITE_PARAM 0x15
#define MIPI_DSI_DCS_LONG_WRITE 0x39
#define MIPI_DSI_COMPRESSION_MODE 0x07
#define MIPI_DSI_PICTURE_PARAMETER_SET 0x0a
#define MIPI_DSI_MSG_USE_LPM 2
#define MIPI_DSI_MSG_REQ_ACK 1
#define MIPI_DSI_MODE_VIDEO 1
#define MIPI_DSI_FMT_RGB888 0
#define container_of(p,t,m) ((t*)((char*)(p)-offsetof(t,m)))
typedef uint8_t u8;
struct mutex{int locked;};
static void mutex_init(struct mutex*m){m->locked=0;}
static void mutex_lock(struct mutex*m){assert(!m->locked);m->locked=1;}
static void mutex_unlock(struct mutex*m){assert(m->locked);m->locked=0;}
struct device{int unused;};
struct mipi_dsi_msg{u8 channel,type;unsigned flags;size_t tx_len;const void*tx_buf;size_t rx_len;void*rx_buf;};
struct mipi_dsi_device{u8 channel,lanes;int format;unsigned mode_flags;};
struct mipi_dsi_packet{size_t size;u8 header[4];size_t payload_length;const u8*payload;};
struct mipi_dsi_host;
struct mipi_dsi_host_ops{int(*attach)(struct mipi_dsi_host*,struct mipi_dsi_device*);int(*detach)(struct mipi_dsi_host*,struct mipi_dsi_device*);ssize_t(*transfer)(struct mipi_dsi_host*,const struct mipi_dsi_msg*);};
struct mipi_dsi_host{struct device*dev; const struct mipi_dsi_host_ops*ops;};
struct s10_host_backend{int(*link_ready)(void*);int(*write_packet)(void*,const struct mipi_dsi_packet*,bool);int(*read_packet)(void*,const struct mipi_dsi_packet*,bool,void*,size_t);int(*write_ack_packet)(void*,const struct mipi_dsi_packet*,bool);};
struct s10_host_review{struct mipi_dsi_host host;struct mutex lock;struct mipi_dsi_device*peripheral;const struct s10_host_backend*backend;void*ctx;};
static int packet_calls,ready_fail,write_fail,create_fail,writes;static bool seen_lpm;static u8 seen_type;
static int mipi_dsi_create_packet(struct mipi_dsi_packet*p,const struct mipi_dsi_msg*m){
 packet_calls++;if(create_fail)return -EIO;memset(p,0,sizeof(*p));p->header[0]=m->type;return 0;
}
static int ready(void*ctx){(void)ctx;return ready_fail;}
static int write_packet(void*ctx,const struct mipi_dsi_packet*p,bool lpm){(void)ctx;writes++;seen_lpm=lpm;seen_type=p->header[0];return write_fail;}
static int read_result=1,ack_result,read_calls,ack_calls;
static int read_packet(void*ctx,const struct mipi_dsi_packet*p,bool lpm,void*out,size_t cap){
 (void)ctx;(void)lpm;assert(p->header[0]==6);read_calls++;
 if(read_result>0 && (size_t)read_result<=cap)memset(out,0x42,(size_t)read_result);
 return read_result;
}
static int write_ack_packet(void*ctx,const struct mipi_dsi_packet*p,bool lpm){
 (void)ctx;(void)p;(void)lpm;ack_calls++;return ack_result;
}
static const struct s10_host_backend backend={ready,write_packet,read_packet,write_ack_packet};
static const struct s10_host_backend no_rx={ready,write_packet,NULL,NULL};
'''
tail=r'''
int main(void){
 struct s10_host_review h;struct device dev={0};u8 cmd=4,out[128]={0};
 struct mipi_dsi_device d={.lanes=4,.format=MIPI_DSI_FMT_RGB888};
 struct mipi_dsi_msg m={.type=MIPI_DSI_DCS_READ,.tx_len=1,.tx_buf=&cmd,.rx_len=1,.rx_buf=out};
 assert(!s10_host_review_init(&h,&dev,&backend,NULL));
 assert(h.host.ops->transfer(&h.host,&m)==-ENODEV);
 assert(!h.host.ops->attach(&h.host,&d));
 assert(h.host.ops->transfer(&h.host,&m)==1&&out[0]==0x42&&read_calls==1);
 m.flags=MIPI_DSI_MSG_REQ_ACK;assert(h.host.ops->transfer(&h.host,&m)==1);m.flags=0;
 m.rx_len=128;read_result=128;assert(h.host.ops->transfer(&h.host,&m)==128);
 m.rx_len=129;assert(h.host.ops->transfer(&h.host,&m)==-EINVAL);m.rx_len=1;
 m.rx_buf=NULL;assert(h.host.ops->transfer(&h.host,&m)==-EINVAL);m.rx_buf=out;
 m.tx_len=2;assert(h.host.ops->transfer(&h.host,&m)==-EINVAL);m.tx_len=1;
 read_result=0;assert(h.host.ops->transfer(&h.host,&m)==-ENODATA);
 read_result=2;assert(h.host.ops->transfer(&h.host,&m)==-EPROTO);
 read_result=-ETIMEDOUT;assert(h.host.ops->transfer(&h.host,&m)==-ETIMEDOUT);
 h.backend=&no_rx;assert(h.host.ops->transfer(&h.host,&m)==-EOPNOTSUPP);
 h.backend=&backend;ready_fail=-EBUSY;assert(h.host.ops->transfer(&h.host,&m)==-EBUSY);ready_fail=0;
 m.type=MIPI_DSI_DCS_SHORT_WRITE;m.rx_len=0;m.rx_buf=NULL;m.flags=MIPI_DSI_MSG_REQ_ACK;
 assert(h.host.ops->transfer(&h.host,&m)==1&&ack_calls==1);
 ack_result=-EPROTO;assert(h.host.ops->transfer(&h.host,&m)==-EPROTO);
 ack_result=1;assert(h.host.ops->transfer(&h.host,&m)==-EIO);
 h.backend=&no_rx;assert(h.host.ops->transfer(&h.host,&m)==-EOPNOTSUPP);
 m.flags=0;assert(h.host.ops->transfer(&h.host,&m)==1&&writes==1);
 assert(!h.host.ops->detach(&h.host,&d));
 puts("18 standard host RX/ACK checks PASS (mock packet API and backend)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
