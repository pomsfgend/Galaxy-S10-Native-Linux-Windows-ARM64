# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess,sys
s=Path(sys.argv[1]).read_text()
body=s[s.index("struct s10_rx_fifo {"):s.index("/* s6e3ha9 (beyond1")]
head=r'''
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <assert.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
typedef uint8_t u8;typedef uint32_t u32;
#define __maybe_unused
#define BIT(i) (1u<<(i))
#define DIV_ROUND_UP(n,d) (((n)+(d)-1)/(d))
#define MIPI_DSI_RX_ACKNOWLEDGE_AND_ERROR_REPORT 0x02
#define MIPI_DSI_RX_END_OF_TRANSMISSION 0x08
#define MIPI_DSI_RX_DCS_SHORT_READ_RESPONSE_1BYTE 0x21
#define MIPI_DSI_RX_DCS_SHORT_READ_RESPONSE_2BYTE 0x22
#define MIPI_DSI_RX_DCS_LONG_READ_RESPONSE 0x1c
#define MIPI_DSI_SET_MAXIMUM_RETURN_PACKET_SIZE 0x37
#define MIPI_DSI_DCS_READ 0x06
#define DSIM_RX_FIFO_MAX_DEPTH 64
#define DSIM_RXFIFO 0x60
#define DSIM_FIFOCTRL 0x68
#define DSIM_FIFOCTRL_EMPTY_RX BIT(12)
#define DSIM_FIFOCTRL_EMPTY_PH_SFR BIT(10)
#define DSIM_FIFOCTRL_EMPTY_PL_SFR BIT(8)
#define DSIM_ESCMODE 0x2c
#define DSIM_ESCMODE_CMD_LPDT BIT(7)
#define DSIM_INTSRC 0x50
#define DSIM_INTSRC_BTA_TOUT BIT(20)
#define DSIM_INTSRC_RX_DATA_DONE BIT(18)
#define DSIM_INTSRC_ERR_RX_ECC BIT(15)
#define DSIM_INTSRC_RX_CRC BIT(14)
#define DSIM_PKTHDR 0x58
#define DSIM_PKTHDR_BTA BIT(24)
#define DSIM_PKTHDR_DATA 0x1ffffff
#define S10_DSIM_RX_EVENTS (DSIM_INTSRC_BTA_TOUT|DSIM_INTSRC_RX_DATA_DONE|DSIM_INTSRC_ERR_RX_ECC|DSIM_INTSRC_RX_CRC)
#define USEC_PER_MSEC 1000
struct s10_decon{u8*dsim;int panel_lock;};
#define lockdep_assert_held(x) assert(*(x)==1)
struct mock_fifo{u32 q[70];size_t n,i;};
static bool empty(void*ptr){struct mock_fifo*f=ptr;return f->i>=f->n;}
static u32 word(void*ptr){struct mock_fifo*f=ptr;assert(f->i<f->n);return f->q[f->i++];}
static struct mock_fifo mock_rx,staged;static u8 bank[256];static int reads,writes,wait_error,poll_error,owner_error,faults;
static u32 end_status,headers[2];static unsigned ph_writes;
static u32 readl(u8*p){u32 v=0;reads++;if(p-bank==DSIM_RXFIFO)return word(&mock_rx);if(p-bank==DSIM_FIFOCTRL){memcpy(&v,p,4);return v|(empty(&mock_rx)?DSIM_FIFOCTRL_EMPTY_RX:0);}memcpy(&v,p,4);return v;}
static void writel(u32 v,u8*p){writes++;if(p-bank==DSIM_PKTHDR){assert(ph_writes<2);headers[ph_writes++]=v;}memcpy(p,&v,4);}
static int s10_dsim_wait_ph_empty(struct s10_decon*p){(void)p;return wait_error;}
#define readl_poll_timeout(addr,val,cond,sleep,timeout) (mock_rx=staged,(val)=end_status,(poll_error)?-ETIMEDOUT:((cond)?0:-ETIMEDOUT))
static int verify(void*x){(void)x;return owner_error;}
static void mark_fault(void*x){(void)x;faults++;}
static void reset(void){u32 f=DSIM_FIFOCTRL_EMPTY_PH_SFR|DSIM_FIFOCTRL_EMPTY_PL_SFR;memset(bank,0,sizeof(bank));memcpy(bank+DSIM_FIFOCTRL,&f,4);mock_rx=(struct mock_fifo){0};staged=(struct mock_fifo){0};reads=writes=wait_error=poll_error=owner_error=faults=0;ph_writes=0;end_status=DSIM_INTSRC_RX_DATA_DONE;}
'''
tail=r'''
int main(void){
 u8 out[128];memset(out,0xa5,sizeof(out));
 struct mock_fifo m={.q={0x0000ab21},.n=1};struct s10_rx_fifo f={empty,word,&m};
 assert(s10_dsim_rx_parse(&f,out,1,false)==1&&out[0]==0xab);
 m=(struct mock_fifo){.q={0x341222},.n=1};assert(s10_dsim_rx_parse(&f,out,2,false)==2&&out[0]==0x12&&out[1]==0x34);
 m=(struct mock_fifo){.q={2,0x51c,0x44332211,0x55,8},.n=5};assert(s10_dsim_rx_parse(&f,out,5,false)==5&&out[4]==0x55);
 m=(struct mock_fifo){.q={2,8},.n=2};assert(s10_dsim_rx_parse(&f,NULL,0,true)==0);
 m=(struct mock_fifo){.q={0x10002},.n=1};assert(s10_dsim_rx_parse(&f,NULL,0,true)==-EPROTO);
 m=(struct mock_fifo){.q={0x51c,0x44332211,0x55},.n=3};out[0]=0xa5;assert(s10_dsim_rx_parse(&f,out,4,false)==-EMSGSIZE&&out[0]==0xa5);
 m=(struct mock_fifo){.q={0x51c,0x44332211},.n=2};assert(s10_dsim_rx_parse(&f,out,5,false)==-EPROTO&&out[0]==0xa5);
 m=(struct mock_fifo){.q={0x0000ab61},.n=1};assert(s10_dsim_rx_parse(&f,out,1,false)==-EPROTO);
 m=(struct mock_fifo){.q={0x0000ab21,0x0000cd21},.n=2};assert(s10_dsim_rx_parse(&f,out,1,false)<0&&out[0]==0xa5);
 m=(struct mock_fifo){.q={2},.n=1};assert(s10_dsim_rx_parse(&f,out,1,false)==-ENODATA);
 m=(struct mock_fifo){.q={0x801c},.n=1};assert(s10_dsim_rx_parse(&f,out,127,false)==-EMSGSIZE);
 m=(struct mock_fifo){.q={0x0000ab21,8,2},.n=3};assert(s10_dsim_rx_parse(&f,out,1,false)==-EPROTO);
 struct s10_decon p={bank,1};
 reset();staged=(struct mock_fifo){.q={0x00001221},.n=1};assert(s10_dsim_native_dcs_read(&p,0x04,out,1,false,verify,mark_fault,NULL)==1&&out[0]==0x12);
 assert(headers[0]==0x137&&headers[1]==(DSIM_PKTHDR_BTA|0x406)&&!faults);
 reset();owner_error=-EBUSY;assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-EBUSY&&!reads&&!writes);
 reset();assert(s10_dsim_native_dcs_read(&p,4,out,1,true,verify,mark_fault,NULL)==-EAGAIN&&!writes);
 reset();mock_rx=(struct mock_fifo){.q={2},.n=1};assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-EBUSY&&!writes);
 reset();wait_error=-ETIMEDOUT;assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-ETIMEDOUT&&faults==1&&ph_writes==1);
 reset();poll_error=1;assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-ETIMEDOUT&&faults==1);
 reset();end_status=DSIM_INTSRC_RX_CRC;assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-EPROTO&&faults==1);
 reset();staged=(struct mock_fifo){.q={0x10002},.n=1};assert(s10_dsim_native_dcs_read(&p,4,out,1,false,verify,mark_fault,NULL)==-EPROTO&&faults==1);
 puts("20 RX/ACK parser and transaction fixtures PASS (mock register/FIFO; no panel access)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
