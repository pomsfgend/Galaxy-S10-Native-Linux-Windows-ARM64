#ifndef G973F_ADAPTIVE_PUMP_H
#define G973F_ADAPTIVE_PUMP_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { uint8_t short_count; } g973f_pump_state;
static inline uint32_t g973f_pump_delay(g973f_pump_state *s, bool successful_bulk_data){
 /* Idle/errors/old ABI preserve 1ms. Bound shortened waits to two,
    then a mandatory normal wait, even if traffic never stops. */
 if(!s)return 1000;
 if(!successful_bulk_data||s->short_count>=2){s->short_count=0;return 1000;}
 s->short_count++;return 500;
}
#endif
