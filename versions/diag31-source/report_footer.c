#include "report_footer.h"
bool g973f_report_finish(char*p,size_t cap,size_t n,uint32_t crc,size_t*out){
 static const char h[]="0123456789ABCDEF";
 if(!out)return false;*out=0;
 if(!p||!n||n>=cap||cap-n<19||p[n]!='\0')return false;
 for(size_t i=0;i<n;i++)if((unsigned char)p[i]<32||(unsigned char)p[i]>126)return false;
 p[n++]=' ';p[n++]='C';p[n++]='R';p[n++]='C';p[n++]='=';
 for(unsigned i=0;i<8;i++)p[n++]=h[(crc>>(28-4*i))&15u];
 p[n++]=' ';p[n++]='E';p[n++]='N';p[n++]='D';p[n++]='\n';p[n]='\0';*out=n;return true;
}
