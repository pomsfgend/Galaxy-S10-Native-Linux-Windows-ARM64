#include "splash_player.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
static void le16(uint8_t*p,unsigned v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
static void le32(uint8_t*p,unsigned v){for(unsigned i=0;i<4;i++)p[i]=(uint8_t)(v>>(i*8));}
static size_t fixture(uint8_t*b){
    const unsigned width=180,height=380,n=2,colors=2;
    memcpy(b,"GSPLSH01",8);le16(b+8,width);le16(b+10,height);le16(b+12,n);le16(b+14,colors);le32(b+16,1000);
    size_t off=44;
    for(unsigned frame=0;frame<n;frame++){
        uint8_t*e=b+20+12*frame;size_t start=off;le32(e,(unsigned)start);le32(e+8,frame*500);
        const uint8_t palette[]={1,2,3,7,8,9};
        memcpy(b+off,palette,sizeof palette);off+=sizeof palette;
        unsigned rest=width*height;
        while(rest){unsigned run=rest>255?255:rest;b[off++]=(uint8_t)run;b[off++]=(uint8_t)frame;rest-=run;}
        le32(e+4,(unsigned)(off-start));
    }
    return off;
}
int main(void){
    uint8_t buf[2048];size_t n=fixture(buf);gs_player p;
    gs_pixel*out=malloc(GS_PIXELS*sizeof *out);assert(out);
    assert(gs_open(&p,buf,n));assert(gs_tick(&p,0,0,out,GS_PIXELS)==GS_FRAME);
    assert(out[0].Blue==3&&out[0].Green==2&&out[0].Red==1);
    assert(out[GS_PIXELS-1].Blue==3);
    assert(gs_tick(&p,250,0,out,GS_PIXELS)==GS_IDLE);
    assert(gs_tick(&p,400,1,out,GS_PIXELS)==GS_STOP);
    assert(gs_tick(&p,500,0,out,GS_PIXELS)==GS_STOP);
    assert(gs_open(&p,buf,n));assert(gs_tick(&p,500,0,out,GS_PIXELS)==GS_FRAME);
    assert(out[0].Blue==9&&out[0].Red==7);assert(gs_tick(&p,1000,0,out,GS_PIXELS)==GS_STOP);
    assert(gs_open(&p,buf,n));assert(gs_tick(&p,0,0,out,GS_PIXELS-1)==GS_BAD);
    assert(!gs_open(&p,buf,n-1));
    buf[50]=0;assert(!gs_open(&p,buf,n));
    free(out);puts("PASS: splash synthetic frames, alert stop, time bound, malformed data");return 0;
}
