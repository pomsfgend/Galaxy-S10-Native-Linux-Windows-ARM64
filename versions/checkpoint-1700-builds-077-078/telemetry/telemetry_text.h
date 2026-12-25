#ifndef G973F_TELEMETRY_TEXT_H
#define G973F_TELEMETRY_TEXT_H
#include <stdint.h>
#include <stdbool.h>
#define TELEMETRY_TEXT_CAP 80
static inline unsigned tele_text(uint16_t *d,unsigned n,const uint16_t*s){
 while(*s&&n+1<TELEMETRY_TEXT_CAP)d[n++]=*s++;
 return n;
}
static inline unsigned tele_int(uint16_t*d,unsigned n,int32_t v){
 if(v<0){d[n++]='-';v=-v;}
 if(v>=100)d[n++]=(uint16_t)('0'+v/100);
 if(v>=10)d[n++]=(uint16_t)('0'+(v/10)%10);
 d[n++]=(uint16_t)('0'+v%10);return n;
}
static inline void g973f_telemetry_text_ex(uint16_t d[TELEMETRY_TEXT_CAP],int32_t soc,int32_t cpu,bool stale){
 unsigned n=tele_text(d,0,(const uint16_t*)u"Заряд: ");
 if(soc>=0&&soc<=100){if(stale)d[n++]='~';n=tele_int(d,n,soc);d[n++]='%';}
 else d[n++]=0x2014;
 n=tele_text(d,n,(const uint16_t*)u"  /  CPU: ");
 if(cpu>=-40&&cpu<=150){n=tele_int(d,n,cpu);d[n++]=' ';d[n++]='C';}
 else d[n++]=0x2014;
 d[n++]='\r';d[n++]='\n';d[n]=0;
}
static inline void g973f_telemetry_text(uint16_t d[TELEMETRY_TEXT_CAP],int32_t soc,int32_t cpu){g973f_telemetry_text_ex(d,soc,cpu,false);}
#endif
