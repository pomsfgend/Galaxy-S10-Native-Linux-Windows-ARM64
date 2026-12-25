#ifndef G973F_TOUCH_POINTER_CORE_H
#define G973F_TOUCH_POINTER_CORE_H
#include "touch_y771.h"
#define TOUCH_QUEUE_MAX 64
typedef enum { TOUCH_ROT_0,TOUCH_ROT_90,TOUCH_ROT_180,TOUCH_ROT_270 } touch_rotation;
typedef struct {uint16_t Width,Height;touch_rotation Rotation;bool MirrorX,MirrorY;bool CornersVerified;} touch_map;
typedef struct {uint16_t X,Y;bool Down;} touch_point;
typedef struct {touch_map Map;touch_point Queue[TOUCH_QUEUE_MAX];unsigned Head,Count;uint8_t ActiveId;bool Active,Fault;} touch_core;
bool touch_map_point(const touch_map*,uint16_t,uint16_t,touch_point*);
bool touch_core_init(touch_core*,const touch_map*);
bool touch_core_feed(touch_core*,const uint8_t*,size_t);
bool touch_core_get(touch_core*,touch_point*);
void touch_core_fault(touch_core*);
typedef struct {uint16_t X0,Y0,X1,Y1;unsigned Item;} touch_hitbox;
typedef struct {bool Armed,Tracking;uint16_t X,Y;unsigned Item;} touch_tap;
bool touch_tap_event(touch_tap*,const touch_point*,const touch_hitbox*,unsigned,unsigned*);
#endif
