#ifndef G973F_TELEMETRY_CACHE_H
#define G973F_TELEMETRY_CACHE_H
#include <stdbool.h>
#include <stdint.h>
typedef enum {TELEMETRY_GOOD,TELEMETRY_TRANSIENT,TELEMETRY_INVALID} telemetry_result;
typedef struct {int32_t percent;uint8_t misses;bool stale;} telemetry_cache;
static inline void telemetry_cache_reset(telemetry_cache *c){*c=(telemetry_cache){.percent=-1};}
/* 2s nominal menu sampling; four misses retain last known for up to ~8s,
 * fifth miss clears; do not retain across explicit invalid/absent gauge. */
static inline bool telemetry_cache_update(telemetry_cache*c,telemetry_result r,int32_t soc){
 int32_t old=c->percent;bool stale=c->stale;
 if(r==TELEMETRY_GOOD&&soc>=0&&soc<=100){c->percent=soc;c->misses=0;c->stale=false;}
 else if(r==TELEMETRY_TRANSIENT&&c->percent>=0&&c->misses<4){++c->misses;c->stale=true;}
 else telemetry_cache_reset(c);
 return old!=c->percent||stale!=c->stale;
}
#endif
