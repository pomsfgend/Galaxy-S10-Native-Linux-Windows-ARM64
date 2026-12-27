/* SPDX-License-Identifier: GPL-2.0-only
 * Synthetic host fixture for the pure framing core; no driver/device.
 */
#include "s10_hid_framing.h"
#include <assert.h>
#include <string.h>
#include <stdio.h>
static void event(uint8_t *e,unsigned tid,unsigned state,unsigned x,unsigned y,unsigned left,unsigned type)
{
    memset(e,0,S10_EVENT_SIZE);
    e[0]=(uint8_t)((state<<6)|(tid<<2));
    e[1]=(uint8_t)(x>>4);e[2]=(uint8_t)(y>>4);e[3]=(uint8_t)((x&15)<<4|(y&15));
    e[6]=(uint8_t)((type>>2)<<6);e[7]=(uint8_t)(left|((type&3)<<6));
}
static uint16_t u16(const uint8_t *p){return (uint16_t)(p[0]|((unsigned)p[1]<<8));}
int main(void)
{
    struct s10_state s={0}, before;
    struct s10_frame out[S10_BATCH_MAX_FRAMES];
    uint8_t in[31*8]={0};
    size_t n; unsigned st,i;
    assert(s10_report_descriptor_size==654);
    event(in,1,1,0x123,0x456,0,0);
    in[7]|=0x20; /* max_energy flag must not add 32 events */
    st=s10_decode_batch(&s,in,8,0x5432,out,S10_BATCH_MAX_FRAMES,&n);
    assert(st==0&&n==1&&out[0].report[0]==0x54&&out[0].report[1]==1&&out[0].report[2]==0&&
           u16(out[0].report+3)==0x123&&u16(out[0].report+5)==0x456&&u16(out[0].report+61)==0x5432&&
           out[0].report[63]==1&&!out[0].move_only);
    event(in,1,2,5,6,2,0); event(in+8,1,3,5,6,1,0); event(in+16,1,1,100,200,0,0);
    st=s10_decode_batch(&s,in,24,1,out,S10_BATCH_MAX_FRAMES,&n);
    assert(st==0&&n==3&&out[0].move_only&&out[0].report[1]==1&&out[1].report[1]==0&&
           !out[1].move_only&&out[2].report[1]==1&&!out[2].move_only&&u16(out[2].report+3)==100);
    event(in,2,1,4095,4095,0,0);
    st=s10_decode_batch(&s,in,8,2,out,S10_BATCH_MAX_FRAMES,&n);
    assert(st==0&&n==1&&out[0].report[63]==2&&out[0].report[8]==1&&u16(out[0].report+9)==4095);
    event(in,1,2,250,450,1,0);event(in+8,2,2,300,400,0,0);
    st=s10_decode_batch(&s,in,16,3,out,S10_BATCH_MAX_FRAMES,&n);
    assert(st==0&&n==1&&out[0].move_only&&u16(out[0].report+3)==250&&u16(out[0].report+9)==300);
    event(in,3,1,22,33,0,1); /* not an allowed touch type */
    assert(s10_decode_batch(&s,in,8,4,out,S10_BATCH_MAX_FRAMES,&n)==0&&n==0&&!s.contacts[2].down);
    event(in,0,1,0,0,0,0);
    assert(s10_decode_batch(&s,in,8,4,out,S10_BATCH_MAX_FRAMES,&n)==0&&n==0);
    before=s;event(in,3,1,3,3,0,0);
    assert(s10_decode_batch(&s,in,8,5,out,2,&n)==S10_INVALID_ARGUMENT&&n==0&&!memcmp(&s,&before,sizeof(s)));
    assert(s10_decode_batch(&s,in,7,5,out,S10_BATCH_MAX_FRAMES,&n)==S10_INVALID_ARGUMENT&&!memcmp(&s,&before,sizeof(s)));
    assert(s10_decode_batch(&s,in,16,5,out,S10_BATCH_MAX_FRAMES,&n)==S10_INVALID_ARGUMENT&&!memcmp(&s,&before,sizeof(s)));
    event(in,1,2,77,88,2,0);
    assert(s10_decode_batch(&s,in,8,6,out,S10_BATCH_MAX_FRAMES,&n)==S10_PARTIAL&&n==1&&u16(out[0].report+3)==77);
    assert(s10_repeat(&s,7,out,1)==1&&out[0].move_only&&out[0].report[63]==2);
    memset(in,0,8);in[0]=(2<<2)|1;in[2]=0x20;
    assert(s10_decode_batch(&s,in,8,8,out,S10_BATCH_MAX_FRAMES,&n)==S10_REINIT_REQUIRED&&n==1&&
           out[0].report[63]==2&&out[0].report[1]==0&&out[0].report[7]==0);
    assert(s10_repeat(&s,9,out,1)==0);
    for(i=1;i<=10;i++)event(in+(i-1)*8,i,1,i,4095,10-i,0);
    assert(s10_decode_batch(&s,in,80,10,out,S10_BATCH_MAX_FRAMES,&n)==0&&n==10&&
           out[9].report[63]==10&&out[9].report[56]==9);
    assert(s10_release_all(&s,11,out,1)==1&&out[0].report[63]==10&&!out[0].move_only);
    for(i=0;i<10;i++)assert(out[0].report[1+i*6]==0);
    assert(s10_release_all(&s,12,out,1)==0);
    event(in,1,1,0,0,0,0);
    assert(s10_decode_batch(&s,in,8,13,out,S10_BATCH_MAX_FRAMES,&n)==0&&n==1);
    memset(in,0,8);in[0]=(1<<2)|1;in[1]=1;
    assert(s10_decode_batch(&s,in,8,13,out,S10_BATCH_MAX_FRAMES,&n)==S10_QUEUE_FULL&&n==1&&out[0].report[1]==0);
    event(in,1,1,0,0,0,0);
    assert(s10_decode_batch(&s,in,8,13,out,S10_BATCH_MAX_FRAMES,&n)==0&&n==1);
    event(in,1,2,0,0,31,0);
    assert(s10_decode_batch(&s,in,8,13,out,S10_BATCH_MAX_FRAMES,&n)==S10_OVERFLOW&&n==1&&out[0].report[1]==0);
    memset(in,0,8);in[0]=3;
    assert(s10_decode_batch(&s,in,8,14,out,S10_BATCH_MAX_FRAMES,&n)==S10_BAD_EVENT&&n==0);
    puts("synthetic HID framing fixtures PASS (not WDK, not hardware)");
    return 0;
}
