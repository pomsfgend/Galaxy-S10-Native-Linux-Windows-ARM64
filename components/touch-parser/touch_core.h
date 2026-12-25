#ifndef G973F_TOUCH_CORE_H
#define G973F_TOUCH_CORE_H
#include <stdint.h>
#include <stdbool.h>
#define TG_MAX 10u
#define TG_REPORT_SIZE 62u
#define TG_DESC_MAX 1024u
typedef struct { uint16_t x,y; } tg_point;
/* corners TL,TR,BL,BR in raw sensor space; actual measurement required. */
typedef struct {tg_point corner[4]; uint16_t width_tenth_mm,height_tenth_mm; uint16_t tolerance;} tg_cal;
typedef struct {uint16_t minx,maxx,miny,maxy; bool swap,revx,revy;uint16_t width,height,tolerance;} tg_geometry;
typedef struct {uint16_t x,y;bool down,ignored;} tg_contact;
typedef struct {tg_geometry geometry;tg_contact contacts[TG_MAX];bool ready,poisoned;} tg_state;
typedef enum {TG_NO_REPORT, TG_REPORT, TG_BAD} tg_result;
bool tg_calibrate(const tg_cal*,tg_geometry*);
bool tg_init(tg_state*,const tg_cal*);
unsigned tg_descriptor(const tg_geometry*,uint8_t*,unsigned);
tg_result tg_event(tg_state*,const uint8_t[8],uint8_t[TG_REPORT_SIZE]);
#endif
