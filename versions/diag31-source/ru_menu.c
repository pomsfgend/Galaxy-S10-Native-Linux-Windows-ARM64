#include "ru_menu.h"
typedef struct {uint16_t Code,Width;uint32_t Offset;} ru_glyph;
#include "ru_font_data.h"
static const ru_glyph* glyph(uint16_t c){
 unsigned a=0,b=sizeof(glyphs)/sizeof(glyphs[0]);
 while(a<b){unsigned i=a+(b-a)/2;if(glyphs[i].Code<c)a=i+1;else b=i;}
 if(a<sizeof(glyphs)/sizeof(glyphs[0])&&glyphs[a].Code==c)return &glyphs[a];
 return c=='?'?&glyphs[0]:glyph('?');
}
void ru_reset(ru_page*p){p->Count=0;p->Overflow=false;}
bool ru_add(ru_page*p,const uint16_t*s,ru_style style,bool selected){
 if(!p||!s||p->Overflow)return false;
 while(*s){
  if(p->Count>=RU_LINES){p->Overflow=true;return false;}
  ru_line*l=&p->Lines[p->Count++];l->Length=0;l->Style=style;l->Selected=selected;
  while(*s&&*s!='\r'&&*s!='\n'){if(l->Length+1>=RU_TEXT){p->Overflow=true;return false;}l->Text[l->Length++]=*s++;}
  l->Text[l->Length]=0;if(*s=='\r')s++;if(*s=='\n')s++;
  if(!l->Length)l->Style=RU_GAP;
 }
 return true;
}
static unsigned scale_for(ru_style s,unsigned base){switch(s){case RU_TITLE:return base*125/100;case RU_SUBTITLE:case RU_FOOTER:return base*78/100;case RU_BODY:return base*90/100;default:return base;}}
static unsigned width_glyph(uint16_t c,unsigned scale){return (glyph(c)->Width*scale+99)/100;}
static unsigned take(const ru_line*l,unsigned pos,unsigned limit,unsigned scale){
 unsigned n=0,w=0,last=0;
 while(pos+n<l->Length){unsigned a=width_glyph(l->Text[pos+n],scale);if(w+a>limit)break;w+=a;if(l->Text[pos+n]==' ')last=n;n++;}
 if(pos+n<l->Length&&last>0&&last>=n/2)n=last;
 return n;
}
bool ru_fit(const ru_page*p,unsigned w,unsigned h,ru_layout*out){
 if(!p||!out||p->Overflow||w<480||w>4096||h<480||h>4096)return false;
 for(unsigned b=85;b>=40;b-=5){
  ru_layout f={.Width=w,.Height=h,.PanelW=w*3/4,.X=w/8};unsigned y=h/20;bool bad=false;
  for(unsigned i=0;i<p->Count&&!bad;i++){
   const ru_line*l=&p->Lines[i];unsigned pos=0,sc=scale_for(l->Style,b),pad=l->Style==RU_ITEM?12*b/100:8*b/100;
   if(l->Style==RU_GAP){y+=20*b/100;continue;}
   unsigned max=f.PanelW-64*b/100;
   do{
    unsigned n=take(l,pos,max,sc);if(!n||f.Count>=RU_ROWS){bad=true;break;}
    unsigned end=pos+n;while(end<l->Length&&l->Text[end]==' ')end++;
    bool last=end==l->Length;
    unsigned rh=(80*sc+99)/100+2*pad;
    if(y+rh>h-h/40){bad=true;break;}
    f.Rows[f.Count++]=(ru_row){i,pos,n,y,rh,sc,pos==0,last};y+=rh;
    if(last)y+=l->Style==RU_ITEM?6*b/100:8*b/100;
    pos=end;
   }while(pos<l->Length);
  }
  if(!bad&&f.Count){unsigned content=y-h/20;unsigned centered=(h-content)/2;unsigned shift=centered>h/20?centered-h/20:0;for(unsigned i=0;i<f.Count;i++)f.Rows[i].Y+=shift;f.Used=y+shift;*out=f;return true;}
 }
 return false;
}
static uint32_t blend(uint32_t bg,uint32_t fg,unsigned a){
 unsigned r=(((bg>>16)&255)*(15-a)+((fg>>16)&255)*a+7)/15;
 unsigned g=(((bg>>8)&255)*(15-a)+((fg>>8)&255)*a+7)/15;
 unsigned b=((bg&255)*(15-a)+(fg&255)*a+7)/15;
 return r<<16|g<<8|b;
}
bool ru_draw(const ru_page*p,const ru_layout*f,unsigned index,uint32_t*d,size_t n){
 if(!p||!f||!d||index>=f->Count)return false;
 const ru_row*r=&f->Rows[index];const ru_line*l=&p->Lines[r->Line];unsigned w=f->PanelW,h=r->H,scale=r->Scale;
 if(n!=(size_t)w*h||!scale||r->Start+r->Length>l->Length)return false;
 uint32_t bg=RU_BACKGROUND,fg=0x00E9EEF7u;
 if(l->Style==RU_ITEM){bg=l->Selected?0x00273E58u:RU_BACKGROUND;fg=0x00FFFFFFu;}
 if(l->Style==RU_TITLE)fg=0x0085D7FFu;
 if(l->Style==RU_SUBTITLE||l->Style==RU_FOOTER)fg=0x00A7B9CFu;
 for(size_t i=0;i<n;i++)d[i]=bg;
 if(l->Style==RU_ITEM&&l->Selected)for(unsigned y=0;y<h;y++)for(unsigned x=0;x<5&&x<w;x++)d[(size_t)y*w+x]=0x0085D7FFu;
 unsigned x=32*scale/100,gh=(80*scale+99)/100,top=(h-gh)/2;
 if(l->Style==RU_TITLE||l->Style==RU_SUBTITLE){unsigned tw=0;for(unsigned i=0;i<r->Length;i++)tw+=width_glyph(l->Text[r->Start+i],scale);if(tw<w)x=(w-tw)/2;}
 for(unsigned i=0;i<r->Length;i++){
  const ru_glyph*g=glyph(l->Text[r->Start+i]);unsigned gw=(g->Width*scale+99)/100;
  if(x+gw>w||top+gh>h)return false;
  for(unsigned y=0;y<gh;y++)for(unsigned z=0;z<gw;z++){
   unsigned src=(y*100/scale)*g->Width+z*100/scale;unsigned byte=alpha4[g->Offset+src/2];unsigned a=(src&1)?byte&15:byte>>4;
   if(a)d[(size_t)(top+y)*w+x+z]=blend(bg,fg,a);
  }
  x+=gw;
 }
 return true;
}
