#include "telemetry_cache.h"
#include "telemetry_text.h"
bool smoke(telemetry_cache*c,uint16_t*d,int32_t soc){bool b=telemetry_cache_update(c,TELEMETRY_GOOD,soc);g973f_telemetry_text_ex(d,c->percent,-32768,c->stale);return b;}
