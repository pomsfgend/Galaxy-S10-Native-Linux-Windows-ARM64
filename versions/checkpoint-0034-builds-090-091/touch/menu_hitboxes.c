#include "menu_hitboxes.h"
bool G973fTouchMenuBoxes(const ru_page *p,const ru_layout *f,touch_hitbox *boxes,unsigned cap,unsigned *count)
{
 if(!count)return false;
 *count=0;
 if(!p||!f||!boxes||!cap||p->Overflow||p->Count>RU_LINES||f->Count>RU_ROWS||
    f->Width>65535||f->Height>65535||!f->PanelW||f->X>=f->Width||f->PanelW>f->Width-f->X)return false;
 unsigned n=0,last=RU_LINES,previousBottom=0;
 for(unsigned i=0;i<f->Count;i++){
   const ru_row *r=&f->Rows[i];
   if(r->Line>=p->Count||!r->H||r->Y<previousBottom||r->Y>=f->Height||r->H>f->Height-r->Y)return false;
   previousBottom=r->Y+r->H;
   if(p->Lines[r->Line].Style!=RU_ITEM){last=RU_LINES;continue;}
   if(last==r->Line){if(r->First||r->Y!=boxes[n-1].Y1)return false;boxes[n-1].Y1=(uint16_t)(previousBottom);continue;}
   if(!r->First||n>=cap)return false;
   for(unsigned j=0;j<n;j++)if(boxes[j].Item==r->Line)return false;
   boxes[n++]=(touch_hitbox){(uint16_t)f->X,(uint16_t)r->Y,(uint16_t)(f->X+f->PanelW),(uint16_t)(previousBottom),r->Line};
   last=r->Line;
 }
 *count=n;return true;
}
