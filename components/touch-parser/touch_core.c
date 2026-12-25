#include "touch_core.h"
static unsigned delta(unsigned a,unsigned b){return a>b?a-b:b-a;}
static unsigned min2(unsigned a,unsigned b){return a<b?a:b;}
static unsigned max2(unsigned a,unsigned b){return a>b?a:b;}
bool tg_calibrate(const tg_cal*c,tg_geometry*g){
 if(!c||!g||!c->width_tenth_mm||!c->height_tenth_mm||c->width_tenth_mm>3000||c->height_tenth_mm>3000||c->tolerance>256)return false;
 for(unsigned i=0;i<4;i++)if(c->corner[i].x>4095||c->corner[i].y>4095)return false;
 tg_point a=c->corner[0],b=c->corner[1],d=c->corner[2],e=c->corner[3];unsigned t=c->tolerance;
 bool sw=delta(a.y,b.y)>delta(a.x,b.x);
 if(sw){a=(tg_point){a.y,a.x};b=(tg_point){b.y,b.x};d=(tg_point){d.y,d.x};e=(tg_point){e.y,e.x};}
 if(delta(a.y,b.y)>t||delta(d.y,e.y)>t||delta(a.x,d.x)>t||delta(b.x,e.x)>t||delta(a.x,b.x)<3072||delta(a.y,d.y)<3072)return false;
 if((b.x>a.x)!=(e.x>d.x)||(d.y>a.y)!=(e.y>b.y))return false;
 unsigned xl=(a.x+d.x+1)/2,xr=(b.x+e.x+1)/2,yt=(a.y+b.y+1)/2,yb=(d.y+e.y+1)/2;
 *g=(tg_geometry){min2(xl,xr),max2(xl,xr),min2(yt,yb),max2(yt,yb),sw,xr<xl,yb<yt,c->width_tenth_mm,c->height_tenth_mm,t};
 return true;
}
bool tg_init(tg_state*s,const tg_cal*c){if(!s)return false;*s=(tg_state){0};return s->ready=tg_calibrate(c,&s->geometry);}
static bool pos(tg_geometry*g,unsigned x,unsigned y,uint16_t*X,uint16_t*Y){
 if(g->swap){unsigned z=x;x=y;y=z;}
 if(x+g->tolerance<g->minx||x>g->maxx+g->tolerance||y+g->tolerance<g->miny||y>g->maxy+g->tolerance)return false;
 x=max2(g->minx,min2(x,g->maxx));y=max2(g->miny,min2(y,g->maxy));
 unsigned dx=g->maxx-g->minx,dy=g->maxy-g->miny;
 x=((x-g->minx)*4095+dx/2)/dx;y=((y-g->miny)*4095+dy/2)/dy;
 *X=(uint16_t)(g->revx?4095-x:x);*Y=(uint16_t)(g->revy?4095-y:y);return true;
}
static void le(uint8_t*p,unsigned v){p[0]=(uint8_t)v;p[1]=(uint8_t)(v>>8);}
static tg_result bad(tg_state*s){s->poisoned=true;return TG_BAD;}
tg_result tg_event(tg_state*s,const uint8_t p[8],uint8_t out[TG_REPORT_SIZE]){
 if(!s||!p||!out||!s->ready||s->poisoned)return TG_BAD;
 for(unsigned i=0;i<TG_REPORT_SIZE;i++)out[i]=0;
 if(p[0]==0)return TG_NO_REPORT; /* empty/no event */
 if((p[0]&3)!=0)return TG_NO_REPORT; /* caller must validate status before invoking */
 unsigned tid=(p[0]>>2)&15,act=p[0]>>6,type=((p[6]>>6)<<2)|(p[7]>>6);
 if(!tid||tid>TG_MAX||!act)return bad(s);
 tg_contact*c=&s->contacts[tid-1];bool report=false,release=false;
 if(act==3){
  if(c->ignored){c->ignored=false;return TG_NO_REPORT;}
  if(!c->down)return bad(s);
  c->down=false;report=true;release=true; /* last genuine point */
 }else{
  /* Palm/hover/stylus etc never produce finger presses. An unexpected change
   * during published contact poisons session; caller removes HID child. */
  if(type!=0&&type!=3&&type!=6){if(c->down)return bad(s);c->ignored=true;return TG_NO_REPORT;}
  if(c->ignored)return TG_NO_REPORT;
  if((act==1&&c->down)||(act==2&&!c->down))return bad(s);
  uint16_t X,Y;
  if(!pos(&s->geometry,((unsigned)p[1]<<4)|(p[3]>>4),((unsigned)p[2]<<4)|(p[3]&15),&X,&Y))return bad(s);
  c->x=X;c->y=Y;c->down=true;report=true;
 }
 if(!report)return TG_NO_REPORT;
 out[0]=1;unsigned count=0;
 for(unsigned i=0;i<TG_MAX;i++)if(s->contacts[i].down||(release&&i==tid-1)){
  uint8_t*q=&out[1+6*count++];q[0]=s->contacts[i].down?1:0;q[1]=(uint8_t)i;
  le(q+2,s->contacts[i].x);le(q+4,s->contacts[i].y);
 }
 out[TG_REPORT_SIZE-1]=(uint8_t)count;return TG_REPORT;
}
static bool append(uint8_t*out,unsigned cap,unsigned*i,const uint8_t*p,unsigned n){if(n>cap-*i)return false;for(unsigned j=0;j<n;j++)out[(*i)++]=p[j];return true;}
#define ADD(...) do{const uint8_t v[]={__VA_ARGS__};if(!append(out,cap,&i,v,sizeof(v)))return 0;}while(0)
unsigned tg_descriptor(const tg_geometry*g,uint8_t*out,unsigned cap){
 if(!g||!out||!g->width||!g->height||!cap)return 0;unsigned i=0;
 ADD(0x05,0x0d,0x09,0x04,0xa1,0x01,0x85,0x01);
 for(unsigned c=0;c<TG_MAX;c++){
  ADD(0x05,0x0d,0x09,0x22,0xa1,0x02,0xa4,0x09,0x42,0x15,0x00,0x25,0x01,0x75,0x01,0x95,0x01,0x81,0x02,
      0x75,0x07,0x95,0x01,0x81,0x03,0x09,0x51,0x15,0x00,0x25,0x09,0x75,0x08,0x95,0x01,0x81,0x02,
      0x05,0x01,0x09,0x30,0x16,0,0,0x26,0xff,0x0f,0x35,0x00,0x46,(uint8_t)g->width,(uint8_t)(g->width>>8),0x55,0x0e,0x65,0x11,0x75,0x10,0x95,0x01,0x81,0x02,
      0x09,0x31,0x46,(uint8_t)g->height,(uint8_t)(g->height>>8),0x81,0x02,0xb4,0xc0);
 }
 ADD(0x05,0x0d,0x09,0x54,0x15,0x00,0x25,0x0a,0x75,0x08,0x95,0x01,0x81,0x02,
     0x85,0x02,0x09,0x55,0x15,0x00,0x25,0x0a,0x75,0x08,0x95,0x01,0xb1,0x02,0xc0);
 return i;
}
