#include "touch_pointer_core.h"
bool touch_map_point(const touch_map*m,uint16_t x,uint16_t y,touch_point*out){
 if(!m||!out||!m->CornersVerified||m->Width<2||m->Height<2||m->Width>4096||m->Height>4096||x>4095||y>4095)return false;
 uint32_t a=x,b=y;
 switch(m->Rotation){
 case TOUCH_ROT_0:break;
 case TOUCH_ROT_90:a=4095-y;b=x;break;
 case TOUCH_ROT_180:a=4095-x;b=4095-y;break;
 case TOUCH_ROT_270:a=y;b=4095-x;break;
 default:return false;
 }
 if(m->MirrorX)a=4095-a;
 if(m->MirrorY)b=4095-b;
 out->X=(uint16_t)(a*(m->Width-1u)/4095u);out->Y=(uint16_t)(b*(m->Height-1u)/4095u);return true;
}
bool touch_core_init(touch_core*c,const touch_map*m){
 touch_point p={0};if(!c||!touch_map_point(m,0,0,&p))return false;
 *c=(touch_core){.Map=*m};return true;
}
void touch_core_fault(touch_core*c){if(c){c->Fault=true;c->Head=0;c->Count=0;c->Active=false;}}
static bool enqueue(touch_core*c,const struct Y771Event*e,bool down){
 if(c->Count>=TOUCH_QUEUE_MAX)return false;
 touch_point p={.Down=down};
 if(!touch_map_point(&c->Map,e->x,e->y,&p))return false;
 c->Queue[(c->Head+c->Count)%TOUCH_QUEUE_MAX]=p;c->Count++;return true;
}
bool touch_core_feed(touch_core*c,const uint8_t*b,size_t n){
 if(!c||c->Fault)return false;
 if(!b||n<8||n>Y771_BATCH_MAX*8||n%8)goto Fault;
 size_t expected=0;if(!y771_batch_length(b,8,&expected))goto Fault;
 if(!expected){if(n==8)return true;goto Fault;} /* Empty FIFO is never a synthesized lift. */
 if(expected!=n)goto Fault;
 touch_core Next=*c;
 for(size_t i=0;i<n;i+=8){
  struct Y771Event e;enum Y771Kind k=y771_decode(b+i,8,&e);
  if(k==Y771_INVALID)goto Fault;
  if(k!=Y771_COORD){if(k!=Y771_EMPTY&&Next.Active)goto Fault;continue;}
  if(!e.normal_finger){if(Next.Active||e.action!=3)goto Fault;continue;}
  if(e.action==1){
   if(Next.Active)goto Fault; // single contact only; ambiguous multi-touch cancels entire session
   Next.Active=true;Next.ActiveId=e.contact_id;if(!enqueue(&Next,&e,true))goto Fault;
  }else if(e.action==2){
   if(!Next.Active)continue; // finger held at startup, no press seen
   if(Next.ActiveId!=e.contact_id||!enqueue(&Next,&e,true))goto Fault;
  }else if(e.action==3){
   if(!Next.Active)continue;
   if(Next.ActiveId!=e.contact_id||!enqueue(&Next,&e,false))goto Fault;
   Next.Active=false;
  }
 }
 *c=Next;return true;
Fault:touch_core_fault(c);return false;
}
bool touch_core_get(touch_core*c,touch_point*out){
 if(!c||!out||c->Fault||!c->Count)return false;
 *out=c->Queue[c->Head];c->Head=(c->Head+1)%TOUCH_QUEUE_MAX;c->Count--;return true;
}
static bool hit(const touch_point*p,const touch_hitbox*b,unsigned n,unsigned*item){
 if(!b||!item||n>32)return false;
 bool found=false;for(unsigned i=0;i<n;i++)if(b[i].X0<b[i].X1&&b[i].Y0<b[i].Y1&&p->X>=b[i].X0&&p->X<b[i].X1&&p->Y>=b[i].Y0&&p->Y<b[i].Y1){
  if(found)return false;
  *item=b[i].Item;found=true;
 }
 return found;
}
bool touch_tap_event(touch_tap*t,const touch_point*p,const touch_hitbox*b,unsigned n,unsigned*item){
 if(!t||!p||!item)return false;
 unsigned index=0;bool inside=hit(p,b,n,&index);
 if(p->Down){
  if(!t->Tracking){t->Tracking=true;if(inside){t->Armed=true;t->Item=index;t->X=p->X;t->Y=p->Y;}return false;}
  if(!t->Armed)return false;
  unsigned dx=t->X>p->X?t->X-p->X:p->X-t->X,dy=t->Y>p->Y?t->Y-p->Y:p->Y-t->Y;
  if(!inside||index!=t->Item||dx>40||dy>40){t->Armed=false;t->Item=UINT32_MAX;}return false;
 }
 bool ok=t->Armed&&inside&&index==t->Item;
 unsigned dx=t->X>p->X?t->X-p->X:p->X-t->X,dy=t->Y>p->Y?t->Y-p->Y:p->Y-t->Y;
 t->Armed=false;t->Tracking=false;t->Item=0;
 if(ok&&dx<=40&&dy<=40){*item=index;return true;}return false;
}
