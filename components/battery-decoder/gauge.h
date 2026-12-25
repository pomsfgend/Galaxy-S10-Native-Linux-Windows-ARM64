#ifndef G973F_GAUGE_H
#define G973F_GAUGE_H
#include <stdint.h>
#include <stdbool.h>
#define G_FULL 1000u
#define G_ONLINE 1u
#define G_DISCHARGING 2u
#define G_CHARGING 4u
typedef struct { uint16_t status0,soc,vcell,avg,design,full,status1; uint8_t input,details0,details1,mode; } gauge_raw;
typedef struct { uint32_t cap,design,voltage,state; int32_t rate; } gauge_sample;
enum gauge_result { GAUGE_OK,GAUGE_ABSENT,GAUGE_UNKNOWN };
enum gauge_result g973f_gauge_decode(const gauge_raw*,gauge_sample*);
#endif

