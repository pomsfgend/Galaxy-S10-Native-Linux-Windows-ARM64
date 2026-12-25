#include "boot_reason.h"
static bool separator(char c){return c==0||c==' '||c=='\t'||c=='\n'||c=='\r';}
static bool token(const char *p,size_t n,const char*q){
 size_t i=0;while(i<n&&q[i]&&p[i]==q[i])++i;return i==n&&!q[i];
}
bool g973f_charger_bootarg(const char*s,size_t n,bool fdt_verified){
 if(!fdt_verified||!s||!n||n>16384u)return false;
 size_t i=0;while(i<n&&s[i]){
  while(i<n&&s[i]&&separator(s[i]))++i;
  size_t start=i;while(i<n&&!separator(s[i]))++i;
  if(token(s+start,i-start,"lpcharge=1")||token(s+start,i-start,"androidboot.mode=charger"))
   return i<n;
 }
 return false;
}
