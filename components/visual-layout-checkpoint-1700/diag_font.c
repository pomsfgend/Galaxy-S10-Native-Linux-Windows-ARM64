#include "diag_font.h"
/* Original compact 5x7 geometric glyphs. Uppercase display intentionally;
 * unknown punctuation renders '?', never indexes beyond the table. */
static const uint8_t font[][7]={
 {14,17,19,21,25,17,14},/*0*/{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},{2,6,10,18,31,2,2},
 {31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14},
 {14,17,17,31,17,17,17},/*A*/{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
 {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,14},{17,17,17,31,17,17,17},
 {14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
 {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
 {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
 {0,0,0,0,0,0,0},/*space*/{0,0,0,31,0,0,0},/*-*/{0,4,4,0,4,4,0},/*:*/
 {1,1,2,4,8,16,16},/*slash*/{0,0,0,0,0,12,12},/*dot*/{0,0,0,0,0,0,31},/*_*/
 {0,0,31,0,31,0,0},/*=*/{14,17,1,2,4,0,4},/*?*/{4,4,4,31,4,4,4},/*+*/
 {2,4,8,8,8,4,2},/*(*/{8,4,2,2,2,4,8},/*)*/{4,4,4,4,4,4,4},/*|*/
 {17,2,4,8,17,0,0},/*%*/{0,0,0,0,0,4,8},/*,*/
};
static unsigned glyph(unsigned c){
 if(c>='a'&&c<='z')c-=32;
 if(c>='0'&&c<='9')return c-'0';
 if(c>='A'&&c<='Z')return c-'A'+10;
 switch(c){case ' ':return 36;case '-':return 37;case ':':return 38;case '/':return 39;case '.':return 40;case '_':return 41;case '=':return 42;case '+':return 44;case '(':return 45;case ')':return 46;case '|':return 47;case '%':return 48;case ',':return 49;default:return 43;}
}
unsigned g973f_diag_scale(unsigned w,unsigned h,unsigned cols,unsigned rows){
 if(w<64||h<64||!cols||!rows||cols>80||rows>40)return 0;
 unsigned x=(w-32)/(6*cols),y=(h-32)/(9*rows),s=x<y?x:y;
 if(s>12)s=12;return s;
}
bool g973f_diag_line(uint32_t*d,size_t n,unsigned w,unsigned h,unsigned s,const char*text,uint32_t fg,uint32_t bg){
 if(!d||!text||!w||w>4096||!h||h>128||!s||s>12||h<7*s||n!=(size_t)w*h)return false;
 for(size_t i=0;i<n;i++)d[i]=bg;
 unsigned cols=w/(6*s);
 for(unsigned c=0;c<cols&&text[c];c++){
  const uint8_t*g=font[glyph((unsigned char)text[c])];unsigned base=c*6*s;
  for(unsigned y=0;y<7;y++)for(unsigned x=0;x<5;x++)if(g[y]&(1u<<(4-x)))
   for(unsigned dy=0;dy<s;dy++)for(unsigned dx=0;dx<s;dx++)d[(size_t)(y*s+dy)*w+base+x*s+dx]=fg;
 }
 return true;
}
