#ifndef G973F_MENU_LAYOUT_H
#define G973F_MENU_LAYOUT_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#define MENU_MAX_LINES 48
#define MENU_MAX_TEXT 256
typedef struct {char Text[MENU_MAX_TEXT];bool Selected;unsigned Length;} menu_line;
typedef struct {menu_line Line[MENU_MAX_LINES];unsigned Count;bool Overflow;} menu_page;
typedef struct {unsigned Scale,Columns,Rows,LineHeight;} menu_fit;
/* Convert existing menu strings exactly enough for human-readable ASCII bitmap.
   Non-ASCII UTF-16 code units are exposed as U+XXXX, not silently omitted. */
static inline void menu_page_reset(menu_page*p){p->Count=0;p->Overflow=false;}
static inline bool menu_emit(menu_page*p,menu_line*l,unsigned c){
 if(c<32||c>126){
  static const char Hex[]="0123456789ABCDEF";
  if(l->Length+7>=MENU_MAX_TEXT){p->Overflow=true;return false;}
  l->Text[l->Length++]=' ';l->Text[l->Length++]='U';l->Text[l->Length++]='+';
  for(int i=12;i>=0;i-=4)l->Text[l->Length++]=Hex[(c>>i)&15];
 }else{
  if(l->Length+1>=MENU_MAX_TEXT){p->Overflow=true;return false;}
  l->Text[l->Length++]=(char)c;
 }
 l->Text[l->Length]=0;return true;
}
static inline bool menu_page_add(menu_page*p,const uint16_t*str,bool selected){
 if(!p||!str||p->Overflow)return false;
 while(*str){
  if(p->Count>=MENU_MAX_LINES){p->Overflow=true;return false;}
  menu_line*l=&p->Line[p->Count++];l->Length=0;l->Selected=selected;l->Text[0]=0;
  while(*str&&*str!='\r'&&*str!='\n')if(!menu_emit(p,l,*str++))return false;
  if(*str=='\r')str++;
  if(*str=='\n')str++;
 }
 return true;
}
static inline unsigned menu_take(const menu_line*l,unsigned pos,unsigned cols){
 unsigned remain=l->Length-pos,take=remain<cols?remain:cols;
 if(take<remain){unsigned cut=take;while(cut>0&&l->Text[pos+cut]!=' ')cut--;
  if(cut>=cols/2)take=cut;}
 return take;
}
static inline unsigned menu_rows(const menu_page*p,unsigned cols){
 unsigned rows=0;if(!p||p->Overflow||!cols)return 0;
 for(unsigned i=0;i<p->Count;i++){
  const menu_line*l=&p->Line[i];unsigned pos=0;
  if(!l->Length){rows++;continue;}
  while(pos<l->Length){unsigned take=menu_take(l,pos,cols);if(!take)return 0;pos+=take;while(pos<l->Length&&l->Text[pos]==' ')pos++;rows++;}
 }
 return rows;
}
static inline menu_fit menu_choose(const menu_page*p,unsigned w,unsigned h){
 menu_fit no={0};if(!p||p->Overflow||w<480||w>4096||h<480||h>4096)return no;
 for(unsigned scale=12;scale>=2;scale--){
  unsigned cols=(w-32)/(6*scale),height=9*scale,rows=menu_rows(p,cols);
  if(cols>=12&&rows&&rows<=(h-32)/height)return (menu_fit){scale,cols,rows,height};
 }
 return no;
}
#endif
