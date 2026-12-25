#include "touch_y771.h"
bool y771_batch_length(const uint8_t *b,size_t len,size_t *bytes) {
    if (!b || !bytes || len!=Y771_EVENT_BYTES) return false;
    if (b[0]==0) { *bytes=0; return true; }
    unsigned count=(b[7]&0x1fu)+1u;
    if (count>Y771_BATCH_MAX) return false;
    *bytes=count*Y771_EVENT_BYTES;
    return true;
}
enum Y771Kind y771_decode(const uint8_t *b,size_t len,struct Y771Event *o) {
    if (!b||!o||len!=Y771_EVENT_BYTES) return Y771_INVALID;
    *o=(struct Y771Event){0};
    o->remaining=b[7]&0x1fu;
    if (b[0]==0 || (b[0]&3u)==3u) return o->kind=Y771_EMPTY;
    if ((b[0]&3u)==1u) return o->kind=Y771_STATUS;
    if ((b[0]&3u)==2u) return o->kind=Y771_GESTURE;
    unsigned id=(b[0]>>2)&0xfu, act=b[0]>>6;
    if (!id||id>11||!act) return o->kind=Y771_INVALID;
    o->contact_id=(uint8_t)(id-1u); o->action=(uint8_t)act;
    o->x=(uint16_t)(((uint16_t)b[1]<<4)|(b[3]>>4));
    o->y=(uint16_t)(((uint16_t)b[2]<<4)|(b[3]&0xf));
    o->major=b[4]; o->minor=b[5];o->pressure=b[6]&0x3f;
    o->type=(uint8_t)(((b[6]>>6)<<2)|(b[7]>>6));
    o->max_energy=(b[7]&0x20)!=0;
    o->normal_finger=(o->contact_id<10&&o->type==0);
    return o->kind=Y771_COORD;
}
