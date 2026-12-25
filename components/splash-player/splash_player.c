#include "splash_player.h"
#define H 20u
#define I 12u
static uint16_t u16(const uint8_t *p){return (uint16_t)p[0]|((uint16_t)p[1]<<8);}
static uint32_t u32(const uint8_t *p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static int spans(const uint8_t *f,size_t n,unsigned colors,size_t pixels){size_t off=3u*colors,total=0;if(n<off||(n-off)%2)return 0;for(;off<n;off+=2){unsigned run=f[off],idx=f[off+1];if(!run||idx>=colors||run>pixels-total)return 0;total+=run;}return total==pixels;}
void gs_stop(gs_player *p){if(p)p->stopped=1;}
int gs_open(gs_player *p,const uint8_t *b,size_t n){
 static const uint8_t magic[8]={'G','S','P','L','S','H','0','1'}; unsigned i;size_t expect;
 if(!p)return 0;
 p->stopped=1;p->last=-1;p->bytes=0;
 if(!b||n<H||n>GS_MAX_BYTES)return 0;
 for(i=0;i<8;i++)if(b[i]!=magic[i])return 0;
 p->width=u16(b+8);p->height=u16(b+10);p->count=u16(b+12);p->colors=u16(b+14);p->duration=u32(b+16);
 if(!((p->width==180&&p->height==380)||(p->width==360&&p->height==760))||p->count==0||p->count>10||p->colors<2||p->colors>128||p->duration!=500u*p->count)return 0;
 expect=H+I*p->count;if(expect>n)return 0;
 for(i=0;i<p->count;i++){const uint8_t *e=b+H+I*i;size_t fileoff=u32(e),len=u32(e+4);if(fileoff!=expect||len>n-expect||u32(e+8)!=500u*i||!spans(b+fileoff,len,p->colors,(size_t)p->width*p->height))return 0;expect+=len;}
 if(expect!=n)return 0;
 p->bytes=b;p->length=n;p->stopped=0;return 1;
}
static int render(gs_player *p,int frame,gs_pixel *o,size_t count){
 if(!o||count<GS_PIXELS)return 0;
 const uint8_t *e=p->bytes+H+I*frame;size_t off=u32(e),n=u32(e+4),k=3u*p->colors;
 if(off<H+I*p->count||off>p->length||n>p->length-off)return 0;
 const uint8_t *f=p->bytes+off;
 if(!spans(f,n,p->colors,(size_t)p->width*p->height))return 0;
 unsigned scale=GS_DISPLAY_WIDTH/p->width, x=0,y=0;
 for(;k<n;k+=2){unsigned runs=f[k],idx=f[k+1];const uint8_t *c=f+3u*idx;gs_pixel px={c[2],c[1],c[0],0};
  while(runs--){size_t base=(size_t)y*scale*GS_DISPLAY_WIDTH+(size_t)x*scale;for(unsigned i=0;i<scale;i++)o[base+i]=px;
   if(++x==p->width){size_t row=(size_t)y*scale*GS_DISPLAY_WIDTH;for(unsigned j=1;j<scale;j++)for(unsigned i=0;i<GS_DISPLAY_WIDTH;i++)o[row+(size_t)j*GS_DISPLAY_WIDTH+i]=o[row+i];x=0;y++;}}}
 return y==p->height&&x==0;
}
gs_result gs_tick(gs_player *p,uint32_t t,int alert,gs_pixel *out,size_t count){if(!p||!p->bytes)return GS_BAD;if(p->stopped)return GS_STOP;if(alert||t>=p->duration){gs_stop(p);return GS_STOP;}int frame=(int)(t/500u);if(frame<=p->last)return GS_IDLE;if(!render(p,frame,out,count)){gs_stop(p);return GS_BAD;}p->last=frame;return GS_FRAME;}
