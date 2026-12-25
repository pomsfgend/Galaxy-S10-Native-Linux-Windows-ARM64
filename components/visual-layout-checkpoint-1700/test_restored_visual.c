#include "diag_font.h"
#include "menu_layout.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 uint32_t b[128*16];size_t n=sizeof b/sizeof b[0];
 assert(g973f_diag_line(b,n,128,16,2,"ARM64!",0xffffff,0x0));
 unsigned lit=0;for(size_t i=0;i<n;++i)lit+=(b[i]==0xffffff);assert(lit>0&&lit<n);
 assert(!g973f_diag_line(b,n-1,128,16,2,"ARM64",0xffffff,0x0));
 assert(!g973f_diag_line(b,n,128,16,0,"ARM64",0xffffff,0x0));
 assert(g973f_diag_scale(1440,3040,30,20)>0);
 menu_page p;menu_page_reset(&p);const uint16_t text[]={'U','E','F','I',' ',0x41b,0};
 assert(menu_page_add(&p,text,true));assert(p.Count==1&&p.Line[0].Selected);
 menu_fit f=menu_choose(&p,1440,3040);assert(f.Scale&&f.Rows==1);
 assert(menu_rows(&p,0)==0);assert(menu_choose(&p,100,100).Scale==0);
 puts("PASS restored visual font/layout: synthetic pixels, bounds checks, menu fit");return 0;
}