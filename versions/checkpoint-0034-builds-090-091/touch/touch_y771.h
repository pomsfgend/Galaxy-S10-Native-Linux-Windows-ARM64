#ifndef S10_TOUCH_Y771_H
#define S10_TOUCH_Y771_H
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
/* Pure parser for documented Samsung sec_ts/y771 records, no hardware I/O.
   Do not treat status/gesture/wet/palm/hover as a normal confident finger. */
#define Y771_EVENT_BYTES 8u
#define Y771_BATCH_MAX 31u
enum Y771Kind { Y771_INVALID, Y771_EMPTY, Y771_COORD, Y771_STATUS, Y771_GESTURE };
struct Y771Event {
    enum Y771Kind kind;
    uint16_t x,y;
    uint8_t contact_id; /* 0..10; 10 is reserved hover index */
    uint8_t action,type,pressure,major,minor,remaining;
    bool max_energy,normal_finger;
};
/* Accept exact frame count derived from first record. No 64-record y761 guess. */
bool y771_batch_length(const uint8_t *first,size_t len,size_t *bytes);
enum Y771Kind y771_decode(const uint8_t *buf,size_t len,struct Y771Event *out);
#endif
