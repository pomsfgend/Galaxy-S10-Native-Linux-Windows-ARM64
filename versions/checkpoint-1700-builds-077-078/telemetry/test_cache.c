#include "telemetry_cache.h"
#include "telemetry_text.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 telemetry_cache c;telemetry_cache_reset(&c);assert(c.percent==-1&&!c.stale);
 assert(telemetry_cache_update(&c,TELEMETRY_GOOD,97)&&c.percent==97);
 for(int n=0;n<4;n++){assert(telemetry_cache_update(&c,TELEMETRY_TRANSIENT,-1)==(n==0));assert(c.stale&&c.percent==97);}
 assert(telemetry_cache_update(&c,TELEMETRY_TRANSIENT,-1)&&c.percent==-1&&!c.stale);
 assert(telemetry_cache_update(&c,TELEMETRY_GOOD,96)&&c.percent==96&&!c.stale);
 assert(telemetry_cache_update(&c,TELEMETRY_INVALID,-1)&&c.percent==-1&&!c.stale);
 assert(!telemetry_cache_update(&c,TELEMETRY_TRANSIENT,-1));
 uint16_t text[TELEMETRY_TEXT_CAP];g973f_telemetry_text_ex(text,97,-32768,true);
 bool found=false;for(unsigned i=0;text[i];i++)if(text[i]=='~')found=true;assert(found);
 g973f_telemetry_text(text,97,-32768);for(unsigned i=0;text[i];i++)assert(text[i]!='~');
 puts("TELEMETRY CACHE PASS");
}
