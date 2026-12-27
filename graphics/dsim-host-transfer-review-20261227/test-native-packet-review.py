# SPDX-License-Identifier: GPL-2.0-only
from pathlib import Path
import tempfile,subprocess,sys
s=Path(sys.argv[1]).read_text()
body=s[s.index("static int s10_dsim_write("):s.index("/* s6e3ha9 (beyond1")]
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
#define MIPI_DSI_DCS_SHORT_WRITE 0x05
#define MIPI_DSI_DCS_SHORT_WRITE_PARAM 0x15
#define MIPI_DSI_DCS_LONG_WRITE 0x39
#define MIPI_DSI_COMPRESSION_MODE 0x07
#define MIPI_DSI_PICTURE_PARAMETER_SET 0x0a
#define DSIM_ESCMODE 0x2c
#define DSIM_ESCMODE_CMD_LPDT (1u<<7)
#define DSIM_FIFOCTRL_EMPTY_PL_SFR (1u<<8)
#define DSIM_FIFOCTRL_EMPTY_PH_SFR (1u<<10)
#define DSIM_PKTHDR 0x58
#define DSIM_PKTHDR_DATA 0x1ffffff
#define DSIM_PAYLOAD 0x5c
#define DSIM_FIFOCTRL 0x68
#define DSIM_FIFOCTRL_NUM_PH_SFR(v) (((v)>>16)&0x3f)
#define DSIM_FIFOCTRL_PH_THRESHOLD 32
struct s10_decon {u8 *dsim;int panel_lock;};
struct mipi_dsi_packet{size_t size;u8 header[4];size_t payload_length;const u8 *payload;};
static u8 bank[256];
static unsigned writes,reads,payload_count;
static u32 last_header,payload_last;
static int wait_result,owner_result;
static u32 readl(u8*p){u32 v;reads++;memcpy(&v,p,4);return v;}
static void writel(u32 v,u8*p){writes++;if(p-bank==DSIM_PKTHDR)last_header=v;if(p-bank==DSIM_PAYLOAD){payload_count++;payload_last=v;}memcpy(p,&v,4);}
static int s10_dsim_wait_ph_empty(struct s10_decon*p){(void)p;return wait_result;}
#define lockdep_assert_held(x) assert(*(x)==1)
static int verify(void*ctx){(void)ctx;return owner_result;}
static void reset(void){memset(bank,0,sizeof(bank));writes=reads=payload_count=0;last_header=payload_last=0;wait_result=owner_result=0;u32 f=DSIM_FIFOCTRL_EMPTY_PH_SFR|DSIM_FIFOCTRL_EMPTY_PL_SFR;memcpy(bank+DSIM_FIFOCTRL,&f,4);}
'''
tail=r'''
int main(void){
 struct s10_decon p={bank,1};u8 data[128]={0x80,0x81,0x82,0x83};
 struct mipi_dsi_packet m={.size=4,.header={7,1,0,0}};
 reset();assert(!s10_dsim_native_packet_write(&p,&m,false,verify,NULL));assert(last_header==0x107&&writes==1);
 reset();owner_result=-EBUSY;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EBUSY&&!reads&&!writes);
 reset();assert(s10_dsim_native_packet_write(&p,&m,true,verify,NULL)==-EAGAIN&&!writes);
 reset();u32 lp=DSIM_ESCMODE_CMD_LPDT;memcpy(bank+DSIM_ESCMODE,&lp,4);assert(!s10_dsim_native_packet_write(&p,&m,true,verify,NULL));
 reset();u32 f=DSIM_FIFOCTRL_EMPTY_PH_SFR;memcpy(bank+DSIM_FIFOCTRL,&f,4);assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EBUSY&&!writes);
 reset();m.header[0]=0x47;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EINVAL&&!reads);m.header[0]=7;
 m.header[3]=1;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EINVAL);m.header[3]=0;
 m.header[2]=1;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EINVAL);m.header[2]=0;
 reset();m.header[0]=0x0a;m.header[1]=128;m.size=132;m.payload_length=128;m.payload=data;
 assert(!s10_dsim_native_packet_write(&p,&m,false,verify,NULL));assert(payload_count==32&&last_header==0x800a);
 reset();m.header[1]=127;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-EINVAL&&!reads);m.header[1]=128;
 reset();m.header[0]=0x15;m.header[1]=0x51;m.header[2]=0x80;m.size=4;m.payload_length=0;m.payload=NULL;
 assert(!s10_dsim_native_packet_write(&p,&m,false,verify,NULL));assert(last_header==0x805115);
 reset();wait_result=-ETIMEDOUT;assert(s10_dsim_native_packet_write(&p,&m,false,verify,NULL)==-ETIMEDOUT);
 reset();u8 legacy[]={1};assert(!s10_dsim_write(&p,MIPI_DSI_COMPRESSION_MODE,legacy,1)&&last_header==0x107);
 reset();u8 dcs[]={0x51,0x80};assert(!s10_dsim_dcs_write(&p,dcs,2)&&last_header==0x239&&payload_last==0x8051);
 reset();f=32u<<16;memcpy(bank+DSIM_FIFOCTRL,&f,4);assert(s10_dsim_write(&p,MIPI_DSI_COMPRESSION_MODE,legacy,1)==-EBUSY&&!writes);
 puts("15 native packet sender checks PASS (mock register bank; no hardware)");
}
'''
with tempfile.TemporaryDirectory() as d:
 p=Path(d)/"test.c";p.write_text(head+body+tail);exe=Path(d)/"test"
 subprocess.run(["cc","-std=c17","-Wall","-Wextra","-Werror",str(p),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
